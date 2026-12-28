// Contour 2612 blank panel.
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

#include "widget/blank.hpp"

/// Display the Contour 2612 artwork with the current Rack theme.
struct Contour2612Widget : BlankWidget {
    explicit Contour2612Widget(Module* module)
        : BlankWidget(module, "res/BossFight-Envelope.svg") {}
};

Model* modelContour2612 = createModel<Module, Contour2612Widget>("2612_Blank1");
