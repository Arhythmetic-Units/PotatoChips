// Shared Rack controls and native register mapping for the two OPL3 modules.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef ENGINE_YMF262_HPP_
#define ENGINE_YMF262_HPP_

#include <algorithm>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>
#include "../plugin.hpp"
#include "../dsp/yamaha_ymf262/voice.hpp"
#include "../dsp/trigger_threshold.hpp"

namespace YamahaYMF262 {

/// Parameter and port IDs are contiguous in panel group order.
template <bool single>
struct Module262 : rack::Module {
    enum ParamIds {
        TUNE,
        FEEDBACK,
        LEVEL,
        AM_DEPTH,
        VIB_DEPTH,
        MODE_OR_PM,
        CONNECTION,
        PAIR,
        ROUTE,
        BASS_CONNECTION,
        DRUM_TUNE,
        DRUM_ROUTE = DRUM_TUNE + 3,
        OP = single ? 6 : 16,
        PARAMS = OP + (single ? 1 : 6) * 12
    };
    enum InputIds {
        PITCH,
        GATE,
        RETRIGGER,
        FB_CV,
        LEVEL_CV,
        ALGO_OR_PM,
        DRUM_PITCH,
        DRUM_GATE = DRUM_PITCH + 3,
        OP_CV = single ? 6 : 14,
        INPUTS = OP_CV + (single ? 1 : 6) * 7
    };
    enum Field { WAVE, MULT, TL, AR, DR, SL, RR, SUSTAIN, KSL, KSR, AM, VIB };

    struct Lane {
        Voice voice;
        Trigger::Threshold gate[5], retrigger;
        float level = 1;
        void reset(Mode mode) {
            voice.reset(mode);
            for (auto& g : gate) g.reset();
            retrigger.reset();
        }
    };
    Lane lanes[PORT_MAX_CHANNELS];
    /// Lane one, including CV. Voice frames group two-op, four-op and kick routing.
    std::atomic<unsigned> display_frame{0};
    Converter filter;
    Mode mode = single ? SINGLE : TWO;
    int active = 0;
    unsigned divider = 0;
    float rate = 48000;

    Module262() {
        config(PARAMS, INPUTS, single ? 1 : 4, 0);
        configParam(TUNE, -4, 4, 0, "YMF262 tune", " oct");
        configParam(FEEDBACK, 0, 7, 0, "Operator 1 feedback")->snapEnabled = true;
        configParam(LEVEL, 0, 1, 1, "Level", "%", 0, 100);
        configSwitch(AM_DEPTH, 0, 1, 0, "Tremolo depth", {"Shallow", "Deep"});
        configSwitch(VIB_DEPTH, 0, 1, 0, "Vibrato depth", {"Shallow", "Deep"});
        if (single) {
            configParam(MODE_OR_PM, -1, 1, 0, "Phase modulation amount");
            configOutput(0, "YMF262 audio");
        } else {
            configSwitch(MODE_OR_PM, 0, 2, 0, "YMF262 mode",
                         {"Two operators", "Four operators", "Rhythm"});
            configSwitch(CONNECTION, 0, 1, 0, "Two operators", {"1 > 2", "1 + 2"});
            configSwitch(
                PAIR, 0, 3, 0, "Four operators",
                {"1 > 2 > 3 > 4", "1 + (2 > 3 > 4)", "(1 > 2) + (3 > 4)", "1 + (2 > 3) + 4"});
            configSwitch(BASS_CONNECTION, 0, 1, 0, "Bass drum", {"1 > 2", "2 only"});
            const std::vector<std::string> routes = {"Mute", "A",   "B",   "AB",  "C",  "AC",
                                                     "BC",   "ABC", "D",   "AD",  "BD", "ABD",
                                                     "CD",   "ACD", "BCD", "ABCD"};
            configSwitch(ROUTE, 0, 15, 3, "Melodic buses", routes);
            const char* channels[] = {"Bass drum", "Hi-hat and snare", "Tom and cymbal"};
            for (int i = 0; i < 3; ++i) {
                const std::string name = channels[i];
                configParam(DRUM_TUNE + i, -4, 4, 0, name + " tune", " oct");
                configSwitch(DRUM_ROUTE + i, 0, 15, 3, name + " buses", routes);
                configInput(DRUM_PITCH + i, name + " V/oct");
            }
            const char* drums[] = {"Bass drum", "Snare", "Tom", "Cymbal", "Hi-hat"};
            for (int i = 0; i < 5; ++i) configInput(DRUM_GATE + i, std::string(drums[i]) + " gate");
            for (int i = 0; i < 4; ++i) configOutput(i, std::string("YMF262 bus ") + char('A' + i));
        }
        const char* ports[] = {"V/oct",     "Gate",
                               "Retrigger", "Feedback",
                               "Level",     single ? "Phase modulation" : "Melodic connection"};
        for (int i = 0; i < 6; ++i) configInput(i, ports[i]);
        const char* fields[] = {"Waveform",       "Multiplier", "Total attenuation",
                                "Attack rate",    "Decay rate", "Sustain attenuation",
                                "Release rate",   "Envelope",   "Key scale level",
                                "Key scale rate", "Tremolo",    "Vibrato"};
        const int maxima[] = {7, 15, 63, 15, 15, 15, 15, 1, 3, 1, 1, 1};
        const int defaults[] = {0, 1, 0, 15, 0, 0, 15, 1, 0, 0, 0, 0};
        for (int op = 0; op < (single ? 1 : 6); ++op) {
            for (int f = 0; f < 12; ++f) {
                const int id = OP + 12 * op + f;
                const auto name = "Operator " + std::to_string(op + 1) + " " + fields[f];
                if (f == WAVE)
                    configSwitch(id, 0, 7, 0, name,
                                 {"Sine", "Half sine", "Absolute sine", "Gated absolute sine",
                                  "Gated double sine", "Gated double absolute sine", "Square",
                                  "Exponential"});
                else if (f == MULT)
                    configSwitch(id, 0, 15, 1, name,
                                 {"0.5x", "1x", "2x", "3x", "4x", "5x", "6x", "7x", "8x", "9x",
                                  "10x", "10x", "12x", "12x", "15x", "15x"});
                else if (f == SUSTAIN)
                    configSwitch(id, 0, 1, 1, name, {"Percussive", "Sustained"});
                else if (maxima[f] == 1)
                    configSwitch(id, 0, 1, 0, name, {"Off", "On"});
                else
                    configParam(id, 0, maxima[f], defaults[f], name)->snapEnabled = true;
                if (f < 7) configInput(OP_CV + 7 * op + f, name);
            }
        }
    }

    float input(int id, int lane) {
        auto& p = inputs[id];
        if (!p.isMonophonic() && lane >= p.getChannels()) return 0;
        float v = p.getPolyVoltage(lane);
        return std::isfinite(v) ? v : 0;
    }

    /// Bound even malformed Rack state before integer narrowing.
    float value(int id, int lane = 0, int cv = -1) {
        auto* q = paramQuantities[id];
        float v = params[id].getValue();
        if (!std::isfinite(v)) v = q->defaultValue;
        if (cv >= 0) v += input(cv, lane) * (.1f * q->maxValue);
        return std::max(q->minValue, std::min(q->maxValue, v));
    }

    void configure(int lane) {
        auto& voice = lanes[lane].voice;
        lanes[lane].level = value(LEVEL, lane, LEVEL_CV);
        const bool rhythm = mode == RHYTHM;
        const int fb = int(value(FEEDBACK, lane, FB_CV) + .5f);
        const int algorithm =
            single   ? 0
            : rhythm ? int(value(BASS_CONNECTION) + .5f)
                     : int(value(mode == FOUR ? PAIR : CONNECTION, lane, ALGO_OR_PM) + .5f);
        if (!single && lane == 0) {
            const unsigned base = rhythm ? 6 : mode == FOUR ? 2 : 0;
            display_frame.store(base + algorithm, std::memory_order_relaxed);
        }
        voice.write(0xbd, (int(value(AM_DEPTH) + .5f) << 7) | (int(value(VIB_DEPTH) + .5f) << 6) |
                              (rhythm ? 32 : 0));
        for (int i = 0; i < (rhythm ? 3 : 1); ++i) {
            int ch = rhythm ? 6 + i : 0;
            unsigned freq = pitch(value(rhythm ? DRUM_TUNE + i : TUNE) +
                                  input(rhythm ? DRUM_PITCH + i : PITCH, lane));
            voice.write(0xa0 + ch, freq & 255);
            voice.write(0xb0 + ch, freq >> 8);
            int buses = single ? 0 : int(value(rhythm ? DRUM_ROUTE + i : ROUTE) + .5f) << 4;
            voice.write(0xc0 + ch, buses | (i ? 0 : 2 * fb + (algorithm & 1)));
            // Mirror the route on both halves. Only the first owns feedback and pitch.
            if (mode == FOUR) voice.write(0xc3, buses | (algorithm >> 1));
        }
        const int offsets[] = {0, 3, 8, 11, 16, 19, 17, 20, 18, 21};
        for (int i = 0; i < (single ? 1 : rhythm ? 6 : mode == FOUR ? 4 : 2); ++i) {
            int op = offsets[i + (rhythm ? 4 : 0)];
            int f[12];
            for (int j = 0; j < 12; ++j)
                f[j] = int(value(OP + 12 * i + j, lane, j < 7 ? OP_CV + 7 * i + j : -1) + .5f);
            if (single && lane == 0)
                display_frame.store(f[WAVE], std::memory_order_relaxed);
            voice.write(0x20 + op,
                        f[MULT] | f[KSR] << 4 | f[SUSTAIN] << 5 | f[VIB] << 6 | f[AM] << 7);
            voice.write(0x40 + op, f[TL] | f[KSL] << 6);
            voice.write(0x60 + op, f[AR] << 4 | f[DR]);
            voice.write(0x80 + op, f[SL] << 4 | f[RR]);
            voice.write(0xe0 + op, f[WAVE]);
        }
    }

    void onReset() override {
        for (int i = 0; i < active; ++i) lanes[i].reset(mode);
        active = divider = 0;
    }

    void process(const ProcessArgs& args) override {
        int n = updatePolyphony(*this);
        if (rate != args.sampleRate) filter.configure(rate = args.sampleRate);
        const bool scan = (divider++ % 16) == 0;
        if (!single && scan) {
            const Mode next = Mode(int(value(MODE_OR_PM) + .5f));
            if (mode != next) {
                mode = next;
                // The old unit is discarded. Reset each retained lane once below.
                for (int i = n; i < active; ++i) lanes[i].reset(mode);
                active = 0;
            }
        }
        for (int i = n; i < active; ++i) lanes[i].reset(mode);
        float amount = single && inputs[ALGO_OR_PM].isConnected() ? value(MODE_OR_PM) : 0;
        for (int i = 0; i < n; ++i) {
            auto& lane = lanes[i];
            if (i >= active) {
                lane.reset(mode);
                configure(i);
                lane.voice.prepare();
            } else if (scan)
                configure(i);
            if (mode == RHYTHM) {
                unsigned mask = 0;
                for (int j = 0; j < 5; ++j) {
                    lane.gate[j].process(gateSignal(input(DRUM_GATE + j, i)));
                    if (lane.gate[j].isHigh()) mask |= 16 >> j;
                }
                lane.voice.key(mask);
            } else {
                float gate = single && !inputs[GATE].isConnected() ? 5 : input(GATE, i);
                bool rise = lane.gate[0].process(gateSignal(gate));
                bool strike = lane.retrigger.process(gateSignal(input(RETRIGGER, i)));
                bool high = lane.gate[0].isHigh();
                lane.voice.key(high ? 32 : 0, high && !rise && strike);
            }
            float audio[4];
            lane.voice.process(filter, audio, single ? input(ALGO_OR_PM, i) : 0, amount);
            for (int b = 0; b < (single ? 1 : 4); ++b)
                outputs[b].setVoltage(std::max(-10.f, std::min(10.f, audio[b] * lane.level)), i);
        }
        active = n;
    }
};
}  // namespace YamahaYMF262
#endif  // ENGINE_YMF262_HPP_
