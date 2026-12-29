# OPL3 Prototype

From the root, use a C++17 compiler for upstream ymfm, a C compiler for
Nuked and Python 3 with NumPy. Production and the local probe use C++11.

```shell
mkdir -p .build/014
git clone https://github.com/aaronsgiles/ymfm .build/014/ymfm
git -C .build/014/ymfm checkout 81aec25ccbb98f4873a255f7551ac4dadac59b4a
git clone https://github.com/nukeykt/Nuked-OPL3 .build/014/nuked-src
git -C .build/014/nuked-src checkout 267ec689abd2792469698a85bec1ebb4d57254ce
bash specs/assets/014/compare.sh .build/014/ymfm .build/014/nuked-src
```

The trace orders two serial/parallel choices, four paired connections,
five individual drum keys in ascending bit order and eight feedback
settings. Each of 19 cases saves 4,096 native frames with the gate held
and 2,048 after release. Compare all four buses exactly against upstream.
For the independent implementation require distinct melodic and drum
signals, standard deviation above 50 DAC units and absolute final 256
samples below 16. Print the strongest FFT bins and RMS for review. The
engines use different amplitude scales and percussion equations.

For the standalone modulator use sine sidebands at carrier +/-100 Hz
with one radian deviation. Require sideband/carrier ratio 0.575 +/-0.01.
For reconstruction test each fractional phase at 1 and 15 kHz within 5%
of unity and at min(24 kHz, host Nyquist) below 0.02 linear gain. The
separate filter measurement excludes native aliases. For Rack chain delay
use the first difference above 10 mV between a lane receiving a one-frame
2 V pulse and an otherwise identical lane.

## Parameter And Port Map

The contract fixture in [contracts.txt](../../../test/rack/fixtures/contracts.txt)
freezes ordered names, ranges, defaults and snap flags. Only standard Rack
parameters are serialized. All indices start at zero.

| Group | Voice | Operator |
| --- | --- | --- |
| Parameters 0-4 | Tune, feedback, level, AM depth, vibrato depth | Same |
| Parameter 5 | Mode 0/1/2, default 0 | PM -1 to +1, default 0 |
| Parameters 6-9 | Two-op connection, pair connection, melodic buses, bass connection | Strip starts at 6 |
| Parameters 10-15 | Three drum tunes then three drum bus masks, in channel order | Within strip |
| Strips | 16 + 12 times strip index, six strips | One strip |
| Inputs 0-4 | V/oct, gate, retrigger, feedback, level | Same |
| Input 5 | Active melodic connection | PM |
| Inputs 6-13 | Three drum pitches then BD, snare, tom, cymbal, hat | Strip CV starts at 6 |
| Strip CV | 14 + 7 times strip index | One group |
| Outputs | 0-3 are A-D | 0 is Audio |

Strip order is waveform, multiplier, TL, AR, DR, SL, RR, sustain, KSL,
KSR, tremolo, vibrato. The first seven have CV in that order. Routes use
four bits with A least significant, default 3. Connections start at 0.
Drum tunes start at zero with the same range as melodic Tune. The first
two strips are common to both melodic choices, the next two extend the
pair. Rhythm repurposes all six in channel order. Inactive parameters
remain saved. See the manuals for signal flow.

## Rendering And Timing

Regenerate the SVG paths with `python3 specs/assets/014/panels.py` using
fontTools and the spec 012 font. The geometry snapshot is reviewed native
Rack output. Rebuild the captures and TeX diagrams as in spec 014 using
Voice262 and Operator262 as manual directories.

Run `make -C test/rack benchmark-ymf262 RACK_DIR="$RACK_DIR"` from the root
with an absolute SDK path. The CSV contains one worker's elapsed time as
a percentage of each block budget. Modes 0, 1, 2 and 3 are two operators,
four operators, rhythm and standalone operators. Multiple operators are
connected by native Rack cables. Bytes cover inline module storage only,
excluding ymfm heap objects, Rack vectors and the host.
