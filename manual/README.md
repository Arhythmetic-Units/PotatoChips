# Potato Chips Manuals

The 18 sound-module manuals share typography and build rules while keeping
module-specific operating instructions in `manual/<Module>/sections/`.
`manual.tex` declares the manifest name, explicit version and section order.

## Build And Check

From the repository root:

```shell
make -C manual
make -C manual/Echo
make -C manual clean
python3 manual/latex/test-build.py
```

Install Python 3, Make, `latexmk`, pdfLaTeX and BibTeX. The shared style uses
T1/UTF-8 support, Helvetica (PSNFSS), AMS math, microtype, natbib, xcolor,
graphicx, booktabs, tabularx, longtable, array, TikZ, geometry, enumitem,
fancyhdr, titlesec, needspace, caption, hyperref, bookmark and hyperxmp.
TeX Live with its recommended fonts and extra LaTeX packages supplies these;
the 2.1.1 collection was built with TeX Live 2026 and latexmk 4.87 on macOS.
No Rack SDK, running Rack instance, shell escape or capture tool is required.

Individual output is `<Module>/.build/manual.pdf`. The root build copies
successful outputs into `.build/` with the names below. Builds read
tracked sources directly; they never copy TeX or images into an output tree.
`BUILD` can override an individual output directory. Both build and clean
reject old output directories containing copied sources. Choose a fresh
`.build` directory instead of building from a legacy `build/` copy.

`latexmk` converges references and bibliographies. A successful build removes
auxiliaries, including the generated bibliography. Failure keeps the log and
auxiliaries for diagnosis and removes the failed PDF; the collection target
removes its previous copy before starting that module. The log check rejects
overflow and unresolved references. Version drift from `plugin.json` fails
before compilation. Clean works even after the manifest version changes.

The disposable build regression covers a fresh build, missing input,
undefined reference, overflow, version mismatch, stale copied sources,
recovery and cleaning. It runs real TeX without modifying these sources.

## Publication Inventory

Directory and PDF names match the C++ source basename. Remove spaces and
hyphens from the display name. When upgrading an existing build, move the
previous collection out of `manual/.build/` before rebuilding. The validator
rejects unexpected PDFs.

| Module | Source Directory | Collection Filename |
| --- | --- | --- |
| Contour | `Contour` | `Contour.pdf` |
| Echo | `Echo` | `Echo.pdf` |
| Facets | `Facets` | `Facets.pdf` |
| Gaussian | `Gaussian` | `Gaussian.pdf` |
| Octal 163 | `Octal163` | `Octal163.pdf` |
| Operator 2612 | `Operator2612` | `Operator2612.pdf` |
| Pocket APU | `PocketAPU` | `PocketAPU.pdf` |
| Polynomial | `Polynomial` | `Polynomial.pdf` |
| Pulse FME-7 | `PulseFME7` | `PulseFME7.pdf` |
| Ramp VRC6 | `RampVRC6` | `RampVRC6.pdf` |
| Staircase 2A03 | `Staircase2A03` | `Staircase2A03.pdf` |
| Tone 76489 | `Tone76489` | `Tone76489.pdf` |
| Trio AY | `TrioAY` | `TrioAY.pdf` |
| Voice 262 | `Voice262` | `Voice262.pdf` |
| Operator 262 | `Operator262` | `Operator262.pdf` |
| Operator 2151 | `Operator2151` | `Operator2151.pdf` |
| Voice 2151 | `Voice2151` | `Voice2151.pdf` |
| Voice 2612 | `Voice2612` | `Voice2612.pdf` |

With Poppler's `pdfinfo`, `pdftotext` and `pdftoppm` on PATH, validate the
collection and render every page for inspection:

```shell
python3 scripts/validate.py manuals manual/.build
mkdir -p /tmp/potatochips-manual-review
for pdf in manual/.build/*.pdf; do
    name=$(basename "$pdf" .pdf)
    pdfinfo "$pdf" > "/tmp/potatochips-manual-review/$name-info.txt"
    pdftotext -layout "$pdf" "/tmp/potatochips-manual-review/$name.txt"
    pdftoppm -scale-to 1400 -png "$pdf" "/tmp/potatochips-manual-review/$name"
done
git diff --check
```

Inspect every rendered page, including covers, contents, tables, figures and
colophons. Check selectable text, linked contents, outline destinations,
external links and English language metadata in a PDF reader. Rebuild and
review all 18 after a shared-style or shared-figure change. Generated PDFs,
auxiliaries and temporary renders are not source files to commit.

## Writing And Source Checks

Start the first section file with `\manualcheck` and its three arguments.
Give a cable route, a change the reader can hear or see, and a check for
an unexpected result. This block shares the contents page with the chapter
links. Keep the first chapter and control reference labels in place.

Use a working first patch, spatial control reference, practical variations
and troubleshooting. Explain the voltage scale, defaults, quantization,
normalled cables, polyphonic channel behavior and saved state where relevant.
Follow the [prose guide](../docs/style-guides/markdown.md). Keep useful
bibliographies and reference labels; do not preserve a numerical claim merely
because it appeared in an older guide.

Check the source file named for the display name without spaces or hyphens
(for example, `src/Voice2151.cpp`), its parameter quantities and widget placement,
`src/engine/chip_module.hpp`, and the corresponding `src/dsp/` implementation.
For example, voice columns and polyphonic cable channels are different;
mono CV repeats only where the implementation uses Rack's poly accessors.
`normalChain()` by itself does not repeat mono CV.

The Rack contract test restores [legacy module settings](../test/rack/fixtures/legacy-modules.json)
and [Echo presets](../presets/SuperEcho/) and checks their parameters.
To verify a musical example, build the patch in Rack and listen to it.

Check these details when revising a module manual.

| Area | Current Implementation |
| --- | --- |
| Echo timing | 512 frames per positive delay level, plus FIR tap latency. Bypass advances both sides once per frame. The 16 ms tooltip calibration assumes 32 kHz. |
| Echo mix/filter | Wet signal adds to dry; FIR affects wet audio even with feedback at zero. Mix CV is additive. |
| FM oscillator inputs | Staircase 2A03, Facets, Pulse FME-7, Tone 76489, Polynomial, Trio AY and both wavetable modules add pitch exponentially. Ramp VRC6 uses half their FM scale. |
| Noise and pulse CV | Several old per-step voltages were incorrect; tables now follow the actual scaling, truncation and reversed chip registers. |
| Operator 2612 | One operator; VOL is additive, not a multiplicative VCA. Envelope CV uses an 8 V scale. |
| Voice 2612 | Algorithm/feedback/LFO CV uses 7/8 setting per volt. Only gate, retrigger and pitch forward across operators. Both outputs are identical. |
| Voice 262 | Melodic gates and the five drum gates are separate. All four buses carry the widest input channel count. |
| Operator 262 | An open gate sustains. PM and gate events run every frame. |
| Operator 2151 | Unpatched Gate sustains. Mono PM broadcasts and Level follows feedback. |
| Voice 2151 | Mono gates broadcast. Retriggers only restart a held note. Removed channels reset immediately. |
| Octal 163 | Active-count depth uses 1.25 V per voice at full depth; changing count changes pitch. One global morph control feeds all eight oscillators per chip instance. |
| Pocket APU | Wave Level is off/25/50/100%; Morph 0--1 selects the first wave. Use AMP for noise articulation. There is no noise sync input. |
| Contour | Last slider is SR (sustain rate). Release is fixed at up to 8 ms; sustain threshold is 12.5--100%; all stages use a 32 kHz clock. |
| Gaussian | Input conversion is 8-bit; level is signed. Frequency drives interpolation and is not a measured cutoff. Only the mode button updates gain compensation. |

The old Staircase 2A03 exact noise-frequency/MIDI table and Contour
schematic were retired because they imply calibration or stages not supported
by the current implementation. Operator routing/envelope figures, LFO tables,
shape/mode references and all existing bibliography entries are retained or
rewritten with current meanings. Unverified historical instrument assignments
are replaced by patch starting points.

The [2.1.1 regression record](../specs/archive/019-audio-and-patch-state.md)
covers echo bypass, the sync thresholds, channel retirement and invalid
saved data. Check release-specific claims against those tests.

## Artwork And Handoffs

### Repository And Social Banner

`PotatoChips-SocialMedia.svg` is the vector master for the Arhythmetic Units
banner. Its text is outlined and its logo is embedded from
`../res/ArhythmeticUnits.svg`, so it needs no external fonts or images.
The matching PNG is 1280 by 640 pixels; the PDF is a single vector page
with the same 2:1 aspect ratio. Keep all three exports aligned when editing
the master. These tracked publication assets retain their established names
so existing links continue to work. The root README embeds the PNG.

GitHub's custom social preview is a separate uploaded image. After changing
the banner, upload `PotatoChips-SocialMedia.png` in the repository's
**Settings > General > Social preview**; changing the tracked file does not
update that upload. Artwork terms and provenance are in
[the component inventory](../docs/licenses/THIRD-PARTY.txt).

### Module Artwork

Covers and panel maps share the dark Rack capture in `img/Panel.png`.
The maps overlay numbered control groups from `figures/panel-layout.tex`
using `latex/panel-drawing.tex`. The numbers match the control reference.

See [the capture guide](../tools/capture/README.md) for SDK/OpenGL/Pillow
prerequisites, deterministic fixtures, reviewed geometry, failure checks and
refresh commands. Ordinary manual builds need only the committed PNG and TeX
sources; they never invoke the native renderer. Update the production capture
and numbered groups together when widget geometry changes.

The shared wordmark `latex/ArhythmeticUnits.pdf` is a byte-for-byte copy of
RackNES `manual/RackNES/img/ArhythmeticUnits.pdf` at commit
`b783a8e473f00242773e3fccbd4ed9e1a6ae17d5`. Its artwork terms and the retained
legacy illustration provenance gaps are recorded in
[LICENSING.md](../LICENSING.md) and the
[component inventory](../docs/licenses/THIRD-PARTY.txt). The repository has no
build dependency on RackNES or Fourier. PDF metadata links to the scoped
license guide rather than declaring one blanket license for the document.

Use the 18 PDFs in `manual/.build/` as separate release assets after
validation. Building the collection does not publish it.

Use the display name in `plugin.json` for the title. Set `manualAccent` in
`manual.tex` to the light panel title color. The shared style uses it for
the cover, links, captions and page numbers.

Retired per-module logos, chip pictures,
unused envelope/mode drawings, VU and switch graphics are no longer build
inputs. The two YM2612 envelope PNGs and the Voice 2612 operator PDF/SVG
remain explanatory figures in active use.
