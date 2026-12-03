# 8W8 core provenance

8W8 by A Thousand Details - https://github.com/athousanddetails/schwung-8W8

Pinned commit: `1dbef27e13a6c63cb1fc078dd9b4d86172237c51`.
This is a port for ZeroAcid, not the original product, and is not endorsed by
A Thousand Details. The core has a ZeroAcid patch adding a constant-time voice-gate silence
operation and preventing unmute during a mute fade from reviving a tail. `src/dsp/` contains the
engine and its `w8_*.h` dependencies. The host plugin and UI are not included.
See `LICENSE` and `NOTICE` for terms.
