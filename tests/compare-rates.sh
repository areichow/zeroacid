#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

if [[ $# != 1 ]]; then
    echo 'Usage: bash tests/compare-rates.sh /path/to/miniacid-checkout' >&2
    exit 2
fi

repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
revision=d6b8ab50c5b78802f62da29bd166fbd70e83a5a3
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
export ZEROACID_9W9_ASSETS="$repo/third_party/schwung-9w9"
"${CC:-cc}" -std=c11 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -c "$repo/third_party/schwung-9w9/src/dsp/9w9_engine.c" -o "$scratch/w9.o"
mkdir "$scratch/upstream"
git -C "$1" archive "$revision" src/dsp src/miniacid_config.h scenes.cpp scenes.h \
    json_evented.cpp json_evented.h scene_storage.h | tar -x -C "$scratch/upstream"

compile() {
    local source="$1" target="$2"
    "${CXX:-c++}" -std=c++17 -O2 -I"$repo/third_party/schwung-9w9/src/dsp" -I"$repo/third_party/schwung-8w8/src/dsp" -I"$repo/third_party/schwung-6w6/src/dsp" -I"$repo/third_party/schwung-6w6/src/vendor/606" -I"$source" -I"$source/src/dsp" "$repo/tests/rate_probe.cpp" \
        "$source"/src/dsp/*.cpp "$source"/{scenes,json_evented}.cpp "$repo/third_party/schwung-6w6/src/dsp/sd606_engine.cpp" "$repo/third_party/schwung-8w8/src/dsp/w8_engine.cpp" "$scratch/w9.o" -o "$target"
}

compile "$scratch/upstream" "$scratch/reference"
compile "$repo/third_party/miniacid" "$scratch/candidate"
"$scratch/reference" --fixture "$scratch/fixed.adv"
"$scratch/reference" "$scratch/fixed.adv" > "$scratch/reference.txt"
"$scratch/candidate" "$scratch/fixed.adv" > "$scratch/candidate.txt"
python3 - "$scratch/reference.txt" "$scratch/candidate.txt" <<'PY'
import sys

def read_metrics(path):
    with open(path) as data:
        return {key: float(value) for key, value in map(str.split, data)}

reference, candidate = map(read_metrics, sys.argv[1:])
tolerances = {
    "loop_s": 0.0003,
    "automation_first_s": 0.012,
    "automation_peak_s": 0.012,
    "automation_peak_hz": 1.0,
    "scene_rms": 0.12 * reference["scene_rms"],
    "pitch_hz": 0.5,
    "slide_s": 0.004,
    "echo_s": 0.0001,
    "reflection_s": 0.0001,
}

print(f"{'metric':<22} {'upstream 22050':>16} {'ZeroAcid 44100':>16}")
for metric, tolerance in tolerances.items():
    before, after = reference[metric], candidate[metric]
    print(f"{metric:<22} {before:>16.6f} {after:>16.6f}")
    assert before >= 0 and after >= 0 and abs(before - after) <= tolerance, metric
print(f'{"kick_s (20 dB tail)":<22} {reference["kick_s"]:>16.6f} {candidate["kick_s"]:>16.6f}')
# Mid-length 808 references Kick03 / Kick04 measure 0.22 s / 0.41 s.
assert 0.22 <= candidate["kick_s"] <= 0.41
assert candidate["loop_s"] == 2.0
assert abs(candidate["pitch_hz"] - 220) < 0.5
PY
