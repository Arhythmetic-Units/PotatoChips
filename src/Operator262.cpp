// Single YMF262 modulator with audio-rate external phase modulation.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#include "widget/ymf262.hpp"

struct Operator262 : YamahaYMF262::Module262<true> {};

struct Operator262Widget : YamahaYMF262::Panel262<Operator262> {
    explicit Operator262Widget(Operator262* owner)
        : Panel262(owner, "res/YMF262Operator.svg", 150, 1) {
        for (int i = 0; i < 6; ++i) {
            knob(i, 29 + 46 * (i % 3), 75 + 50 * (i / 3));
            port(i, 29 + 46 * (i % 3), 207 + 50 * (i / 3));
        }
        output(0, 75, 325);
    }
};
Model* modelOperator262 = createModel<Operator262, Operator262Widget>("YMF262Operator");
