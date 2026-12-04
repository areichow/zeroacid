# Performance baseline

CPU percentages below are normalized so 100% is one fully occupied logical core; thread percentages can add to more than 100%. They are derived from `/proc` user + system CPU ticks, sampled about once per second. PSS/RSS are process values, not per-thread values. Waiting time is not CPU execution time. Data, thread stacks, and the deterministic scene are in [the physical result directory](performance-results/zero-20261204/).

## Physical Zero: stock release

On 2026-12-04 the device was a four-core Cortex-A53, 1 GHz maximum, Linux `6.18.39+rpt-rpi-v8`, `zeroacid 0.2.1-rev13`, `/usr/bin/zeroacid` SHA-256 `f181124f414874c502f922e90be9a555ea29dce49ae017c6c8ad7e9a896240be`. See [device metadata](performance-results/zero-20261204/device-info.txt) and the [per-thread window summary](performance-results/zero-20261204/thread-cpu-summary.json). The launcher was running and no ZeroAcid or other profiling test was active at inspection. The launcher was stopped while the app was run as a transient user unit with display, input, and audio access; the release executable was not replaced. PipeWire 1.4.2's PulseAudio compatibility server used default sink `alsa_output.platform-sound.stereo-fallback`. CPU governor was `ondemand`; CPU0 was usually at 1 GHz; long-run telemetry also sampled 800 MHz. Idle started at approximately 45°C; later idle samples were 50–54°C and playback was roughly 58–63.4°C, so temperature was not held constant between idle and playback. `vcgencmd get_throttled` returned `0x0` at checks; this is not continuous throttle monitoring.

The app initially read the user's enabled MIDI in/out and encoder settings despite `XDG_CONFIG_HOME` isolation. That stopped-transport capture is labeled configured idle. The controlled runs used a disposable `HOME` and factory settings: MIDI in/out, USB audio, and encoder disabled. A blank data home was used for idle and the fixed 160 BPM [busy scene](performance-results/zero-20261204/baseline-busy.adv) for playback. It has two bass parts, all eight drum lanes on all steps, accent, and 16 per-step kit automation points. The recording was written to disposable data. A virtual evdev keyboard provided input through the normal application input path; this is injected input, not physical keyboard timing. The driver process was sampled separately.

| Case | Condition and samples | Main / producer / callback CPU (% one core) | App RSS / PSS | Audio queue result |
| --- | --- | --- | --- | --- |
| A | Launcher, app closed; 1 × 60 s before testing plus 2 × 60 s after launcher restart | launcher main 2.2–2.4%; all launcher threads 3.3–3.5%; PipeWire and pulse main 0.03% and 0.02% | launcher sampled RSS 25,160–27,872 KiB; PSS unavailable | no app stream |
| Configured idle | 303A Params, stopped, existing MIDI and encoder enabled; 3 × 60 s | main 92.5–92.7%; render worker 1.6%; external I/O 0.5% | RSS 10,976 KiB; PSS 8,077 KiB snapshot | closed |
| B | 303A Params, stopped, factory MIDI/encoder off, recording off; 3 × 60 s | main 92.3–92.5%; LVGL render 1.6%; external I/O 0.5%; playback worker ~0% | RSS 11,096 KiB; PSS 8,140 KiB snapshot | closed |
| C | MIDI armed/live notes | Deferred at owner's request; no verified MIDI source | — | — |
| D | 303A Params, bass A audible; bass B and drum lanes muted; 3 × 60 s | main 91.9–92.7%; producer 6.1%; callback 3.0–3.2% | RSS 14,116 KiB / PSS 10,567 KiB snapshot | combined D/E session reported 512 missing frames; debugger pauses between D and E confound attribution |
| E | Busy scene, 303A Params; 3 × 60 s | main 82.7–83.2%; producer 26.5%; callback 3.1–3.3% | sampled RSS 13,736–13,752 KiB; PSS unavailable | same combined 512-frame counter |
| E | Same busy scene, Waveform page; 3 × 60 s | main 82.7–82.9%; producer 26.4–26.6%; callback 3.1–3.2% | sampled RSS 13,736 KiB; PSS unavailable | same combined counter |
| F | Busy scene, card navigation and edits, recording off; 3 × 60 s | main 82.7–82.9%; producer 26.3–26.4%; callback 3.2% | sampled RSS 14,100 KiB / PSS 10,548 KiB snapshot | 512 missing frames over full session; timing within session unavailable |
| G, tmpfs | Busy interaction plus WAV recording to RAM-backed `/tmp`; 10 × 60 s | main 82.5–83.0%; producer 26.4–26.5%; callback 3.2–3.3%; recorder 0.63–0.65% | sampled RSS 11,144–14,412 KiB; PSS 7,530–10,809 KiB | 0 missing frames over the full session |
| G, ext4 | Same scene, injected interaction and recording on `/dev/mmcblk0p2` ext4; 10 × 60 s | main 82.6–83.1%; producer 26.4–26.5%; callback 3.2–3.3%; recorder 0.75–0.77% | sampled RSS 13,316–14,052 KiB; PSS 9,764–10,502 KiB | 2,304 missing frames over full session; location in session unknown |

All intervals followed at least 15 seconds of warm-up; the first A capture used a launcher already running for hours, and the two repeats followed a restart. Each 3-minute CPU capture contains three successive 60-second windows, not three independent restarts. F uses Alt+M, Alt+L, D, Z, one chord every 0.5 s; it starts and ends on the same card. A standalone 60-second sample of the input driver averaged 0.13% of one core. Playback samples include the default PulseAudio stream and PipeWire audio services: in E the PipeWire data-loop used ~4.2% and pipewire-pulse used ~6.8–7.2% across its main and data-loop threads. These are separate processes and must not be added to the app's threads twice.

F's 60-second context-switch snapshots give main thread ~163 voluntary and ~232 involuntary switches/s, producer ~239 and ~56/s, callback ~192 and ~17/s. Context switches are not equivalent to wakeups. In D, muting suppresses note triggers and oscillator processing for the muted synth, but the engine still clocks its delay and calls the drum render/effects path. Thus D is not an isolated one-engine render.

The stock idle main thread was caught in `lv_delay_ms` or its clock read in five debugger snapshots, called from `Application::run`; the other threads were identified as LVGL rendering, external I/O, playback producer, and PulseAudio callback in [idle](performance-results/zero-20261204/configured-idle-gdb.txt) and [playback](performance-results/zero-20261204/D-playback-gdb.txt) stacks. LVGL's fallback `lv_delay_ms` busy-waits; the embedded app does not register a sleep callback. Debugger snapshots were outside measured windows. The controlled sleep-callback comparison below tests that cause directly.

## Audio, timing and latency

The stock playback log reports engine 44,100 Hz S16 mono, PulseAudio stream 44,100 Hz S32 mono, internal period 384 frames (8.71 ms), `tlength=1536` bytes (384 S32 mono frames, 8.71 ms), `prebuf=1028` bytes (257 frames, 5.83 ms), and `minreq=512` bytes (128 frames, 2.90 ms). The hardware reported 48,000 Hz stereo, 1,024-frame period (21.33 ms), 32,768-frame buffer capacity (682.67 ms), and one observed 196-frame delay (4.08 ms). These describe different layers and cannot simply be added into a measured end-to-end latency. Software event-to-render timing was not instrumented in this run. The app producer targets 2,048 engine frames (46.44 ms); the traced run observed 1,536–2,048 pre-callback frames (34.83–46.44 ms). No physical trigger-to-analog-onset measurement was made. It requires a MIDI or physical trigger source, audio output cable, and a recorder or oscilloscope capturing both trigger edge and audio onset on the same clock; the owner deferred MIDI setup.

Audio queue missing frames are application starvation counters and do not establish backend xruns. An independent backend xrun counter was not available in this capture. The 512-frame F count is real over the whole session, but cannot be localized to startup, steady state, or shutdown without finer instrumentation. Do not treat it as a p99 deadline measurement.

## Reproduction

Generate the fixed scene in a disposable directory, never in existing user data:

```sh
mkdir -p /tmp/zeroacid-scene
XDG_DATA_HOME=/tmp/zeroacid-scene bash tests/make-performance-scene.sh
sha256sum /tmp/zeroacid-scene/zeroacid/baseline-busy.adv
```

Expected scene SHA-256 on this checkout: `19ec782a81e41fe1be022c55e97cd10ebf9b506c4aa3f5d427bcfc1fe700966e`. On the Zero, inspect active tests and the installed build first. Stop APPLaunch only for the test and restore it afterwards. Start `tests/zero-key-driver.py` as root before the app so its virtual input device is discovered. Run the installed executable in the `rev` user session with `HOME`, `XDG_DATA_HOME`, and `XDG_CONFIG_HOME` pointing to disposable directories; place the scene in `$XDG_DATA_HOME/zeroacid/` and write `baseline-busy` without a newline to its `current` file. Use `space` to play, `2` through `0` to mute/unmute B and the drum lanes, and `cycle 195` for the F schedule. `leftctrl+r` toggles master recording. The test driver takes one command per line and requires `python3-evdev` and `/dev/uinput` access. The scope timings and CPU samples include scheduling delays and measurement overhead. Save and verify a recording before cleanup.

After 15 seconds warm-up, on the device (substitute the actual process IDs and fresh filenames):

```sh
python3 tests/collect-process-baseline.py APP_PID /tmp/app.csv --seconds 180 --interval 1
python3 tests/collect-process-baseline.py PIPEWIRE_PID /tmp/pipewire.csv --seconds 180 --interval 1
python3 tests/collect-process-baseline.py PULSE_PID /tmp/pulse.csv --seconds 180 --interval 1
python3 tests/collect-zero-telemetry.py APP_PID /tmp/telemetry.csv --seconds 180 --interval 10
python3 tests/summarize-process-baseline.py /tmp/app.csv --window 60
```

Run samplers concurrently, not sequentially. The sampler's CPU percent is based on thread tick deltas over monotonic elapsed time; short-lived threads can be missed. PSS/RSS are repeated per thread in telemetry, not additive. The summary weights intervals that cross a window boundary by overlap. Sample intervals are approximate and the reported extrema are only sampled observations.

## Desktop offline fixtures

| Fixture | Environment and result |
| --- | --- |
| Engine + recorder stress | x86-64 Linux 6.12.117, GCC 16.2.1, source `54c6962ac984d1bf32b1fd617282f8f543e4dd3d`: 358,400 frames, 86 kit changes, mean 0.240 ms, maximum 1.513 ms, 0 blocks over 5.805 ms, peak RSS 7,108 KiB; one run. This is an offline fixture, not an audio-device xrun test. |
| AJR reference | `bash tests/check-ajr.sh /tmp/zeroacid-ajr-baseline` produces mono S16 44.1 kHz matched-gain Juno, analog and LP comparison reel and offsets. Observed WAV SHA-256 `657d6e1621fa7ab5fd2fc547da33de95b3c4641b2b1f3d6d1fd7db0ed5b86905`; compiler/floating-point differences can change it. |

Run `bash tests/check-drum-recording-stress.sh` for the desktop fixture and `bash tests/check-ajr.sh /tmp/zeroacid-ajr-baseline` for the sound fixture. See the scripts for compiler and optional upstream reference arguments.

A concrete device setup matching this run (the temporary directory must be new; inspect and preserve any existing device data first):

```sh
ssh rev@zero 'mkdir -p /tmp/zeroacid-baseline/data/zeroacid /tmp/zeroacid-baseline/home /tmp/zeroacid-baseline/config'
ssh rev@zero 'cat > /tmp/zeroacid-baseline/data/zeroacid/baseline-busy.adv' < docs/performance-results/zero-20261204/baseline-busy.adv
ssh rev@zero 'printf baseline-busy > /tmp/zeroacid-baseline/data/zeroacid/current'
ssh rev@zero 'cat > /tmp/zeroacid-baseline/sampler.py' < tests/collect-process-baseline.py
ssh rev@zero 'cat > /tmp/zeroacid-baseline/telemetry.py' < tests/collect-zero-telemetry.py
ssh root@zero 'cat > /tmp/zeroacid-baseline/key-driver.py' < tests/zero-key-driver.py
ssh rev@zero 'systemctl --user stop APPLaunch.service'
# Run this in its own terminal and wait for "ready"; leave it running.
ssh -tt root@zero 'python3 -u /tmp/zeroacid-baseline/key-driver.py'
# In another terminal, after the keyboard is ready:
ssh rev@zero 'systemd-run --user --unit=zeroacid-baseline --setenv=HOME=/tmp/zeroacid-baseline/home --setenv=XDG_DATA_HOME=/tmp/zeroacid-baseline/data --setenv=XDG_CONFIG_HOME=/tmp/zeroacid-baseline/config /usr/bin/zeroacid'
ssh rev@zero 'pgrep -a -x zeroacid; pgrep -a -x pipewire; pgrep -a -x pipewire-pulse'
```

Use the identified PID values in the concurrent sampler commands above. In the driver terminal send `space`, then `cycle 195` for F after the scene starts. Start the three app/audio 180-second samplers after 15 seconds; leave sufficient extra cycle time to cover SSH setup. For G, send `leftctrl+r` after playback starts and run `cycle 660`; after at least 15 seconds start the samplers with `--seconds 600` and telemetry with `--seconds 600 --interval 10`. Stop recording with `leftctrl+r`, then stop playback with `space`, and quit with `leftctrl+q` once the driver finishes. Inspect the WAV with `python3 tests/inspect-performance-wav.py FILE`, preserve the desired output, close the driver, and restore the launcher with `ssh rev@zero 'systemctl --user start APPLaunch.service'`. Never interpret a zero run in musical PCM alone as proof of a dropout.

The opt-in tracing build is created separately; it is not the installed release:

```sh
PATH="$PWD/.cache/cross-bin:$PATH" cmake --preset cp0-cross -B build/cp0-perf \
  -DCMAKE_CXX_FLAGS=-DZEROACID_PERF_TRACE \
  -DFETCHCONTENT_SOURCE_DIR_FMT="$PWD/.cache/fmt-src" \
  -DFETCHCONTENT_SOURCE_DIR_LVGL="$PWD/.cache/linux-x86_64-deps/lvgl-src" \
  -DFETCHCONTENT_SOURCE_DIR_MINIAUDIO="$PWD/.cache/miniaudio-src"
PATH="$PWD/.cache/cross-bin:$PATH" cmake --build build/cp0-perf --config Release --target zeroacid
sha256sum build/cp0-perf/Release/zeroacid
```

These local dependency paths reflect this workstation's populated cache. The tracing build logs per-thread statistics on thread exit. It stores the first 32,768 observations per metric; `count` and `stored` reveal truncation, percentiles are of stored observations, and min/max cover all observations. Times are wall durations, not CPU time. Draw duration includes its lock wait, producer fill can contain zero or multiple render blocks, queue depth is sampled before each callback, and recorder depth is measured after adding the incoming block. Clock calls and per-thread sample buffers change overhead and memory. Never compare its absolute CPU or tail timing to stock without a matched run.

The RAM-backed recording lasted 659.667 s and contained 29,091,328 frames. Its header and complete payload passed inspection, with no clipped samples and a longest all-zero run of one sample; the queue logged zero missing frames over that entire playback session. These observations do not prove analog output had no dropouts. The file was intentionally on tmpfs and does not test flash-write behavior.

The ext4 recording was 659.725 s / 29,093,888 frames, with a valid complete header and payload, no clipped samples and a longest zero run of 768 frames (17.415 ms). The stock app reported 2,304 missing engine frames over the session (52.24 ms at 44.1 kHz). This is an observed application-queue starvation failure, though its timing and cause are not located by the stock counter. A finalized file indicates the recorder did not report an overflow; stock does not expose a separate numeric overflow counter. A short WAV-scanner validation overlapped the first sample interval; the remaining intervals were free of that test. The test file remains at `/home/rev/zeroacid-perf-20261204-HxqdxA/zeroacid/recordings/zeroacid-baseline-G-ext4.wav`.

## Instrumented timing (separate build)

Tracing binary SHA-256 `1fd84b15fa0a82d3f36399b7865cffa13694db5c03d52363238053e181225e1d`, same scene, ext4 recording, input schedule and route, about 105 seconds of playback. See [tracing log](performance-results/zero-20261204/traced-app.log), [trace metrics JSON](performance-results/zero-20261204/trace-metrics.json), and [CPU samples](performance-results/zero-20261204/trace-input.csv). The 256-frame block period is 5.805 ms; this is a throughput budget, not a claim that every block longer than that causes a dropout.

| Wall-time metric | Count | p50 | p95 | p99 | max |
| --- | ---: | ---: | ---: | ---: | ---: |
| DSP render block | 18,088 | 1.115 ms | 3.826 ms | 4.121 ms | 9.428 ms |
| Producer fill invocation | 25,077 | 0 ms | 4.058 ms | 7.831 ms | 46.429 ms |
| UI draw including lock wait | 3,184 | 0.430 ms | 0.555 ms | 0.631 ms | 2.512 ms |
| Main-thread engine lock wait | 23,626 | 0 ms | 2.775 ms | 6.508 ms | 42.164 ms |
| Main-thread engine lock hold | 23,626 | 0 ms | 0.432 ms | 0.498 ms | 2.494 ms |
| Audio callback | 9,040 | 0.006 ms | 0.008 ms | 0.012 ms | 0.042 ms |

The producer's try-lock failed 53 times. The callback observed 1,536–2,048 queued frames (p50/p95/p99 2,048), zero missing frames in 9,040 callbacks, and recorder backlog 512 frames at p50/p95/p99, maximum 1,536 frames; no recorder overflow was observed. The traced run therefore did not reproduce the stock ext4 missing frames; it cannot explain their cause. Min/max and quantiles are from the separate instrumented process and include its startup and shutdown. UI lock wait measures wall time, not CPU consumption.

## Causal comparison and tracing overhead

Two local cross-built, uninstrumented binaries from source `54c6962` used the same fixed scene, 303A Params page, stopped transport, disabled peripherals and route. After 15 seconds warm-up, a 60-second idle sample showed the source-stock main thread at **93.249%** of one core and the [sleep-callback variant](performance-results/zero-20261204/sleep-callback.patch) at **4.049%**, a decrease of 89.200 percentage points. Their other thread totals were ~2.08% and ~2.95%, respectively. The variant registers `std::this_thread::sleep_for` as LVGL's delay callback; it is a test binary, not a shipped optimization. The stock comparison binary SHA-256 is `921508d6b3d2c5d36eb4d7a5f0042e49d157ee4e0cc3eb7e429b898a6df73050` and the variant SHA-256 is `c392bafaa299fd39fd8db970f9c0d8f236c3c517a5a3f32dbab718df3ff00396`. [Stock samples](performance-results/zero-20261204/match-stock-idle.csv) and [sleep samples](performance-results/zero-20261204/match-sleep-idle.csv) are separate from the installed release. Temperatures differed: stock 58.5–60.1°C versus sleep 54.8–57.5°C; CPU0 clock was 1 GHz for stock and 600 MHz–1 GHz for sleep. This is one run of each, not proof of playback or UI correctness under the variant.

For tracing overhead, a matched 60-second ext4 busy-recording and input interval on source-stock had main 82.933%, producer 26.550%, callback 3.233%, recorder 0.752%, RSS 14,224 KiB and PSS 10,700 KiB. The traced build had main 83.333%, producer 26.600%, callback 3.284%, recorder 0.752%, RSS 22,380 KiB and PSS 18,840 KiB. These single windows imply +0.400 and +0.050 percentage points for main and producer and +8,156 KiB RSS; they are not a statistical bound on overhead. The traced build also includes the later opt-in source instrumentation, while source-stock predates it.

For a reproducible causal variant in a clean checkout, build the normal source first and save the binary, apply the committed patch, rebuild and copy the variant, then reverse the patch. Do not run this with unrelated edits to `src/app/app.cpp`:

```sh
PATH="$PWD/.cache/cross-bin:$PATH" cmake --build build/cp0-cross --config Release --target zeroacid
cp build/cp0-cross/Release/zeroacid /tmp/zeroacid-source-stock
git apply --unidiff-zero --check docs/performance-results/zero-20261204/sleep-callback.patch
git apply --unidiff-zero docs/performance-results/zero-20261204/sleep-callback.patch
PATH="$PWD/.cache/cross-bin:$PATH" cmake --build build/cp0-cross --config Release --target zeroacid
cp build/cp0-cross/Release/zeroacid /tmp/zeroacid-sleep-variant
git apply --unidiff-zero -R docs/performance-results/zero-20261204/sleep-callback.patch
sha256sum /tmp/zeroacid-source-stock /tmp/zeroacid-sleep-variant
```

The exact hashes above identify the tested binaries; a rebuild from a later source revision or toolchain will differ. The next change justified by the evidence is to test a proper sleeping delay callback on the device, including playback, UI responsiveness and audio deadlines; keep that optimization separate from this baseline.

At idle the main thread consumed the most CPU, predominantly in the busy-waiting LVGL delay. During busy playback it remained the largest app thread, while the DSP producer was the next largest at about 26.5% of one core. The ext4 busy recording did miss 2,304 application PCM frames; the instrumented repeat did not reproduce that loss, so its cause remains open. Test a sleeping delay callback first, then rerun the busy recording and measure whether contention and missing frames change.

## LVGL sleeping delay qualification, 2026-12-04

This section records a later experiment; the original baseline above remains the historical reference. The Zero was rebooted before this experiment. The matched control was source `cb11cbe`, the candidate `d2d9c9f`; both were uninstrumented ARM64 Release builds from the same local cross toolchain. SHA-256: control `921508d6b3d2c5d36eb4d7a5f0042e49d157ee4e0cc3eb7e429b898a6df73050`, candidate `6ed8956f2742b9307774ea83c51372a01e2f171baca7eac30aa3ac65949244a1`. Neither ELF has a GNU build ID; these hashes identify the binaries. The installed rev13 executable retained its original hash. The governor was `ondemand`; the route and scene were the same as above. See [raw samples, logs and screenshots](performance-results/zero-sleep-20261204/). CPU percentages are one-core normalized; total is the sum of sampled threads.

| Case | Control main / total | Candidate main / total | Other observations |
| --- | --- | --- | --- |
| B, three independent 60 s captures each | 92.89–93.27% / 94.95–95.36% | 4.08–4.17% / 7.03–7.20% | Target passes: even the smallest cross-run reduction is 88.72 percentage points. Each followed 15 s warm-up. |
| E, 60 s each | 83.04% / 115.15% | 3.52% / 35.76% | Producer 26.61% / 26.83%; callback 3.14% / 3.10%; both sessions reported 0 missing engine frames. |
| F, 60 s each | 82.26% / 114.56% | 3.47% / 36.10% | Producer 26.83% / 27.00%; callback 3.14% / 3.25%; both sessions reported 0 missing frames. |
| G, candidate, 600 s | — | 3.45% / 36.81% | Producer 26.97%, callback 3.26%, recorder 0.76%; 0 missing frames over the full playback session. |

The initial B order was before1, after1, after2, before2, before3, after3. Candidate after2 is excluded: its log shows playback starting near the end of the interval. A fourth candidate capture replaced it after the other cases; this replacement was not alternated with a fresh control. Endpoint temperatures for the original B trials ranged 41.3–48.3°C and observed CPU0 clock 700–1000 MHz; see `environment.txt` for individual endpoints and the replacement. G telemetry sampled 54.8–58.0°C and 700–1000 MHz, with RSS 14,264 KiB and PSS 10,186–10,187 KiB. `vcgencmd get_throttled` was `0x0` after G, not continuous monitoring.

E playback ran 15:51:04–15:52:32 for control and 15:52:48–15:54:14 for candidate; the 60 s windows were 15:51:27–15:52:27 and 15:53:10–15:54:10 local time. The stock counter covers each whole session and cannot distinguish startup, steady playback, and shutdown. F used the baseline injected schedule for 95 s, including 15 s warm-up and a 60 s sample. Candidate screenshots after F show 303A Params, cutoff 800 Hz, and help; a separate two-second held D changed cutoff from 800 to 2500 Hz, demonstrating repeat. Transport start and stop and Ctrl+Q quit followed by relaunch worked. The screenshots do not prove every scheduled event was received, and software input-to-update latency was not measured. Thus a complete no-regression claim for input is still pending.

G recorded to ext4 under `/home/rev/zeroacid-qualify-20261204/data/zeroacid/recordings/zeroacid-1796421544.wav` while the driver ran `cycle 640`; the timed CPU window was 15:59:28–16:09:29. Inspection occurred after recording stopped. The finalized WAV contained 28,205,056 frames (639.57 s), no clipped samples and a longest zero run of one sample; see [WAV inspection](performance-results/zero-sleep-20261204/G-wav.json). The application reported no recording failure and its queue reported zero missing frames. Backend xruns remain unavailable independently. This single candidate run cannot explain the earlier ext4 loss. The launcher was restored and the installed executable verified unchanged.

Reproduce the builds with the cross-build commands in the causal comparison above, using the respective commits in clean checkouts. On this workstation the candidate was built with `PATH="$PWD/.cache/cross-bin:$PATH" cmake --build build/cp0-cross --config Release --target zeroacid`; desktop was built with `cmake --build build/linux-x86-64 --config Release --target zeroacid`. Copy the two binaries to separate temporary device paths and use the isolated-home setup and sampler commands in **Reproduction** above. For B, launch a fresh transient user unit for each capture, wait 15 seconds, run `python3 tests/collect-process-baseline.py PID OUTPUT --seconds 60 --interval 1`, stop the unit, and inspect its journal for unexpected playback. For E and F, start playback with the virtual keyboard, wait 15 seconds, sample for 60 seconds, then stop playback and save the journal; for F issue `cycle 95` immediately after play. For G, use a disposable ext4 data home, play, toggle recording with `leftctrl+r`, run `cycle 640`, collect 600 seconds after warm-up, stop recording then playback, and inspect the finalized WAV with `python3 tests/inspect-performance-wav-fast.py FILE`. Use the same driver and environment described above; restore APPLaunch afterward.

The idle CPU target passed and neither E nor F showed application queue starvation in these individual matched sessions. The G recording reported zero missing frames. The input evidence supports basic functionality and repeat, but does not establish that every scheduled input was received or quantify responsiveness. Complete that verification before treating the candidate as fully qualified for release.
