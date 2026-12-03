# Drum models and audition

ZeroAcid synthesizes all drum voices at the engine rate of 44,100 Hz.
The drum samples are private development references and are absent from
the app and its package. Kit selection preserves drum steps, shared
accents, mutes, effects and MIDI channel/note assignments.

## Keyboard audition

Load a beat and press **Space**. From 303A Params, press **Fn+M** four
times to reach Drums, then **Alt+M** for Drum Settings. On a fresh visit,
press **Fn+C** five times to focus **KIT**. **Fn+F** and **Fn+X** step
forward and backward through **808, 909, 606, 808 Early, CR-78**.

Starting on 606, three **Fn+F** presses land on 808, then one more lands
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
| 606 | `606Kick03.wav` measured ~80 ms and settled near 62 Hz. Old model ~400 ms and 58 Hz. `606TomLo03.wav` and `606TomHi03.wav` measured ~110/70 ms and settled near 134/206 Hz. | Shorter kick with less pitch excursion, tighter snare and tuned toms. Closed hat tightened from ~90 to ~40 ms against `606Hat_C03.wav`. Open hat rings longer and chokes on the closed hit; cymbal was shortened against `606Cymb03.wav`. |
| 808 | `808Kick03.wav` and `808Kick04.wav` gave ~220/410 ms and about 52 Hz at the body. `808Kick08.wav` was a much longer take. `808Hat_O01.wav`–`O03.wav` ranged ~160–540 ms. | Less flattened kick at ~340 ms with 52–53 Hz body. Toms converge on the `808Tom03.wav` and `808Tom05.wav` pitches, while the snare favors the lower body in `808Snare05.wav`. Shorter closed hat, stronger choke and a longer metallic open hat. Stock clap spacing follows `808Clap02.wav`; the Early clap path is preserved. |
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
hit peaks while leaving smaller signals at their original gain.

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
