#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

if [[ $# != 2 ]]; then
    echo 'Usage: bash tests/check-scenes.sh /path/to/original.json /path/to/rev3.adv' >&2
    exit 2
fi

repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
source="$repo/third_party/miniacid"
"${CXX:-c++}" -std=c++17 -O2 -I"$repo/third_party/schwung-8w8/src/dsp" -I"$repo/third_party/schwung-6w6/src/dsp" -I"$repo/third_party/schwung-6w6/src/vendor/606" -I"$source" -I"$source/src/dsp" -I"$repo/src/model" \
    "$repo/tests/scene_storage_probe.cpp" "$repo/src/model/scene_session.cpp" \
    "$source"/src/dsp/*.cpp "$source"/{scenes,json_evented}.cpp "$repo/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$repo/third_party/schwung-8w8/src/dsp/w8_engine.cpp" -o "$scratch/probe"
XDG_DATA_HOME="$scratch" "$scratch/probe" "$scratch" "$1" "$2"
echo 'Scene load, import, retry, and recovery checks passed'
