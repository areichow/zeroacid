# 9W9 core provenance

9W9 by A Thousand Details - https://github.com/athousanddetails/schwung-9W9

Pinned commit: `a9e030d9bad46e3e53aafce92c7104b8e7bba47f`.
This is a port for ZeroAcid, not the original product, and is not endorsed by
A Thousand Details. The C11 core is modified to add per-trigger mute gates and an
allocation-free silence operation while continuing to advance shared state. `src/dsp/` contains
the engine and required headers; `samples/` contains the three upstream WAVs.
The host plugin and UI are not included. See `LICENSE` and `NOTICE`.

Upstream's current [credits](https://github.com/athousanddetails/schwung-9W9#credits-and-provenance)
identify `hh.wav`, `ride.wav`, and `crash.wav` as originating in ER-99 by
Matthew Cieplak and say the ER-99-derived samples are GPL-3.0. The pinned
revision lacks that explanation; the recordings' source before ER-99 and the
underlying rights are not independently established. Treat redistribution of
these three files as unresolved pending confirmation; do not call a package
containing them distributable on the strength of the repository license alone.
