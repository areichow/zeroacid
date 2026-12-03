#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Drive the real desktop app through PTY MIDI and the clickable Zero keypad.

Run under X11 with xdotool and SDL's disk audio driver available.
"""
import array
import math
import json
import os
from pathlib import Path
import pty
import subprocess
import sys
import tempfile
import time
import tty
import wave


def xdo(*args):
    return subprocess.check_output(["xdotool", *args], text=True).strip()


def midi_bytes(fd):
    result = bytearray()
    while True:
        try:
            result += os.read(fd, 4096)
        except BlockingIOError:
            return [tuple(result[i:i + 3]) for i in range(0, len(result), 3)]


def rms(path, offset):
    samples = array.array("h", path.read_bytes()[offset:])
    assert samples, "No SDL audio frames written"
    return math.sqrt(sum(s * s for s in samples) / len(samples))


def run(binary, root):
    home = root / "home"
    old = home / ".config/zeroacid"
    old.mkdir(parents=True)
    pcm = root / "audio.pcm"
    source, slave_in = pty.openpty()
    destination, slave_out = pty.openpty()
    tty.setraw(slave_in)
    tty.setraw(slave_out)
    os.set_blocking(destination, False)
    (old / "zeroacid.conf").write_text(f"""[application]
dark_mode=yes
[external]
midi_in=yes
midi_out=yes
usb_audio=yes
audio_sink=missing-test-sink
source={os.ttyname(slave_in)}
destination={os.ttyname(slave_out)}
[routing]
303a_receive=20 # invalid setting must leave the default intact
303a_send=3
clap_receive=11
clap_receive_note=65
[hotkeys]
# keep this comment
bass.rotate_right=Alt+Y
bass.transpose_up=Alt+Y
drums.rotate_right=Alt+Y
[other]
keep=verbatim
""")
    env = dict(os.environ, HOME=str(home), XDG_CONFIG_HOME=str(home / ".config"),
               XDG_DATA_HOME=str(root / "data"), SDL_VIDEODRIVER="x11",
               SDL_RENDER_DRIVER="software", SDL_AUDIODRIVER="disk",
               SDL_DISKAUDIOFILE=str(pcm))
    log = root / "app.log"
    with log.open("w") as stream, subprocess.Popen([binary], env=env, stderr=stream) as app:
        try:
            for _ in range(60):
                try:
                    window = xdo("search", "--onlyvisible", "--pid", str(app.pid)).splitlines()[0]
                    break
                except subprocess.CalledProcessError:
                    time.sleep(.1)
            else:
                raise AssertionError(log.read_text())
            xdo("windowfocus", "--sync", window)
            time.sleep(1.2)

            def keys(*chords):
                xdo("key", "--clearmodifiers", *chords)
                time.sleep(.17)

            def click(row, column):
                xdo("mousemove", "--window", window, str(33 + column * 57), str(218 + row * 49), "click", "1")
                time.sleep(.1)

            def rest_pattern_audio(*messages):
                offset = pcm.stat().st_size & ~1
                for message in messages:
                    os.write(source, bytes(message))
                time.sleep(.34)
                return rms(pcm, offset)

            assert (home / ".zeroacid.conf").read_text() == (old / "zeroacid.conf").read_text()
            quiet = rest_pattern_audio((0x92, 60, 100))  # unmatched channel
            live = rest_pattern_audio((0x90, 60, 100))
            assert quiet < 2 and live > 100, (quiet, live)
            newer = rest_pattern_audio((0x90, 67, 100), (0x80, 60, 0))
            assert newer > 100, newer
            rest_pattern_audio((0x90, 67, 0))
            time.sleep(.35)
            assert rest_pattern_audio((0x90, 67, 0)) < 10
            assert rest_pattern_audio((0x90, 64, 120)) > 100
            rest_pattern_audio((0xB0, 120, 0))
            assert rest_pattern_audio((0x80, 64, 0)) < 10
            drum = rest_pattern_audio((0x9A, 65, 120))
            assert drum > 40, drum
            assert not midi_bytes(destination), "External notes echoed to MIDI output"
            os.write(source, bytes((0xB0, 70, 127, 72, 127, 74, 0)))
            time.sleep(.15)
            assert not midi_bytes(destination), "Incoming CC echoed to MIDI output"
            keys("ctrl+s")
            scene = root / "data/zeroacid/default.adv"
            settings = json.loads(scene.read_bytes())["state"]["synthParams"][0]
            assert settings["oscType"] == 5 and settings["filterType"] == 3, settings
            keys("d")  # local cutoff adjustment must send its CC on 303A send channel
            assert any(status == 0xB2 and cc == 74 and value > 0
                       for status, cc, value in midi_bytes(destination))
            keys("Page_Down")
            before = scene.read_bytes()
            click(3, 2)  # Alt on the clickable Zero keyboard
            click(1, 6)  # Y
            keys("ctrl+s")
            rotated = scene.read_bytes()
            assert rotated != before, "Keypad override did not alter the saved scene"
            click(3, 2)
            click(2, 4)  # F, previously rotate right
            keys("ctrl+s")
            assert scene.read_bytes() == rotated
            keys("ctrl+u", "ctrl+s", "Escape")
            saved = (home / ".zeroacid.conf").read_text()
            assert "# keep this comment\nbass.rotate_right=Alt+Y" in saved
            assert "[other]\nkeep=verbatim" in saved and "303a_receive=1 # invalid" in saved
            keys("space", "ctrl+r")
            time.sleep(.8)
            events = midi_bytes(destination)
            assert any(st == 0x92 and vel for st, _, vel in events), events
            assert any(st == 0x99 and vel for st, _, vel in events), events
            keys("space")
            released = midi_bytes(destination)
            assert any(st == 0x82 or st == 0x89 for st, _, _ in released), released
            keys("ctrl+q")
            assert app.wait(timeout=5) == 0
            assert "SDL playback failed" in log.read_text(), "Missing-sink fallback was not exercised"
            takes = list((root / "data/zeroacid/recordings").glob("*.wav"))
            assert len(takes) == 1, takes
            with wave.open(str(takes[0]), "rb") as take:
                assert (take.getframerate(), take.getnchannels(), take.getsampwidth()) == (44100, 1, 2)
                assert take.getnframes() > 22050
            with subprocess.Popen([binary], env=env, stderr=stream) as relaunched:
                try:
                    window = xdo("search", "--sync", "--onlyvisible", "--pid", str(relaunched.pid)).splitlines()[0]
                    xdo("windowfocus", "--sync", window)
                    keys("Page_Down")
                    click(3, 2)
                    click(1, 6)
                    keys("ctrl+s")
                    assert scene.read_bytes() != rotated, "Hotkey did not survive relaunch"
                    keys("ctrl+q")
                    assert relaunched.wait(timeout=5) == 0
                finally:
                    if relaunched.poll() is None:
                        relaunched.terminate()
        finally:
            if app.poll() is None:
                app.terminate()
            print(log.read_text(), end="")
    print(f"PTY routing, mono ownership, drum override, no echo, output release, config migration, "
          f"keypad remap after relaunch, and 44.1 kHz mono WAV passed. Stopped synth RMS {live:.0f}, drum RMS {drum:.0f}.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="zeroacid-midi-") as scratch:
        run(str(Path(sys.argv[1]).resolve()), Path(scratch))
