# miniacid source

The engine, DSP, scene data, JSON code, IGfx interface and editor pages come from [miniacid by Hector Urtubia](https://github.com/urtubia/miniacid) at revision `d6b8ab50c5b78802f62da29bd166fbd70e83a5a3`. See LICENSE for the original MIT notice.

ZeroAcid loads the upstream default scene and uses the ADV format for the editor's named session scenes. The LVGL canvas uses the editor's Adafruit 5×7 bitmap face. The Adafruit GFX license is in `fonts/Adafruit-GFX-LICENSE.txt`.

The editor is hosted in the template application's viewport. A timer draws complete frames, layout uses the available height, and keyboard repeat is carried with the routed event. The template handles exit and screenshots. The splash uses the 5×7 face, and the 320×170 header includes the exit shortcut.

ZeroAcid runs the engine at 44,100 Hz. The rate changes preserve time constants encoded at 22,050 Hz in the original 808 and 909 envelopes and filters, the 303 slide and nonlinear filter feedback, compressor smoothing, synth automation cadence, and reverb delay lines. The sequencer carries sub-sample step timing across steps to avoid accumulating rounding error. Oscillator increments, the 303 envelope and filter cutoff, the 606 envelopes and filters, tempo delay, and transient shaping already use the supplied rate. Random noise and discrete-time filters can produce differences in the rendered waveforms across rates.

## ajrAcid sound sources

Juno saw, dirty analog saw, Juno PWM and AJR LP come from Aaron Reichow's
ajrAcid tag `ajracid-20260116` at `8253209182c2db620ce703db85b43b6c21fe6a33`
under the fork's [MIT notice](LICENSE), copyright Hector Urtubia.
The oscillator IDs are 3–5 and AJR LP is filter ID 3. The filter takes the raw
oscillator input, uses the tagged 1.7× accent envelope and damping/saturation
path, and returns its low-pass state. The unused experimental input drive and
output compensation in that revision are omitted. The integrated filter uses
the engine's sample rate and shared knob ranges. At 44,100 Hz the 1.1×
small-signal nonlinear feedback is scaled from its original 22,050 Hz
per-sample value. At 22,050 Hz the filter still directly assigns the
tagged saturation result.

The tagged drum module matches MiniAcid's pinned upstream. `808 Early` restores
Hector Urtubia's pre-module clap from `485c729f55b020da6ef4a2ab4aebd3149c77fdef`.
It shares the seven unchanged lanes with the stock 808. The earlier clap combines
noise with an 1100 Hz tone and three 24 ms segments, with the envelope scaled
from 22,050 Hz. The later 808 from `66b01946f2ce0550be8d32d4c1a180c03ead5dbd`
uses staggered exponential bursts, filtered noise and an accent-dependent tail.
