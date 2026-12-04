#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Test-only evdev keyboard. Start before ZeroAcid; send one chord per stdin line.

Requires python3-evdev and access to /dev/uinput. Example lines: space, leftctrl+r,
rightbrace, 2, or cycle 180. The cycle sends Alt+M, Alt+L, D, Z at 0.5-second intervals
for the requested seconds (next card, previous card, parameter up/down). EOF releases the virtual
device. Do not use during another test.
"""
import sys
import time
from evdev import UInput, ecodes

keys = {name[4:].lower(): value for name, value in ecodes.ecodes.items()
        if name.startswith('KEY_') and isinstance(value, int) and 0 <= value <= ecodes.KEY_MAX}
with UInput({ecodes.EV_KEY: sorted(set(keys.values()))}, name='ZeroAcid baseline virtual keyboard') as ui:
    print('ready', flush=True)
    def send(codes):
        for code in codes:
            ui.write(ecodes.EV_KEY, code, 1)
            ui.syn()
            time.sleep(0.06)
        for code in reversed(codes):
            ui.write(ecodes.EV_KEY, code, 0)
            ui.syn()
            time.sleep(0.06)

    for line in sys.stdin:
        command = line.strip().lower()
        if command.startswith('cycle '):
            try:
                seconds = float(command.split()[1])
                if not 0 < seconds <= 3600:
                    raise ValueError()
            except (ValueError, IndexError):
                print('invalid cycle duration', file=sys.stderr, flush=True)
                continue
            start = time.monotonic()
            actions = (('leftalt', 'm'), ('leftalt', 'l'), ('d',), ('z',))
            count = 0
            print('cycle started', flush=True)
            while count * 0.5 < seconds:
                time.sleep(max(0, start + count * 0.5 - time.monotonic()))
                send([keys[name] for name in actions[count % len(actions)]])
                count += 1
            print(f'cycle complete: {count} keys', flush=True)
            continue
        names = command.split('+')
        if not all(name in keys for name in names):
            print('unknown chord: ' + line.strip(), file=sys.stderr, flush=True)
            continue
        codes = [keys[name] for name in names]
        send(codes)
        print('sent ' + line.strip(), flush=True)
