# Performance baseline collection

The workload matrix referred to in the redesign request was not supplied with this checkout. The repeatable workload below is a DSP and recording stress fixture, not a substitute for interactive application measurements. Save the missing matrix and scene when available, and report each case separately with duration, warm-up, sample rate, output device, build ID, recording and UI state. Do not compare desktop and Zero numbers as equivalent.

## DSP and sound fixtures

From the repository root, with the vendored dependencies present:

```sh
bash tests/check-drum-recording-stress.sh
bash tests/check-ajr.sh /tmp/zeroacid-ajr-baseline
sha256sum /tmp/zeroacid-ajr-baseline/*
```

The stress fixture uses 44.1 kHz, 256-frame blocks, 160 BPM, eight drum lanes on every step, two synth parts, per-step kit changes across eight kits, and master recording. It paces 1,400 blocks in real time and reports mean and maximum generate-plus-capture duration, blocks exceeding 5.805 ms, and process peak RSS. This is an offline engine fixture: exceeding a block budget is not an audio-device xrun, and its timing excludes the application's producer, UI and audio backend.

The audition reel is mono S16 at 44.1 kHz, fixed gain within each instrument group. Its labels file gives offsets for Juno saw, dirty analog saw, Juno PWM, stock LP and AJR LP resonance sweeps. It also includes stock oscillators and clap comparisons. The generator and probe are the reference fixture; retain the generated WAV and labels alongside build and compiler information when comparing revisions. The optional upstream filter comparison is documented in `tests/check-ajr.sh`.

## Process sampling

On the machine running ZeroAcid, start a reproducible workload, then sample its PID (choose a fresh output filename):

```sh
python3 tests/collect-process-baseline.py PID /tmp/zeroacid-threads.csv --seconds 30 --interval 1
```

The CSV records per-thread CPU percent of one core from `/proc` tick deltas and process RSS at each sample. Thread IDs and start ticks distinguish reused IDs; threads created or lost between samples can be missed. RSS is repeated per thread, not additive. Collect stdout/stderr separately and stop playback cleanly to obtain the application's `Audio queue missed ... engine frames` and, with `ZEROACID_DRAW_TIMING=1` set before launch, canvas draw statistics. Missing engine frames are not necessarily backend xruns. Capture backend xrun counters separately if the active backend exposes them; absence of a counter is unknown, not zero. Sampling itself has overhead.

For the Zero, copy the sampler to the device or run it from a checkout. Record `uname -a`, `dpkg-query -W zeroacid`, the executable hash, audio route and backend, and check for active tests first. Do not replace the installed build without recording the change. Repeat each workload and archive raw CSV and application logs. Lock wait/hold times, queue occupancy and render duration in the running app are not measured by this sampler; they require further instrumentation before those baseline fields can be reported.

## Latency method

Use a wired loopback and a timestamped input trigger whose electrical edge is captured simultaneously with the audio output by the same external recorder or oscilloscope. Measure edge to first resulting audio transient over many triggers, report median, p95, maximum, sample rate and routing, and subtract only independently measured interface delays. A software timestamp or nominal queue size is not end-to-end latency. Document cabling and levels and avoid feeding an amplified output into an incompatible input.

## Observations on 2026-12-04

Desktop x86-64, Linux 6.12.117, GCC 16.2.1, source `54c6962ac984d1bf32b1fd617282f8f543e4dd3d`: the stress fixture rendered 358,400 frames and made 86 kit changes; mean 0.240 ms, maximum 1.513 ms, zero blocks above 5.805 ms, peak RSS 7,108 KiB. This is one run, not a distribution across runs. AJR scene checks passed; the generated WAV SHA-256 was `657d6e1621fa7ab5fd2fc547da33de95b3c4641b2b1f3d6d1fd7db0ed5b86905` (floating point and compiler differences can change hashes).

Physical Zero: SSH identified aarch64 host `zero`, installed package `0.2.1-rev13`, and no running ZeroAcid or profiling process during inspection. No timed physical workload, thread samples, backend xruns, or loopback latency were collected. Those measurements remain pending; this installed package is not identified as the source revision above.
