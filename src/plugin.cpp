// The Potato Chips VCVRack plug-in.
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

#include "plugin.hpp"

/// the global instance of the plug-in
Plugin* plugin_instance;

/// Initialize an instance of the plug-in.
///
/// @param instance a fresh instance of the plug-in to initialize
///
void init(Plugin* instance) {
    plugin_instance = instance;
    instance->addModel(modelFacets);
    instance->addModel(modelTrioAY);
    instance->addModel(modelStaircase2A03);
    instance->addModel(modelPolynomial);
    instance->addModel(modelRampVRC6);
    instance->addModel(modelPulseFME7);
    instance->addModel(modelOctal163);
    instance->addModel(modelPocketAPU);
    instance->addModel(modelTone76489);
    instance->addModel(modelVoice2612);
    instance->addModel(modelOperator2612);
    instance->addModel(modelEcho);
    instance->addModel(modelContour);
    instance->addModel(modelGaussian);
    instance->addModel(modelVoice2151);
    instance->addModel(modelVoice262);
    instance->addModel(modelOperator262);
    instance->addModel(modelOperator2151);
}
