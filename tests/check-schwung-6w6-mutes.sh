#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/third_party/schwung-6w6/src"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -I"$source/dsp" -I"$source/vendor/606" \
  -I"$root/third_party/miniacid/src/dsp" "$root/tests/schwung-6w6-mutes.cpp" \
  "$source/dsp/sd606_engine.cpp" -o "$scratch/test"
"$scratch/test"
