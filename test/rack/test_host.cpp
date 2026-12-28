// Headless Rack construction smoke test.
//
// Copyright (c) 2026 Christian Kauten
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//

// This executable acts as a host. Read host-only declarations before rack.hpp
// restricts internal APIs; production plugin sources still use rack.hpp.
#include <engine/Engine.hpp>
#undef PRIVATE
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "../../src/Staircase2A03.cpp"
#include "../../src/PocketAPU.cpp"
#include <memory>

Plugin* plugin_instance = nullptr;

CATCH_TEST_CASE("Pocket APU reads each channel's oscillator clock") {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    context.engine->setSampleRate(48000.f);
    struct Probe : PocketAPU {
        using PocketAPU::getFrequency;
        using ChipModule<NintendoGBS>::buffers;
    };
    Probe module;
    for (unsigned channel = 0; channel < 16; ++channel) {
        for (unsigned oscillator = 0; oscillator < 3; ++oscillator) {
            auto& buffer = module.buffers[channel][oscillator];
            buffer.set_sample_rate(48000, 500000 + channel * 48000 + oscillator * 96000);
            auto expected = 2048 - (static_cast<uint32_t>(
                buffer.get_clock_rate() / rack::dsp::FREQ_C4) >> 5);
            CATCH_CHECK(module.getFrequency(oscillator, channel) == expected);
        }
    }
    rack::contextSet(nullptr);
}

CATCH_TEST_CASE("Staircase 2A03 constructs under a real Rack engine") {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    context.engine->setSampleRate(48000.f);
    {
        std::unique_ptr<rack::engine::Module> module(modelStaircase2A03->createModule());
        CATCH_REQUIRE(module != nullptr);
        CATCH_REQUIRE(module->outputs.size() == 4);
        CATCH_REQUIRE(modelStaircase2A03->slug == "2A03");
    }
    rack::contextSet(nullptr);
}

CATCH_TEST_CASE("Staircase 2A03 reuses monophonic CV on all voices") {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    context.engine->setSampleRate(48000.f);
    struct Probe : Staircase2A03 { using Staircase2A03::getFrequency; };
    Probe module;
    module.inputs[Staircase2A03::INPUT_VOCT].channels = 1;
    module.inputs[Staircase2A03::INPUT_VOCT].setVoltage(1.f);
    auto first = module.getFrequency(0, 0, 8, 1023, 16);
    for (unsigned channel = 1; channel < 16; ++channel)
        CATCH_CHECK(module.getFrequency(0, channel, 8, 1023, 16) == first);
    rack::contextSet(nullptr);
}

CATCH_TEST_CASE("Ricoh reset initializes registers even in reused storage") {
    alignas(Ricoh2A03) unsigned char storage[sizeof(Ricoh2A03)];
    std::memset(storage, 2, sizeof(storage));
    auto chip = new (storage) Ricoh2A03;
    chip->reset();
    chip->~Ricoh2A03();
    CATCH_SUCCEED("Construction/reset did not read an uninitialized bool under UBSan");
}
