#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Sample Linux per-thread context switches and process memory/thermal state."""
import argparse
import csv
from pathlib import Path
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('pid', type=int)
parser.add_argument('output')
parser.add_argument('--seconds', type=float, default=60)
parser.add_argument('--interval', type=float, default=10)
args = parser.parse_args()
if args.seconds <= 0 or args.interval <= 0:
    parser.error('seconds and interval must be positive')
proc = Path('/proc') / str(args.pid)

def fields(path):
    result = {}
    for line in path.read_text().splitlines():
        if ':' in line:
            key, value = line.split(':', 1)
            result[key] = value.strip().split()[0] if value.strip() else ''
    return result

def read_optional(path):
    try:
        return Path(path).read_text().strip()
    except OSError:
        return ''

with open(args.output, 'x', newline='') as out:
    writer = csv.writer(out, lineterminator='\n')
    writer.writerow(['elapsed_s', 'tid', 'thread_name', 'voluntary_switches', 'involuntary_switches', 'rss_kib', 'pss_kib', 'thermal_zone0_millicelsius', 'cpu0_khz'])
    start = time.monotonic()
    while True:
        try:
            memory = fields(proc / 'smaps_rollup')
            entries = list((proc / 'task').iterdir())
        except FileNotFoundError:
            break
        elapsed = time.monotonic() - start
        temp = read_optional('/sys/class/thermal/thermal_zone0/temp')
        clock = read_optional('/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq')
        for entry in entries:
            try:
                status = fields(entry / 'status')
            except FileNotFoundError:
                continue
            writer.writerow([f'{elapsed:.3f}', entry.name, status.get('Name', ''), status.get('voluntary_ctxt_switches', ''), status.get('nonvoluntary_ctxt_switches', ''), memory.get('Rss', ''), memory.get('Pss', ''), temp, clock])
        out.flush()
        if elapsed >= args.seconds:
            break
        time.sleep(min(args.interval, args.seconds - elapsed))
