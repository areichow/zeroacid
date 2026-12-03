#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/third_party/miniacid"
core="$root/third_party/schwung-6w6/src"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -I"$source" -I"$source/src/dsp" -I"$root/src/model" -I"$core/dsp" -I"$core/vendor/606" \
  "$root/tests/schwung-6w6-engine.cpp" "$source"/src/dsp/*.cpp \
  "$source"/{scenes,json_evented}.cpp "$core/dsp/sd606_engine.cpp" -o "$scratch/test"
"$scratch/test"
