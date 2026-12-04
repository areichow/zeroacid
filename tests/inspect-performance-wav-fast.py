#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Vectorized WAV inspection. Requires numpy; zero runs do not prove dropouts."""
import json
from pathlib import Path
import sys
import wave

import numpy as np

path = Path(sys.argv[1])
total = zeros = longest = run = clipped = peak = sum_squares = 0
with wave.open(str(path), 'rb') as wav:
    rate, channels, width, frames = wav.getframerate(), wav.getnchannels(), wav.getsampwidth(), wav.getnframes()
    if (rate, channels, width) != (44100, 1, 2):
        raise ValueError('expected 44.1 kHz mono 16-bit PCM')
    while data := wav.readframes(65536):
        samples = np.frombuffer(data, dtype='<i2').astype(np.int32)
        count = len(samples)
        total += count
        absolute = np.abs(samples)
        peak = max(peak, int(absolute.max()))
        clipped += int(np.count_nonzero(absolute >= 32767))
        sum_squares += int(np.sum(samples.astype(np.int64) ** 2))
        nonzero = np.flatnonzero(samples)
        zeros += count - len(nonzero)
        if len(nonzero):
            gap = int(np.max(np.diff(nonzero) - 1)) if len(nonzero) > 1 else 0
            longest = max(longest, run + int(nonzero[0]), gap)
            run = count - 1 - int(nonzero[-1])
            longest = max(longest, run)
        else:
            run += count
            longest = max(longest, run)
    if total != frames:
        raise ValueError(f'header declares {frames} frames but read {total}')
    print(json.dumps({'file': path.name, 'bytes': path.stat().st_size, 'sample_rate': rate,
                      'frames': frames, 'duration_seconds': round(frames / rate, 3),
                      'rms_s16': round((sum_squares / frames) ** 0.5, 2) if frames else 0,
                      'peak_s16': peak, 'clipped_samples': clipped, 'zero_samples': zeros,
                      'longest_zero_run_frames': longest,
                      'longest_zero_run_ms': round(longest * 1000 / rate, 3)}, indent=2))
