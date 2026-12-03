# ZeroAcid 0.2.1 rev13

The arm64 package and matching Git source snapshot are in `dist/`. Build the package with `cmake --workflow --preset cp0-cross-package`. The project dependency pins and the vendored sample assets are as described in [the rev12 build notes](rev12-build.md).

## Verification

- Native-resolution simulator acceptance changed 6W6 Kick Decay from 24 to 104, authored two points, switched kits, saved, and reopened. It recovered the selected kit, both kits' separate base values, and the 6W6 lane. One Previous card press from Drum Sequencer opened Drum Automation.
- The card test traversed both directions and wrap points for all eight drum kits, including all 28 stops on 9W9. It also exercised both bass editors, independent 303 output levels, a remapped voice shortcut, and the matching Help binding.
- DSP tests checked every advertised kit control at its bounds, the 13 delay choices, same-step kit switching, inactive lanes, independent synth automation, scene rollback at capacity, and unavailable keys. Integrated PCM checks detected the 6W6 kick's longer decay and output from each Schwung kit's reverb and delay return.
- Schwung factory-sound parity passed using the three independent vendor references. The 9W9 comparison used the same CC0 samples on both sides. MIDI routing, AJR synth behavior, legacy scene import and recovery, recording, and the drum frame boundary tests also passed.

| Desktop recording and kit-switch test | rev12 | rev13 |
| --- | ---: | ---: |
| Frames rendered | 358,400 | 358,400 |
| Kit changes | 86 | 86 |
| Mean callback | 0.259 ms | 0.246 ms |
| Maximum callback | 0.857 ms | 0.901 ms |
| Callbacks over 5.805 ms | 0 | 0 |
| Peak process RSS | 6,912 KiB | 7,188 KiB |

The native-resolution SDL simulator also played a four-row song with all drum lanes firing, both bass parts, per-step kit changes, and nine engine lanes per drum pattern while cards changed and the master recording ran. It wrote 634,368 mono S16 frames at 44.1 kHz and reported zero missed engine frames. Canvas draws averaged 0.54 ms, with p95 of 1.21 ms and a maximum of 1.98 ms across 398 frames. The simulator process reached 304,072 KiB peak RSS under Xvfb. The callback benchmark and full simulator are separate measurements. Comparable rev12 canvas timing and full simulator RSS were unavailable.

[Drum Sequencer rail](../screenshot/zeroacid-drum-card-rail.png) · [Kit Master](../screenshot/zeroacid-kit-master.png) · [6W6 Kick](../screenshot/zeroacid-6w6-kick.png) · [Engine automation](../screenshot/zeroacid-kit-automation.png) · [Remapped Help](../screenshot/zeroacid-remapped-help.png) · [28-stop 9W9 rail](../screenshot/zeroacid-9w9-card-rail.png)

The screenshots and timing above came from the desktop simulator. The Debian metadata and AArch64 executable were inspected locally. Physical keyboard, audio playback, and device timing still require a CardputerZero. The [engine parameter guide](engine-parameters.md) contains the coverage and exact Zero key sequence.
