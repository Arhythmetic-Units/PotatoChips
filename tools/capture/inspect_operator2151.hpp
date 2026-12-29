// Native preset, duplication, cable and reset checks in the isolated capture scene.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: GPL-3.0-or-later
#ifndef CAPTURE_INSPECT_OPERATOR2151_HPP_
#define CAPTURE_INSPECT_OPERATOR2151_HPP_

static void inspectOperator2151(ModuleWidget* widget, const std::string& root) {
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
    auto* cord = new CableWidget;
    cord->outputPort = widget->getOutput(0);
    cord->inputPort = copy->getInput(1);
    cord->updateCable();
    scene->addCable(cord);
    copy->module->params[1].setValue(.2f);
    widget->module->inputs[0].channels = 16;
    APP->engine->stepBlock(256);
    if (copy->module->inputs[1].getChannels() != 16)
        throw std::runtime_error("Polyphonic cable failed");
    for (bool dark : {false, true}) {
        settings::preferDarkPanels = dark;
        widget->step();
        copy->step();
        cord->step();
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
