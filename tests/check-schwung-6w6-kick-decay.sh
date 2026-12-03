#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
core="$root/third_party/schwung-6w6/src"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -I"$core/dsp" -I"$core/vendor/606" \
  "$root/tests/schwung-6w6-kick-decay.cpp" "$core/dsp/sd606_engine.cpp" -o "$scratch/test"
"$scratch/test"
