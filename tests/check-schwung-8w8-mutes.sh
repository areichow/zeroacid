#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/third_party/schwung-8w8/src"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -I"$source/dsp" \
  -I"$root/third_party/miniacid/src/dsp" "$root/tests/schwung-8w8-mutes.cpp" \
  "$source/dsp/w8_engine.cpp" -o "$scratch/test"
"$scratch/test"
