# Potato Chips

![Arhythmetic Units Potato Chips: a golden potato crisp on a rainbow-pinned sound chip](manual/PotatoChips-SocialMedia.png)

[![Build and tests](https://github.com/Arhythmetic-Units/PotatoChips/actions/workflows/build.yml/badge.svg)](https://github.com/Arhythmetic-Units/PotatoChips/actions/workflows/build.yml)

Potato Chips is an Arhythmetic Units plugin for VCV Rack 2, by Christian
Kauten and contributors. Build chiptune voices from classic sound-chip
oscillators, four-operator FM, wavetables, envelopes, and echo. The modules
support polyphonic Rack signals and expose chip controls as knobs and CV.

[VCV Library](https://library.vcvrack.com/KautenjaDSP-PotatoChips) ·
[GitHub releases](https://github.com/Arhythmetic-Units/PotatoChips/releases) ·
[Source license: GPL-3.0-or-later](LICENSE) ·
[Artwork and dependency terms](LICENSING.md)

## Install

1.  Install [VCV Rack 2.4 or newer](https://vcvrack.com/) for your platform.
2.  Sign in to the [VCV Library][library] and add Potato Chips to your account.
3.  Sign in through Rack's **Library** menu, choose **Update all** when
    available, and restart Rack after the download.
4.  Right-click empty rack space and search for a module such as
    **Staircase 2A03** or **Voice 2612**.

The Library may still show **KautenjaDSP Potato Chips**. The saved plugin
identifier remains `KautenjaDSP-PotatoChips`, so the brand change does not
rename existing patches. Library builds, GitHub releases, and this checkout
can be at different versions. The current source manifest is `2.1.1`.
See the [changelog](CHANGELOG.md) for changes and patch compatibility notes.

For a manually downloaded build, follow Rack's
[plugin installation instructions][installing] and select a `.vcvplugin`
matching your operating system, CPU architecture, and Rack major version.
Use the Library or an actual release asset; the source ZIP is not a plugin.

## Make A First Sound

1.  Add **Staircase 2A03** and a VCV **Audio** module. Select your audio
    driver/device and begin with your monitoring level low.
2.  Connect Staircase 2A03' leftmost output, **Pulse 1 Audio**, to Audio's
    **To device 1** input. It is a free-running oscillator; no gate is needed.
3.  Leave Pulse 1's frequency at its default C4, FM at zero, and volume at
    10. Turn its frequency and duty-cycle controls to hear the change.
4.  For played notes, add VCV **MIDI-CV**, select your MIDI device, and
    connect **V/OCT** to Pulse 1's **V/Oct** input. Use a separate envelope
    and VCA if you want notes to become silent when the keys are released.

The [Staircase 2A03 manual][Staircase2A03] explains its other voices,
voltage ranges, and output mixing. Patching its first output separately
keeps that voice out of the normalled mix at the next output.

## Modules

This checkout includes 18 sound modules. PDF links target the latest
GitHub release, which may lag the checkout.

| Module | Chip / Source | Use | Manual |
| --- | --- | --- | --- |
| Facets | Mutable Instruments Edges | Digital waveforms and stepped noise | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Facets.pdf) |
| Staircase 2A03 | Ricoh 2A03 | NES pulse, triangle, and noise voices | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Staircase2A03.pdf) |
| Ramp VRC6 | Konami VRC6 | Pulse and quantized saw voices | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/RampVRC6.pdf) |
| Pulse FME-7 | Sunsoft FME-7 | Three pulse voices | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/PulseFME7.pdf) |
| Trio AY | General Instrument AY-3-8910 | Tone, noise, and envelope synthesis | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/TrioAY.pdf) |
| Polynomial | Atari POKEY | Pulse voices, noise, and distortion modes | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Polynomial.pdf) |
| Tone 76489 | Texas Instruments SN76489 | Pulse voices and periodic/white noise | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Tone76489.pdf) |
| Voice 262 | Yamaha YMF262 | Two or four operators, five percussion gates and four buses | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice262.pdf) |
| Operator 262 | Yamaha YMF262 | Single operator with external phase modulation | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator262.pdf) |
| Voice 2151 | Yamaha YM2151 | Four-operator FM, per-lane LFO and noise | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice2151.pdf) |
| Operator 2151 | Yamaha YM2151 | Single operator with audio-rate phase modulation | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator2151.pdf) |
| Voice 2612 | Yamaha YM2612 | Four-operator FM voice | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice2612.pdf) |
| Operator 2612 | Yamaha YM2612 | Single FM operator with external modulation | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator2612.pdf) |
| Octal 163 | Namco 163 | Eight voices with editable wavetables | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Octal163.pdf) |
| Pocket APU | Game Boy sound system | Pulse, wavetable, and noise voices | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/PocketAPU.pdf) |
| Contour | Sony S-DSP | Two envelope generators | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Contour.pdf) |
| Echo | Sony S-DSP | Stereo echo with an eight-tap FIR filter | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Echo.pdf) |
| Gaussian | Sony S-DSP | Two Gaussian interpolation filters/VCAs | [PDF](https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Gaussian.pdf) |

Version 2.1.1 removes the **Contour 2612** and **Silicon S-SMP** art panels.
Rack may report missing modules when opening patches that contain them.
The **Contour** envelope generator remains available.

## Names And Panel Themes

Choose **View > Use dark panels if available** in Rack 2.4 or newer. The
setting applies immediately to patches and browser previews.
The module's sound, parameters and saved state are independent of this
setting. Older Rack versions are unsupported; upgrade Rack before installing
this build (pre-2.4 clients do not enforce the minimum-version download rule).

The 15 earlier sound modules keep their existing identifiers. Manual PDFs use current
module names without spaces or hyphens. Browser descriptions and keywords
retain the former names listed below.
These names and panels describe the checkout; published releases may lag it.

| Former Name | Current Name |
| --- | --- |
| Blocks | Facets |
| Mini Boss | Operator 2612 |
| Pallet Town Waves System | Pocket APU |
| Infinite Stairs | Staircase 2A03 |
| Step Saw | Ramp VRC6 |
| Pulses | Pulse FME-7 |
| Jairasullator | Trio AY |
| Pot Keys | Polynomial |
| Mega Tone | Tone 76489 |
| Boss Fight | Voice 2612 |
| Name Corp Octal Wave Generator | Octal 163 |
| Super ADSR | Contour |
| Super Echo | Echo |
| Super VCA | Gaussian |

## Patch Ideas

-   Combine Staircase 2A03' pulse and triangle voices for a melody and bass,
    then add its noise voice for percussion.
-   Connect one Operator 2151 OUT to another's PM and raise the receiving
    PM amount to 0.1. The [example patch](patches/debug/YM2151Operator.vcv)
    adds four-stage and mixed 2612 networks using VCV Fundamental.
-   Patch Operator 2612 into its FM input, starting with a small modulation
    depth, or use Voice 2612's algorithms for layered FM sounds.
-   Send a synth voice through Gaussian and Echo; modulate the echo
    filter coefficients to change the repeats' tone.

The first-sound steps above need only Potato Chips and VCV's built-in modules.

## Support And Development

Read [SUPPORT.md](SUPPORT.md) for troubleshooting and useful bug reports.
[CONTRIBUTING.md](CONTRIBUTING.md) covers setup, the source map, builds,
tests, manual assets, and release preparation. [Specifications](specs/README.md)
describe planned work; a spec is not an implemented feature or release date.

Source API documentation lives in code comments.

## License

You may sell your original music and recordings made with Potato Chips
and show our artwork in use in monetized tutorials, reviews and demos.

Project code uses [GPL-3.0-or-later](LICENSE). Original artwork and branding
use [CC BY-NC-ND 4.0](docs/licenses/CC-BY-NC-ND-4.0.txt).
See [LICENSING.md](LICENSING.md) for the demonstration permission, preset
and patch terms, and trademarks. The [component inventory](docs/licenses/THIRD-PARTY.txt)
records dependency terms and outstanding asset questions. It distinguishes
the MAME 0.172 implementation from the historical YM2612 import.

[library]: https://library.vcvrack.com/KautenjaDSP-PotatoChips
[installing]: https://vcvrack.com/manual/Installing#installing-plugins-not-available-on-the-vcv-library
[Staircase2A03]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Staircase2A03.pdf
