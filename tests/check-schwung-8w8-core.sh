#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="${1:-$root/third_party/schwung-8w8}"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++14 -O3 -I"$source/src/dsp" \
  "$root/tests/schwung-8w8-core.cpp" "$source/src/dsp/w8_engine.cpp" -o "$scratch/core"
"$scratch/core" > "$scratch/first"
"$scratch/core" > "$scratch/second"
cmp "$scratch/first" "$scratch/second"
