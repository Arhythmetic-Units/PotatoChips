// A 4-operator FM synthesizer based on Yamaha YM2612 emulation.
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

#ifndef DSP_YAMAHA_YM2612_VOICE4OP_HPP_
#define DSP_YAMAHA_YM2612_VOICE4OP_HPP_

#include "operator.hpp"

namespace YamahaYM2612 {

/// A single OPN channel with separately tunable, independently keyed slots.
struct Voice4Op {
    friend struct TestAccess;
    static constexpr unsigned NUM_OPERATORS = 4;
    static constexpr unsigned NUM_ALGORITHMS = 8;

 private:
    OperatorContext state;
    Operator operators[NUM_OPERATORS];  // Panel order, independent of register order.
    Feedback delay;
    unsigned algorithm = 0;
    int memory = 0;
    bool dirty = true;

    /// MAME op_calc accepts modulation in half sine-table steps.
    int run(unsigned index, int input) const {
        return operators[index].sample(state, input * 32768);
    }

    /// Direct signal paths equivalent to setup_connection and chan_calc.
    /// Algorithms 4, 6 and 7 retain the memory latch during route changes.
    int mix(int first) {
        const int saved = memory;
        switch (algorithm) {
        case 0:
            memory = run(1, first);
            return run(3, run(2, saved));
        case 1:
            memory = first + run(1, 0);
            return run(3, run(2, saved));
        case 2:
            memory = run(1, 0);
            return run(3, first + run(2, saved));
        case 3:
            memory = run(1, first);
            return run(3, saved + run(2, 0));
        case 4:
            return run(1, first) + run(3, run(2, 0));
        case 5:
            memory = first;
            return run(1, first) + run(2, saved) + run(3, first);
        case 6:
            return run(1, first) + run(2, 0) + run(3, 0);
        default:
            return first + run(1, 0) + run(2, 0) + run(3, 0);
        }
    }

 public:
    explicit Voice4Op(float rate = 44100, float clock = 768000) {
        set_sample_rate(rate, clock);
        reset();
    }

    void set_sample_rate(float rate, float clock) { state.set_sample_rate(rate, clock); }
    void reset() {
        state.reset();
        delay = Feedback();
        memory = 0;
        algorithm = 0;
        dirty = true;
        for (auto& slot : operators) slot.reset();
    }

    void set_lfo(uint8_t value) { state.set_lfo(value); }
    void set_feedback(uint8_t value) { delay.set(value); }
    void set_algorithm(uint8_t value) { algorithm = value & 7; }

    /// Slot indices follow the four panel columns from zero to three.
    void set_gate(unsigned i, bool open, bool soft = false) { operators[i].set_gate(open, soft); }
    void set_frequency(unsigned i, float hz) { dirty |= operators[i].set_frequency(state, hz); }
    void set_detune(unsigned i, uint8_t v = 4) { dirty |= operators[i].set_detune(v); }
    void set_multiplier(unsigned i, uint8_t v) { dirty |= operators[i].set_multiplier(v); }
    void set_rate_scale(unsigned i, uint8_t v) { dirty |= operators[i].set_rate_scale(v); }
    void set_attack_rate(unsigned i, uint8_t v) { operators[i].set_attack_rate(v); }
    void set_decay_rate(unsigned i, uint8_t v) { operators[i].set_decay_rate(v); }
    void set_sustain_rate(unsigned i, uint8_t v) { operators[i].set_sustain_rate(v); }
    void set_sustain_level(unsigned i, uint8_t v) { operators[i].set_sustain_level(v); }
    void set_release_rate(unsigned i, uint8_t v) { operators[i].set_release_rate(v); }
    void set_total_level(unsigned i, uint8_t v) { operators[i].set_total_level(v); }
    void set_ssg_enabled(unsigned i, bool v) { operators[i].set_ssg_enabled(v); }
    void set_am_sensitivity(unsigned i, uint8_t v) { operators[i].set_am_sensitivity(v); }
    void set_fm_sensitivity(unsigned i, uint8_t v) { operators[i].set_fm_sensitivity(v); }

    /// Produce one unclipped channel sum and advance the common timebase once.
    int16_t step() {
        for (auto& slot : operators) {
            if (dirty) slot.refresh_phase_and_envelope(state);
            slot.update_ssg_envelope_generator();
        }
        dirty = false;
        const int result = mix(delay.process(operators[0], state));
        for (auto& slot : operators) slot.update_phase_counters(state);
        state.advance([this](uint32_t count) {
            for (auto& slot : operators) slot.update_envelope_generator(count);
        });
        return static_cast<int16_t>(result);
    }
};

}  // namespace YamahaYM2612
#endif  // DSP_YAMAHA_YM2612_VOICE4OP_HPP_
