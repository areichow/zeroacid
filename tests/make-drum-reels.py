#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Assemble WAVs from tests/render-drums.sh output. References require ffmpeg."""
import argparse
import array
import subprocess
import wave
from pathlib import Path

RATE = 44100
REFERENCES = {
    "606": ["606Kick03.wav", "606Snare03.wav", "606Hat_C03.wav", "606Hat_O03.wav",
            "606TomLo03.wav", "606TomHi03.wav", "606Cymb03.wav", None],
    "808": ["808Kick04.wav", "808Snare05.wav", "808Hat_C02.wav", "808Hat_O03.wav",
            "808Tom03.wav", "808Tom05.wav", "808Rim01.wav", "808Clap02.wav"],
    "909": [f"909_{name}.wav" for name in [
        "Kick Mid Tone Mid Attack Mid Decay", "Snare Mid Tuning Mid Tone Mid Snap",
        "Hat Closed Mid Decay", "Hat Open Mid Decay", "Tom Mid Mid Tune Mid Decay",
        "Tom Hi Mid Tune Mid Decay", "Rim Shot", "Clap"]],
    "CR-78": [f"cr-78_{name}.wav" for name in [
        "Kick2", "Snare", "Hat_Closed", "Cymbal", "Bongo_Low", "Bongo_High", "Guiro_Short", "Tamb2"]],
}
NAMES = ["Kick", "Snare", "Closed hat", "Open hat", "Low/mid tom", "High tom", "Rim", "Clap"]
CR_NAMES = ["Kick", "Snare", "Closed hat", "Cymbal", "Low bongo", "High bongo", "Güiro", "Tambourine"]
ACCENT_909 = {
    0: "909_Kick Accent Mid Tone Mid Attack Mid Decay.wav",
    1: "909_Snare Accent Mid Tuning Mid Tone Mid Snap.wav",
    2: "909_Hat Closed Accent Mid Decay.wav",
    3: "909_Hat Open Accent Mid Decay..wav",
    6: "909_Rim Shot Accent.wav", 7: "909_Clap Accent.wav",
}


def decode_ref(path):
    return array.array("h", subprocess.check_output([
        "ffmpeg", "-v", "error", "-i", str(path), "-ac", "1", "-ar", str(RATE), "-f", "s16le", "-"]))


def hit(samples, gain, length):
    threshold = max(map(abs, samples), default=0) * .035
    onset = next((i for i, x in enumerate(samples) if abs(x) > threshold), 0)
    return array.array("h", (max(-32768, min(32767, round(gain * x)))
                             for x in samples[onset:onset + length]))


class Reel:
    def __init__(self):
        self.pcm = array.array("h")
        self.labels = []

    def add(self, name, samples, gap=.18):
        self.labels.append(f"{len(self.pcm) / RATE:07.3f}  {name}")
        self.pcm.extend(samples)
        self.pcm.extend(array.array("h", [0]) * round(RATE * gap))

    def save(self, stem):
        with wave.open(str(stem.with_suffix(".wav")), "wb") as out:
            out.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
            out.writeframes(self.pcm.tobytes())
        stem.with_suffix(".txt").write_text("\n".join(self.labels) + "\n")


def main(args):
    args.output.mkdir(parents=True, exist_ok=True)
    synth = Reel()
    for kit in REFERENCES:
        synth.add(f"{kit}  two-bar groove at 120 BPM", array.array("h", (args.revised / f"{kit}-groove.pcm").read_bytes()), .35)
    synth.add("CR-78  bongo, güiro and tambourine fill", array.array("h", (args.revised / "CR-78-fill.pcm").read_bytes()))
    synth.save(args.output / "drum-synth-only")
    if not args.samples:
        return
    if not args.baseline:
        raise SystemExit("--baseline is required with --samples")
    review = Reel()
    for kit, files in REFERENCES.items():
        folder = args.samples / kit.lower()
        for lane, file in enumerate(files):
            if file is None:
                continue
            label = f"{kit} {(CR_NAMES if kit == 'CR-78' else NAMES)[lane]}"
            if kit == "606" and lane == 6:
                label = "606 Cymbal (Rim lane)"
            length = round(RATE * 1.4) if (kit, lane) == ("606", 3) else RATE // 2
            ref = decode_ref(folder / file)
            new = array.array("h", (args.revised / f"{kit}-{lane}-n.pcm").read_bytes())
            peak = max(map(abs, new))
            # Match the reference gain once per voice, retaining that gain for matched accents.
            gain = peak / max(map(abs, ref))
            review.add(f"{label} reference  {file}", hit(ref, gain, length))
            if kit != "CR-78":
                old = array.array("h", (args.baseline / f"{kit}-{lane}-n.pcm").read_bytes())
                review.add(f"{label} previous", hit(old, 1, length))
            review.add(f"{label} revised", hit(new, 1, length))
            if kit == "909" and lane in ACCENT_909:
                accent_file = ACCENT_909[lane]
                review.add(f"{label} accent reference  {accent_file}",
                           hit(decode_ref(folder / accent_file), gain, length))
                for directory, model in [(args.baseline, "previous"), (args.revised, "revised")]:
                    accent = array.array("h", (directory / f"{kit}-{lane}-a.pcm").read_bytes())
                    review.add(f"{label} accent {model}", hit(accent, 1, length))
    review.save(args.output / "drum-local-review")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("revised", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--baseline", type=Path)
    parser.add_argument("--samples", type=Path)
    main(parser.parse_args())
