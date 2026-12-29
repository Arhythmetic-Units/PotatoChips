// Real Operator 2151 event, polyphony, lifecycle and callback measurements.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: MIT
#include <engine/Engine.hpp>
#undef PRIVATE
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "../../src/Voice2151.cpp"
#include "../../src/Operator2151.cpp"
#include <chrono>
#include <cstdio>
#include <memory>
#include <vector>
Plugin* plugin_instance = nullptr;
namespace {
struct Host {
    rack::Context context;
    rack::Plugin plugin;
    Host() {
        rack::contextSet(&context);
        context.engine = new rack::engine::Engine;
        plugin.slug = "KautenjaDSP-PotatoChips";
        plugin.version = "2.1.1";
        plugin.addModel(modelOperator2151);
        rack::plugin::plugins.push_back(&plugin);
    }
    ~Host() {
        rack::plugin::plugins.clear();
        plugin.models.clear();
        modelOperator2151->plugin = nullptr;
        rack::contextSet(nullptr);
    }
};

void step(Module& module, float rate = 48000) {
    Module::ProcessArgs args{};
    args.sampleRate = rate;
    args.sampleTime = 1 / rate;
    module.process(args);
}
}  // namespace

CATCH_TEST_CASE("Operator 2151 callback matrix", "[.][benchmark]") {
    Host host;
    std::puts("rate,frames,lanes,instances,workload,median,p95,worst,bytes");
    for (float rate : {44100.f, 48000.f, 96000.f})
        for (int frames : {64, 256})
            for (int lanes : {1, 4, 16})
                for (int count : {1, 4})
                    for (std::string work : {"silent", "held", "feedback", "pm", "chain", "voice"}) {
                        if (work == "voice" && (count != 1 || lanes != 16)) continue;
                        const bool reference = work == "voice";
                        std::vector<std::unique_ptr<Module>> modules;
                        size_t bytes = 0;
                        for (int j = 0; j < count; ++j) {
                            if (reference) {
                                auto* voice = new Voice2151;
                                modules.emplace_back(voice);
                                bytes = sizeof(*voice) + 16 * voice->voices[0].heap_bytes();
                                voice->inputs[Voice2151::GATE_INPUT].channels = lanes;
                                for (int i = 0; i < lanes; ++i)
                                    voice->inputs[Voice2151::GATE_INPUT].setVoltage(5, i);
                            } else {
                                auto* op = new Operator2151;
                                modules.emplace_back(op);
                                bytes += sizeof(*op) + 16 * (8 * sizeof(ymfm::fm_channel<ymfm::opm_registers>) +
                                                             32 * sizeof(ymfm::fm_operator<ymfm::opm_registers>));
                                op->inputs[Operator2151::TUNE].channels = lanes;
                                if (work == "silent") op->inputs[Operator2151::GATE_INPUT].channels = 1;
                                if (work == "feedback") op->params[Operator2151::FEEDBACK].setValue(7);
                                if (work == "pm" || work == "chain") {
                                    op->params[Operator2151::PM].setValue(.6f);
                                    op->inputs[Operator2151::PM].channels = lanes;
                                }
                            }
                            modules.back()->outputs[0].channels = lanes;
                        }
                        int n = 0;
                        auto frame = [&]() {
                            const float v = 5 * std::sin(++n * .1f);
                            for (int j = count - 1; j >= 0; --j) {
                                auto& module = *modules[j];
                                if (work == "chain" || work == "pm")
                                    for (int i = 0; i < lanes; ++i)
                                        module.inputs[Operator2151::PM].setVoltage(
                                            j && work == "chain" ? modules[j - 1]->outputs[0].getVoltage(i) : v, i);
                                step(module, rate);
                            }
                        };
                        for (int i = 0; i < 2048; ++i) frame();
                        std::vector<double> times;
                        for (int repeat = 0; repeat < 300; ++repeat) {
                            auto start = std::chrono::steady_clock::now();
                            for (int i = 0; i < frames; ++i) frame();
                            times.push_back(std::chrono::duration<double>(
                                std::chrono::steady_clock::now() - start).count() * rate / frames);
                        }
                        std::sort(times.begin(), times.end());
                        std::printf("%.0f,%d,%d,%d,%s,%.6f,%.6f,%.6f,%zu\n", rate, frames,
                                    lanes, count, work.c_str(), times[150], times[284], times.back(), bytes);
                    }
}

namespace {
/// Replace the nonlinear slot with unity to isolate propagation delay.
struct Probe : Module {
    YamahaYM2151::Conversion rate;
    YamahaYM2151::SampleHistory input, output;
    double phase = 0;
    bool source = false;
    float impulse = 1;
    Probe() { config(0, 1, 1, 0); }
    void process(const ProcessArgs&) override {
        input.push(source ? impulse : inputs[0].getVoltage());
        impulse = 0;
        phase += rate.ratio;
        while (phase >= 1) {
            phase -= 1;
            output.push(input.read(rate.input, phase / rate.ratio));
        }
        outputs[0].setVoltage(output.read(rate.output, 1 - phase));
    }
};
}  // namespace

CATCH_TEST_CASE("Converter impulse through actual Rack cables") {
    Host host;
    auto* engine = host.context.engine;
    rack::random::local().seed(123, 456);
    const int threads = rack::settings::threadCount;
    rack::settings::threadCount = 1;
    for (float rate : {44100.f, 48000.f, 96000.f}) {
        engine->setSampleRate(rate);
        Probe probes[4];
        rack::engine::Cable cables[3];
        probes[0].source = true;
        for (auto& probe : probes) {
            probe.rate.prepare(rate);
            engine->addModule(&probe);
        }
        for (int i = 0; i < 3; ++i) {
            auto& cable = cables[i];
            cable.inputId = cable.outputId = 0;
            cable.outputModule = &probes[i];
            cable.inputModule = &probes[i + 1];
            engine->addCable(&cable);
        }
        double sum[4]{}, moment[4]{};
        for (int n = 0; n < 512; ++n) {
            engine->stepBlock(1);
            for (int i = 0; i < 4; ++i) {
                const float v = probes[i].outputs[0].getVoltage();
                sum[i] += v;
                moment[i] += v * n;
            }
        }
        for (int i : {0, 1, 3}) {
            const double delay = 1000 * moment[i] / (rate * sum[i]);
            std::printf("delay_ms,%.0f,%d,%.5f\n", rate, i + 1, delay);
            CATCH_CHECK(sum[i] == Catch::Approx(1).margin(.02));
            CATCH_CHECK(delay < i + 1);
        }
        for (auto& cable : cables) engine->removeCable(&cable);
        for (auto& probe : probes) engine->removeModule(&probe);
    }
    rack::settings::threadCount = threads;
}

CATCH_TEST_CASE("Operator 2151 recognizes every divider-offset pulse and event precedence") {
    Host host;
    for (float rate : {44100.f, 48000.f, 96000.f})
        for (int offset = 0; offset < 16; ++offset) {
            Operator2151 module;
            module.inputs[Operator2151::GATE_INPUT].channels = 1;
            module.inputs[Operator2151::RETRIG_INPUT].channels = 1;
            for (int frame = 0; frame < 128 + offset; ++frame) step(module, rate);
            module.inputs[Operator2151::GATE_INPUT].setVoltage(5);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(5);
            step(module, rate);
            for (int frame = 0; frame < 16; ++frame) step(module, rate);
            CATCH_CHECK(module.lanes[0].op.key_writes() == 1);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(0);
            step(module, rate);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(5);
            step(module, rate);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(0);
            step(module, rate);
            for (int frame = 0; frame < 16; ++frame) step(module, rate);
            CATCH_CHECK(module.lanes[0].op.key_writes() == 3);
            module.inputs[Operator2151::GATE_INPUT].setVoltage(0);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(5);
            step(module, rate);
            for (int frame = 0; frame < 16; ++frame) step(module, rate);
            CATCH_CHECK(module.lanes[0].op.key_writes() == 4);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(0);
            step(module, rate);
            module.inputs[Operator2151::RETRIG_INPUT].setVoltage(5);
            step(module, rate);
            for (int frame = 0; frame < 16; ++frame) step(module, rate);
            CATCH_CHECK(module.lanes[0].op.key_writes() == 4);
        }
}

CATCH_TEST_CASE("PM impulses reach mono and poly lanes at every host offset") {
    Host host;
    using O = Operator2151;
    for (float rate : {44100.f, 48000.f, 96000.f}) {
        O mod, plain;
        for (auto* m : {&mod, &plain}) {
            m->outputs[0].channels = 1;
            m->inputs[O::TUNE].channels = 16;
            m->params[O::PM].setValue(1);
        }
        mod.inputs[O::PM].channels = 1;
        for (int offset = 0; offset < 16; ++offset) {
            mod.onReset();
            plain.onReset();
            float delta = 0;
            for (int i = 0; i < 256; ++i) {
                mod.inputs[O::PM].setVoltage(i == 128 + offset ? 2 : 0);
                step(mod, rate);
                step(plain, rate);
                delta += std::abs(mod.outputs[0].getVoltage() - plain.outputs[0].getVoltage());
                CATCH_REQUIRE(mod.outputs[0].getVoltage() == mod.outputs[0].getVoltage(15));
            }
            CATCH_CHECK(delta > .01f);
            CATCH_CHECK(mod.outputs[0].getVoltage() == plain.outputs[0].getVoltage());
        }
    }
}

CATCH_TEST_CASE("Missing poly lanes, gate removal, shrink, growth and malformed controls") {
    Host host;
    using O = Operator2151;
    O m;
    m.outputs[0].channels = 1;
    auto& pitch = m.inputs[O::TUNE];
    auto& gate = m.inputs[O::GATE_INPUT];
    pitch.channels = 16;
    gate.channels = 2;
    gate.setVoltage(2);
    gate.setVoltage(5, 15);
    for (int i = 0; i < 512; ++i) step(m);
    CATCH_REQUIRE(m.outputs[0].getChannels() == 16);
    CATCH_CHECK(m.lanes[0].held);
    CATCH_CHECK_FALSE(m.lanes[15].held);
    gate.channels = 1;
    for (int i = 0; i < 128; ++i) step(m);
    CATCH_CHECK(m.lanes[15].held);
    gate.setVoltage(.5);
    step(m);
    CATCH_CHECK(m.lanes[0].held);
    gate.setVoltage(.01);
    step(m);
    CATCH_CHECK_FALSE(m.lanes[0].held);
    gate.channels = 0;
    pitch.channels = 1;
    step(m);
    CATCH_CHECK(m.lanes[0].held);
    CATCH_CHECK(m.lanes[15].op.key_writes() == 0);
    pitch.channels = 16;
    O fresh;
    fresh.outputs[0].channels = 1;
    for (float rate : {48000.f, 96000.f, 44100.f})
        for (int i = 0; i < 512; ++i) {
            step(m, rate);
            step(fresh, rate);
            CATCH_REQUIRE(m.outputs[0].getVoltage(15) == fresh.outputs[0].getVoltage());
        }
    auto& cv = m.inputs[O::MUL];
    cv.channels = 1;
    for (float v : {-10.f, 5.f, 10.f, NAN, INFINITY}) {
        cv.setVoltage(v);
        const float expected = !std::isfinite(v) ? 1.f : v == 5 ? 8.5f : v < 0 ? 0 : 15;
        CATCH_CHECK(m.control(O::MUL, 15, 15) == expected);
    }
    for (auto& param : m.params) param.setValue(NAN);
    for (auto& port : m.inputs) {
        port.channels = 1;
        port.setVoltage(INFINITY);
    }
    for (int i = 0; i < 256; ++i) {
        step(m);
        CATCH_CHECK(std::abs(m.outputs[0].getVoltage()) <= 10);
    }
}

CATCH_TEST_CASE("Factory presets round-trip into independent modules and survive randomize") {
    Host host;
    const auto files = rack::system::getEntries("presets/YM2151Operator");
    CATCH_REQUIRE(files.size() == 3);
    for (const auto& path : files) {
        std::unique_ptr<Module> a(modelOperator2151->createModule());
        std::unique_ptr<Module> b(modelOperator2151->createModule());
        json_t* preset = json_load_file(path.c_str(), 0, nullptr);
        CATCH_REQUIRE(preset);
        a->fromJson(preset);
        json_decref(preset);
        json_t* saved = a->toJson();
        b->fromJson(saved);
        json_decref(saved);
        a->outputs[0].channels = b->outputs[0].channels = 1;
        float peak = 0;
        for (int i = 0; i < 2048; ++i) {
            step(*a);
            step(*b);
            CATCH_REQUIRE(a->outputs[0].getVoltage() == b->outputs[0].getVoltage());
            peak = std::max(peak, std::abs(a->outputs[0].getVoltage()));
        }
        CATCH_CHECK(peak > .1);
        for (auto* p : b->paramQuantities) p->randomize();
        for (int i = 0; i < 1024; ++i) {
            step(*b);
            CATCH_REQUIRE(std::abs(b->outputs[0].getVoltage()) <= 10);
        }
    }
}

CATCH_TEST_CASE("Half-step CV rounds up and PM disconnect flushes pending input") {
    Host host;
    using O = Operator2151;
    O a, b;
    a.inputs[O::MUL].channels = 1;
    a.inputs[O::MUL].setVoltage(5);
    b.params[O::MUL].setValue(9);
    a.inputs[O::PM].channels = 1;
    a.params[O::PM].setValue(1);
    a.outputs[0].channels = b.outputs[0].channels = 1;
    for (int i = 0; i < 1024; ++i) {
        if (i == 250) a.inputs[O::PM].setVoltage(5);
        if (i == 251) a.inputs[O::PM].channels = 0;
        if (i == 252) {
            a.inputs[O::PM].channels = 1;
            a.inputs[O::PM].setVoltage(0);
        }
        step(a, 96000);
        step(b, 96000);
        CATCH_REQUIRE(a.outputs[0].getVoltage() == b.outputs[0].getVoltage());
    }
}
