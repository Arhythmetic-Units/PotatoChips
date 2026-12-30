// Native OPL3 synthesis and host conversion for one polyphonic lane.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DSP_YAMAHA_YMF262_VOICE_HPP_
#define DSP_YAMAHA_YMF262_VOICE_HPP_

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include "../../../vendor/ymfm/ymfm_opl.h"

namespace YamahaYMF262 {

constexpr double RATE = 14318180.0 / 288;
enum Mode { TWO, FOUR, RHYTHM, SINGLE };

/// Quantize C4-relative octaves to the finest available block.
inline unsigned pitch(float octaves) {
    if (!std::isfinite(octaves)) octaves = 0;
    double f = 261.6255653 * 1048576 / RATE * std::exp2(std::max(-16.f, std::min(5.f, octaves)));
    unsigned block = 0;
    while (f >= 1023.5 && block < 7) {
        f *= 0.5;
        ++block;
    }
    return (block << 10) | unsigned(std::max(1., std::min(1023., f + .5)));
}

/// Fractional-delay Blackman sinc bank shared by all lanes of a module.
struct Converter {
    enum { TAPS = 32, PHASES = 256 };
    float kernel[PHASES][TAPS];
    double step;
    Converter() { configure(48000); }

    void configure(double rate) {
        if (!std::isfinite(rate)) rate = 48000;
        step = RATE / std::max(8000., std::min(384000., rate));
        const double cutoff = std::min(.4 / step, .414);
        const double pi = 3.141592653589793;
        for (int p = 0; p < PHASES; ++p) {
            double sum = 0;
            for (int i = 0; i < TAPS; ++i) {
                const double x = i - 15. - double(p) / PHASES;
                const double w = .42 + .5 * std::cos(pi * x / 16) + .08 * std::cos(pi * x / 8);
                kernel[p][i] = x ? w * std::sin(2 * pi * cutoff * x) / (pi * x) : 2 * cutoff;
                sum += kernel[p][i];
            }
            for (float& c : kernel[p]) c /= sum;
        }
    }
};

/// One active channel, pair, percussion cluster or isolated modulator.
/// Storage for the engine and its cold snapshot is allocated at construction.
class Voice : private ymfm::ymfm_interface {
    using Engine = ymfm::fm_engine_base<ymfm::opl3_registers>;
    Engine engine;
    std::vector<uint8_t> cold;
    Mode mode = TWO;
    std::array<uint8_t, 512> desired{}, applied{};
    std::array<bool, 512> pending{};
    std::array<unsigned, 512> queue{};
    unsigned first = 0, count = 0, startup = 0;
    uint8_t events[64]{};
    unsigned head = 0, size = 0, keys = 0, writes = 0;
    int last = 0, older = 0;
    double fraction = 0, integrated = 0;
    float history[4][2 * Converter::TAPS]{};
    unsigned pos = 0;

    /// Merge key bits only at dispatch so pitch and depth edits cannot
    /// resurrect a released note or consume a queued edge.
    void dispatch() {
        const unsigned key_reg = mode == RHYTHM ? 0xbd : 0xb0;
        unsigned reg;
        uint8_t value;
        if (size && !startup) {
            keys = events[head++ % 64];
            --size;
            ++writes;
            reg = key_reg;
            value = applied[reg];
        } else if (count) {
            reg = queue[first++ % queue.size()];
            --count;
            if (startup) --startup;
            pending[reg] = false;
            value = applied[reg] = desired[reg];
        } else
            return;
        if (reg == key_reg) value |= keys;
        engine.write(reg, value);
    }

 public:
    Voice() : engine(*this) {
        engine.reset();
        ymfm::ymfm_saved_state state(cold, true);
        engine.save_restore(state);
    }

    void reset(Mode next) {
        ymfm::ymfm_saved_state state(cold, false);
        engine.save_restore(state);
        mode = next;
        first = count = startup = head = size = keys = writes = pos = 0;
        last = older = 0;
        fraction = integrated = 0;
        for (auto& bus : history) std::fill_n(bus, 2 * Converter::TAPS, 0.f);
        desired.fill(0);
        applied.fill(0);
        pending.fill(false);
        write(0x105, 1);
        if (mode == FOUR) write(0x104, 1);
    }

    /// One pending entry per address, in first-change order.
    void write(unsigned reg, uint8_t value) {
        if (reg >= desired.size() || desired[reg] == value) return;
        desired[reg] = value;
        if (pending[reg]) return;
        pending[reg] = true;
        queue[(first + count++) % queue.size()] = reg;
    }

    void prepare() { startup = count; }
    unsigned key_writes() const { return writes; }

    /// A retrigger is atomic. Leave room for five independent drum falls.
    bool key(unsigned mask, bool retrigger = false) {
        mask &= mode == RHYTHM ? 31 : 32;
        const unsigned previous = size ? events[(head + size - 1) % 64] : keys;
        if (!retrigger && previous == mask) return true;
        if (size + 1 + retrigger > 59 && (retrigger || (mask & ~previous))) {
            if ((previous & mask) != previous) events[(head + size++) % 64] = previous & mask;
            return false;
        }
        if (retrigger) events[(head + size++) % 64] = 0;
        events[(head + size++) % 64] = mask;
        return true;
    }

    /// One register transaction per 288 clocks. Return signed native DAC units.
    Engine::output_data native(int pm = 0) {
        dispatch();
        Engine::output_data out;
        out.clear();
        const unsigned mask = mode == RHYTHM ? 0x1c0 : 1;
        engine.clock(mask);
        if (mode == SINGLE) {
            auto* op = engine.debug_operator(0);
            const unsigned fb = engine.regs().ch_feedback(0);
            const int feedback = fb ? (last + older) >> (10 - fb) : 0;
            older = last;
            last = op->compute_volume(op->phase() + feedback + pm, engine.regs().lfo_am_offset(0));
            out.data[0] = last;
        } else {
            engine.output(out, 0, 32767, mask);
            out.clamp16();
        }
        return out;
    }

    /// Integrate each held PM sample over its overlap with native intervals.
    /// Double-write history so every convolution reads a contiguous window.
    void process(const Converter& filter, float* output, float volts = 0, float amount = 0) {
        if (!std::isfinite(volts)) volts = 0;
        if (!std::isfinite(amount)) amount = 0;
        const double pm = std::max(-10.f, std::min(10.f, volts)) *
                          std::max(-1.f, std::min(1.f, amount)) * (1024. / 5.);
        if (!amount) integrated = 0;
        double remaining = filter.step;
        const int buses = mode == SINGLE ? 1 : 4;
        while (fraction + remaining >= 1.) {
            const double duration = 1. - fraction;
            const auto sample = native(int(std::round(integrated + pm * duration)));
            for (int b = 0; b < buses; ++b)
                history[b][pos] = history[b][pos + Converter::TAPS] = sample.data[b];
            pos = (pos + 1) % Converter::TAPS;
            remaining = std::max(0., remaining - duration);
            fraction = integrated = 0;
        }
        fraction += remaining;
        integrated += remaining * pm;
        const float* taps = filter.kernel[unsigned(fraction * Converter::PHASES)];
        for (int b = 0; b < buses; ++b) {
            float sum = 0;
            for (unsigned i = 0; i < Converter::TAPS; ++i) sum += taps[i] * history[b][pos + i];
            output[b] = sum * (5.f / 8192);
        }
    }
};

}  // namespace YamahaYMF262
#endif  // DSP_YAMAHA_YMF262_VOICE_HPP_
