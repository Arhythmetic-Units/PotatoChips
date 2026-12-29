// Two-operator, paired and percussion YMF262 voice.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#include "widget/ymf262.hpp"

struct Voice262 : YamahaYMF262::Module262<false> {};

struct Voice262Widget : YamahaYMF262::Panel262<Voice262> {
    explicit Voice262Widget(Voice262* owner) : Panel262(owner, "res/Voice262.svg", 270, 6) {
        display("res/Voice262_frames/route", Vec(181, 133), Vec(80, 42));
        for (int i = 0; i < 6; ++i) {
            if (i == Voice262::AM_DEPTH || i == Voice262::VIB_DEPTH)
                toggle(i, 25 + 44 * i, 69);
            else
                knob(i, 25 + 44 * i, 69);
            port(i, 25 + 44 * i, 115);
        }
        for (int i = 0; i < 4; ++i) {
            knob(6 + i, 25 + 44 * i, 161);
            output(i, 69 + 44 * i, 337);
        }
        for (int i = 0; i < 3; ++i) {
            knob(10 + i, 25 + 44 * i, 209);
            knob(13 + i, 157 + 44 * i, 209);
            port(6 + i, 25 + 44 * i, 253);
        }
        for (int i = 0; i < 5; ++i) port(9 + i, 47 + 44 * i, 295);
    }
};
Model* modelVoice262 = createModel<Voice262, Voice262Widget>("YMF262");
