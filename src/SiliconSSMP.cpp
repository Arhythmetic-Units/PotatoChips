// Silicon S-SMP blank panel.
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

/// Display the Silicon S-SMP artwork with the current Rack theme.
struct SiliconSSMPWidget : BlankWidget {
    explicit SiliconSSMPWidget(Module* module)
        : BlankWidget(module, "res/S-SMP-Chip.svg") {}
};

Model* modelSiliconSSMP = createModel<Module, SiliconSSMPWidget>("Sony_S_SMP_Blank1");
