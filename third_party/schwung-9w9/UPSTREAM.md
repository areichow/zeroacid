# 9W9 core provenance

9W9 by A Thousand Details - https://github.com/athousanddetails/schwung-9W9

Pinned commit: `a9e030d9bad46e3e53aafce92c7104b8e7bba47f`.
This is a port for ZeroAcid, not the original product, and is not endorsed by
A Thousand Details. The C11 core is modified to add per-trigger mute gates and an
allocation-free silence operation while continuing to advance shared state. `src/dsp/` contains
the engine and required headers. The host plugin and UI are not included. See
`LICENSE` and `NOTICE` for the upstream code terms.

The upstream hi-hat, ride and crash WAVs have been replaced with original CC0
recordings by Aaron Reichow. See `samples/README.md` and
`samples/AJR-909-LICENSE.md` for source, conversion and licensing. Installed
copies are under `/usr/share/zeroacid/9w9/samples/`. The
sampled-metal signal path is upstream 9W9; its sampled sound intentionally
changes with these replacement recordings. The native reference and adapter
parity test feed both implementations the same replacement samples.
