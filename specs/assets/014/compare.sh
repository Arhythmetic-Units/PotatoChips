#!/bin/bash
set -eu
ym=$(cd "$1" && pwd)
nk=$(cd "$2" && pwd)
test "$(git -C "$ym" rev-parse HEAD)" = 81aec25ccbb98f4873a255f7551ac4dadac59b4a
test "$(git -C "$nk" rev-parse HEAD)" = 267ec689abd2792469698a85bec1ebb4d57254ce
mkdir -p .build/014
src=specs/assets/014/reference.cpp
c++ -O2 -std=c++11 -Isrc "$src" vendor/ymfm/ymfm_opl.cpp -o .build/014/local
c++ -O2 -std=c++17 -DUPSTREAM -I"$ym/src" "$src" "$ym"/src/ymfm_{opl,pcm,adpcm}.cpp -o .build/014/upstream
cc -O2 -c "$nk/opl3.c" -o .build/014/nuked.o
c++ -O2 -std=c++17 -DNUKED -I"$nk" "$src" .build/014/nuked.o -o .build/014/nuked
for tool in upstream local nuked; do
    .build/014/$tool > .build/014/$tool.txt
done
cmp .build/014/upstream.txt .build/014/local.txt
python3 specs/assets/014/measure.py
