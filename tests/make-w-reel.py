#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Assemble the same groove and busy pass for the six comparison kits."""
import argparse
import array
import wave
from pathlib import Path

RATE = 44100
KITS = ("606", "6W6", "808", "8W8", "909", "9W9")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    pcm = array.array("h")
    labels = []
    for variant in ("groove", "busy"):
        for kit in KITS:
            labels.append(f"{len(pcm) / RATE:07.3f}  {kit}  {variant}")
            samples = array.array("h", (args.input / f"{kit}-{variant}.pcm").read_bytes())
            if not samples or not any(samples):
                raise ValueError(f"{kit} {variant} is silent")
            pcm.extend(samples)
            pcm.extend(array.array("h", [0]) * round(RATE * .35))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(args.output.with_suffix(".wav")), "wb") as out:
        out.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        out.writeframes(pcm.tobytes())
    args.output.with_suffix(".txt").write_text("\n".join(labels) + "\n")


if __name__ == "__main__":
    main()
