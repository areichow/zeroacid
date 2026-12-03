#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Convert Aaron Reichow's CC0 AJR 909 recordings to the upstream player's rate.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
source="$root/samples/ajr_909"
output="${1:-$root/third_party/schwung-9w9/samples}"
mkdir -p "$output"
for name in hh ride crash; do
  ffmpeg -v error -nostdin -y -i "$source/ajr_${name}.wav" -map_metadata -1 \
    -ac 1 -ar 44100 -c:a pcm_s24le -fflags +bitexact "$output/${name}.wav"
done
