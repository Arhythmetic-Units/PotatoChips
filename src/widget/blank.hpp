// Shared four-screw blank panel.
// Copyright 2020 Christian Kauten
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//

#ifndef WIDGET_BLANK_HPP_
#define WIDGET_BLANK_HPP_

#include "../plugin.hpp"

/// Themed panel shared by the two decorative modules.
struct BlankWidget : ModuleWidget {
    BlankWidget(Module* module, const char* panel) {
        setModule(module);
        setPanel(createThemedPanel(plugin_instance, panel));
        const float right = box.size.x - 2 * RACK_GRID_WIDTH;
        const float bottom = RACK_GRID_HEIGHT - RACK_GRID_WIDTH;
        addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, 0)));
        addChild(createWidget<ThemedScrew>(Vec(right, 0)));
        addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, bottom)));
        addChild(createWidget<ThemedScrew>(Vec(right, bottom)));
    }
};

#endif  // WIDGET_BLANK_HPP_
