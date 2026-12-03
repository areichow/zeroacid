#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
src="$root/third_party/miniacid/src/dsp"
"${CXX:-c++}" -std=c++17 -O2 -I"$src" "$root/tests/drum-frame-boundary.cpp" \
  "$src/mini_drumvoices.cpp" "$src/tube_distortion.cpp" -o "$scratch/test"
"$scratch/test"
