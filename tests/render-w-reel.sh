#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
output="${1:?output stem required}"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
engine="$root/third_party/miniacid"
six="$root/third_party/schwung-6w6/src"
eight="$root/third_party/schwung-8w8/src/dsp"
nine="$root/third_party/schwung-9w9"
export ZEROACID_9W9_ASSETS="$nine"
mkdir -p "$scratch/pcm"
"${CC:-cc}" -std=c11 -O2 -I"$nine/src/dsp" -c "$nine/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
"${CXX:-c++}" -std=c++17 -O2 -I"$engine" -I"$engine/src/dsp" -I"$six/dsp" \
  -I"$six/vendor/606" -I"$eight" -I"$nine/src/dsp" "$root/tests/drum-audition.cpp" \
  "$engine"/src/dsp/*.cpp "$engine"/{scenes,json_evented}.cpp \
  "$six/dsp/sd606_engine.cpp" "$eight/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/render"
"$scratch/render" "$scratch/pcm"
python3 "$root/tests/make-w-reel.py" "$scratch/pcm" "$output"
