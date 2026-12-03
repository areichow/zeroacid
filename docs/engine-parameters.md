# Engine parameters

From Drum Sequencer, **Next card** opens ZeroAcid Drum Bus and **Previous card** opens Drum Automation. The drum ring proceeds from Automation to Sequencer, Drum Bus, Kit Master, kit effects, and voice cards. The right-edge rail follows that order from top to bottom. The two 303 pattern pages enter on their grids, with automation one card up. The 303 control pages enter on the oscillator and filter panel, with Output one card down.

The first drum settings card contains the kit selector and the ZeroAcid Drum Bus controls. Focus KIT with the horizontal arrows and change kits with the vertical arrows. Kit Master drive, distortion, and volume act inside the kit. The drum bus acts on the mixed kit output. Shortcut hints and Help use the current bindings from `~/.zeroacid.conf`.

| Engine | Automatable controls | Grid voices and reachability |
| --- | ---: | --- |
| 6W6 | 75 | Kick, snare, closed hat, open hat, low tom, high tom, cymbal, clap. All eight upstream instruments are routed. |
| 8W8 | 72 | Kick, snare, closed hat, open hat, mid tom, high tom, rim, clap. Low tom, three congas, clave, maracas, cowbell, and cymbal require the upstream host. |
| 9W9 | 101 | Kick, snare, closed hat, open hat, mid tom, high tom, rim, clap. Low tom, ride, and crash require the upstream host. |
| 808, 909, 606, 808 Early, CR-78 | 1 each | Kit Master volume, using each engine's native volume range. The eight existing voices retain their grid assignments. |
| 303 A and B | 9 each | Cutoff, resonance, envelope amount and decay, oscillator, filter type, volume, delay enable, and distortion enable. |

All three Schwung engines expose their master and return controls. Voice cards include the controls implemented for that instrument, including level, distortion type, and effects sends. The 8W8 and 9W9 kicks have no upstream sends. Delay division uses the kit's 13 choices and follows ZeroAcid tempo. Pot values use the native 0–127 positions. The 9W9 factory sound retains the engine's unquantized defaults until a control is edited or automated.

The vendored 6W6 and 8W8 pot and enum tables define the callable controls and defaults. Their chain descriptions provide enum labels. For 9W9, ZeroAcid uses the chain descriptions and compiled pot table, checks exposed keys against the compiled getter and setter, and reads factory values from an initialized engine. Parameters reachable only through the 9W9 raw setter without a published pot range remain internal. The 9W9 chain advertises a note-map command handled by the upstream host. The 6W6 and 8W8 note-map commands also belong to host MIDI routing. ZeroAcid assigns voices directly and provides MIDI routing in Setup. Host focus and mute messages, tempo input, sample loading, state blobs, and host presets are outside the parameter catalog. The 9W9 kick's pitch modulation depends on its sweep depth.

## Automation and scenes

In Drum Automation, Tab advances from bank and pattern to group, parameter, and graph. Use Up or Down in a selector, then Tab into the graph. Press Enter on the graph to add or remove a point and Enter on the parameter to enable or disable its lane. The graph shows the cursor's value or the active enum choice. Curves interpolate in the native control domain. Enum and toggle lanes hold their value until the next point.

Base edits are saved independently of playback values. Automation belongs to a pattern and bank, or to that pattern's track in a song. Kit changes apply before any kit control on the same step. Other kits' lanes remain dormant until their kit plays. Stop restores base values. Scenes retain the original kit IDs and read legacy numeric lane IDs. Engine lanes serialize with qualified keys. Base values use native positions or enum IDs, and enum lanes carry the upstream choice names for migration. Unavailable keyed lanes survive reopening. The shared pool has 4,096 slots with up to 36 nodes per lane. An edit that exceeds capacity leaves that lane's existing points intact.

## Zero keyboard acceptance

These steps use factory bindings. On a Zero, **Up** is **Fn+F** and **Down** is **Fn+X**. Use **Alt+L** for Previous card and **Alt+M** for Next card. The simulator also accepts **Ctrl+Up** and **Ctrl+Down**.

1. From Drum Sequencer with 808 selected, press **Alt+M**. Press **Right** five times to focus KIT, then **Down** three times to select 6W6.
2. Press **Alt+M** four times to reach **6W6 / Kick 1/2**. Press or hold **S** to raise Decay. Play a pattern with kick hits using **Space**. The kick tail lengthens as Decay goes up.
3. Press **Alt+L** five times to return to the grid, then **Alt+L** once to open automation. From bank focus, press **Tab** twice, **Down** four times to select Kick, **Tab**, then **Down** once to select Decay. Press **Tab** to enter the graph. Press **Up** 26 times and **Enter**. Press **Right** twice, **Down** six times, and **Enter**. Press **Shift+Tab** and **Enter** to enable the lane.
4. Press **Alt+M** twice to return to Drum Bus. With KIT focused, press **Up** to select 8W8. Play the pattern to hear the 8W8 settings. Press **Down** to return to 6W6 and replay. Its Decay lane takes effect again.
5. Press **Ctrl+S**, then **Ctrl+Q**. Reopen ZeroAcid and enter Drums. From Drum Sequencer, one **Alt+L** reaches automation. Select Kick and Decay as in step 3 to see the restored points. Play to hear the saved result.

The simulator run also remapped the second increase key to `J` and Next card to `Alt+N`. The voice card and Help both showed `J/X`. The simulator recorded the render to disk and verified saved lane data after switching and reopening. Physical Zero keyboard, audio, and timing remain to be verified.
