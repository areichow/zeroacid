#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
checkout="${1:?pass the original MiniAcid checkout}"
revision=d6b8ab50c5b78802f62da29bd166fbd70e83a5a3
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
mkdir -p "$scratch/reference"
git -C "$checkout" archive "$revision" src/dsp | tar -x -C "$scratch/reference"
ref="$scratch/reference/src/dsp"
port="$root/third_party/miniacid/src/dsp"
"${CXX:-c++}" -std=c++17 -O2 -DMINIACID_REFERENCE -I"$ref" \
  "$root/tests/miniacid-original-voices.cpp" "$ref/mini_drumvoices.cpp" "$ref/tube_distortion.cpp" -o "$scratch/ref"
"${CXX:-c++}" -std=c++17 -O2 -I"$port" "$root/tests/miniacid-original-voices.cpp" \
  "$port/original_drumvoices.cpp" "$port/tube_distortion.cpp" -o "$scratch/port"
"$scratch/ref" > "$scratch/ref.f32"
"$scratch/port" > "$scratch/port.f32"
python3 - "$scratch/ref.f32" "$scratch/port.f32" <<'PY'
import array
import math
import sys
ref, port = (array.array('f', open(path, 'rb').read()) for path in sys.argv[1:])
if len(ref) != len(port):
    raise SystemExit('different sample counts')
error = max(abs(a-b) for a, b in zip(ref, port))
if not math.isfinite(error) or error > 1e-4:
    raise SystemExit(f'MiniAcid comparison failed: max error {error:g}')
print(f'MiniAcid 606/808 dry voices at 22,050 Hz: max absolute error {error:g}')
PY
