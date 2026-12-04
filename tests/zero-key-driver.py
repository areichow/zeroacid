#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Test-only evdev keyboard. Start before ZeroAcid; send one chord per stdin line.

Requires python3-evdev and access to /dev/uinput. Example lines: space, leftctrl+r,
rightbrace, 2. EOF releases the virtual device. Do not use during another test.
"""
import sys
import time
from evdev import UInput, ecodes

keys = {name[4:].lower(): value for name, value in ecodes.ecodes.items()
        if name.startswith('KEY_') and isinstance(value, int) and 0 <= value <= ecodes.KEY_MAX}
with UInput({ecodes.EV_KEY: sorted(set(keys.values()))}, name='ZeroAcid baseline virtual keyboard') as ui:
    print('ready', flush=True)
    for line in sys.stdin:
        names = line.strip().lower().split('+')
        if not all(name in keys for name in names):
            print('unknown chord: ' + line.strip(), file=sys.stderr, flush=True)
            continue
        codes = [keys[name] for name in names]
        for code in codes:
            ui.write(ecodes.EV_KEY, code, 1)
            ui.syn()
            time.sleep(0.06)
        for code in reversed(codes):
            ui.write(ecodes.EV_KEY, code, 0)
            ui.syn()
            time.sleep(0.06)
        print('sent ' + line.strip(), flush=True)
