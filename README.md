# Potato Chips

Potato Chips brings classic sound chips to VCV Rack 2. Play a four-operator
FM synth, draw a Game Boy waveform or build a drum kit from clocked noise.
These 18 polyphonic modules are by Christian Kauten and contributors at
[Arhythmetic Units](https://arhythmetic-units.com).

[Install](#install) · [Make a first sound](#make-a-first-sound) ·
[Find a renamed module](#names-and-panel-themes) · [Support](SUPPORT.md)

## Modules

Select a module for its panel and a patch to try. On GitHub, the panels
follow your GitHub theme. To change them in Rack, see [panel themes](#names-and-panel-themes).
The PDFs come from the latest [GitHub release][releases], which may
lag this guide.

| Module | Chip / Source | Function | HP | Manual |
| --- | --- | --- | ---: | --- |
| [Staircase 2A03](#staircase-2a03) | Ricoh 2A03 | NES pulse, triangle, and noise voices | 10 | [PDF][Staircase2A03-pdf] |
| [Ramp VRC6](#ramp-vrc6) | Konami VRC6 | Pulse and quantized saw voices | 8 | [PDF][RampVRC6-pdf] |
| [Pulse FME-7](#pulse-fme-7) | Sunsoft FME-7 | Three pulse voices | 8 | [PDF][PulseFME7-pdf] |
| [Tone 76489](#tone-76489) | Texas Instruments SN76489 | Pulse voices and periodic/white noise | 10 | [PDF][Tone76489-pdf] |
| [Trio AY](#trio-ay) | General Instrument AY-3-8910 | Tone, noise, and envelope synthesis | 17 | [PDF][TrioAY-pdf] |
| [Polynomial](#polynomial) | Atari POKEY | Pulse voices, noise, and distortion modes | 14 | [PDF][Polynomial-pdf] |
| [Facets](#facets) | Mutable Instruments Edges | Digital waveforms and stepped noise | 10 | [PDF][Facets-pdf] |
| [Pocket APU](#pocket-apu) | Game Boy sound system | Pulse, wavetable, and noise voices | 20 | [PDF][PocketAPU-pdf] |
| [Octal 163](#octal-163) | Namco 163 | Eight voices with editable wavetables | 34 | [PDF][Octal163-pdf] |
| [Voice 2612](#voice-2612) | Yamaha YM2612 | Four-operator FM voice | 65 | [PDF][Voice2612-pdf] |
| [Operator 2612](#operator-2612) | Yamaha YM2612 | Single FM operator with external modulation | 16 | [PDF][Operator2612-pdf] |
| [Voice 2151](#voice-2151) | Yamaha YM2151 | Four-operator FM, per-lane LFO and noise | 60 | [PDF][Voice2151-pdf] |
| [Operator 2151](#operator-2151) | Yamaha YM2151 | Single operator with audio-rate phase modulation | 28 | [PDF][Operator2151-pdf] |
| [Voice 262](#voice-262) | Yamaha YMF262 | Two or four operators, five percussion gates and four buses | 78 | [PDF][Voice262-pdf] |
| [Operator 262](#operator-262) | Yamaha YMF262 | Single operator with external phase modulation | 20 | [PDF][Operator262-pdf] |
| [Contour](#contour) | Sony S-DSP | Two envelope generators | 12 | [PDF][Contour-pdf] |
| [Gaussian](#gaussian) | Sony S-DSP | Two Gaussian interpolation filters/VCAs | 6 | [PDF][Gaussian-pdf] |
| [Echo](#echo) | Sony S-DSP | Stereo echo with an eight-tap FIR filter | 16 | [PDF][Echo-pdf] |

## Make A First Sound

Play a pulse wave with [Staircase 2A03](#staircase-2a03), then shape each
note with [Contour](#contour).

1.  Add **Staircase 2A03** and VCV **Audio**. Choose your audio device and
    turn the monitoring level down.
2.  Connect **TONE1** (Pulse 1 Audio) to **To device 1**. You'll hear a
    continuous C4. Turn **PW** through the four pulse widths. Listen for
    the brighter sound of the narrower pulses.
3.  To play notes, add VCV **MIDI-CV**, select your device and patch
    **V/OCT** to the first **V/OCT** input on Staircase. The oscillator
    keeps playing when you release a key.
4.  Add **Contour**. Send **GATE** from MIDI-CV to Contour's first
    **GATE** and its positive envelope to the first **AMP** on Staircase.
    Now each key press shapes the volume as well as setting the pitch.

## Install

1.  Install [VCV Rack 2.4 or newer](https://vcvrack.com/). Add Potato Chips
    to your account in the [VCV Library][library]. Look for **KautenjaDSP
    Potato Chips** if you don't see the new brand.
2.  Sign in through Rack's **Library** menu, choose **Update all** when
    available and restart Rack after the download.
3.  Right-click empty rack space and search for a module by name.

For manual installation, choose a `.vcvplugin` from [GitHub releases][releases]
that matches your OS, CPU architecture and Rack major version. Follow
[Rack's installation instructions][installing]. Choose the plugin file
instead of the source ZIP.

## Oscillators And Wavetables

On modules with arrows between outputs, an empty jack passes its audio
to the next output. Take the last output for the mix or patch an earlier
one to pull that voice out. Lower the individual levels before summing.

### Staircase 2A03

<p align="center">
  <img src="manual/Staircase2A03/img/Panel.png#gh-dark-mode-only" width="160" alt="Staircase 2A03 panel in Rack's dark theme">
  <img src="manual/Staircase2A03/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="160" alt="Staircase 2A03 panel in Rack's light theme">
</p>

Detune two NES pulses for a beating lead, then add a noise snare.

Move the [first patch](#make-a-first-sound) cable from **TONE1** to
**TONE2**. With **TONE1** empty you hear both pulses. Leave the second
**V/OCT** empty so both follow the first pitch input.
Set different **PW** positions and turn the second **MOD** slightly
sharp to hear the two pulses beat against each other.

For a snare, take **NOISE** separately and patch **TRNGL** to a muted mixer
channel to keep it out of the mix. Send a short envelope to noise **AMP** and the
trigger that starts it to noise **SYNC**. Each hit now starts at the same
point in the noise sequence. Try both **LFSR** settings.

[Staircase 2A03 manual (PDF)][Staircase2A03-pdf]

### Ramp VRC6

<p align="center">
  <img src="manual/RampVRC6/img/Panel.png#gh-dark-mode-only" width="128" alt="Ramp VRC6 panel in Rack's dark theme">
  <img src="manual/RampVRC6/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="128" alt="Ramp VRC6 panel in Rack's light theme">
</p>

Use the saw level to change the shape of the ramp as you play.

Turn both pulses down and listen to **Saw**. Start with **Level** at 32
and **FM** at zero. Sweep the level from 0 to 63. The steps in the ramp
change shape as well as volume. Use an external VCA for a fade that keeps
the same waveform.

For a sharper lead, send a high pulse wave to **Saw Sync** and sweep the
saw pitch. Each pulse restarts the ramp.

[Ramp VRC6 manual (PDF)][RampVRC6-pdf]

### Pulse FME-7

<p align="center">
  <img src="manual/PulseFME7/img/Panel.png#gh-dark-mode-only" width="128" alt="Pulse FME-7 panel in Rack's dark theme">
  <img src="manual/PulseFME7/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="128" alt="Pulse FME-7 panel in Rack's light theme">
</p>

Build a three-note chord with one pitch cable.

Tune the second pulse a fifth above the first and the third an octave
above it. Send pitch to the first **V/OCT** and a 0 to 10 V envelope
to the first **Level** input.
Leave the matching inputs empty on voices 2 and 3 and listen at output 3.

Patch a shorter envelope to voice 3 to let the octave drop out while
the lower notes sustain. Each pulse has 16 volume steps.

[Pulse FME-7 manual (PDF)][PulseFME7-pdf]

### Tone 76489

<p align="center">
  <img src="manual/Tone76489/img/Panel.png#gh-dark-mode-only" width="160" alt="Tone 76489 panel in Rack's dark theme">
  <img src="manual/Tone76489/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="160" alt="Tone 76489 panel in Rack's light theme">
</p>

Use Tone 3 to play a melody on the noise channel.

Turn down all three tone levels, monitor **Noise**
and send a short envelope to **Noise Level**. Set **Noise Period** to 0
and play a sequence into Tone 3's **V/OCT**. Tone 3 clocks the noise
even with its volume at zero.

Switch between periodic and white noise while the sequence plays.
Choose a fixed noise clock to free Tone 3 for a separate melody.

[Tone 76489 manual (PDF)][Tone76489-pdf]

### Trio AY

<p align="center">
  <img src="manual/TrioAY/img/Panel.png#gh-dark-mode-only" width="272" alt="Trio AY panel in Rack's dark theme">
  <img src="manual/TrioAY/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="272" alt="Trio AY panel in Rack's light theme">
</p>

Make a repeating pluck with the AY chip's shared envelope.

Listen to **Pulse A** with **Tone** on and **Noise** off. Enable its
internal envelope, select mode 5 (repeating fall) and adjust
**Envelope Frequency** until you hear a train of plucks. Try mode 6 for
a triangle that swells and fades.

Turn on **Noise** for A and sweep **Noise Period**. The three channels
share one noise generator and one envelope. To give B a different rhythm,
leave its internal envelope off and patch a 0 to 10 V envelope to B's
**Level** input.

[Trio AY manual (PDF)][TrioAY-pdf]

### Polynomial

<p align="center">
  <img src="manual/Polynomial/img/Panel.png#gh-dark-mode-only" width="224" alt="Polynomial panel in Rack's dark theme">
  <img src="manual/Polynomial/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="224" alt="Polynomial panel in Rack's light theme">
</p>

Turn a steady tone into percussion by sequencing the POKEY noise modes.

Listen to **Tone 1** with **Noise** and **Level** both at 7. Hold pitch
steady and step **Noise** through its eight settings. For percussion,
sequence those changes and send a short envelope to **Level**.

Enable **High-Pass Tone 1 from Tone 3**. Sweep Tone 3's frequency to hear
it change Tone 1 without mixing in Tone 3. Use a tuner when matching other
instruments. The pitch steps are coarse and the frequency tooltip can
show the wrong octave.

[Polynomial manual (PDF)][Polynomial-pdf]

### Facets

<p align="center">
  <img src="manual/Facets/img/Panel.png#gh-dark-mode-only" width="160" alt="Facets panel in Rack's dark theme">
  <img src="manual/Facets/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="160" alt="Facets panel in Rack's light theme">
</p>

Layer a burst of stepped noise over a triangle wave.

Right-click the panel and select **Triangle** for voice 1 and **Sample+Hold**
for voice 2. Tune voice 2 higher. Send a long envelope to the first
**Level** and a short one to the second. Leave output 1 empty and listen
at output 2 for a noisy attack followed by a clear tone.

Each level has 256 steps. A 0 to 10 V envelope on voice 1 also shapes
the following voices until you patch another Level input. Save the patch
to keep all four waveform choices.

[Facets manual (PDF)][Facets-pdf]

### Pocket APU

<p align="center">
  <img src="manual/PocketAPU/img/Panel.png#gh-dark-mode-only" width="320" alt="Pocket APU panel in Rack's dark theme">
  <img src="manual/PocketAPU/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="320" alt="Pocket APU panel in Rack's light theme">
</p>

Draw a Game Boy waveform and blend it with the other four shapes.

Turn both pulse levels and the noise level down. Set **Wave Level** to 3
and monitor the third output. Drag in a large waveform editor to draw a
new shape, then sweep **Wave Morph** from 1 to 5 to hear it blend with
the others.

Send a slow 0 to 10 V envelope to **Wave Level** to hear the Game Boy's
four volume settings. For a smooth fade, run the wave output through
a separate VCA.

[Pocket APU manual (PDF)][PocketAPU-pdf]

### Octal 163

<p align="center">
  <img src="manual/Octal163/img/Panel.png#gh-dark-mode-only" width="544" alt="Octal 163 panel in Rack's dark theme">
  <img src="manual/Octal163/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="544" alt="Octal 163 panel in Rack's light theme">
</p>

Start with one wavetable voice, then spread a chord across four voices.

Set **Active Channels** to 1 and patch output **8**. The Namco 163
activates voices from 8 down. Sweep **Morph** from 1 to 2 to blend the
sine into a pulse. Drag to redraw either wave. All eight voices share
the same five waves, each with 32 four-bit samples.

For a moving chord, set **Active Channels** to 4 before tuning voices
5 through 8. Changing the count changes the tuning. Leave outputs 5
through 7 empty, send an envelope to voice 5's **Level** and patch a
slow LFO to **Morph**. Bring up its depth to animate the whole chord.

[Octal 163 manual (PDF)][Octal163-pdf]

## Yamaha FM

Choose a **Voice** for a complete synth with built-in operator routing.
Choose an **Operator** to build your own routing with cables. The operator
you listen to is the carrier. A second operator feeding its modulation
input can change the tone without going to the mixer.

### Voice 2612

<p align="center">
  <img src="manual/Voice2612/img/Panel.png#gh-dark-mode-only" width="840" alt="Voice 2612 panel in Rack's dark theme">
  <img src="manual/Voice2612/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="840" alt="Voice 2612 panel in Rack's light theme">
</p>

Build a layered sound with four parallel operators.

Connect either bottom output to your mixer. Both carry the same mono
signal. Send pitch and a 5 V gate to operator 1's **V/OCT** and **GATE**.
Leave the other three pairs empty to share the keyboard across all four.

The default algorithm puts all four operators in parallel. Lower **TL** on
operators 2 through 4 to isolate the first. Bring them back one at a time
at different multipliers. Lower **SAT** if the sum clips. When comparing
the diagram with Rack's parameter, diagram 8 corresponds to index 7.

[Voice 2612 manual (PDF)][Voice2612-pdf]

### Operator 2612

<p align="center">
  <img src="manual/Operator2612/img/Panel.png#gh-dark-mode-only" width="256" alt="Operator 2612 panel in Rack's dark theme">
  <img src="manual/Operator2612/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="256" alt="Operator 2612 panel in Rack's light theme">
</p>

Start with feedback, then use a second oscillator to modulate the first.

Patch **OUT** to your mixer and send a 5 V gate to **GATE**. This operator
starts silent until it gets a gate. Leave the multiplier at 1, then raise
**Feedback** from 0 toward 7 for a brighter tone. Lower **RR** to let it
ring longer after key release.

For external modulation, patch another oscillator into **FM** and bring
the depth slowly away from zero. To control volume with a positive
envelope, turn **VOL** down to zero first. Incoming CV adds to the knob
and the default is already at maximum.

[Operator 2612 manual (PDF)][Operator2612-pdf]

### Voice 2151

<p align="center">
  <img src="manual/Voice2151/img/Panel.png#gh-dark-mode-only" width="840" alt="Voice 2151 panel in Rack's dark theme">
  <img src="manual/Voice2151/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="840" alt="Voice 2151 panel in Rack's light theme">
</p>

Listen to each stage of a four-operator chain.

Patch MIDI-CV **V/OCT** and **GATE** to the matching inputs. Monitor **L**
and **R**. The default algorithm sends operator 1 into 2, then 3, then 4.
Turn down **VOL** on the first three operators to hear the carrier alone.
Bring up 3 first, then 2 and finally 1 to hear each stage change the tone.

Set MIDI-CV to four voices and try **Modulated Sustain** from Rack's preset
menu. Each note has its own LFO and noise generator. Load **Noise Percussion**
to hear operator 4 switch from a pitched carrier to noise.

[Voice 2151 manual (PDF)][Voice2151-pdf]

### Operator 2151

<p align="center">
  <img src="manual/Operator2151/img/Panel.png#gh-dark-mode-only" width="448" alt="Operator 2151 panel in Rack's dark theme">
  <img src="manual/Operator2151/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="448" alt="Operator 2151 panel in Rack's light theme">
</p>

Patch two operators together for a bright attack that fades to a sine.

Load **Clean Sustain** on two copies. Listen to the first **OUT** and send
the second **OUT** to the first **PM**. Patch the same pitch to both, set
the second **MUL** to 2 and raise the first **PM** from 0 to 0.1. Try a
multiplier of 3 to hear a different set of harmonics.

Send the same gate to both and load **Percussive Feedback** on the second.
As the modulator fades, the bright attack gives way to a sine. The
[example patch](patches/debug/YM2151Operator.vcv) uses VCV Fundamental
to explore four-stage chains and combinations with Operator 2612.

[Operator 2151 manual (PDF)][Operator2151-pdf]

### Voice 262

<p align="center">
  <img src="manual/Voice262/img/Panel.png#gh-dark-mode-only" width="840" alt="Voice 262 panel in Rack's dark theme">
  <img src="manual/Voice262/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="840" alt="Voice 262 panel in Rack's light theme">
</p>

Try a two-operator bass, then split a drum kit across four output buses.

Load **Copper Bass**, patch pitch and gate to **V/OCT** and **GATE** and
listen on bus **A**. Raise operator 1's **TL** to reduce modulation until
the bass approaches a sine. Load **Paired Reeds** and try **4-OP** at 2
to hear two pairs of operators.

For drums, load **Split Kit**. Send patterns to **KICK**, **SNARE**, **TOM**,
**CYM** and **HAT**. Route the kick to A and B, hats and snare to C, and
tom and cymbal to D. Turn **H+S** to tune the hat and snare together.
The melodic gate has no effect in rhythm mode.

[Voice 262 manual (PDF)][Voice262-pdf]

### Operator 262

<p align="center">
  <img src="manual/Operator262/img/Panel.png#gh-dark-mode-only" width="320" alt="Operator 262 panel in Rack's dark theme">
  <img src="manual/Operator262/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="320" alt="Operator 262 panel in Rack's light theme">
</p>

Use one operator to add short bursts of harmonics to a sustained tone.

Load **Clean Sine** on one copy and **Phase Receiver** on another. Patch
the first **AUDIO** to the second **PM** and listen to the second **AUDIO**.
Set the first **MULT** to 2. Sweep the receiver's **PM** through center.
Modulation disappears at zero and reverses direction on the other side.

Send the same pitch to both and gate only the first. The receiver
sustains between notes while the first adds bursts of harmonics.
At full positive depth, 1.25 V at **PM** shifts the wave by a quarter cycle.

[Operator 262 manual (PDF)][Operator262-pdf]

## Envelopes And Effects

### Contour

<p align="center">
  <img src="manual/Contour/img/Panel.png#gh-dark-mode-only" width="192" alt="Contour panel in Rack's dark theme">
  <img src="manual/Contour/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="192" alt="Contour panel in Rack's light theme">
</p>

Shape a note as you hold the key, then use the second envelope for a filter.

Send a keyboard gate to **GATE** and patch the corresponding envelope
to a VCA. Keep **Amplitude** at 127 for a positive envelope reaching
about 10 V. Lower **Attack** for a quicker onset.

Hold a key and move the last slider, **Sustain Rate**, from 31 toward 0.
At 31 the sustain holds. Lower settings let the sound die away under
your finger. Releasing the key always ends the envelope within 8 ms.
Try the same gate on both channels with a slower second attack to
open a filter after the volume rises.

[Contour manual (PDF)][Contour-pdf]

### Gaussian

<p align="center">
  <img src="manual/Gaussian/img/Panel.png#gh-dark-mode-only" width="96" alt="Gaussian panel in Rack's dark theme">
  <img src="manual/Gaussian/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="96" alt="Gaussian panel in Rack's light theme">
</p>

Make a stereo pair from one pulse wave and two interpolation filters.

Patch a pulse wave into the left audio input and a 0 to 10 V envelope
into left **Level**. Start with **Input Gain** at 0 dB and **Output Level**
at 60. Sweep **Frequency** to hear the interpolation change the texture
of the 8-bit signal. Tune it by ear. The display gives a pitch reference
for the interpolation engine.

Leave the right inputs empty to share the wave and envelope. Set the
two frequencies slightly apart and mix both outputs. Turn the right
level below zero to invert that side and hear which frequencies cancel.

[Gaussian manual (PDF)][Gaussian-pdf]

### Echo

<p align="center">
  <img src="manual/Echo/img/Panel.png#gh-dark-mode-only" width="256" alt="Echo panel in Rack's dark theme">
  <img src="manual/Echo/img/Panel-Light.png#gh-light-mode-only" hidden style="display:none" width="256" alt="Echo panel in Rack's light theme">
</p>

Set up a stereo echo and soften the repeats with the eight-tap filter.

Send a short note to **IN-L** and monitor **OUT-L** and **OUT-R**.
Leave **IN-R** empty to feed both sides. Set **Delay** to 15, **Feedback**
to 40 and both **Mix** controls to 64. Set the first filter coefficient
to 127 and the other seven to zero.

At 48 kHz, listen for repeats about 160 ms apart. Each positive delay
step adds 512 samples, so the 240 ms tooltip for this setting applies
at 32 kHz. Try a low-pass preset from the [Echo preset bank](presets/SuperEcho)
to soften the repeats.

[Echo manual (PDF)][Echo-pdf]

## Names And Panel Themes

Toggle **View > Use dark panels if available** in Rack to change the panels
and browser previews. Changing themes leaves the sound and saved settings
unchanged. The PDF covers show the dark panels.

Older patches still use the plugin ID `KautenjaDSP-PotatoChips`. Search
the browser by either name below. The renamed modules keep their IDs.

| Former Name | Current Name |
| --- | --- |
| Blocks | [Facets](#facets) |
| Mini Boss | [Operator 2612](#operator-2612) |
| Pallet Town Waves System | [Pocket APU](#pocket-apu) |
| Infinite Stairs | [Staircase 2A03](#staircase-2a03) |
| Step Saw | [Ramp VRC6](#ramp-vrc6) |
| Pulses | [Pulse FME-7](#pulse-fme-7) |
| Jairasullator | [Trio AY](#trio-ay) |
| Pot Keys | [Polynomial](#polynomial) |
| Mega Tone | [Tone 76489](#tone-76489) |
| Boss Fight | [Voice 2612](#voice-2612) |
| Name Corp Octal Wave Generator | [Octal 163](#octal-163) |
| Super ADSR | [Contour](#contour) |
| Super Echo | [Echo](#echo) |
| Super VCA | [Gaussian](#gaussian) |

Version 2.1.1 removes the **Contour 2612** and **Silicon S-SMP** art panels.
Rack may report them missing in older patches. The **Contour** envelope
generator remains available. Check its timing when revisiting a patch.
At 48 kHz its stages now last 1.5 times as long as before because the
envelope runs at a fixed 32 kHz. See the [changelog](CHANGELOG.md) for
other compatibility notes.

## Support And Development

[![Build and tests](https://github.com/Arhythmetic-Units/PotatoChips/actions/workflows/build.yml/badge.svg)](https://github.com/Arhythmetic-Units/PotatoChips/actions/workflows/build.yml)

See the [support guide](SUPPORT.md) for troubleshooting and bug reports.
The [contributor guide](CONTRIBUTING.md) covers [setup](CONTRIBUTING.md#set-up-your-environment),
[builds and tests](CONTRIBUTING.md#development-and-validation) and
[release preparation](CONTRIBUTING.md#prepare-a-release).
See the [manual sources](manual/README.md) to build
the PDFs and [specifications](specs/README.md) for development plans.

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
[releases]: https://github.com/Arhythmetic-Units/PotatoChips/releases
[Staircase2A03-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Staircase2A03.pdf
[RampVRC6-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/RampVRC6.pdf
[PulseFME7-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/PulseFME7.pdf
[Tone76489-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Tone76489.pdf
[TrioAY-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/TrioAY.pdf
[Polynomial-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Polynomial.pdf
[Facets-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Facets.pdf
[PocketAPU-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/PocketAPU.pdf
[Octal163-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Octal163.pdf
[Voice2612-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice2612.pdf
[Operator2612-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator2612.pdf
[Voice2151-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice2151.pdf
[Operator2151-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator2151.pdf
[Voice262-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Voice262.pdf
[Operator262-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Operator262.pdf
[Contour-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Contour.pdf
[Gaussian-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Gaussian.pdf
[Echo-pdf]: https://github.com/Arhythmetic-Units/PotatoChips/releases/latest/download/Echo.pdf
