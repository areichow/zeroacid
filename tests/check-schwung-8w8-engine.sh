#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/third_party/miniacid"
core="$root/third_party/schwung-6w6/src"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$root/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -c "$root/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
"${CXX:-c++}" -std=c++17 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -I"$root/third_party/schwung-8w8/src/dsp" -I"$source" -I"$source/src/dsp" -I"$root/src/model" -I"$core/dsp" -I"$core/vendor/606" \
  "$root/tests/schwung-8w8-engine.cpp" "$source"/src/dsp/*.cpp \
  "$source"/{scenes,json_evented}.cpp "$core/dsp/sd606_engine.cpp" "$root/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/test"
"$scratch/test"
