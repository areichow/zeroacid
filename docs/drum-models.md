# Drum models and audition

ZeroAcid synthesizes all drum voices at the engine rate of 44,100 Hz.
Private drum reference recordings are absent from the app and package.
9W9 uses Aaron Reichow’s CC0 hi-hat, ride and crash recordings. Kit selection preserves drum steps, shared
accents, mutes, effects and MIDI channel/note assignments.

## Keyboard audition

Load a beat and press **Space**. From 303A Params, press **Fn+M** four
times to reach Drums, then **Alt+M** for Drum Settings. On a fresh visit,
press **Fn+C** five times to focus **KIT**. **Fn+F** and **Fn+X** step
forward and backward through **808, 909, 606, 808 Early, CR-78, 6W6, 8W8, 9W9**.

Starting on 606, six **Fn+F** presses land on 808, then one more lands
on 909. Another three **Fn+F** presses from 909 land on CR-78. The
intermediate stops are the saved kit order. **Alt+L** returns to the drum
grid. Use **Fn+Z/C** left and right, **Fn+F/X** up and down, and **Enter**
to toggle hits. Try güiro on steps 1 and 9, low bongo on 4 and 12, high
bongo on 6 and 14, and tambourine on 8 and 16. **W** accents the selected
step. **Esc** opens contextual help, **Ctrl+R** records the master while
playing, and **Ctrl+S** saves the scene.

| CR-78 lane | Grid | Mute key | Factory MIDI note |
|---:|---|---:|---:|
| 1 Kick | KICK | 3 | 36 |
| 2 Snare | SNARE | 4 | 38 |
| 3 Closed Hat | CH | 5 | 42 |
| 4 Cymbal | CYM | 6 | 46 |
| 5 Low Bongo | LB | 7 | 47 |
| 6 High Bongo | HB | 8 | 50 |
| 7 Güiro | GUI | 9 | 37 |
| 8 Tambourine | TAM | 0 | 39 |

MIDI defaults to channel 10 and follows the lane assignments even
when a kit changes. The Setup rows show the active CR-78 names.
Kit selection is available locally and through drum automation.
The MIDI implementation has no drum-kit select message. The CR-78
kit omits the reference set's separate conga, cowbell, rim shot and
extra hi-hat variants. Accent extends the güiro scrape; the regular
hit follows the short take. The 606's historical clap lane stays silent
and its Rim lane plays cymbal. The 808 Early clap stays distinct.

## Measurement and tuning notes

The 337 reference headers report mono PCM at 44.1 kHz. The 189 909
files are 16-bit. The 606, 808 and CR-78 files are 24-bit. A hash of
each WAV's audio chunk found no exact duplicates. Several 606 numbered
kick and tom takes gave near-identical measurements, so take 03
represents the numbered series. The `_OD` takes are explicitly
processed. CR-78 combinations such as `Kick_Cowbell`, `Kick_Hat`,
`Hat_Bongo` and `Snare_Cymbal` were excluded from isolated calibration.
The measurements describe these particular reference takes.

The probe renders the actual master signal with drum effects bypassed.
It renders isolated normal and accent hits from a fresh engine and the
same two-bar trigger sequence at 120 BPM for each kit. The comparison
reel aligns the first sample above 3.5% of each hit's peak. Tail values
use the last 10 ms block whose RMS is within 20 dB of the loudest block.
Pitch figures are approximate dominant bands in the first 35 ms and
50–160 ms windows. For very short or noise-dominated hits these are
descriptors, not reliable estimates of the perceived pitch.

| Kit | Reference evidence | Model change |
|---|---|---|
| 606 | The original MiniAcid voice, carried to 44.1 kHz in ZeroAcid revision `3784740`. | Restored to that implementation. |
| 808 | The original MiniAcid voice, carried to 44.1 kHz in ZeroAcid revision `3784740`. | Restored to that implementation. 808 Early retains all eight revision-10 voices, including its distinct clap. |
| 909 | The Mid Tone/Mid Attack kick measured ~116 Hz attack and 54 Hz body at Mid Decay. At fixed Mid Tuning/Mid Tone, reference snare Min/Mid/Max Snap tails were ~60/90/100 ms. The matched Mid Snap accent had a stronger peak and similar body pitch. | The kick now measures about 118/56 Hz. The snare emphasizes a lower descending body with a separate longer noise envelope. Mid-tuned toms sweep down instead of sounding as static tones. Open/closed hat changes extend the bright component and tighten the choke. Rim has a short bipolar attack and the clap's impulses have more body. |
| CR-78 | `Kick1–3` landed near 60–62 Hz, `Guiro_Short` lasted ~170 ms and the long versions ~550 ms. The bongos had very short, distinct ringing bodies. `Tamb1–4` showed different jingle lengths. | Damped pitched modes and shaped noise. Successive uneven scrape impulses distinguish the güiro. Tambourine uses inharmonic modes and three staggered impacts. The kit uses the short güiro as its normal hit and a longer accented variation. |

A 23 ms Hann-windowed attack compared the spectral centroids of the
metallic sounds. The 606 closed hat moved from 14.1 to 8.2 kHz
(reference 8.0 kHz). The 808 open hat moved from 11.8 to 7.0 kHz
(reference 8.0 kHz). The 909 open hat moved from 11.7 to 7.4 kHz
(reference 7.2 kHz). These are summary measures. The 606 cymbal still
has stronger low metallic peaks than its reference, and the CR-78
tambourine's tail is brighter than `Tamb2`. The reels are the listening
check for those remaining differences.

The reel keeps previous and revised synth gains, matches each reference
voice once to the revised normal peak and retains that gain for matched
909 accents. The synth-only reel uses the same gain for all kits.

Kit changes use preallocated placement storage and a short, decaying
handoff from the preceding drum sample. Muted voices advance to prevent
old tails from restarting. A gentle drum-bus knee reduces simultaneous
hit peaks for 909, 808 Early and CR-78. The restored 606 and 808 bypass
that later knee to match the original master gain. Consequently the extreme
all-lanes-accented stress pattern clips substantially more on those kits.

## Regenerate both reels

From the repository root, pass your reference directory to the assembly
script. The baseline source revision is `3784740`. The shareable
synth-only WAV and the private reference-containing WAV are separate files.

```sh
mkdir -p /tmp/za-drum-base
git archive 3784740 third_party/miniacid | tar -x -C /tmp/za-drum-base
bash tests/render-drums.sh /tmp/za-drums-prev /tmp/za-drum-base/third_party/miniacid
bash tests/render-drums.sh /tmp/za-drums-new
python3 tests/make-drum-reels.py /tmp/za-drums-new /tmp/za-drum-reels \
  --baseline /tmp/za-drums-prev --samples .local/samples
```

Keep `drum-local-review.wav` local. The synth-only reel can also be
generated without references by omitting `--baseline` and `--samples`.

For a pre-master regression capture of the revision-10 909, CR-78 and
808 Early voices, run `bash tests/render-drum-dry.sh OUTPUT_DIRECTORY`.
It writes mono 44,100 Hz native-endian float32 files for normal and
accented isolated hits and a two-bar groove. The harness constructs a
fresh kit for each file, seeds the C random generator with 78, advances
all eight voices in lane order, and applies no master effects or gain.
The groove uses the same trigger pattern and sample-accurate step times
as `drum-audition.cpp`. For a neutral-effects master capture, compile
`drum-audition.cpp` without `MINIACID_PERF_TEST_DISABLE_DRUM_FX`; the
existing `render-drums.sh` captures the effects-bypassed master instead.

Run `bash tests/compare-restored-drums.sh` in a checkout containing revisions
`3784740` and `d14fa9c` to compare normal and accented hits and grooves
at the effects-bypassed and default master outputs against both baselines.

## 6W6 integration

6W6 by A Thousand Details - https://github.com/athousanddetails/schwung-6W6

ZeroAcid uses a modified port of the pinned upstream core, not the original
product, and is not endorsed by A Thousand Details. The eight lanes map to
kick, snare, closed hat, open hat, low tom, high tom, cymbal and clap. The
sequencer sends velocity 100 for an ordinary hit and 127 for an accent; incoming
MIDI retains its velocity. The upstream factory settings run before the normal
ZeroAcid drum effects and bus mixer, without an additional adapter gain.

The core is allocated on engine creation, not on kit switches. On the desktop
compiler used for development its core state occupies 398,224 bytes, excluding
allocator overhead. These are desktop results, not a measurement on the Zero.
Run `bash tests/compare-schwung-6w6.sh .local/schwung-6W6` for a sample-level
comparison against the independently compiled pinned core, and
`bash tests/check-schwung-6w6-mutes.sh` for the mute-tail regression.

## 8W8 integration

8W8 by A Thousand Details - https://github.com/athousanddetails/schwung-8W8

ZeroAcid uses a modified port of the pinned upstream core, not the original
product, and is not endorsed by A Thousand Details. Its eight lanes are kick,
snare, closed hat, open hat, mid tom, high tom, rim and clap. The upstream low
tom, three congas, claves, maracas, cowbell and cymbal are not reachable through
the eight-lane sequencer or its MIDI assignments. Its preallocated core state
occupies 385,512 bytes on the development desktop, excluding allocator
overhead; no physical Zero memory measurement has been made. Sequencer velocities are 100
and 127 for normal and accented hits; MIDI velocity is retained. The factory
core runs before the ZeroAcid effects and bus mixer without adapter gain.

Run `bash tests/compare-schwung-8w8.sh .local/schwung-8W8` for the dry
comparison and `bash tests/check-schwung-8w8-mutes.sh` for mute behavior.

## 9W9 integration

9W9 by A Thousand Details - https://github.com/athousanddetails/schwung-9W9

ZeroAcid uses a modified port of the pinned upstream core, not the original
product, and is not endorsed by A Thousand Details. The mapped voices are
kick, snare, closed hat, open hat, mid tom, high tom, rim and clap. Upstream
low tom, ride and crash are not reachable through the eight-lane sequencer or
its MIDI assignments. The hats play the CC0 replacement recordings through the upstream sampled-metal path. Ordinary
and accented sequencer velocities are 100 and 127; incoming MIDI retains its
velocity. The factory core runs before ZeroAcid effects with no adapter gain.
On the development desktop the core state occupies 383,704 bytes and decoded
samples occupy another 457,616 bytes, excluding allocator overhead; this is
not a physical Zero measurement.

The three replacement samples are loaded at startup from the installed
`/usr/share/zeroacid/9w9/samples` directory, independent of working directory.
The development build uses its source checkout; `ZEROACID_9W9_ASSETS` can
override the parent directory at startup for tests. See
[sample provenance](../third_party/schwung-9w9/samples/README.md) for the CC0
license and conversion. The reference and adapter dry comparison uses the same
replacement samples on both sides; it does not claim parity with upstream's
original WAVs. Run `bash tests/compare-schwung-9w9.sh .local/schwung-9W9`
for that comparison and `bash tests/check-schwung-9w9-mutes.sh` for mutes.
`bash tests/compare-9w9-tonal-voices.sh .local/schwung-9W9` compares the
synthesized voices with upstream versus replacement samples loaded; it is
bit-identical on the development host.

## Six-kit comparison reel

Run `bash tests/render-w-reel.sh /tmp/zeroacid-reel` to create a mono
44.1 kHz WAV and timestamp list. Both passes use the same two-bar pattern;
the second adds fast hats, accents and kick retriggers. All kits use the
same default master settings, drum volume 1.0, and no fixed adapter gain.
The 606/808 retain the original bus behavior; the other kits use the later
bus knee described above. The file has 0.35 seconds of silence between takes.

| Start | Kit | Pass |
|---:|---|---|
| 0:00.000 | 606 | groove |
| 0:04.850 | 6W6 | groove |
| 0:09.700 | 808 | groove |
| 0:14.550 | 8W8 | groove |
| 0:19.400 | 909 | groove |
| 0:24.250 | 9W9 | groove |
| 0:29.100 | 606 | fast |
| 0:33.950 | 6W6 | fast |
| 0:38.800 | 808 | fast |
| 0:43.650 | 8W8 | fast |
| 0:48.500 | 909 | fast |
| 0:53.350 | 9W9 | fast |

On the Zero, go from 303A Params to Drums with **Fn+M** four times,
then open Drum Settings with **Alt+M** and focus KIT with **Fn+C** five
times. From 606, use **Fn+F** three times for 6W6, three more for 808,
**Fn+X** twice for 8W8, **Fn+F** three times for 909, and **Fn+X** twice
for 9W9. Start and stop playback with **Space**.

For the original MiniAcid 606/808 dry voices, run
`bash tests/compare-miniacid-voices.sh .local/miniacid`. It archives the pinned
MiniAcid revision, compiles it independently, and compares every lane at normal
and accented levels at the upstream 22,050 Hz reference rate. On the
current desktop compiler the maximum absolute float difference is zero. The
separate `compare-restored-drums.sh` check compares the carried 44,100 Hz
implementation and neutral master output against ZeroAcid `3784740`.

For a paced desktop load check with both 303s, all drum lanes, per-step
kit automation, and master recording active, run
`bash tests/check-drum-recording-stress.sh`. One development-host run rendered
358,400 frames, made 86 kit changes, and recorded successfully: mean callback
0.606 ms, maximum 3.738 ms, zero callbacks longer than the 5.805 ms block
period, and 7,048 KiB peak RSS for the test process. This is a desktop test
harness measurement, not full GUI memory or physical Zero performance.
