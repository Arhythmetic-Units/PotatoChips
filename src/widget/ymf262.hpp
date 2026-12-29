// OPL3 operator strips, with the same field positions on both modules.
// Copyright 2026 Arhythmetic Units
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef WIDGET_YMF262_HPP_
#define WIDGET_YMF262_HPP_

#include "../engine/ymf262.hpp"

namespace YamahaYMF262 {
template <class M>
struct Panel262 : rack::ModuleWidget {
    void knob(int id, float x, float y) {
        addParam(createParamCentered<RoundSmallBlackKnob>(Vec(x, y), module, id));
    }
    void port(int id, float x, float y) {
        addInput(createInputCentered<ThemedPJ301MPort>(Vec(x, y), module, id));
    }
    void output(int id, float x, float y) {
        addOutput(createOutputCentered<ThemedPJ301MPort>(Vec(x, y), module, id));
    }
    Panel262(M* owner, const char* path, int left, int strips) {
        setModule(owner);
        setPanel(createThemedPanel(plugin_instance, path));
        for (int x : {15, left + 150 * strips - 30})
            for (int y : {0, 365}) addChild(createWidget<ThemedScrew>(Vec(x, y)));
        for (int op = 0; op < strips; ++op) {
            int x = left + 150 * op;
            for (int f = 0; f < 12; ++f)
                knob(M::OP + 12 * op + f, x + 29 + 46 * (f % 3), 75 + 50 * (f / 3));
            for (int f = 0; f < 7; ++f)
                port(M::OP_CV + 7 * op + f, x + (f < 3 ? 29 + 46 * f : 24 + 34 * (f - 3)),
                     f < 3 ? 285 : 333);
        }
    }
};
}  // namespace YamahaYMF262
#endif  // WIDGET_YMF262_HPP_
