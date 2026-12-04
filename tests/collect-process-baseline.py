#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Sample Linux process and thread CPU counters without modifying the target."""
import argparse
import csv
import os
from pathlib import Path
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('pid', type=int)
parser.add_argument('output', help='new CSV file')
parser.add_argument('--seconds', type=float, default=30)
parser.add_argument('--interval', type=float, default=1)
args = parser.parse_args()
if args.seconds <= 0 or args.interval <= 0:
    parser.error('seconds and interval must be positive')
proc = Path('/proc') / str(args.pid)
hz = os.sysconf('SC_CLK_TCK')
page = os.sysconf('SC_PAGE_SIZE')

def sample():
    now = time.monotonic()
    memory = (proc / 'statm').read_text().split()
    threads = {}
    for entry in (proc / 'task').iterdir():
        try:
            stat = (entry / 'stat').read_text()
            end = stat.rfind(')')
            fields = stat[end + 2:].split()
            # Fields after comm start at field 3; starttime disambiguates reused TIDs.
            threads[(int(entry.name), fields[19])] = (stat[stat.find('(') + 1:end], int(fields[11]) + int(fields[12]))
        except FileNotFoundError:
            continue
    return now, int(memory[1]) * page, threads

with open(args.output, 'x', newline='') as out:
    writer = csv.writer(out, lineterminator='\n')
    writer.writerow(['elapsed_s', 'interval_s', 'tid', 'thread_start_ticks', 'name', 'cpu_percent_one_core', 'process_rss_bytes'])
    start, _, previous = sample()
    last = start
    while True:
        remaining = args.seconds - (time.monotonic() - start)
        if remaining <= 0:
            break
        time.sleep(min(args.interval, remaining))
        try:
            now, rss, current = sample()
        except FileNotFoundError:
            break
        for key, (name, ticks) in sorted(current.items()):
            if key in previous:
                cpu = 100 * (ticks - previous[key][1]) / hz / (now - last)
                writer.writerow([f'{now-start:.3f}', f'{now-last:.3f}', key[0], key[1], name, f'{cpu:.2f}', rss])
        out.flush()
        last, previous = now, current
