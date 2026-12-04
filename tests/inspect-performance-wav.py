#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Inspect a finalized ZeroAcid WAV; zero runs are not proof of dropouts."""
import argparse
import array
import json
from pathlib import Path
import sys
import wave

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('wav')
args = parser.parse_args()
path = Path(args.wav)
with wave.open(str(path), 'rb') as wav:
    rate, channels, width, frames = wav.getframerate(), wav.getnchannels(), wav.getsampwidth(), wav.getnframes()
    if (rate, channels, width) != (44100, 1, 2):
        raise ValueError('expected 44.1 kHz mono 16-bit PCM')
    count = zeros = longest = run = clipped = peak = 0
    sum_squares = 0
    while True:
        data = wav.readframes(65536)
        if not data:
            break
        if len(data) % 2:
            raise ValueError('partial sample')
        samples = array.array('h')
        samples.frombytes(data)
        if sys.byteorder != 'little':
            samples.byteswap()
        for sample in samples:
            count += 1
            peak = max(peak, abs(sample))
            sum_squares += sample * sample
            clipped += abs(sample) >= 32767
            if sample == 0:
                zeros += 1
                run += 1
                longest = max(longest, run)
            else:
                run = 0
    if count != frames:
        raise ValueError(f'header declares {frames} frames but read {count}')
    print(json.dumps({'file': path.name, 'bytes': path.stat().st_size, 'sample_rate': rate,
                      'frames': frames, 'duration_seconds': round(frames / rate, 3),
                      'rms_s16': round((sum_squares / count) ** 0.5, 2) if count else 0,
                      'peak_s16': peak, 'clipped_samples': clipped, 'zero_samples': zeros,
                      'longest_zero_run_frames': longest,
                      'longest_zero_run_ms': round(longest * 1000 / rate, 3)}, indent=2))
