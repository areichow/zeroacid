#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Render matched parts using the compiled ajr-audition.cpp probe."""
import array
from pathlib import Path
import subprocess
import sys
import wave

probe, folder = (Path(arg).resolve() for arg in sys.argv[1:])
folder.mkdir(parents=True, exist_ok=True)
rate = 44100
tracks = [
    ("01-saw", ("osc", rate, 0, 0, "phrase")),
    ("02-square", ("osc", rate, 1, 0, "phrase")),
    ("03-supersaw", ("osc", rate, 2, 0, "phrase")),
    ("04-juno-saw", ("osc", rate, 3, 0, "phrase")),
    ("05-dirty-analog-saw", ("osc", rate, 4, 0, "phrase")),
    ("06-juno-pwm", ("osc", rate, 5, 0, "phrase")),
    ("07-stock-lp-resonance-sweep", ("osc", rate, 0, 0, "sweep")),
    ("08-ajr-lp-resonance-sweep", ("osc", rate, 0, 3, "sweep")),
    ("09-stock-808-clap", ("hit", rate, 0, 7, 0)),
    ("10-early-808-clap", ("hit", rate, 1, 7, 0)),
    ("11-stock-808-clap-accent", ("hit", rate, 0, 7, 1)),
    ("12-early-808-clap-accent", ("hit", rate, 1, 7, 1)),
]

def pcm(values, gain):
    samples = array.array("h", (round(max(-1.0, min(1.0, x * gain)) * 32767) for x in values))
    if sys.byteorder != "little":
        samples.byteswap()
    return samples.tobytes()

with wave.open(str(folder / "zeroacid-ajr-comparison.wav"), "wb") as wav:
    wav.setparams((1, 2, rate, 0, "NONE", "not compressed"))
    offset = 0
    labels = []
    for label, args in tracks:
        samples = array.array("f", subprocess.check_output([str(probe), *map(str, args)]))
        # Fixed gain within the synth and drum groups; no per-option normalization.
        gain = 0.70 if args[0] == "osc" else 0.85
        wav.writeframes(pcm(samples, gain))
        duration = len(samples) / rate
        labels.append(f"{offset:.2f}\t{offset + duration:.2f}\t{label}")
        offset += duration + 0.25
        wav.writeframes(bytes(rate // 4 * 2))
(folder / "zeroacid-ajr-comparison-labels.txt").write_text("\n".join(labels) + "\n")
