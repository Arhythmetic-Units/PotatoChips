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

#ifndef DSP_YAMAHA_YM2612_FEEDBACK_OPERATOR_HPP_
#define DSP_YAMAHA_YM2612_FEEDBACK_OPERATOR_HPP_

#include "operator.hpp"

namespace YamahaYM2612 {

/// One OPN slot with its own clock, feedback and bipolar external PM.
struct FeedbackOperator : Operator {
    friend struct TestAccess;

 private:
    OperatorContext state;
    Feedback delay;
    bool dirty = true;

 public:
    explicit FeedbackOperator(float rate = 44100, float clock = 768000) {
        set_sample_rate(rate, clock);
        reset();
    }

    void set_sample_rate(float rate, float clock) { state.set_sample_rate(rate, clock); }
    void reset() {
        state.reset();
        Operator::reset();
        delay = Feedback();
        dirty = true;
    }

    void set_feedback(uint8_t value) { delay.set(value); }
    void set_lfo(uint8_t value) { state.set_lfo(value); }
    void set_frequency(float hz) { dirty |= Operator::set_frequency(state, hz); }
    void set_rate_scale(uint8_t value) { dirty |= Operator::set_rate_scale(value); }
    void set_multiplier(uint8_t value) { dirty |= Operator::set_multiplier(value); }
    void set_detune(uint8_t value = 4) { dirty |= Operator::set_detune(value); }

    /// Return the delayed carrier sample before advancing the lane clocks.
    int16_t step(int16_t pm = 0) {
        if (dirty) {
            refresh_phase_and_envelope(state);
            dirty = false;
        }
        update_ssg_envelope_generator();
        const int result = delay.process(*this, state, pm);
        update_phase_counters(state);
        state.advance([this](uint32_t count) { update_envelope_generator(count); });
        return static_cast<int16_t>(result);
    }
};

}  // namespace YamahaYM2612
#endif  // DSP_YAMAHA_YM2612_FEEDBACK_OPERATOR_HPP_
