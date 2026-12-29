// Operator 2151: one patchable OPM operator per Rack lane.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#include "plugin.hpp"
#include "dsp/yamaha_ym2151/operator.hpp"
#include "dsp/trigger_threshold.hpp"
#include <algorithm>
#include <cmath>

struct Operator2151 : Module {
    // The first 16 parameter IDs also identify their dedicated inputs.
    enum ParamIds {
        TUNE, PM, MUL, DT1, DT2, FEEDBACK, AR, TL, DR, SL, SR, RR, LFO, AMD, PMD, LEVEL,
        KS, WAVE, AMS, PMS, AM, NUM_PARAMS
    };
    enum InputIds { GATE_INPUT = LEVEL + 1, RETRIG_INPUT, NUM_INPUTS };
    enum OutputIds { AUDIO, NUM_OUTPUTS };

    struct Lane {
        YamahaYM2151::Operator op;
        Trigger::Threshold gate, retrig;
        bool held = false;
        float level = 1;

        void reset() {
            op.reset();
            gate.reset();
            retrig.reset();
            held = false;
        }
    };
    Lane lanes[PORT_MAX_CHANNELS];
    YamahaYM2151::Conversion conversion;
    float sample_rate = 0;
    int active = 0;
    unsigned divider = 0;

    Operator2151() {
        config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, 0);
        configParam(TUNE, -4, 4, 0, "Tune", " oct");
        configParam(PM, -1, 1, 0, "PM phase modulation amount");
        configParam(MUL, 0, 15, 1, "Multiplier (0 = half speed)");
        configSwitch(DT1, 0, 7, 0, "Fine detune", {"0", "+1", "+2", "+3", "0", "-1", "-2", "-3"});
        configSwitch(DT2, 0, 3, 0, "Coarse detune", {"0 cents", "600 cents", "781 cents", "950 cents"});
        configParam(FEEDBACK, 0, 7, 0, "Internal feedback");
        configParam(AR, 0, 31, 31, "Attack rate");
        configParam(TL, 0, 127, 0, "Total level attenuation (higher is quieter)");
        configParam(DR, 0, 31, 0, "Decay rate");
        configParam(SL, 0, 15, 0, "Sustain level attenuation (higher is quieter)");
        configParam(SR, 0, 31, 0, "Sustain rate");
        configParam(RR, 0, 15, 15, "Release rate");
        configParam(LFO, 0, 255, 0, "LFO rate");
        configParam(AMD, 0, 127, 0, "LFO AM depth");
        configParam(PMD, 0, 127, 0, "LFO PM depth");
        configParam(LEVEL, 0, 1, 1, "Output level", "%", 0, 100);
        configParam(KS, 0, 3, 0, "Key rate scaling");
        configSwitch(WAVE, 0, 3, 0, "LFO waveform", {"Saw", "Square", "Triangle", "Noise"});
        configParam(AMS, 0, 3, 0, "AM sensitivity");
        configParam(PMS, 0, 7, 0, "PM sensitivity");
        configSwitch(AM, 0, 1, 0, "AM enable", {"Off", "On"});
        for (int id = MUL; id < NUM_PARAMS; ++id)
            if (id != LEVEL) getParamQuantity(id)->snapEnabled = true;
        configInput(TUNE, "Pitch (1 V/oct)");
        configInput(PM, "PM phase modulation (5 V/cycle)");
        for (int id = MUL; id <= LEVEL; ++id) configInput(id, getParamQuantity(id)->name);
        configInput(GATE_INPUT, "Gate");
        configInput(RETRIG_INPUT, "Retrigger");
        configOutput(AUDIO, "Audio");
    }

    static float finiteValue(float value) { return std::isfinite(value) ? value : 0.f; }

    /// Missing poly lanes must be silent even if a disconnected port retained data.
    float voltage(int id, int lane) {
        auto& port = inputs[id];
        const int width = port.getChannels();
        if (width == 1) lane = 0;
        return lane < width ? finiteValue(port.getVoltage(lane)) : 0.f;
    }

    float control(int id, int lane, float maximum) {
        float value = finiteValue(params[id].getValue());
        if (id <= LEVEL) value += voltage(id, lane) * maximum / 10.f;
        return std::max(0.f, std::min(maximum, value));
    }

    void processCV(int lane) {
        auto& op = lanes[lane].op;
        auto value = [&](int id, int maximum) {
            return static_cast<int>(control(id, lane, maximum) + .5f);
        };
        op.pitch(finiteValue(params[TUNE].getValue()) + voltage(TUNE, lane));
        op.write(0x20, 0xc7 | (value(FEEDBACK, 7) << 3));
        op.write(0x40, (value(DT1, 7) << 4) | value(MUL, 15));
        op.write(0x60, value(TL, 127));
        op.write(0x80, (value(KS, 3) << 6) | value(AR, 31));
        op.write(0xa0, (value(AM, 1) << 7) | value(DR, 31));
        op.write(0xc0, (value(DT2, 3) << 6) | value(SR, 31));
        op.write(0xe0, (value(SL, 15) << 4) | value(RR, 15));
        op.write(0x18, value(LFO, 255));
        op.write(0x19, value(AMD, 127));
        op.write(0x19, 128 | value(PMD, 127));
        op.write(0x1b, value(WAVE, 3));
        op.write(0x38, (value(PMS, 7) << 4) | value(AMS, 3));
        lanes[lane].level = control(LEVEL, lane, 1);
    }

    void onReset() override {
        for (int i = 0; i < active; ++i) lanes[i].reset();
        active = divider = 0;
    }

    void process(const ProcessArgs& args) override {
        const int width = updatePolyphony(*this);
        if (sample_rate != args.sampleRate) {
            sample_rate = args.sampleRate;
            conversion.prepare(sample_rate);
        }
        for (int i = width; i < active; ++i) lanes[i].reset();
        const bool update = (divider++ % 16) == 0;
        const float amount = inputs[PM].isConnected() ? finiteValue(params[PM].getValue()) : 0;
        for (int i = 0; i < width; ++i) {
            auto& lane = lanes[i];
            if (update || i >= active) processCV(i);
            lane.gate.process(inputs[GATE_INPUT].isConnected() ? gateSignal(voltage(GATE_INPUT, i)) : 1.f);
            const bool retrig = lane.retrig.process(gateSignal(voltage(RETRIG_INPUT, i)));
            const bool high = lane.gate.isHigh();
            if (high != lane.held) {
                if (lane.op.key(high)) lane.held = high;
            } else if (high && retrig) {
                lane.op.key(true, true);
            }
            const float audio = lane.op.process(conversion, voltage(PM, i), amount) * lane.level;
            outputs[AUDIO].setVoltage(std::max(-10.f, std::min(10.f, finiteValue(audio))), i);
        }
        active = width;
    }
};

/// Three banks at 28 HP. Each CV socket sits under its knob.
struct Operator2151Widget : ModuleWidget {
    explicit Operator2151Widget(Operator2151* module) {
        using O = Operator2151;
        setModule(module);
        setPanel(createThemedPanel(plugin_instance, "res/YM2151Operator.svg"));
        for (float x : {15.f, 390.f})
            for (float y : {0.f, 365.f}) addChild(createWidget<ThemedScrew>(Vec(x, y)));
        const int envelope[] = {O::AR, O::TL, O::DR, O::SL, O::SR, O::RR};
        for (int i = 0; i < 6; ++i) {
            const float x = 36 + 58 * i;
            addParam(createParamCentered<VCVSlider>(Vec(x, 73), module, envelope[i]));
            addInput(createInputCentered<ThemedPJ301MPort>(Vec(x, 136), module, envelope[i]));
        }
        addParam(createParamCentered<Rogan2PWhite>(Vec(384, 73), module, O::KS));
        const int ids[] = {
            O::TUNE, O::MUL, O::DT1, O::DT2, O::FEEDBACK, O::PM, O::LEVEL,
            O::LFO, O::AMD, O::PMD, O::WAVE, O::AM, O::AMS, O::PMS
        };
        for (int i = 0; i < 14; ++i) {
            const Vec pos(36 + 58 * (i % 7), 193 + 100 * (i / 7));
            if (ids[i] == O::AM)
                addParam(createParamCentered<CKSS>(pos, module, ids[i]));
            else
                addParam(createParamCentered<Rogan2PWhite>(pos, module, ids[i]));
            if (ids[i] <= O::LEVEL)
                addInput(createInputCentered<ThemedPJ301MPort>(
                    pos.plus(Vec(0, 49)), module, ids[i]));
        }
        addInput(createInputCentered<ThemedPJ301MPort>(Vec(239, 342), module, O::GATE_INPUT));
        addInput(createInputCentered<ThemedPJ301MPort>(Vec(297, 342), module, O::RETRIG_INPUT));
        addOutput(createOutputCentered<ThemedPJ301MPort>(Vec(384, 342), module, O::AUDIO));
    }
};
Model* modelOperator2151 = createModel<Operator2151, Operator2151Widget>("YM2151Operator");
