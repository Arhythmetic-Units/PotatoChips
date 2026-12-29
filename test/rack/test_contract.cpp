// Registration, saved patches, presets, and representative audio contracts.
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

#include <engine/Engine.hpp>
#undef PRIVATE
#include <rack.hpp>
#include <plugin.hpp>
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
extern void init(rack::Plugin*);

namespace {
/// @brief Verify invalid patch fields leave the existing selection intact.
void checkPatchData(rack::engine::Module& module, const std::string& slug) {
    const char* key = nullptr;
    int count = 0;
    if (slug == "Blocks") {
        key = "shape1";
        count = 6;
    } else if (slug == "AY_3_8910") {
        key = "envMode";
        count = 8;
    } else if (slug == "SuperVCA") {
        key = "filterMode";
        count = 4;
    }
    if (key) {
        json_t* patch = json_object();
        json_object_set_new(patch, key, json_integer(count - 1));
        module.dataFromJson(patch);
        for (auto value : {json_integer(-1), json_integer(count), json_integer(256),
                           json_real(1.5), json_string("bad")}) {
            json_object_set_new(patch, key, value);
            module.dataFromJson(patch);
            json_t* state = module.dataToJson();
            CATCH_CHECK(json_integer_value(json_object_get(state, key)) == count - 1);
            json_decref(state);
        }
        json_decref(patch);
    }
    if (slug != "106" && slug != "GBS") return;
    json_t* patch = json_object();
    json_t* table = json_array();
    json_object_set_new(patch, "wavetable0", table);
    for (int i = 0; i < 32; ++i) json_array_append_new(table, json_integer(15));
    module.dataFromJson(patch);
    json_array_set_new(table, 0, json_integer(0));
    for (auto value : {json_integer(-1), json_integer(16), json_integer(256),
                       json_null(), json_real(1.5)}) {
        json_array_set_new(table, 31, value);
        module.dataFromJson(patch);
    }
    json_array_remove(table, 31);
    module.dataFromJson(patch);
    json_t* state = module.dataToJson();
    json_t* saved = json_object_get(state, "wavetable0");
    CATCH_CHECK(json_array_size(saved) == 32);
    for (int i = 0; i < 32; ++i)
        CATCH_CHECK(json_integer_value(json_array_get(saved, i)) == 15);
    json_decref(state);
    json_decref(patch);
}

/// @brief Compare meter decay after a shared impulse at two cable widths.
void checkMeters(rack::Model& model) {
    const bool echo = model.slug == "SuperEcho";
    if (!echo && model.slug != "SuperVCA") return;
    for (bool bypass : {false, true}) {
        float mono[12] = {};
        for (int channels : {1, 16}) {
            std::unique_ptr<rack::engine::Module> module(model.createModule());
            module->params.back().setValue(bypass);
            // The first audio input follows filter and level CV on SuperVCA.
            auto& input = module->inputs[echo ? 0 : 3];
            input.channels = channels;
            rack::engine::Module::ProcessArgs args = {};
            args.sampleRate = 48000;
            args.sampleTime = 1.f / args.sampleRate;
            for (int frame = 0; frame < 1024; ++frame) {
                for (int c = 0; c < channels; ++c)
                    input.setVoltage(frame < 32 ? 5.f : 0.f, c);
                module->process(args);
            }
            for (int i = 0; i < 12; ++i) {
                const float brightness = module->lights[i].getBrightness();
                if (channels == 1) mono[i] = brightness;
                else CATCH_CHECK(brightness == Catch::Approx(mono[i]).margin(.001));
            }
        }
        CATCH_CHECK(mono[1] > 0);
        if (bypass) CATCH_CHECK(mono[7] > 0);
    }
}
}  // namespace

CATCH_TEST_CASE("Registered models preserve saved-patch and audio contracts") {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    rack::Plugin plugin;
    plugin.slug = "KautenjaDSP-PotatoChips";
    plugin.version = "2.1.1";
    init(&plugin);
    rack::plugin::plugins.push_back(&plugin);
    CATCH_REQUIRE(plugin.models.size() == 18);
    CATCH_CHECK(plugin.getModel("2612_Blank1") == nullptr);
    CATCH_CHECK(plugin.getModel("Sony_S_SMP_Blank1") == nullptr);
    CATCH_CHECK(plugin.getModel("SuperSampler") == nullptr);
    CATCH_CHECK(plugin.getModel("SuperSynth") == nullptr);
    json_t* manifest = json_load_file("plugin.json", 0, nullptr);
    CATCH_REQUIRE(manifest != nullptr);
    json_t* models = json_object_get(manifest, "modules");
    CATCH_CHECK(json_array_size(models) == plugin.models.size());
    unsigned disabled = 0;
    size_t modelIndex;
    json_t* modelData;
    json_array_foreach(models, modelIndex, modelData) {
        const char* slug = json_string_value(json_object_get(modelData, "slug"));
        CATCH_REQUIRE(slug != nullptr);
        CATCH_CHECK(plugin.getModel(slug) != nullptr);
        if (json_is_true(json_object_get(modelData, "disabled"))) {
            ++disabled;
        }
    }
    CATCH_CHECK(disabled == 0);
    json_decref(manifest);
    std::ostringstream out;
    out << std::setprecision(17);
    for (auto model : plugin.models) {
        context.engine->setSampleRate(48000.f);
        std::unique_ptr<rack::engine::Module> module(model->createModule());
        CATCH_INFO(model->slug);
        checkMeters(*model);
        json_t* saved = module->toJson();
        std::unique_ptr<rack::engine::Module> restored(model->createModule());
        restored->fromJson(saved);
        json_decref(saved);
        json_t* before = module->dataToJson();
        json_t* after = restored->dataToJson();
        CATCH_CHECK(((!before && !after) || json_equal(before, after)));
        json_decref(before);
        json_decref(after);
        for (unsigned i = 0; i < module->params.size(); ++i)
            CATCH_CHECK(module->params[i].getValue() == restored->params[i].getValue());
        checkPatchData(*restored, model->slug);
        out << model->slug << ' ' << module->params.size() << ' ' << module->inputs.size()
            << ' ' << module->outputs.size() << ' ' << module->lights.size() << '\n';
        for (auto quantity : module->paramQuantities)
            out << quantity->name << ' ' << quantity->minValue << ' ' << quantity->maxValue
                << ' ' << quantity->defaultValue << ' ' << quantity->snapEnabled << '\n';
        json_t* data = module->dataToJson();
        char* text = json_dumps(data, JSON_SORT_KEYS);
        out << (text ? text : "null") << '\n';
        free(text);
        json_decref(data);
        if (model->slug != "2A03" && model->slug != "106" &&
            model->slug != "GBS" && model->slug != "SuperEcho") continue;
        for (float rate : {44100.f, 48000.f, 96000.f}) for (int channels : {1, 16}) {
            context.engine->setSampleRate(rate);
            module.reset(model->createModule());
            // Headless host connection: setChannels() cannot connect a port.
            module->inputs[0].channels = channels;
            for (int channel = 0; channel < channels; ++channel)
                module->inputs[0].setVoltage(0.01f * channel, channel);
            for (auto& output : module->outputs) output.channels = channels;
            rack::engine::Module::ProcessArgs args;
            args.sampleRate = rate;
            args.sampleTime = 1.f / rate;
            double sum = 0, energy = 0;
            for (int frame = 0; frame < 2048; ++frame) {
                args.frame = frame;
                module->process(args);
                for (auto& output : module->outputs) for (int channel = 0; channel < channels; ++channel) {
                    double voltage = output.getVoltage(channel);
                    sum += voltage;
                    energy += voltage * voltage;
                }
            }
            out << rate << ' ' << channels << ' ' << sum << ' ' << energy << '\n';
        }
    }

    std::ifstream fixture("test/rack/fixtures/contracts.txt");
    CATCH_REQUIRE(fixture.good());
    std::istringstream actual(out.str());
    std::string expectedLine, actualLine;
    while (std::getline(fixture, expectedLine)) {
        CATCH_REQUIRE(static_cast<bool>(std::getline(actual, actualLine)));
        CATCH_INFO(expectedLine);
        if (expectedLine.find("44100 ") == 0 || expectedLine.find("48000 ") == 0 ||
            expectedLine.find("96000 ") == 0) {
            std::istringstream expectedValues(expectedLine), actualValues(actualLine);
            double expectedValue, actualValue;
            for (unsigned i = 0; i < 4; ++i) {
                CATCH_REQUIRE(static_cast<bool>(expectedValues >> expectedValue));
                CATCH_REQUIRE(static_cast<bool>(actualValues >> actualValue));
                // Float synthesis and aggregate summation may differ by compiler.
                CATCH_CHECK(actualValue == Catch::Approx(expectedValue).epsilon(1e-5).margin(1e-7));
            }
        } else CATCH_CHECK(actualLine == expectedLine);
    }
    CATCH_CHECK_FALSE(static_cast<bool>(std::getline(actual, actualLine)));
    unsigned presetCount = 0;
    auto restore = [&](json_t* saved) {
        auto model = rack::plugin::modelFromJson(saved);
        CATCH_REQUIRE(model != nullptr);
        std::unique_ptr<rack::engine::Module> module(model->createModule());
        module->fromJson(saved);
        json_t* params = json_object_get(saved, "params");
        size_t i;
        json_t* param;
        json_array_foreach(params, i, param) {
            auto id = json_integer_value(json_object_get(param, "id"));
            CATCH_REQUIRE(id >= 0);
            CATCH_REQUIRE(id < static_cast<int64_t>(module->params.size()));
            float value = json_number_value(json_object_get(param, "value"));
            auto quantity = module->paramQuantities[id];
            if (!quantity->isBounded()) value = quantity->defaultValue;
            else {
                value = std::max(std::min(quantity->minValue, quantity->maxValue),
                    std::min(std::max(quantity->minValue, quantity->maxValue), value));
                if (quantity->snapEnabled) value = std::round(value);
            }
            CATCH_CHECK(module->params[id].getValue() == Catch::Approx(value));
        }
    };
    for (auto folder : {"presets/SuperEcho", "presets/YMF262", "presets/YMF262Operator"}) {
        for (const auto& path : rack::system::getEntries(folder)) {
            CATCH_INFO(path);
            json_t* saved = json_load_file(path.c_str(), 0, nullptr);
            CATCH_REQUIRE(saved != nullptr);
            restore(saved);
            json_decref(saved);
            ++presetCount;
        }
    }
    CATCH_CHECK(presetCount == 66);
    json_t* modules = json_load_file("test/rack/fixtures/legacy-modules.json", 0, nullptr);
    CATCH_REQUIRE(json_is_array(modules));
    CATCH_CHECK(json_array_size(modules) == 44);
    size_t index;
    json_t* saved;
    json_array_foreach(modules, index, saved) {
        CATCH_INFO(index);
        restore(saved);
    }
    json_decref(modules);
    for (auto path : {"patches/debug/YMF262.vcv", "patches/debug/YMF262Operator.vcv"}) {
        json_t* patch = json_load_file(path, 0, nullptr);
        CATCH_REQUIRE(patch);
        unsigned restored = 0;
        json_array_foreach(json_object_get(patch, "modules"), index, saved) {
            const char* slug = json_string_value(json_object_get(saved, "plugin"));
            if (!slug || plugin.slug != slug) continue;
            restore(saved);
            ++restored;
        }
        CATCH_CHECK(restored == (std::string(path).find("Operator") == std::string::npos ? 1 : 2));
        json_decref(patch);
    }
    json_t* patch = json_load_file("patches/debug/YM2151Operator.vcv", 0, nullptr);
    CATCH_REQUIRE(patch);
    unsigned operators = 0;
    json_array_foreach(json_object_get(patch, "modules"), index, saved) {
        if (plugin.slug != json_string_value(json_object_get(saved, "plugin"))) continue;
        restore(saved);
        ++operators;
    }
    CATCH_CHECK(operators == 8);
    json_decref(patch);
    rack::plugin::plugins.clear();
    rack::contextSet(nullptr);
}

CATCH_TEST_CASE("Module process timing at fixed polyphony", "[.][benchmark]") {
    rack::Context context;
    rack::contextSet(&context);
    context.engine = new rack::engine::Engine;
    rack::Plugin plugin;
    plugin.slug = "KautenjaDSP-PotatoChips";
    plugin.version = "2.1.1";
    init(&plugin);
    rack::plugin::plugins.push_back(&plugin);
    std::puts("model,rate,channels,frames,median_us,p99_us,max_us,budget_us");
    for (auto model : plugin.models) {
        for (float rate : {44100.f, 48000.f, 96000.f}) {
            context.engine->setSampleRate(rate);
            for (int channels : {1, 4, 16}) {
                std::unique_ptr<rack::engine::Module> module(model->createModule());
                for (auto& output : module->outputs) output.channels = 1;
                for (size_t i = 0; i < module->inputs.size(); ++i) {
                    const auto& name = module->inputInfos[i]->name;
                    const bool gate = name.find("Gate") != std::string::npos;
                    const bool audio = name.find("Audio") != std::string::npos;
                    if (i != 0 && !gate && !audio) continue;
                    module->inputs[i].channels = channels;
                    for (int c = 0; c < channels; ++c)
                        module->inputs[i].setVoltage(gate ? 5.f : audio ? 1.f : c * .01f, c);
                }
                rack::engine::Module::ProcessArgs args = {};
                args.sampleRate = rate;
                args.sampleTime = 1.f / rate;
                auto block = [&]() {
                    for (int frame = 0; frame < 64; ++frame) {
                        module->process(args);
                        ++args.frame;
                    }
                };
                for (int i = 0; i < 32; ++i) block();
                CATCH_REQUIRE(module->outputs.front().getChannels() == channels);
                using Clock = std::chrono::steady_clock;
                std::vector<double> samples(200);
                for (auto& sample : samples) {
                    const auto start = Clock::now();
                    block();
                    sample = std::chrono::duration<double, std::micro>(Clock::now() - start).count();
                }
                std::sort(samples.begin(), samples.end());
                std::printf("%s,%.0f,%d,64,%.3f,%.3f,%.3f,%.3f\n", model->slug.c_str(),
                    rate, channels, (samples[99] + samples[100]) / 2, samples[197],
                    samples.back(), 64e6 / rate);
            }
        }
    }
    rack::plugin::plugins.clear();
    rack::contextSet(nullptr);
}
