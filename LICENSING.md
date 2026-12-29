# Potato Chips Licensing

Potato Chips uses separate terms for software, artwork, presets, patches,
and imported components. Earlier grants remain valid for material released
under those terms. The additional permissions below apply only to rights
held by Christian Kauten and Arhythmetic Units.

## Source Code

Project source in `src/` is distributed under the GNU General Public
License, version 3 or, at your option, any later version
(`GPL-3.0-or-later`), as declared in [plugin.json](plugin.json). Existing
Christian Kauten and contributor notices retain their authors and years.
The [GPL](LICENSE) covers the project's C++ panel and widget code.
The artwork terms below impose no additional conditions on that code.
Imported material also carries the provenance and terms recorded in
[THIRD-PARTY.txt](docs/licenses/THIRD-PARTY.txt).

The YM2612 import has an unresolved historical license discrepancy: its
original MAME notice restricted commercial redistribution, while current
local headers state GPL-3.0-or-later. The original notice is reproduced in
[MAME-HISTORICAL.txt](docs/licenses/MAME-HISTORICAL.txt). Modern upstream
licensing alone does not establish permission for this exact older import.
This inventory preserves that evidence and does not certify that the
blanket source declaration resolves the discrepancy.

## Visual Assets

The existing project terms identify the module visual designs, KautenjaDSP
logo, and icon as copyright 2020-2024 Christian Kauten, under Creative
Commons Attribution-NonCommercial-NoDerivatives 4.0 International
(`CC-BY-NC-ND-4.0`). That scope covers project graphics in `res/` and
`manual/`; see the [complete text](docs/licenses/CC-BY-NC-ND-4.0.txt).
The terms follow the original designs across file formats, including light
and dark panels, custom controls, lettering, logos, manual illustrations,
panel guides, marketing graphics and rendered exports. Third-party fonts,
Rack controls and imported illustrations retain their own terms.

You may share unchanged artwork for noncommercial purposes with attribution
and a license link. You may make private noncommercial adaptations. The CC
license does not permit sharing adaptations or commercial use. Exceptions
and limitations under applicable law still apply. See the additional
permission for demonstrations below.

The component inventory separately identifies imported algorithm diagrams
and manual raster illustrations whose original author/license is not
fully established. The project artwork declaration does not establish
third-party ownership.

The runtime footer uses Arhythmetic Units vector artwork,
copyright 2025-2026 Arhythmetic Units, under the same CC-BY-NC-ND-4.0 terms.
The shared manual wordmark uses the same terms; its RackNES PDF source and
revision are recorded in the inventory. The runtime footer source is also in
`res/ArhythmeticUnits.svg`. Other panel artwork and attribution are preserved;
production captures and vector panel guides replace the legacy module
illustrations. Screenshots also depict Rack-provided controls, whose terms
remain separate from project artwork. See the component inventory.

The replacement Potato Chips social banner in
`manual/PotatoChips-SocialMedia.svg`, `.png`, and `.pdf` follows the same
CC-BY-NC-ND-4.0 artwork terms. Its original composition and embedded
Arhythmetic Units logo provenance are recorded in the component inventory.

The original horizontal Echo slider track and handle in
`res/HorizontalSlider*.svg` were prepared with Codex in 2026 and use the
same CC-BY-NC-ND-4.0 project artwork terms. They contain no copied Rack
graphics; Rack supplies the RGB light and widget implementation.

## Music, Recordings, And Demonstrations

You may create, perform, distribute and sell your original music and
recordings made with Potato Chips. This permission concerns your musical
output. Redistribution of the plugin and its components remains subject
to their respective terms, including the unresolved YM2612 issue above.

Christian Kauten and Arhythmetic Units also permit you to show their
Potato Chips artwork as it appears in use in screenshots, videos,
livestreams, tutorials, reviews and demonstrations, including monetized
ones. This additional permission does not cover distributing artwork
separately or incorporating it into another product's interface.

## Presets And Patches

You may use and modify our original factory presets and example patches
in your own music, including commercial performances and recordings.
This includes the three original Voice 2151 presets in `presets/YM2151/`
and our original settings in `patches/misc/` and `patches/plugin.vcv`.

The origins of the game-associated Echo filter settings in
`presets/SuperEcho/` remain under review. Game names do not establish
authorship or permission. Files in `patches/debug/` serve as test fixtures.
This musical-use permission grants no additional rights to redistribute
standalone files or collections, third-party material or other plugins
referenced by a patch.

## Trademarks

Arhythmetic Units reserves its trademark rights in its name, logo and
product marks. You may identify the modules by name. No permission is
granted to imply sponsorship, endorsement or official affiliation.
For other permissions, contact
[Arhythmetic Units](mailto:arhythmetic.units@gmail.com).

## Dependencies And Tests

Blargg-derived audio code retains its authorship and historical LGPL
provenance alongside the local adaptation notices. Mutable Instruments
Edges code retains Emilie Gillet's credit and GPL terms. The
[component inventory](docs/licenses/THIRD-PARTY.txt) lists paths, import
evidence, known versions, and remaining uncertainties.

Tests in `test/` carry their existing MIT notices, reproduced in
[MIT-TESTS.txt](docs/licenses/MIT-TESTS.txt). Catch2 is a test dependency
under the [Boost Software License 1.0](docs/licenses/BSL-1.0.txt); it is not
linked into the plugin. Rack and its runtime resources are supplied by
the host and are not bundled as Potato Chips assets.

Plugin packages include `LICENSE`, this guide, and `docs/licenses/` via
the [Makefile](Makefile). Individual source notices remain authoritative
evidence; uncertain provenance is recorded rather than replaced with a
new grant of rights.

## Rebranded Panel Lettering

The shared title outlines use Liberation Sans Bold 1.07.4, under the
[SIL Open Font License 1.1](docs/licenses/OFL-Liberation.txt). The pinned
font, editable titles, palettes, original panel inputs and export scripts
are retained in [the artwork handoff](specs/assets/012/README.md). Ordinary
builds use committed SVG paths; no font is loaded by the plugin. The font
license is separate from the project's panel composition/artwork terms.
The module palettes and title compositions were prepared with Codex in 2026;
AI concept sheets are design references, not runtime assets.

## YM2151 Dependencies

Voice 2151 links the pinned ymfm OPM core under its
[BSD 3-Clause license](docs/licenses/BSD-3-Clause-ymfm.txt). The independently
pinned Nuked-OPM core is a test reference only, under
[LGPL-2.1-or-later](docs/licenses/LGPL-2.1-Nuked-OPM.txt). Exact revisions,
checksums and local ymfm changes are recorded in each
`dep/` provenance file and the component inventory.
