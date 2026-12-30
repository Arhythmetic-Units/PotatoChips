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

Voice 2612 and Operator 2612 use an adaptation of the OPN synthesis code
in [MAME 0.172](https://github.com/mamedev/mame/blob/f67cb62dbcd3f6158e3c9187b1bd8719c8c5a955/src/devices/sound/fm.cpp).
Jarek Burczynski and Tatsuyuki Satoh are credited in the upstream file.
Its GPL-2.0-or-later terms allow the project to use version 3.

Earlier revisions used Shay Green's 2006 Game_Music_Emu add-on. Its
[historical notice](docs/licenses/MAME-HISTORICAL.txt) restricts sale
and commercial use. The [MAME license](https://www.mamedev.org/legal.html)
does not apply retroactively. Review the conflicting terms before
redistributing those earlier sources or binaries.

The separate TercerBrazo CV2612 integration has a GPL-3.0-or-later
declaration in its upstream manifest. The [component inventory][inventory]
records the contributors, revisions and changes to both code families.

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

Voice 2612 ships eight redrawn algorithm diagrams with a TercerBrazo
history. Confirm the artwork terms for the SVGs and their reproductions.
The two 2612 manuals share one envelope image of unknown authorship.
Its technical reference to Sega does not establish permission to share
the image in source or PDFs. Obtain permission or create independent
illustrations before relying on the project artwork terms.

The runtime footer uses Arhythmetic Units vector artwork,
copyright 2025-2026 Arhythmetic Units, under the same CC-BY-NC-ND-4.0 terms.
The shared manual wordmark uses the same terms; its RackNES PDF source and
revision are recorded in the inventory. The runtime footer source is also in
`manual/ArhythmeticUnits.svg`. Other panel artwork and attribution are preserved;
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
to their respective terms, including third-party asset terms.

Christian Kauten and Arhythmetic Units also permit you to show their
Potato Chips artwork as it appears in use in screenshots, videos,
livestreams, tutorials, reviews and demonstrations, including monetized
ones. This additional permission does not cover distributing artwork
separately or incorporating it into another product's interface.

## Presets And Patches

You may use and modify our original factory presets and example patches
in your own music, including commercial performances and recordings.
This includes the original presets in `presets/YM2151/` and
`presets/YM2151Operator/`, the Operator 2151 debug patch,
and our original settings in example patches from earlier releases.

Echo's `Default.vcvm` matches the project's own filter initialization.
The other 59 presets in `presets/SuperEcho/` transcribe settings matching
[Vitor Vilela's SnesLab tables](https://sneslab.net/mw/index.php?title=FIR_Filter&oldid=945).
The [inventory][inventory] records the conversions and attribution.
Keep those credits and review the historical table terms and underlying
game settings before redistributing the collection in source, plugin
packages or separate files.

The musical-use permission grants no additional rights to redistribute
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

## YMF262 Dependencies

Voice 262 and Operator 262 use the OPL3 register and shared FM code from
the same [BSD-licensed ymfm revision](vendor/ymfm/provenance.json) as Voice
2151. The comparison script uses a separate checkout of Nuked-OPL3 under
LGPL-2.1-or-later. Neither its sources nor its binary ship here. The six
OPL3 presets and two debug patches are original project examples. The
[panel generator](specs/assets/014/panels.py) uses the licensed lettering
above and the existing Arhythmetic Units mark.

## YM2151 Dependencies

Voice 2151 and Operator 2151 link the pinned ymfm OPM core under its
[BSD 3-Clause license](docs/licenses/BSD-3-Clause-ymfm.txt). The independently
pinned Nuked-OPM core is a test reference only, under
[LGPL-2.1-or-later](docs/licenses/LGPL-2.1-Nuked-OPM.txt). Exact revisions,
checksums and local ymfm changes are recorded in each
`vendor/` provenance file and the component inventory.

[inventory]: docs/licenses/THIRD-PARTY.txt
