#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
core="$root/third_party/schwung-9w9"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
python3 "$root/tests/9w9-sample-assets.py"
"${CC:-cc}" -std=c11 -O2 -I"$core/src/dsp" "$root/tests/schwung-9w9-sample-playback.c" \
  "$core/src/dsp/9w9_engine.c" -lm -o "$scratch/check"
"$scratch/check" "${1:-$core}"
