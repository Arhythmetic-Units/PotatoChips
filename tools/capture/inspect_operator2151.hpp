// Native preset, duplication, cable and reset checks in the isolated capture scene.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: GPL-3.0-or-later
#ifndef CAPTURE_INSPECT_OPERATOR2151_HPP_
#define CAPTURE_INSPECT_OPERATOR2151_HPP_

/// Draw both widgets and Rack's actual cable layers on a two-module canvas.
struct OperatorPairView : ModuleWidget {
    OperatorPairView() { box.size = Vec(840, 380); }
    void step() override { APP->scene->rack->step(); }
    void draw(const DrawArgs& args) override { APP->scene->rack->draw(args); }
};

static void inspectOperator2151(ModuleWidget* widget, const std::string& root,
                                const std::string& output) {
    auto* scene = APP->scene->rack;
    scene->addModule(widget);
    const auto path = root + "/presets/YM2151Operator/Modulated Sustain.vcvm";
    widget->load(path);
    widget->resetAction();
    widget->load(path);
    widget->cloneAction(false);
    auto modules = scene->getModules();
    if (modules.size() != 2) throw std::runtime_error("Operator duplication failed");
    auto* copy = modules.front() == widget ? modules.back() : modules.front();
    if (copy->module->params[12].getValue() != 205)
        throw std::runtime_error("Duplicate lost LFO rate");
    widget->box.pos = Vec(0, 0);
    copy->box.pos = Vec(420, 0);
    auto* cord = new CableWidget;
    cord->color = nvgRGB(224, 147, 41);
    cord->outputPort = widget->getOutput(0);
    cord->inputPort = copy->getInput(1);
    cord->updateCable();
    scene->addCable(cord);
    copy->module->params[1].setValue(.2f);
    widget->module->inputs[0].channels = 16;
    APP->engine->stepBlock(256);
    if (copy->module->inputs[1].getChannels() != 16)
        throw std::runtime_error("Polyphonic cable failed");
    OperatorPairView pair;
    for (bool dark : {false, true}) {
        settings::preferDarkPanels = dark;
        // Warm each real module cache before drawing the detached scene view.
        capture(widget, output + "-Source.ppm");
        capture(copy, output + "-Carrier.ppm");
        capture(&pair, output + (dark ? "-Dark.ppm" : "-Light.ppm"));
        themed(widget);
        themed(copy);
    }
    scene->clearCables();
    copy->resetAction();
    if (copy->module->params[12].getValue() || copy->module->inputs[1].isConnected())
        throw std::runtime_error("Operator reset or unplug failed");
    scene->removeModule(copy);
    delete copy;
    scene->removeModule(widget);
    delete widget;
}

#endif  // CAPTURE_INSPECT_OPERATOR2151_HPP_
