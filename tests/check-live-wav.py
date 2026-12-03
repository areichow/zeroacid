#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check the drum-only mute take against the SDL disk playback stream."""
import array
import math
import sys
import wave
from pathlib import Path

wav_path, pcm_path = map(Path, sys.argv[1:3])
channels = int(sys.argv[3]) if len(sys.argv) > 3 else 1
with wave.open(str(wav_path), "rb") as recording:
    assert (recording.getframerate(), recording.getsampwidth(), recording.getnchannels()) == (44100, 2, 1)
    frames = recording.getnframes()
    assert 2.0 < frames / 44100 < 5.5, frames
    pcm = recording.readframes(frames)
assert len(pcm) == 2 * frames
disk = array.array("h", pcm_path.read_bytes())
if channels == 2:
    assert disk[::2] == disk[1::2], "SDL stereo channels differ"
    disk = disk[::2]
else:
    assert channels == 1
assert pcm in disk.tobytes(), "Recording differs from the audio handed to SDL"
samples = array.array("h", pcm)
if sys.byteorder != "little":
    samples.byteswap()

def rms(values):
    return math.sqrt(sum(value * value for value in values) / len(values))

before = rms(samples[4410:44100])
after = rms(samples[-22050:])
assert before > 300 and after < before * 0.1, (before, after)
print(f"{frames / 44100:.3f} s, sample-exact with playback, drum RMS {before:.1f} → {after:.1f}")
