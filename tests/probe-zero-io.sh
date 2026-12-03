#!/bin/sh
# SPDX-License-Identifier: MIT
# Read-only USB, ALSA and Grove inventory for Cardputer Zero.
set -u
section() { printf '\n%s\n' "$1"; }
optional() {
    command -v "$1" >/dev/null 2>&1 && "$@" 2>&1 || :
}
section 'Image and kernel'
cat /etc/os-release
uname -a
section 'USB roles and controllers'
for path in /sys/class/usb_role/*/role /sys/class/udc/*/state; do
    if [ -r "$path" ]; then printf '%s ' "$path"; cat "$path"; fi
done
ls -ld /sys/class/udc /sys/kernel/config/usb_gadget 2>&1
optional lsusb -t
section 'Gadget ownership and configuration'
optional systemctl list-units --all '*adb*' '*gadget*'
optional find /sys/kernel/config/usb_gadget -maxdepth 4 -print
for path in /sys/kernel/config/usb_gadget/*/UDC; do
    if [ -r "$path" ]; then printf '%s ' "$path"; cat "$path"; fi
done
section 'ALSA and audio endpoints'
ls -l /dev/snd 2>&1
optional aconnect -l
optional amidi -l
optional aplay -l
optional arecord -l
optional pactl list short sinks
section 'Grove adapter nodes'
ls -l /dev/i2c-* 2>&1
