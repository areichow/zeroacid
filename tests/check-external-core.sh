#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$repo/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -c "$repo/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
source="$repo/third_party/miniacid"
"${CXX:-c++}" -std=c++17 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -I"$repo/third_party/schwung-8w8/src/dsp" -I"$repo/third_party/schwung-6w6/src/dsp" -I"$repo/third_party/schwung-6w6/src/vendor/606" -I"$source" -I"$source/src/dsp" -I"$repo/src/model" \
    "$repo/tests/external_midi_probe.cpp" "$source"/src/dsp/*.cpp \
    "$source"/{scenes,json_evented}.cpp "$repo/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$repo/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/probe"
"$scratch/probe"
echo 'MIDI parser, CC map, channel rejection, and sample timeline passed'
