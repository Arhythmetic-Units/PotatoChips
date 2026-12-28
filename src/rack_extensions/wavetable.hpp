// A VCV Rack widget for viewing and editing samples in waveform.
// Copyright 2026 Christian Kauten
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

#ifndef RACK_EXTENSIONS_WAVETABLE_HPP_
#define RACK_EXTENSIONS_WAVETABLE_HPP_

#include <jansson.h>
#include <string>
#include <atomic>
#include <cstdint>
#include <memory>

/// Fixed storage shared by the engine and its editor. Each sample is independent;
/// a concurrent edit becomes audible at the next CV update without blocking DSP.
struct WavetableBank {
    static constexpr unsigned TABLES = 5;
    static constexpr unsigned SAMPLES = 32;
    std::atomic<uint8_t> samples[TABLES][SAMPLES];

    WavetableBank() {
        static_assert(ATOMIC_CHAR_LOCK_FREE == 2, "Wavetable samples must be lock-free");
        for (auto& table : samples)
            for (auto& sample : table) sample.store(0, std::memory_order_relaxed);
    }
    /// @brief Save all five tables under their historical patch keys.
    json_t* toJson() const {
        json_t* root = json_object();
        for (unsigned i = 0; i < TABLES; ++i) {
            json_t* data = json_array();
            for (const auto& sample : samples[i])
                json_array_append_new(data, json_integer(sample.load(std::memory_order_relaxed)));
            json_object_set_new(root, ("wavetable" + std::to_string(i)).c_str(), data);
        }
        return root;
    }

    /// @brief Preserve a whole table if any of its 32 four-bit samples is invalid.
    void fromJson(json_t* root) {
        for (unsigned i = 0; i < TABLES; ++i) {
            json_t* data = json_object_get(root, ("wavetable" + std::to_string(i)).c_str());
            if (json_array_size(data) != SAMPLES) continue;
            uint8_t values[SAMPLES];
            unsigned j = 0;
            for (; j < SAMPLES; ++j) {
                json_t* sample = json_array_get(data, j);
                if (!json_is_integer(sample)) break;
                const auto value = json_integer_value(sample);
                if (value < 0 || value > 15) break;
                values[j] = static_cast<uint8_t>(value);
            }
            if (j == SAMPLES) {
                for (unsigned k = 0; k < SAMPLES; ++k)
                    samples[i][k].store(values[k], std::memory_order_relaxed);
            }
        }
    }
};

/// Module-owned storage; allocated once, never in process().
struct WavetableOwner {
    std::shared_ptr<WavetableBank> waveBank = std::make_shared<WavetableBank>();
    virtual ~WavetableOwner() = default;
};

#endif  // RACK_EXTENSIONS_WAVETABLE_HPP_
