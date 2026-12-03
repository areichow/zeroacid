#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

if [[ $# -gt 3 ]]; then
    echo 'Usage: bash tests/check-ajr.sh [output-dir [ajrAcid-checkout [rev5-probe]]]' >&2
    exit 2
fi
repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
out="${1:-$repo/dist/ajr-audition}"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$repo/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -c "$repo/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
source="$repo/third_party/miniacid"
dsp="$source/src/dsp"
compiler="${CXX:-c++}"

"$compiler" -std=c++17 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -I"$repo/third_party/schwung-8w8/src/dsp" -UNDEBUG -I"$repo/third_party/schwung-6w6/src/dsp" -I"$repo/third_party/schwung-6w6/src/vendor/606" -I"$source" -I"$dsp" -I"$source/src/ui" -I"$repo/src/model" \
    "$repo/tests/ajr-scene-probe.cpp" "$repo/src/model/scene_session.cpp" \
    "$source/src/ui/components/automation_lane_editor.cpp" \
    "$dsp"/*.cpp "$source"/{scenes,json_evented}.cpp "$repo/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$repo/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$scratch/scenes"
XDG_DATA_HOME="$scratch/data" "$scratch/scenes" "$scratch/data"
echo 'AJR scenes, independent voices, legacy playback and full-pool editor checks passed'

"$compiler" -std=c++17 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -I"$dsp" "$repo/tests/ajr-audition.cpp" \
    "$dsp"/{mini_tb303,mini_drumvoices,filter,tube_distortion}.cpp -o "$scratch/audition"
python3 "$repo/tests/render-ajr-audition.py" "$scratch/audition" "$out"

if [[ $# -ge 2 ]]; then
    revision=8253209182c2db620ce703db85b43b6c21fe6a33
    test "$(git -C "$2" rev-parse 'ajracid-20260116^{commit}')" = "$revision"
    mkdir "$scratch/tagged"
    git -C "$2" archive "$revision" src/dsp | tar -x -C "$scratch/tagged"
    ref="$scratch/tagged/src/dsp"
    "$compiler" -std=c++17 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -DAJR_TAG_REFERENCE -DSTOCK_REFERENCE -I"$ref" \
        "$repo/tests/ajr-audition.cpp" "$ref"/{mini_tb303,mini_drumvoices,tube_distortion}.cpp \
        -o "$scratch/reference"
    baseline=()
    if [[ $# == 3 ]]; then baseline+=("$3"); fi
    python3 "$repo/tests/compare-ajr-filter.py" "$scratch/audition" "$scratch/reference" "$out" "${baseline[@]}"
fi
