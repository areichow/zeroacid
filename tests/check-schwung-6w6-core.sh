#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="${1:-$root/third_party/schwung-6w6}"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++14 -O3 -I"$source/src/dsp" -I"$source/src/vendor/606" \
  "$root/tests/schwung-6w6-core.cpp" "$source/src/dsp/sd606_engine.cpp" -o "$scratch/core"
"$scratch/core" > "$scratch/first"
"$scratch/core" > "$scratch/second"
cmp "$scratch/first" "$scratch/second"
