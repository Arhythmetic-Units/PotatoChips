// Patchable OPM slot with native feedback and bidirectional rate conversion.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DSP_YAMAHA_YM2151_OPERATOR_HPP_
#define DSP_YAMAHA_YM2151_OPERATOR_HPP_

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include "../../../vendor/ymfm/ymfm_opm.h"
#include "../../../vendor/ymfm/ymfm_fm.ipp"

namespace YamahaYM2151 {

/// Fractional-delay Blackman sinc, normalized separately at each phase.
struct Conversion {
    static constexpr double NATIVE_RATE = 3579545.0 / 64;
    enum { TAPS = 24, PHASES = 128 };
    struct Kernel {
        float taps[PHASES + 1][TAPS];

        void prepare(double cutoff) {
            const double pi = 3.141592653589793;
            for (int p = 0; p <= PHASES; ++p) {
                double sum = 0;
                for (int i = 0; i < TAPS; ++i) {
                    const double x = i - (TAPS / 2 - 1) - double(p) / PHASES;
                    const double a = 2 * pi * x / TAPS;
                    const double window = .42 + .5 * std::cos(a) + .08 * std::cos(2 * a);
                    taps[p][i] = window * (x ? std::sin(2 * pi * cutoff * x) / (pi * x)
                                             : 2 * cutoff);
                    sum += taps[p][i];
                }
                for (float& tap : taps[p]) tap /= sum;
            }
        }
    };
    Kernel input, output;
    double ratio = 1;

    /// Shared by all lanes. Only rebuild on host sample rate changes.
    void prepare(double rate) {
        rate = std::isfinite(rate) ? std::max(8000., std::min(384000., rate)) : 48000.;
        ratio = NATIVE_RATE / rate;
        const double cutoff = std::min(20000., .4 * rate);
        input.prepare(cutoff / rate);
        output.prepare(cutoff / NATIVE_RATE);
    }
};

/// Mirrored history keeps each convolution contiguous, newest sample first.
struct SampleHistory {
    float samples[2 * Conversion::TAPS]{};
    int head = 0;

    void push(float value) {
        if (!head) head = Conversion::TAPS;
        --head;
        samples[head] = samples[head + Conversion::TAPS] = value;
    }
    float read(const Conversion::Kernel& kernel, double fraction) const {
        const float* taps = kernel.taps[int(fraction * Conversion::PHASES + .5)];
        float sum = 0;
        for (int i = 0; i < Conversion::TAPS; ++i) sum += taps[i] * samples[head + i];
        return sum;
    }
};

/// One channel-zero M1. ymfm owns the register bank and slot storage.
/// Only this operator clocks. The engine allocates once at construction.
class Operator : private ymfm::ymfm_interface {
    ymfm::fm_engine_base<ymfm::opm_registers> engine;
    ymfm::fm_operator<ymfm::opm_registers>& slot;
    ymfm::opm_registers initial;
    uint32_t envelope = 0;
    int older = 0, recent = 0;
    bool dirty = true;
    uint64_t keys = 0;
    unsigned count = 0, delivered = 0;
    double phase = 0;
    SampleHistory modulation, audio;
    bool modulating = false;

 public:
    Operator() : engine(*this), slot(*engine.debug_operator(0)) {
        initial.reset();
        reset();
    }

    /// Copy pristine registers including the mutable noise waveform table.
    void reset() {
        engine.regs() = initial;
        slot.reset();
        envelope = keys = count = delivered = 0;
        older = recent = 0;
        dirty = true;
        phase = 0;
        modulation = audio = {};
        modulating = false;
    }

    void write(uint8_t address, uint8_t value) {
        uint32_t channel, mask;
        engine.regs().write(address, value, channel, mask);
        dirty = true;
    }

    /// C4 at zero volts, nearest 1/64 semitone in the OPM key range.
    void pitch(float volts) {
        const int steps = int(std::round(std::max(0., std::min(6143., 3008. + 768. * volts))));
        const int note = steps / 64;
        write(0x28, note + note / 3);
        write(0x30, (steps % 64) * 4);
    }

    /// Packed FIFO, low bit first. Reserve one release and reject whole
    /// retriggers on overload. A held gate can retry a rejected rise.
    bool key(bool high, bool retrigger = false) {
        const unsigned needed = high && retrigger ? 2 : 1;
        if (count + needed > (high ? 63u : 64u)) return false;
        count += needed;
        if (high) keys |= uint64_t(1) << (count - 1);
        return true;
    }
    unsigned key_writes() const { return delivered; }

    /// PM in 1/1024-cycle units. Keep both preceding samples at native gain.
    int native_step(int offset) {
        if (count) {
            slot.keyonoff(keys & 1, ymfm::KEYON_NORMAL);
            keys >>= 1;
            --count;
            ++delivered;
            dirty = true;
        }
        if (dirty) {
            slot.prepare();
            dirty = false;
        }
        auto& regs = engine.regs();
        if ((++envelope & 3) == 3) ++envelope;
        slot.clock(envelope, regs.clock_noise_and_lfo());
        const int feedback = regs.ch_feedback(0);
        const int sum = older + recent;
        const int divisor = 1 << (10 - feedback);
        const int fb = feedback ? (sum < 0 ? (sum - divisor + 1) / divisor : sum / divisor) : 0;
        older = recent;
        recent = slot.compute_volume(slot.phase() + uint32_t(fb) + uint32_t(offset),
                                     regs.lfo_am_offset(0));
        return recent;
    }

    /// Advance one host frame. A zero amount also flushes the PM converter.
    float process(const Conversion& rate, float volts, float amount) {
        if (!std::isfinite(volts)) volts = 0;
        if (!std::isfinite(amount)) amount = 0;
        if (amount) {
            modulation.push(std::max(-10.f, std::min(10.f, volts)) *
                            std::max(-1.f, std::min(1.f, amount)) * (1024.f / 5));
        } else if (modulating) {
            modulation = {};
        }
        modulating = amount != 0;
        phase += rate.ratio;
        while (phase >= 1) {
            phase -= 1;
            const int pm = modulating ? int(std::round(modulation.read(rate.input, phase / rate.ratio))) : 0;
            audio.push(native_step(pm));
        }
        return audio.read(rate.output, 1 - phase) * (5.f / 8192);
    }
};

}  // namespace YamahaYM2151
#endif  // DSP_YAMAHA_YM2151_OPERATOR_HPP_
