#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
reference="${1:?pass the pinned upstream 6W6 checkout}"
port="$root/third_party/schwung-6w6"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -DREFERENCE_CORE -I"$reference/src/dsp" -I"$reference/src/vendor/606" \
  "$root/tests/schwung-6w6-parity.cpp" "$reference/src/dsp/sd606_engine.cpp" -o "$scratch/ref"
"${CXX:-c++}" -std=c++17 -O2 -I"$port/src/dsp" -I"$port/src/vendor/606" -I"$root/third_party/miniacid/src/dsp" \
  "$root/tests/schwung-6w6-parity.cpp" "$port/src/dsp/sd606_engine.cpp" -o "$scratch/port"
"$scratch/ref" > "$scratch/ref.f32"
"$scratch/port" > "$scratch/port.f32"
cmp "$scratch/ref.f32" "$scratch/port.f32"
