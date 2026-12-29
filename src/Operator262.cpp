// Single YMF262 modulator with audio-rate external phase modulation.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#include "widget/ymf262.hpp"

struct Operator262 : YamahaYMF262::Module262<true> {};

struct Operator262Widget : YamahaYMF262::Panel262<Operator262> {
    explicit Operator262Widget(Operator262* owner)
        : Panel262(owner, "res/Operator262.svg", 150, 1) {
        display("res/Operator262_frames/wave", Vec(10, 146), Vec(130, 32));
        for (int i = 0; i < 6; ++i) {
            if (i == Operator262::AM_DEPTH || i == Operator262::VIB_DEPTH)
                toggle(i, 29 + 46 * (i % 3), 75 + 50 * (i / 3));
            else
                knob(i, 29 + 46 * (i % 3), 75 + 50 * (i / 3));
            port(i, 29 + 46 * (i % 3), 207 + 50 * (i / 3));
        }
        output(0, 75, 325);
    }
};
Model* modelOperator262 = createModel<Operator262, Operator262Widget>("YMF262Operator");
