#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/third_party/schwung-9w9"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CC:-cc}" -std=c11 -O2 -I"$source/src/dsp" -c "$source/src/dsp/9w9_engine.c" -o "$scratch/core.o"
"${CXX:-c++}" -std=c++17 -O2 -I"$source/src/dsp" -I"$root/third_party/miniacid/src/dsp" \
  "$root/tests/schwung-9w9-mutes.cpp" "$scratch/core.o" -lm -o "$scratch/test"
"$scratch/test" "$source"
