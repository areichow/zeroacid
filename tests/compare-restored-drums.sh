#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Compare stock and protected kits against the reviewed source revisions.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$root/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -c "$root/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
for revision in 3784740 d14fa9c; do
  mkdir -p "$scratch/$revision/source" "$scratch/$revision/dry" "$scratch/$revision/master"
  git -C "$root" archive "$revision" third_party/miniacid | tar -x -C "$scratch/$revision/source"
done
mkdir -p "$scratch/current/dry" "$scratch/current/master"
render() {
  local source="$1" output="$2" flags="$3"
  "${CXX:-c++}" -std=c++17 -O2 -I"$root/third_party/schwung-9w9/src/dsp" -I"$root/third_party/schwung-8w8/src/dsp" -I"$root/third_party/schwung-6w6/src/dsp" -I"$root/third_party/schwung-6w6/src/vendor/606" $flags -I"$source" -I"$source/src/dsp" \
    "$root/tests/drum-audition.cpp" "$source"/src/dsp/*.cpp \
    "$source"/{scenes,json_evented}.cpp "$root/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$root/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/audition"
  "$scratch/audition" "$output"
}
for revision in 3784740 d14fa9c current; do
  if [[ "$revision" == current ]]; then source="$root/third_party/miniacid"; else source="$scratch/$revision/source/third_party/miniacid"; fi
  render "$source" "$scratch/$revision/dry" -DMINIACID_PERF_TEST_DISABLE_DRUM_FX=1
  render "$source" "$scratch/$revision/master" ''
done
for mode in dry master; do
  for kit in 606 808; do
    for file in "$scratch/3784740/$mode/$kit-"*.pcm; do cmp "$file" "$scratch/current/$mode/${file##*/}"; done
  done
  for kit in 909 '808 Early' CR-78; do
    for file in "$scratch/d14fa9c/$mode/$kit-"*.pcm; do cmp "$file" "$scratch/current/$mode/${file##*/}"; done
  done
done
printf '%s\n' 'Restored and protected drum captures match their reference revisions.'
