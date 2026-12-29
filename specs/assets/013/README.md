# Operator 2151 Prototype

Measured 2026-12-29 UTC on Apple M1 Pro, macOS 27.3 (26C62), Apple Clang
21.0.0. Start at the repository root with RACK_DIR exported to the Rack
checkout. Use the same compiler and SDK as the plugin.

```shell
make test/dsp/yamaha_ym2151/test_operator
make -C test/rack ym2151-operator RACK_DIR="$RACK_DIR"
make -C test/rack benchmark-ym2151-operator RACK_DIR="$RACK_DIR" > .build/timing.log
grep -E '^[0-9]+,|^rate,' .build/timing.log > specs/assets/013/callbacks.csv
clang++ -std=c++11 -O3 -Isrc specs/assets/013/response.cpp -o .build/response
.build/response > specs/assets/013/response.csv
```

## Decision Before Layout

Use the pinned ymfm operator directly. Only M1 advances. Preserve the
three-tick envelope divider and native two-sample feedback. The complete
algorithm 7 chip with just M1 keyed matched exactly after DAC rounding
for 65,536 samples. Use raw M1 times 5/8192 V before Level. Require a
5 V peak within 30 mV, exact whole-cycle periodicity after settling and
first sideband/carrier ratios within 0.004 of 0.100503 at index 0.2.
Chip aliases already present in M1 belong to the instrument. Measure
conversion artifacts separately with unity in place of the nonlinear slot.

Use 24 taps each way, Blackman-windowed sinc at min(20 kHz, 0.4 times
host rate), normalized DC, nearest 1/128 sample. The PM and output delays
are 11 host and 12 native frames respectively. The impulse centroid
through real Rack Engine cables in milliseconds was as follows.

| Hz | One | Two | Four |
| --- | --- | --- | --- |
| 44100 | 0.46391 | 0.95065 | 1.92422 |
| 48000 | 0.44369 | 0.90825 | 1.83751 |
| 96000 | 0.32910 | 0.66859 | 1.34773 |

[Response](response.csv) measures a unit sine after 1024 warmup frames,
one second of coherent projection and residual power including images
and folded aliases, in dB relative to input. Phase delay is unwrapped near
the nominal group delay, excluding cables. Ignore phase in the stopband.
At 12 kHz four stages lost 0.060/0.005/0.368 dB. Voice's 32-tap FIR plus
linear interpolation lost 5.35/5.33/5.71 dB and added 80 us per stage.
Reject that design. At 96 kHz, 32 kHz input left -98.7 dB residual after
one stage. Check independent ideal-bandlimited tones through 12 kHz
within 0.02 RMS, and reject 32 kHz to below 0.001 RMS at 96 kHz.

## Listening And Allocation Check

From the repository root on macOS with the same RACK_DIR, run
`sh specs/assets/013/audition.sh`. Listen to the three `.build/tones-*.wav`
files. The executable returns 2 if it detects a C++ allocation in an
Operator 2151 callback and 3 for invalid or out-of-range output. To
reproduce the spectral measurements, run this with Python and NumPy.

```shell
python3 - <<'PYTHON'
import numpy as np
for rate in (44100, 48000, 96000):
    tones = np.fromfile(f'.build/tones-{rate}.f32', 'f').reshape(6, -1)
    for tone in tones:
        power = abs(np.fft.rfft(tone * np.hanning(len(tone)))) ** 2
        print(rate, 2 * np.argmax(power), 100 * power[500:].sum() / power.sum())
PYTHON
```

## Callback Cost

[Timing](callbacks.csv) gives fractions of the block deadline for 300
blocks after 2048 warmup frames, one worker, direct production callbacks
with previous-frame cable transfer, no audio driver. Flags were C++14,
-O3 -funsafe-math-optimizations -march=armv8-a+fp+simd, macOS 11 target.
Bytes count module storage plus engine channel/operator payloads, excluding
Rack vectors, allocator overhead and shared code. Four 16-lane chained
operators peaked at 14.24% median and 15.88% p95. Single 16-lane medians
were below matching sustained Voice 2151 at all six rate/block pairs.
