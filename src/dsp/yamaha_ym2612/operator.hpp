// An abstraction of a single operator from the Yamaha YM2612.
// Modified 2026-12-29 for Potato Chips from MAME 0.172 fm.cpp
// (GPL-2.0-or-later, Jarek Burczynski and Tatsuyuki Satoh).
// See docs/licenses/THIRD-PARTY.txt for the source and adaptation.
// Historical credits for the previous implementation:
// Copyright 2020 Christian Kauten
// Copyright 2006 Shay Green
// Copyright 2001 Jarek Burczynski
// Copyright 1998 Tatsuyuki Satoh
// Copyright 1997 Nicola Salmoria and the MAME team
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//

#ifndef DSP_YAMAHA_YM2612_OPERATOR_HPP_
#define DSP_YAMAHA_YM2612_OPERATOR_HPP_

#include "../exceptions.hpp"
#include "tables.hpp"

namespace YamahaYM2612 {

/// One lane's clock conversions and shared envelope and LFO timebase.
struct OperatorContext {
    const Tables* tables = &Tables::shared();
    uint32_t increments[4096];
    int32_t detune[8][32];
    uint32_t wrap = 0;
    uint32_t eg_cnt = 0;
    uint32_t eg_timer = 0;
    uint32_t lfo_timer = 0;
    uint32_t envelope_step = 0;
    uint32_t modulation_step = 0;
    uint32_t period = uint32_t(LFO_SAMPLES_PER_STEP[0]) << 24;
    unsigned position = 0;

    void reset() {
        eg_cnt = eg_timer = lfo_timer = position = 0;
        set_lfo(0);
    }

    /// Scale MAME's 12-bit F-number and detune tables to the Rack clock.
    void set_sample_rate(float rate, float clock) {
        if (!(rate > 0 && clock > 0)) throw DSPException("Invalid YM2612 clock");
        const float ratio = clock / rate;
        envelope_step = static_cast<uint32_t>(4096 * ratio);
        modulation_step = static_cast<uint32_t>(1048576 * ratio);
        wrap = static_cast<uint32_t>(8388608 * ratio);
        for (unsigned i = 0; i < 4096; ++i)
            increments[i] = static_cast<uint32_t>(i * 2048 * ratio);
        for (unsigned i = 0; i < 128; ++i) {
            const int delta = static_cast<int>(DT_TAB[i] * 64 * ratio);
            detune[i / 32][i % 32] = delta;
            detune[4 + i / 32][i % 32] = -delta;
        }
    }

    void set_lfo(uint8_t speed) {
        period = uint32_t(LFO_SAMPLES_PER_STEP[speed & 7]) << 24;
    }

    /// Inverted AM triangle starts at 126. Each PM position spans four AM ticks.
    unsigned amplitude() const {
        return 2 * (position < 64 ? 63 - position : position - 64);
    }

    /// Finish one host frame. At the default clock the EG ticks at 256 kHz.
    template<typename Tick>
    void advance(Tick tick) {
        lfo_timer += modulation_step;
        while (lfo_timer >= period) {
            lfo_timer -= period;
            position = (position + 1) % 128;
        }
        eg_timer += envelope_step;
        constexpr uint32_t PERIOD = 3 * 4096;
        while (eg_timer >= PERIOD) {
            eg_timer -= PERIOD;
            tick(++eg_cnt);
        }
    }
};

/// MAME eg_rate_select and eg_rate_shift expressed as rate intervals.
struct EnvelopeRate {
    unsigned base = 0;
    unsigned shift = 0;
    unsigned row = 18;

    void select(unsigned key, bool attack = false) {
        const unsigned rate = base + key;
        shift = rate >= 32 && rate < 76 ? (79 - rate) / 4 : 0;
        if (rate < 32) row = 18;
        else if (rate < 80) row = rate % 4;
        else if (rate < 92) row = rate - 76;
        else row = attack && rate >= 94 ? 17 : 16;
    }

    /// A skipped clock differs from a scheduled increment of zero.
    int increment(uint32_t clock) const {
        if (clock & ((1u << shift) - 1)) return -1;
        return EG_INC[row * 8 + ((clock >> shift) & 7)];
    }
};

/// An independently keyed OPN slot with 16 fractional phase bits.
struct Operator {
    friend struct TestAccess;

 private:
    enum Stage { SILENT, RELEASE, SUSTAIN, DECAY, ATTACK };
    Stage env_stage = SILENT;
    EnvelopeRate rates[5];
    int volume = MAX_ATT_INDEX;
    int sustain = 0;
    unsigned level = 0;
    unsigned latched = MAX_ATT_INDEX;
    bool ssg_enabled = false;
    unsigned am_shift = 8;
    unsigned pm_depth = 0;
    unsigned scale = 3;
    unsigned key_rate = 0;
    unsigned key = 0;
    unsigned pitch = 0;
    unsigned multiple = 1;
    unsigned tuning = 0;
    uint32_t base_step = 0;
    uint32_t step_size = 0;
    uint32_t phase = 0;

    /// Zero holds indefinitely. Nonzero rates span two key-rate indices.
    void set_rate(Stage stage, uint8_t value) {
        const unsigned code = value & 31;
        rates[stage].base = code ? 32 + 2 * code : 0;
        rates[stage].select(key_rate, stage == ATTACK);
    }

 public:
    bool is_gate_open = false;

    static int16_t clip(int16_t sample) {
        if (sample < -8192) return -8192;
        return sample > 8191 ? 8191 : sample;
    }

    /// A Rack reset silences the envelope but keeps phase for soft key-on.
    void reset() {
        const uint32_t saved = phase;
        *this = Operator();
        phase = saved;
        set_release_rate(0);
    }

    void set_gate(bool open, bool soft = false) {
        if (open == is_gate_open) return;
        is_gate_open = open;
        if (open) {
            if (!soft) phase = 0;
            env_stage = ATTACK;
        } else if (env_stage != SILENT) {
            env_stage = RELEASE;
        }
    }

    /// Convert Rack Hz to the existing block-2 tuning convention.
    bool set_frequency(const OperatorContext& context, float hz) {
        unsigned block = 2;
        if (!(hz > 0)) hz = 0;
        while (hz >= 1024 && block < 7) {
            hz *= 0.5f;
            ++block;
        }
        // Round to single precision before truncating to the register value.
        const float scaled = static_cast<float>(hz / 1.458);
        const unsigned number = scaled >= 703 ? 702 : static_cast<unsigned>(scaled);
        pitch = block * 2048 + number;
        key = 4 * block + OPN_FKTABLE[number / 128];
        const uint32_t previous = base_step;
        base_step = context.increments[2 * number] >> (7 - block);
        return previous != base_step;
    }

    bool set_multiplier(uint8_t value = 1) {
        const unsigned previous = multiple;
        multiple = (value & 15) ? 2 * (value & 15) : 1;
        return previous != multiple;
    }

    bool set_detune(uint8_t value = 4) {
        const unsigned previous = tuning;
        tuning = value & 7;
        return previous != tuning;
    }

    bool set_rate_scale(uint8_t value) {
        const unsigned previous = scale;
        scale = 3 - (value & 3);
        return previous != scale;
    }

    void set_attack_rate(uint8_t value) { set_rate(ATTACK, value); }
    void set_decay_rate(uint8_t value) { set_rate(DECAY, value); }
    void set_sustain_rate(uint8_t value) { set_rate(SUSTAIN, value); }
    void set_release_rate(uint8_t value) {
        rates[RELEASE].base = 34 + 4 * (value & 15);
        rates[RELEASE].select(key_rate);
    }

    void set_total_level(uint8_t value) { level = (value & 127) * 8; }
    void set_sustain_level(uint8_t value) {
        const int code = value & 15;
        sustain = 32 * (code == 15 ? 31 : code);
    }
    void set_ssg_enabled(bool enabled = false) { ssg_enabled = enabled; }
    void set_fm_sensitivity(uint8_t value) { pm_depth = value & 7; }
    void set_am_sensitivity(uint8_t value) { am_shift = LFO_AMS_DEPTH_SHIFT[value & 3]; }

    /// The Rack pitch latch includes detune until the next frequency write.
    void refresh_phase_and_envelope(const OperatorContext& context) {
        base_step += context.detune[tuning][key];
        step_size = (base_step * multiple) / 2;
        key_rate = key >> scale;
        for (unsigned i = RELEASE; i <= ATTACK; ++i)
            rates[i].select(key_rate, i == ATTACK);
    }

    /// Potato Chips loop mode checks the half-range boundary before audio.
    /// A slow attack can repeatedly reset phase until it crosses that boundary.
    void update_ssg_envelope_generator() {
        if (!ssg_enabled || volume < 512 || env_stage <= RELEASE) return;
        phase = 0;
        if (env_stage == ATTACK) return;
        if (rates[ATTACK].row == 17) {
            volume = 0;
            env_stage = sustain ? DECAY : SUSTAIN;
        } else {
            env_stage = ATTACK;
        }
    }

    /// Adapt advance_eg_channel to the Rack loop and release policy.
    void update_envelope_generator(uint32_t clock) {
        const int amount = rates[env_stage].increment(clock);
        if (amount >= 0 && env_stage != SILENT) {
            if (env_stage == ATTACK) {
                // Round attenuation reduction up, including the last unit.
                volume -= ((volume + 1) * amount + 15) / 16;
                if (volume <= 0) {
                    volume = 0;
                    env_stage = DECAY;
                }
            } else if (env_stage == RELEASE) {
                volume += amount;
                if (volume >= MAX_ATT_INDEX) {
                    volume = MAX_ATT_INDEX;
                    env_stage = SILENT;
                }
            } else {
                volume += ssg_enabled ? 4 * amount : amount;
                if (env_stage == DECAY) {
                    if (volume >= sustain) env_stage = SUSTAIN;
                } else if (ssg_enabled && volume >= int(ENV_QUIET)) {
                    phase = 0;
                    volume = MAX_ATT_INDEX;
                    env_stage = ATTACK;
                } else if (volume > MAX_ATT_INDEX) {
                    volume = MAX_ATT_INDEX;
                }
            }
        }
        latched = volume + level;
    }

    /// op_calc and op_calc1 share a logarithmic lookup. PM uses phase units.
    int sample(const OperatorContext& context, int32_t modulation) const {
        const unsigned attenuation = latched + (context.amplitude() >> am_shift);
        if (attenuation >= ENV_QUIET) return 0;
        const unsigned angle = ((phase >> 16) + (uint32_t(modulation) >> 16)) & 1023;
        const unsigned index = 8 * attenuation + context.tables->sine[angle];
        return index < LEVEL_COUNT ? context.tables->levels[index] : 0;
    }

    /// Vibrato temporarily adjusts the 12-bit F-number and its detune key.
    void update_phase_counters(const OperatorContext& context) {
        const int offset = context.tables->offsets[(pitch >> 4) & 127][pm_depth][context.position / 4];
        if (!offset) {
            phase += step_size;
            return;
        }
        const unsigned adjusted = pitch * 2 + offset;
        const unsigned block = (adjusted >> 12) & 7;
        const unsigned number = adjusted & 4095;
        const unsigned code = block * 4 + OPN_FKTABLE[number >> 8];
        int delta = int(context.increments[number] >> (7 - block)) + context.detune[tuning][code];
        if (delta < 0) delta += context.wrap;
        phase += (uint32_t(delta) * multiple) / 2;
    }
};

/// Two-sample OPN feedback delay shared by both module types.
struct Feedback {
    int previous = 0;
    int current = 0;
    int gain = 0;

    void set(uint8_t value) {
        const unsigned code = value & 7;
        gain = code ? 64 << code : 0;
    }

    /// The previous sample feeds the routing network during this frame.
    int process(const Operator& op, const OperatorContext& context, int16_t pm = 0) {
        const int modulation = (previous + current) * gain + pm * 32768;
        previous = current;
        current = op.sample(context, modulation);
        return previous;
    }
};

}  // namespace YamahaYM2612
#endif  // DSP_YAMAHA_YM2612_OPERATOR_HPP_
