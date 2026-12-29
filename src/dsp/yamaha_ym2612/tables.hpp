// Lookup tables for YM2612 emulation.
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

#ifndef DSP_YAMAHA_YM2612_TABLES_HPP_
#define DSP_YAMAHA_YM2612_TABLES_HPP_

#include <cmath>
#include <cstdint>

namespace YamahaYM2612 {

constexpr int MAX_ATT_INDEX = 1023;
constexpr unsigned LEVEL_COUNT = 13 * 512;
constexpr unsigned ENV_QUIET = LEVEL_COUNT / 8;

/// MAME 0.172 fm.cpp data in upstream order, with decimal entries.
constexpr uint8_t EG_INC[152] = {
    0, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 1, 1, 0, 1,
    0, 1, 1, 1, 0, 1, 1, 1,
    0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 2, 1, 1, 1, 2,
    1, 2, 1, 2, 1, 2, 1, 2,
    1, 2, 2, 2, 1, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 4, 2, 2, 2, 4,
    2, 4, 2, 4, 2, 4, 2, 4,
    2, 4, 4, 4, 2, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 8, 4, 4, 4, 8,
    4, 8, 4, 8, 4, 8, 4, 8,
    4, 8, 8, 8, 4, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8,
    16, 16, 16, 16, 16, 16, 16, 16,
    0, 0, 0, 0, 0, 0, 0, 0
};

constexpr uint8_t DT_TAB[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
    2, 3, 3, 3, 4, 4, 4, 5, 5, 6, 6, 7, 8, 8, 8, 8,
    1, 1, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5,
    5, 6, 6, 7, 8, 8, 9, 10, 11, 12, 13, 14, 16, 16, 16, 16,
    2, 2, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 6, 6, 7,
    8, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 20, 22, 22, 22, 22
};

constexpr uint8_t OPN_FKTABLE[16] = {
    0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 3, 3, 3, 3, 3, 3
};

constexpr uint8_t LFO_SAMPLES_PER_STEP[8] = {
    108, 77, 71, 67, 62, 44, 8, 5
};

constexpr uint8_t LFO_AMS_DEPTH_SHIFT[4] = {
    8, 3, 1, 0
};

constexpr uint8_t LFO_PM_OUTPUT[448] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 1, 1, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 1, 1, 1,
    0, 0, 1, 1, 2, 2, 2, 3,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 1, 1, 1, 1,
    0, 0, 1, 1, 2, 2, 2, 3,
    0, 0, 2, 3, 4, 4, 5, 6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 1,
    0, 0, 0, 0, 1, 1, 1, 1,
    0, 0, 0, 1, 1, 1, 1, 2,
    0, 0, 1, 1, 2, 2, 2, 3,
    0, 0, 2, 3, 4, 4, 5, 6,
    0, 0, 4, 6, 8, 8, 10, 12,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 1, 1, 1,
    0, 0, 0, 1, 1, 1, 2, 2,
    0, 0, 1, 1, 2, 2, 3, 3,
    0, 0, 1, 2, 2, 2, 3, 4,
    0, 0, 2, 3, 4, 4, 5, 6,
    0, 0, 4, 6, 8, 8, 10, 12,
    0, 0, 8, 12, 16, 16, 20, 24,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 2, 2, 2,
    0, 0, 0, 2, 2, 2, 4, 4,
    0, 0, 2, 2, 4, 4, 6, 6,
    0, 0, 2, 4, 4, 4, 6, 8,
    0, 0, 4, 6, 8, 8, 10, 12,
    0, 0, 8, 12, 16, 16, 20, 24,
    0, 0, 16, 24, 32, 32, 40, 48,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 4, 4, 4, 4,
    0, 0, 0, 4, 4, 4, 8, 8,
    0, 0, 4, 4, 8, 8, 12, 12,
    0, 0, 4, 8, 8, 8, 12, 16,
    0, 0, 8, 12, 16, 16, 20, 24,
    0, 0, 16, 24, 32, 32, 40, 48,
    0, 0, 32, 48, 64, 64, 80, 96
};

/// Immutable OPN logarithmic waveform and modulation tables (init_tables).
/// Construction runs once when the first voice is prepared.
struct Tables {
    int16_t levels[LEVEL_COUNT];
    uint16_t sine[1024];
    int16_t offsets[128][8][32];

    Tables() {
        // Round the 12-bit mantissa to 11 bits before applying octave shifts.
        for (unsigned x = 0; x < 256; ++x) {
            const float linear = 65536.0 / std::exp2((x + 1) / 256.0);
            const int peak = ((static_cast<int>(linear) / 16 + 1) / 2) * 4;
            for (unsigned octave = 0; octave < 13; ++octave) {
                const unsigned index = octave * 512 + x * 2;
                levels[index] = peak >> octave;
                levels[index + 1] = -levels[index];
            }
        }
        // Sample half a phase step past zero. The low bit encodes polarity.
        constexpr double PI = 3.14159265358979323846;
        for (unsigned x = 0; x < 1024; ++x) {
            const float wave = std::sin((x + 0.5) * (PI / 512));
            const float loss = -256.0 * std::log2(std::abs(double(wave)));
            sine[x] = 2 * static_cast<int>(loss + 0.5f) + (wave < 0);
        }
        for (unsigned number = 0; number < 128; ++number) {
            for (unsigned depth = 0; depth < 8; ++depth) {
                auto& cycle = offsets[number][depth];
                for (unsigned step = 0; step < 8; ++step) {
                    int magnitude = 0;
                    for (unsigned bit = 0; bit < 7; ++bit) {
                        if (number & (1u << bit))
                            magnitude += LFO_PM_OUTPUT[64 * bit + 8 * depth + step];
                    }
                    cycle[step] = cycle[15 - step] = magnitude;
                    cycle[16 + step] = cycle[31 - step] = -magnitude;
                }
            }
        }
    }

    static const Tables& shared() {
        static const Tables tables;
        return tables;
    }
};

}  // namespace YamahaYM2612
#endif  // DSP_YAMAHA_YM2612_TABLES_HPP_
