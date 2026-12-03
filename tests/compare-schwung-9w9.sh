#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
reference="${1:?pass the pinned upstream 9W9 checkout}"
port="$root/third_party/schwung-9w9"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CC:-cc}" -std=c11 -O2 -I"$reference/src/dsp" -c "$reference/src/dsp/9w9_engine.c" -o "$scratch/ref.o"
"${CC:-cc}" -std=c11 -O2 -I"$port/src/dsp" -c "$port/src/dsp/9w9_engine.c" -o "$scratch/port.o"
"${CXX:-c++}" -std=c++17 -O2 -DREFERENCE_CORE -I"$reference/src/dsp" \
  "$root/tests/schwung-9w9-parity.cpp" "$scratch/ref.o" -lm -o "$scratch/ref"
"${CXX:-c++}" -std=c++17 -O2 -I"$port/src/dsp" -I"$root/third_party/miniacid/src/dsp" \
  "$root/tests/schwung-9w9-parity.cpp" "$scratch/port.o" -lm -o "$scratch/port"
# Both independently compiled cores receive the same user-created CC0 WAVs.
# This compares DSP parity with the intentional replacement-sample routing.
"$scratch/ref" "$port" > "$scratch/ref.f32"
"$scratch/port" "$port" > "$scratch/port.f32"
cmp "$scratch/ref.f32" "$scratch/port.f32"
