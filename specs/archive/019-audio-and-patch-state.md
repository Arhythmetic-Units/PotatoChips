# 019 Audio Timing And Patch State

Created 2026-12-28

Status: COMPLETE

## Goal And Scope

Keep delay history, trigger edges and shared controls predictable across
polyphonic widths and patch reloads. Preserve parameter IDs, valid saved
data, chip clocks, output normalling, documented mono CV behavior and
Gaussian's historical button-only gain compensation. This patch does not
replace emulators, change tuning or publish a release.

## Acceptance And Evidence

Verified 2026-12-28 on macOS 27.3 arm64 with Rack 2.6.0 and Apple Clang 21.

-   Stereo impulses with 100 bypassed frames repeat at frames 512 and 1024
    with independent sides. Echo and Gaussian meter decay matches at one
    and 16 channels in both signal paths.
-   Invalid mode and shape values leave the last valid choice intact. Both
    wavetable modules ignore a malformed table as a unit. Existing patch,
    preset, audio and registration fixtures pass unchanged.
-   Menu choices use atomic storage. Only the engine updates live Facets
    oscillators. Each Trio AY control tick uses one envelope mode.
-   Staircase rejects 19 mV and accepts a one-sample 20 mV triangle sync
    pulse at all 16 offsets after the linear counter starts. Exact 10 mV
    rearms the detector. Retiring lanes rearms only their chip triggers.
-   Voice 2151 broadcasts a held mono gate through 1, 16, 1 and 16 lanes
    at three rates. Removed voices clear their key history.
-   All 13 DSP and eight Rack executables passed. The package, dependency
    checks and all 15 manual validations passed. All 124 pages of the revised manuals were
    reviewed as rendered contact sheets. PDF checks confirmed English
    metadata, chapter bookmarks and 176 internal link destinations. No interactive Rack listening session,
    sanitizer run or other platform was verified locally.

Run from the repository root with Rack and the documented manual tools
available on PATH.

```shell
make -j5 test
make -j5 all test-rack
make -j2 dist
python3 scripts/validate.py package dist/*.vcvplugin
python3 scripts/validate.py dependencies
make -C manual -j5
python3 manual/latex/test-build.py
python3 scripts/validate.py tag v2.1.1
python3 scripts/validate.py manuals manual/.build
make benchmark-modules
git diff --check
```

## Timing Baseline

Each cell gives the median of three run medians in microseconds per
64-frame block for 1 / 4 / 16 channels. Production objects used C++11,
-O3 and -funsafe-math-optimizations. See the
[workload](../../CONTRIBUTING.md#development-and-validation) for input
levels and warmup. The target also prints p99 and maximum block times.

| Model slug | 44.1 kHz | 48 kHz | 96 kHz |
| --- | --- | --- | --- |
| `Blocks` | 4.8 / 16.1 / 60.5 | 4.7 / 16.3 / 62.0 | 4.7 / 15.9 / 60.1 |
| `AY_3_8910` | 4.5 / 15.2 / 56.0 | 4.5 / 15.2 / 56.0 | 4.5 / 15.6 / 54.7 |
| `2A03` | 3.3 / 11.4 / 43.7 | 3.4 / 12.1 / 46.3 | 3.4 / 11.5 / 43.8 |
| `POKEY` | 3.4 / 10.7 / 39.4 | 3.4 / 11.0 / 39.7 | 3.2 / 10.6 / 39.1 |
| `VRC6` | 3.7 / 12.9 / 49.4 | 3.7 / 13.0 / 49.2 | 3.7 / 12.8 / 47.8 |
| `FME7` | 2.9 / 10.0 / 38.8 | 2.9 / 10.0 / 38.8 | 2.9 / 9.9 / 38.6 |
| `106` | 9.5 / 35.1 / 136.7 | 9.8 / 35.0 / 136.5 | 9.4 / 34.8 / 135.8 |
| `GBS` | 5.5 / 18.8 / 73.2 | 5.5 / 18.7 / 72.9 | 5.4 / 18.8 / 72.0 |
| `SN76489` | 2.6 / 8.5 / 32.6 | 2.7 / 8.5 / 32.6 | 2.6 / 8.5 / 32.4 |
| `2612` | 8.3 / 24.8 / 89.3 | 8.2 / 24.4 / 86.7 | 7.0 / 20.0 / 71.0 |
| `MiniBoss` | 2.3 / 7.1 / 25.5 | 2.2 / 6.9 / 24.8 | 1.9 / 5.7 / 20.7 |
| `SuperEcho` | 2.3 / 7.4 / 26.4 | 2.3 / 7.4 / 26.4 | 2.3 / 7.4 / 26.4 |
| `SuperADSR` | 7.7 / 8.0 / 8.7 | 7.3 / 7.9 / 8.4 | 5.9 / 6.2 / 6.2 |
| `SuperVCA` | 2.3 / 7.7 / 29.1 | 2.4 / 7.7 / 29.1 | 2.3 / 7.7 / 29.1 |
| `YM2151` | 11.6 / 43.8 / 178.4 | 10.8 / 40.8 / 166.0 | 6.2 / 21.9 / 87.6 |

All 135 median times were below the corresponding block durations in
each run. In the first run, 18 configurations exceeded that duration at
least once and three exceeded it at p99. For example, Voice 2151 at
96 kHz and 16 channels peaked at 7535 us against a 667 us budget. The
two repeats peaked at 103 and 102 us for that configuration, with no
overruns across the matrix. The cause of the outliers is unresolved.
These wall-clock observations cannot guarantee real-time performance.
