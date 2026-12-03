#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
output="${1:?output directory required}"
engine="${2:-$root/third_party/miniacid}"
mkdir -p "$output"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$root/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -c "$root/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
"${CXX:-c++}" -std=c++17 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -I"$root/third_party/schwung-8w8/src/dsp" -I"$root/third_party/schwung-6w6/src/dsp" -I"$root/third_party/schwung-6w6/src/vendor/606" -DMINIACID_PERF_TEST_DISABLE_DRUM_FX=1 \
  -I"$engine" -I"$engine/src/dsp" "$root/tests/drum-audition.cpp" \
  "$engine"/src/dsp/*.cpp "$engine"/{scenes,json_evented}.cpp "$root/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$root/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/drums"
"$scratch/drums" "$output"
if [[ "$engine" == "$root/third_party/miniacid" ]]; then
  "${CXX:-c++}" -std=c++17 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -I"$root/third_party/schwung-8w8/src/dsp" -I"$root/third_party/schwung-6w6/src/dsp" -I"$root/third_party/schwung-6w6/src/vendor/606" -I"$engine" -I"$engine/src/dsp" \
    "$root/tests/drum-stress.cpp" "$engine"/src/dsp/*.cpp \
    "$engine"/{scenes,json_evented}.cpp "$root/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$root/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/stress"
  "$scratch/stress"
fi
