# 6W6 core provenance

6W6 by A Thousand Details - https://github.com/athousanddetails/schwung-6W6

Pinned commit: `15ae708998b719db094e84dd1b5971882a78b558`.
This is a port for ZeroAcid, not the original product, and is not endorsed by
A Thousand Details. The core has a ZeroAcid patch adding a constant-time voice-gate silence
operation, preventing unmute during a mute fade from reviving a tail, and
leaving unrelated hi-hat choke ramps untouched by mute changes. `src/dsp/` contains the
engine and its `sd606_*.h` dependencies; `src/vendor/606/` contains the
upstream vendored voices and their MIT license. The host plugin and UI are
not included. See `LICENSE`, `NOTICE`, and `THIRD_PARTY.md` for terms.
