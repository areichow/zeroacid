#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check the installed PCM assets against the creator's source recordings."""
import hashlib
import struct
import wave
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = root / "samples/ajr_909"
installed = root / "third_party/schwung-9w9/samples"
expected = {
    "hh": "23097df5ebf5542f4248256ca7d5a7f6641bf19fd64ee5778fe349a9ed53ff5c",
    "ride": "fe6ee985b6b147364b5fae47058ded7df46af94a929d85a94958583431a5085a",
    "crash": "c2662be09a4778efb4ce1d642d08ba020e7a506a8672b90466b09cc6e75eca85",
}
def read_pcm(path):
    raw = path.read_bytes()
    assert raw[:4] == b"RIFF" and raw[8:12] == b"WAVE"
    chunks = {}
    offset = 12
    while offset + 8 <= len(raw):
        kind, size = struct.unpack_from("<4sI", raw, offset)
        offset += 8
        chunks[kind] = raw[offset:offset + size]
        offset += size + (size & 1)
    fmt, data = chunks[b"fmt "], chunks[b"data"]
    tag, channels, rate, _, align, bits = struct.unpack_from("<HHIIHH", fmt)
    assert tag == 1 or (tag == 0xfffe and fmt[24:40] == bytes.fromhex("0100000000001000800000aa00389b71"))
    assert align == channels * bits // 8 and len(data) % align == 0
    return channels, bits // 8, rate, len(data) // align, data


for name, digest in expected.items():
    original = source / f"ajr_{name}.wav"
    converted = installed / f"{name}.wav"
    assert hashlib.sha256(converted.read_bytes()).hexdigest() == digest, name
    channels, width, rate, frames, data = read_pcm(converted)
    with wave.open(str(original), "rb") as src:
        assert (src.getnchannels(), src.getsampwidth(), src.getframerate()) == (1, 2, 192000), name
        assert (channels, width, rate) == (1, 3, 44100), name
        assert abs(frames - round(src.getnframes() * 44100 / 192000)) <= 1, name
        assert any(data), name
print("9W9 CC0 WAV hashes, mono PCM format, sample rates, duration and signal verified")
