#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Summarize collect-process-baseline.py CSV into fixed time windows."""
import argparse
import csv
import json
import math
from collections import defaultdict

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('csv_file')
parser.add_argument('--window', type=float, default=60)
args = parser.parse_args()
if args.window <= 0:
    parser.error('window must be positive')
with open(args.csv_file, newline='') as f:
    rows = list(csv.DictReader(f))
windows = defaultdict(lambda: defaultdict(lambda: {'cpu_percent_seconds': 0.0, 'observed_seconds': 0.0, 'samples': 0, 'max_rss_bytes': 0}))
for row in rows:
    end = float(row['elapsed_s'])
    start = max(0.0, end - float(row['interval_s']))
    if end <= start:
        continue
    key = (row['tid'], row['thread_start_ticks'], row['name'])
    first = int(start // args.window)
    last = int(math.nextafter(end, -math.inf) // args.window)
    for index in range(first, last + 1):
        overlap = max(0.0, min(end, (index + 1) * args.window) - max(start, index * args.window))
        value = windows[index][key]
        value['cpu_percent_seconds'] += float(row['cpu_percent_one_core']) * overlap
        value['observed_seconds'] += overlap
        value['samples'] += 1
        value['max_rss_bytes'] = max(value['max_rss_bytes'], int(row['process_rss_bytes']))
result = []
for index, threads in sorted(windows.items()):
    for (tid, start_ticks, name), value in sorted(threads.items()):
        duration = value['observed_seconds']
        result.append({'window_start_s': index * args.window, 'window_end_s': (index + 1) * args.window,
                       'tid': int(tid), 'thread_start_ticks': start_ticks, 'name': name,
                       'cpu_percent_one_core': round(value['cpu_percent_seconds'] / duration, 3),
                       'observed_seconds': round(duration, 3), 'samples': value['samples'],
                       'max_rss_bytes': value['max_rss_bytes']})
print(json.dumps(result, indent=2))
