#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="${1:-$root/third_party/schwung-9w9}"
sample_root="${2:-$source}"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CC:-cc}" -std=c11 -O3 -I"$source/src/dsp" \
  "$root/tests/schwung-9w9-core.c" "$source/src/dsp/9w9_engine.c" -lm -o "$scratch/core"
"$scratch/core" "$sample_root" > "$scratch/first"
"$scratch/core" "$sample_root" > "$scratch/second"
cmp "$scratch/first" "$scratch/second"
