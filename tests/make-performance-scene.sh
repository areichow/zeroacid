#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
: "${XDG_DATA_HOME:?Set XDG_DATA_HOME to a disposable directory}"
engine="$root/third_party/miniacid"
six="$root/third_party/schwung-6w6/src"
eight="$root/third_party/schwung-8w8/src/dsp"
nine="$root/third_party/schwung-9w9"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$nine"
"${CC:-cc}" -std=c11 -O2 -I"$nine/src/dsp" -c "$nine/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
"${CXX:-c++}" -std=c++17 -O2 -pthread -I"$engine" -I"$engine/src/dsp" -I"$six/dsp" -I"$six/vendor/606" -I"$eight" -I"$nine/src/dsp" -I"$root/src/model" \
  "$root/tests/make-performance-scene.cpp" "$root/src/model/scene_session.cpp" \
  "$engine"/src/dsp/*.cpp "$engine"/{scenes,json_evented}.cpp \
  "$six/dsp/sd606_engine.cpp" "$eight/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/scene"
"$scratch/scene"
