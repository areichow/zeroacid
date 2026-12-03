#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
output="${1:?output directory required}"
engine="${2:-$root/third_party/miniacid}"
mkdir -p "$output"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -I"$engine/src/dsp" \
  "$root/tests/drum-dry-fixture.cpp" "$engine/src/dsp/mini_drumvoices.cpp" \
  "$engine/src/dsp/cr78.cpp" "$engine/src/dsp/tube_distortion.cpp" -o "$scratch/dry"
"$scratch/dry" "$output"
