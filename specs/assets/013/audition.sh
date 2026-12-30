#!/bin/sh
# Run from the project root on macOS with RACK_DIR set.
set -eu
mkdir -p .build
clang++ -std=c++11 -O3 -DTEST -isystem "$RACK_DIR/include" -isystem "$RACK_DIR/dep/include" \
    specs/assets/013/audition.cpp vendor/ymfm/ymfm_opm.cpp -L"$RACK_DIR" -lRack -o .build/audition
DYLD_LIBRARY_PATH="$RACK_DIR" .build/audition
python3 - <<'PY'
import array
import wave
from pathlib import Path
for hz in (44100, 48000, 96000):
    samples = array.array('f', Path(f'.build/tones-{hz}.f32').read_bytes())
    with wave.open(f'.build/tones-{hz}.wav', 'wb') as out:
        out.setparams((1, 2, hz, 0, 'NONE', ''))
        out.writeframes(array.array('h', (int(x * 1800) for x in samples)).tobytes())
PY
