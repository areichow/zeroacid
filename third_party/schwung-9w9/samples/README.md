# AJR 909 replacement samples

`hh.wav`, `ride.wav`, and `crash.wav` are derived from original recordings by
Aaron Reichow, supplied for ZeroAcid and dedicated by their creator under
[CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/).
The creator's dedication is included in `AJR-909-LICENSE.md`; the
[full CC0 legal code](https://creativecommons.org/publicdomain/zero/1.0/legalcode.en)
applies. The corresponding original recordings are in `samples/ajr_909/`.

The originals are mono 16-bit PCM at 192,000 Hz. The packaged copies are
resampled to mono 24-bit PCM at 44,100 Hz, with no gain adjustment, using
`bash tests/generate-9w9-samples.sh` (FFmpeg n9.0.2 for these outputs). The
upstream 9W9 loader does not convert WAV sample rates, so this conversion
preserves the intended playback speed at ZeroAcid's 44,100 Hz engine rate.

| Installed file | Source | SHA-256 of installed file |
| --- | --- | --- |
| `hh.wav` | `ajr_hh.wav` | `23097df5ebf5542f4248256ca7d5a7f6641bf19fd64ee5778fe349a9ed53ff5c` |
| `ride.wav` | `ajr_ride.wav` | `fe6ee985b6b147364b5fae47058ded7df46af94a929d85a94958583431a5085a` |
| `crash.wav` | `ajr_crash.wav` | `c2662be09a4778efb4ce1d642d08ba020e7a506a8672b90466b09cc6e75eca85` |

These replace the upstream 9W9/ER-99 WAVs; they are not derived from those
files. The 9W9 DSP still follows the pinned upstream sampled-metal path, but
the sound of its sampled voices intentionally differs from upstream defaults.
