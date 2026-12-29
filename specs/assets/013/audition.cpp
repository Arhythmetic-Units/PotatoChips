// Offline Rack test tones and callback allocation probe. No audio device.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: MIT
#include <engine/Engine.hpp>
#undef PRIVATE
#include "../../../src/Operator2151.cpp"
#include "../../../src/Operator2612.cpp"
#include <cstdio>
#include <cstdlib>
#include <new>

Plugin* plugin_instance = nullptr;
static size_t allocations = 0;
void* operator new(size_t n) {
    ++allocations;
    if (void* p = std::malloc(n ? n : 1)) return p;
    throw std::bad_alloc();
}
void* operator new[](size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }

int main() {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    using O = Operator2151;
    for (int hz : {44100, 48000, 96000}) {
        context.engine->setSampleRate(hz);
        Module::ProcessArgs args{};
        args.sampleRate = hz;
        args.sampleTime = 1.f / hz;
        Operator2612 mixed;
        mixed.inputs[Operator2612::INPUT_GATE].channels = mixed.outputs[0].channels = 1;
        mixed.inputs[Operator2612::INPUT_GATE].setVoltage(5);
        mixed.params[Operator2612::PARAM_MUL].setValue(3);
        auto modules = std::unique_ptr<O[]>(new O[4]);
        auto file = std::fopen((".build/tones-" + std::to_string(hz) + ".f32").c_str(), "wb");
        if (!file) return 1;
        for (int mode = 0; mode < 6; ++mode) {
            const int count = mode == 4 ? 4 : mode == 3 ? 2 : 1;
            for (int j = 0; j < count; ++j) {
                auto& m = modules[j];
                m.onReset();
                m.outputs[0].channels = 1;
                m.inputs[O::GATE_INPUT].channels = mode == 1;
                m.inputs[O::PM].channels = mode >= 2;
                m.params[O::MUL].setValue(count - j);
                m.params[O::PM].setValue(mode == 2 ? 1 : .15f);
            }
            for (int i = 0; i < hz / 2; ++i) {
                mixed.process(args);
                for (int j = count - 1; j >= 0; --j) {
                    auto& m = modules[j];
                    m.inputs[O::GATE_INPUT].setVoltage(i % (hz / 4) < hz / 8 ? 5 : 0);
                    const float pm = j ? modules[j - 1].outputs[0].getVoltage() :
                        mode == 5 ? mixed.outputs[0].getVoltage() :
                        mode == 2 ? 5 * std::sin(4000 * args.sampleTime * i) : 0;
                    m.inputs[O::PM].setVoltage(pm);
                    m.inputs[O::TUNE].channels = i < hz / 4 ? 16 : 1;
                    const auto before = allocations;
                    m.process(args);
                    if (allocations != before) return 2;
                }
                const float v = modules[count - 1].outputs[0].getVoltage();
                if (!std::isfinite(v) || std::abs(v) > 10) return 3;
                std::fwrite(&v, sizeof(v), 1, file);
            }
        }
        std::fclose(file);
    }
    rack::contextSet(nullptr);
}
