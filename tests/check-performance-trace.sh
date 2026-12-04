#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")/.." && pwd)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
cat > "$scratch/test.cpp" <<'CPP'
#define ZEROACID_PERF_TRACE
#include "src/platform/performance_trace.h"
#include <cstdlib>
int main(int argc, char**) {
    const unsigned count = argc == 1 ? 100 : 40000;
    for (unsigned i = 0; i < count; ++i) performance_trace::value(performance_trace::QueueDepth, i);
    ++performance_trace::samples.lock_misses;
}
CPP
"${CXX:-c++}" -std=c++17 -O2 -pthread -I"$root" "$scratch/test.cpp" -o "$scratch/test"
"$scratch/test" 2>"$scratch/small"
"$scratch/test" large 2>"$scratch/large"
grep -Eq 'metric=queue_depth_frames count=100 stored=100 min=0 p50=49 p95=94 p99=98 max=99 lock_misses=1' "$scratch/small"
grep -Eq 'metric=queue_depth_frames count=40000 stored=32768 min=0 .* max=39999 lock_misses=1' "$scratch/large"
echo 'Trace quantiles, truncation and full-stream extrema passed'
