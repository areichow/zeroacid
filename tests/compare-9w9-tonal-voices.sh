#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
reference="${1:?pass the pinned upstream 9W9 checkout}"
core="$root/third_party/schwung-9w9"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
"${CC:-cc}" -std=c11 -O2 -I"$core/src/dsp" "$root/tests/9w9-tonal-voices.c" \
  "$core/src/dsp/9w9_engine.c" -lm -o "$scratch/voices"
"$scratch/voices" "$reference/src" > "$scratch/upstream.f32"
"$scratch/voices" "$core" > "$scratch/replacement.f32"
cmp "$scratch/upstream.f32" "$scratch/replacement.f32"
printf '%s\n' '9W9 synthesized voices match with upstream and replacement samples.'
