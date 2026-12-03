#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
reference="${1:?pass the pinned upstream 8W8 checkout}"
port="$root/third_party/schwung-8w8"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CXX:-c++}" -std=c++17 -O2 -DREFERENCE_CORE -I"$reference/src/dsp" \
  "$root/tests/schwung-8w8-parity.cpp" "$reference/src/dsp/w8_engine.cpp" -o "$scratch/ref"
"${CXX:-c++}" -std=c++17 -O2 -I"$port/src/dsp" -I"$root/third_party/miniacid/src/dsp" \
  "$root/tests/schwung-8w8-parity.cpp" "$port/src/dsp/w8_engine.cpp" -o "$scratch/port"
"$scratch/ref" > "$scratch/ref.f32"
"$scratch/port" > "$scratch/port.f32"
cmp "$scratch/ref.f32" "$scratch/port.f32"
