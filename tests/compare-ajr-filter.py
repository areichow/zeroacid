#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare native-rate AJR LP renders and write level-matched-input A/B clips."""
import array
import math
from pathlib import Path
import subprocess
import sys
import wave

rate = 44100
reference_rate = 22050
passages = ("low", "sweep", "release")


def raw(probe, sample_rate, passage):
    # Juno saw, AJR LP. The tagged binary has only the AJR filter.
    return subprocess.check_output([str(probe), "osc", str(sample_rate), "3", "3", passage])


def common_rate(pcm):
    return subprocess.run(
        ["ffmpeg", "-v", "error", "-f", "f32le", "-ar", str(reference_rate), "-ac", "1",
         "-i", "pipe:0", "-ar", str(rate), "-f", "f32le", "pipe:1"],
        input=pcm, check=True, stdout=subprocess.PIPE,
    ).stdout


def db(value):
    return 20 * math.log10(value)


def rms(samples):
    return math.sqrt(sum(value * value for value in samples) / len(samples))


def partials(samples):
    # During the 220 Hz note, compare the 880 Hz partial near cutoff with
    # the fundamental. Use the same Hann window in every common-rate render.
    window = samples[round(0.80 * rate):round(1.11 * rate)]
    windowed = [x * (0.5 - 0.5 * math.cos(2 * math.pi * i / (len(window) - 1)))
                for i, x in enumerate(window)]

    def magnitude(frequency):
        scale = 2 * math.pi * frequency / rate
        return math.hypot(sum(x * math.cos(i * scale) for i, x in enumerate(windowed)),
                          sum(x * math.sin(i * scale) for i, x in enumerate(windowed)))

    return db(magnitude(880) / magnitude(220))


def metrics(samples, passage):
    peak = db(max(map(abs, samples)))
    level = db(rms(samples))
    values = [level, peak]
    if passage == "sweep":
        values.extend((db(rms(samples[round(0.80 * rate):])), partials(samples)))
    if passage == "release":
        # The note is released at 100 ms. Measure the final sample above
        # -60 dBFS, with room in the clip to reach silence.
        last = max(i for i, x in enumerate(samples) if abs(x) > 0.001)
        values.append(last / rate - 0.100)
    return values


def main(candidate, reference, folder, baseline=None):
    folder.mkdir(parents=True, exist_ok=True)
    rows = ["Passage / build         RMS dBFS  Peak dBFS  High RMS  880/220 dB  Tail ms"]
    labels = []
    position = 0
    with wave.open(str(folder / "zeroacid-ajr-native-rate-ab.wav"), "wb") as wav:
        wav.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        for passage in passages:
            native = raw(reference, reference_rate, passage)
            assert native == raw(candidate, reference_rate, passage), f"{passage}: native-rate render changed"
            tagged = array.array("f", common_rate(native))
            current = array.array("f", raw(candidate, rate, passage))
            assert len(tagged) == len(current)
            ref_values = metrics(tagged, passage)
            current_values = metrics(current, passage)
            assert abs(ref_values[0] - current_values[0]) < 0.15, passage
            if passage == "sweep":
                assert abs(ref_values[2] - current_values[2]) < 0.15
                assert abs(ref_values[3] - current_values[3]) < 0.3
            if passage == "release":
                assert abs(ref_values[2] - current_values[2]) < 0.003

            renders = [("ADV tag", ref_values)]
            if baseline:
                renders.append(("rev5", metrics(array.array("f", raw(baseline, rate, passage)), passage)))
            renders.append(("rev6", current_values))
            for name, values in renders:
                text = f"{passage + ' / ' + name:<24}{values[0]:8.2f}{values[1]:11.2f}"
                if passage == "sweep":
                    text += f"{values[2]:10.2f}{values[3]:12.2f}"
                if passage == "release":
                    text += f"{values[2] * 1000:30.2f}"
                rows.append(text)

            for name, samples in (("ADV tag 22050 resampled", tagged), ("ZeroAcid 44100", current)):
                pcm = array.array("h", (round(32767 * 0.8 * x) for x in samples))
                if sys.byteorder != "little":
                    pcm.byteswap()
                wav.writeframes(pcm.tobytes())
                end = position + len(samples)
                labels.append(f"{position / rate:.2f}\t{end / rate:.2f}\t{passage} — {name}")
                wav.writeframes(bytes(rate // 4 * 2))
                position = end + rate // 4

    (folder / "zeroacid-ajr-native-rate-ab-labels.txt").write_text("\n".join(labels) + "\n")
    rows.extend(("", "Renders measured at 44,100 Hz; ADV resampled with FFmpeg.",
                 "High RMS measures the latter half of the resonance sweep.",
                 "880/220 measures the partial near cutoff relative to the fundamental in note 3.",
                 "Tail measures from gate release to the final sample above -60 dBFS.",
                 "The WAV uses the same fixed gain (0.8) for both versions.",
                 "Candidate at 22,050 Hz is sample-identical to the tagged reference in all three passages."))
    report = "\n".join(rows) + "\n"
    (folder / "zeroacid-ajr-native-rate-measurements.txt").write_text(report)
    print(report, end="")


if __name__ == "__main__":
    main(*map(Path, sys.argv[1:]))
