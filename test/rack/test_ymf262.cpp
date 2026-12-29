// Rack lifecycle, one-frame events and connected OPL3 measurements.
#include <engine/Engine.hpp>
#undef PRIVATE
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "../../src/Voice262.cpp"
#include "../../src/Operator262.cpp"
#include <chrono>
#include <cstdio>
#include <memory>
#include <vector>

Plugin* plugin_instance = nullptr;
namespace {
struct Host {
    Context context;
    Plugin plugin;
    Host() {
        contextSet(&context);
        context.engine = new engine::Engine;
        settings::threadCount = 1;
        random::local().seed(262, 14318180);
        plugin.slug = "KautenjaDSP-PotatoChips";
        plugin.version = "2.1.1";
        plugin.addModel(modelVoice262);
        plugin.addModel(modelOperator262);
        plugin::plugins.push_back(&plugin);
    }
    ~Host() {
        plugin::plugins.clear();
        plugin.models.clear();
        modelVoice262->plugin = modelOperator262->plugin = nullptr;
        contextSet(nullptr);
    }
};

void step(Module& m, int frames, float rate = 48000) {
    Module::ProcessArgs args{};
    args.sampleRate = rate;
    args.sampleTime = 1 / rate;
    for (int i = 0; i < frames; ++i) m.process(args);
}

/// Actual Rack engine cables insert a frame between successive PM inputs.
struct Graph {
    engine::Engine* engine;
    std::vector<std::unique_ptr<Module>> modules;
    std::vector<engine::Cable> cables;
    Graph(Host& host, int mode, int count, int lanes, int rate)
        : engine(host.context.engine), cables(count - 1) {
        engine->setSampleRate(rate);
        for (int i = 0; i < count; ++i) {
            const bool op = mode == 3;
            modules.emplace_back((op ? modelOperator262 : modelVoice262)->createModule());
            auto* m = modules.back().get();
            engine->addModule(m);
            m->params[5].setValue(op ? .18f : mode);
            m->params[1].setValue(3);
            m->inputs[0].channels = lanes;
            m->inputs[1].channels = 1;
            m->inputs[1].setVoltage(5);
            if (mode == 2)
                for (int j = 9; j < 14; ++j) {
                    m->inputs[j].channels = 1;
                    m->inputs[j].setVoltage(5);
                }
            if (i && op) {
                auto& cable = cables[i - 1];
                cable.outputModule = modules[i - 1].get();
                cable.outputId = 0;
                cable.inputModule = m;
                cable.inputId = 5;
                engine->addCable(&cable);
            }
        }
    }
    ~Graph() {
        for (auto& c : cables)
            if (c.inputModule) engine->removeCable(&c);
        for (auto& m : modules) engine->removeModule(m.get());
    }
};

}  // namespace

CATCH_TEST_CASE("OPL3 accepts every divider offset with deterministic key precedence") {
    Host host;
    for (auto* model : {modelVoice262, modelOperator262}) {
        std::unique_ptr<Module> m(model->createModule());
        auto& voice = model == modelVoice262 ? static_cast<Voice262*>(m.get())->lanes[0].voice
                                             : static_cast<Operator262*>(m.get())->lanes[0].voice;
        auto& gate = m->inputs[1];
        auto& retrig = m->inputs[2];
        gate.channels = retrig.channels = 1;
        for (int rate : {44100, 48000, 96000})
            for (int offset = 0; offset < 16; ++offset) {
                m->onReset(Module::ResetEvent{});
                gate.setVoltage(0);
                retrig.setVoltage(0);
                step(*m, 128 + offset, rate);
                gate.setVoltage(2);
                retrig.setVoltage(5);
                step(*m, 1, rate);
                gate.setVoltage(.01f);
                step(*m, 1, rate);
                retrig.setVoltage(0);
                step(*m, 14, rate);
                CATCH_REQUIRE(voice.key_writes() == 2);
                gate.setVoltage(5);
                step(*m, 1, rate);
                gate.setVoltage(.5f);
                retrig.setVoltage(5);
                step(*m, 1, rate);
                retrig.setVoltage(0);
                step(*m, 14, rate);
                CATCH_REQUIRE(voice.key_writes() == 5);
                gate.setVoltage(0);
                retrig.setVoltage(5);
                step(*m, 16, rate);
                CATCH_REQUIRE(voice.key_writes() == 6);
            }
    }
}

CATCH_TEST_CASE("OPL3 dynamic lanes, missing poly channels, saved state and live mode switches") {
    Host host;
    for (auto* model : {modelVoice262, modelOperator262}) {
        std::unique_ptr<Module> m(model->createModule()), copy(model->createModule());
        m->outputs[0].channels = 1;
        step(*m, 256);
        CATCH_CHECK((m->outputs[0].getVoltage() != 0) == (model == modelOperator262));
        m->inputs.back().channels = 16;
        m->inputs[1].channels = 2;
        m->inputs[1].setVoltage(5, 0);
        m->inputs[1].setVoltage(5, 15);
        step(*m, 512);
        CATCH_REQUIRE(m->outputs[0].getChannels() == 16);
        CATCH_CHECK(m->outputs[0].getVoltage(15) == 0);
        m->inputs.back().channels = 1;
        m->inputs[1].channels = 1;
        step(*m, 2);
        CATCH_CHECK(m->outputs[0].getChannels() == 1);
        m->inputs.back().channels = 16;
        step(*m, 300);
        CATCH_CHECK(std::abs(m->outputs[0].getVoltage(15)) > .001);
        if (model == modelVoice262) {
            for (int mode : {1, 2, 0, 2}) {
                m->params[5].setValue(mode);
                step(*m, 512);
                CATCH_CHECK((m->outputs[0].getVoltage() == 0) == (mode == 2));
            }
            m->inputs[9].channels = 1;
            m->inputs[9].setVoltage(5);
            step(*m, 300);
            CATCH_CHECK(std::abs(m->outputs[0].getVoltage(15)) > .001);
        }
        m->onRandomize(Module::RandomizeEvent{});
        json_t* state = m->toJson();
        copy->fromJson(state);
        json_decref(state);
        for (unsigned i = 0; i < m->params.size(); ++i)
            CATCH_CHECK(m->params[i].getValue() == Catch::Approx(copy->params[i].getValue()));
        for (auto& p : m->params) p.setValue(NAN);
        for (auto& in : m->inputs) {
            in.channels = 1;
            in.setVoltage(INFINITY);
        }
        for (int rate : {44100, 96000, 48000}) {
            step(*m, 500, rate);
            for (auto& out : m->outputs) CATCH_CHECK(std::abs(out.getVoltage()) <= 10);
        }
    }
}

CATCH_TEST_CASE("Rack PM impulse traverses one, two and four connected operators") {
    Host host;
    for (int rate : {44100, 48000, 96000})
        for (int n : {1, 2, 4}) {
            Graph graph(host, 3, n, 16, rate);
            auto& in = graph.modules.front()->inputs[5];
            in.channels = 16;
            auto& out = graph.modules.back()->outputs[0];
            graph.engine->stepBlock(2048);
            in.setVoltage(2, 0);
            int first = -1;
            for (int i = 0; i < rate * n / 1000; ++i) {
                graph.engine->stepBlock(1);
                in.setVoltage(0, 0);
                if (std::abs(out.getVoltage() - out.getVoltage(15)) > .01f) {
                    first = i + 1;
                    break;
                }
            }
            CATCH_REQUIRE(first > 0);
            std::printf("PM,%d,%d,%d\n", rate, n, first);
        }
}

CATCH_TEST_CASE("OPL3 engine callback budget", "[.][benchmark]") {
    Host host;
    for (int mode = 0; mode < 4; ++mode)
        for (int count : {1, 2, 4}) {
            if (count == 4 && mode != 3) continue;
            for (int rate : {44100, 48000, 96000})
                for (int block : {64, 256})
                    for (int lanes : {1, 4, 16}) {
                        Graph graph(host, mode, count, lanes, rate);
                        graph.engine->stepBlock(2048);
                        double times[300];
                        for (double& t : times) {
                            auto start = std::chrono::steady_clock::now();
                            graph.engine->stepBlock(block);
                            t = std::chrono::duration<double>(std::chrono::steady_clock::now() -
                                                              start)
                                    .count() *
                                rate * 100 / block;
                        }
                        std::sort(times, times + 300);
                        std::printf("OPL,%d,%d,%d,%d,%d,%zu,%.3f,%.3f,%.3f\n", mode, count, rate,
                                    block, lanes,
                                    count * (mode == 3 ? sizeof(Operator262) : sizeof(Voice262)),
                                    times[149], times[284], times[299]);
                    }
        }
}

CATCH_TEST_CASE("OPL3 displays follow the first lane after modulation") {
    Host host;
    std::unique_ptr<Voice262> voice(new Voice262);
    std::unique_ptr<Operator262> op(new Operator262);
    auto& wave = op->inputs[Operator262::OP_CV];
    wave.channels = 2;
    wave.setVoltage(10, 1);
    for (unsigned i = 0; i < 8; ++i) {
        wave.setVoltage(10.f * i / 7);
        step(*op, 16);
        CATCH_CHECK(op->display_frame.load() == i);
    }

    auto& alg = voice->inputs[Voice262::ALGO_OR_PM];
    alg.channels = 2;
    alg.setVoltage(10, 1);
    for (unsigned i = 0; i < 8; ++i) {
        voice->params[Voice262::MODE_OR_PM].setValue(i < 2 ? 0 : i < 6 ? 1 : 2);
        voice->params[Voice262::BASS_CONNECTION].setValue(i % 2);
        alg.setVoltage(i < 2 ? 10.f * i : i < 6 ? 10.f * (i - 2) / 3 : 0);
        step(*voice, 16);
        CATCH_CHECK(voice->display_frame.load() == i);
    }
}

CATCH_TEST_CASE("OPL3 parameter CV spans, clamping and missing lanes") {
    Host host;
    std::unique_ptr<Voice262> m(new Voice262);
    auto& cv = m->inputs[Voice262::OP_CV];
    cv.channels = 1;
    cv.setVoltage(5);
    CATCH_CHECK(std::round(m->value(Voice262::OP, 15, Voice262::OP_CV)) == 4);
    cv.setVoltage(10);
    CATCH_CHECK(m->value(Voice262::OP, 15, Voice262::OP_CV) == 7);
    cv.channels = 2;
    CATCH_CHECK(m->value(Voice262::OP, 15, Voice262::OP_CV) == 0);
    m->params[Voice262::OP].setValue(3);
    cv.setVoltage(-20);
    CATCH_CHECK(m->value(Voice262::OP, 0, Voice262::OP_CV) == 0);
    cv.setVoltage(NAN);
    CATCH_CHECK(m->value(Voice262::OP, 0, Voice262::OP_CV) == 3);
}

CATCH_TEST_CASE("Factory patches produce bounded audio in Rack on all sixteen lanes") {
    Host host;
    for (auto* model : {modelVoice262, modelOperator262}) {
        const bool op = model == modelOperator262;
        for (const auto& path : system::getEntries("presets/" + model->slug)) {
            CATCH_INFO(path);
            Graph graph(host, op ? 3 : 2, op ? 2 : 1, 16, 48000);
            auto& m = graph.modules.back();
            auto* preset = json_load_file(path.c_str(), 0, nullptr);
            CATCH_REQUIRE(preset);
            m->fromJson(preset);
            json_decref(preset);
            for (auto& out : m->outputs) out.channels = 1;
            graph.engine->stepBlock(256);
            float peak[16]{};
            for (int frame = 0; frame < 1024; ++frame) {
                graph.engine->stepBlock(1);
                for (auto& out : m->outputs) {
                    CATCH_REQUIRE(out.getChannels() == 16);
                    for (int lane = 0; lane < 16; ++lane) {
                        const float sample = std::abs(out.getVoltage(lane));
                        CATCH_REQUIRE(sample <= 10);
                        peak[lane] = std::max(peak[lane], sample);
                    }
                }
            }
            for (float value : peak) CATCH_CHECK(value > .01f);
        }
    }
}
