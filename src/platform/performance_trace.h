// SPDX-License-Identifier: MIT
#pragma once

// Test-only instrumentation. Define ZEROACID_PERF_TRACE for a separate build.
// Each thread owns its samples; no allocation, output or shared lock occurs in
// the measured path. The first 32768 observations are retained per metric.
#ifdef ZEROACID_PERF_TRACE
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <thread>
#if defined(__linux__)
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace performance_trace {
using Clock = std::chrono::steady_clock;
enum Metric { LockWait, LockHold, Render, QueueFill, QueueDepth, Callback, RecorderDepth, UiDraw, MissingFrames, Count };
struct Series {
    std::array<uint32_t, 32768> values{};
    uint32_t stored = 0;
    uint64_t total = 0;
    uint32_t minimum = UINT32_MAX;
    uint32_t maximum = 0;
    void add(uint32_t value) {
        ++total;
        minimum = std::min(minimum, value);
        maximum = std::max(maximum, value);
        if (stored < values.size()) values[stored++] = value;
    }
};
struct ThreadSamples {
    std::array<Series, Count> series{};
    uint64_t lock_misses = 0;
    uint64_t callbacks = 0;
    uint64_t missing_frames = 0;
    uint64_t first_missing_callback = 0;
    uint64_t last_missing_callback = 0;
    uint64_t recorder_overflows = 0;
    ~ThreadSamples() {
        constexpr const char* names[] = {"lock_wait_us", "lock_hold_us", "render_us", "fill_us", "queue_depth_frames", "callback_us", "recorder_depth_frames", "ui_draw_us", "missing_frames"};
#if defined(__linux__)
        const auto thread_id = static_cast<size_t>(syscall(SYS_gettid));
#else
        const auto thread_id = std::hash<std::thread::id>{}(std::this_thread::get_id());
#endif
        if (callbacks || recorder_overflows) {
            std::fprintf(stderr, "PERF thread=%zu callbacks=%llu missing_frames=%llu first_missing_callback=%llu last_missing_callback=%llu recorder_overflows=%llu\n",
                thread_id, static_cast<unsigned long long>(callbacks), static_cast<unsigned long long>(missing_frames),
                static_cast<unsigned long long>(first_missing_callback), static_cast<unsigned long long>(last_missing_callback),
                static_cast<unsigned long long>(recorder_overflows));
        }
        for (int i = 0; i < Count; ++i) {
            auto& s = series[i];
            if (!s.stored) continue;
            std::sort(s.values.begin(), s.values.begin() + s.stored);
            const auto at = [&](unsigned p) { return s.values[(s.stored - 1) * p / 100]; };
            std::fprintf(stderr, "PERF thread=%zu metric=%s count=%llu stored=%u min=%u p50=%u p95=%u p99=%u max=%u lock_misses=%llu\n",
                thread_id, names[i],
                static_cast<unsigned long long>(s.total), s.stored, s.minimum, at(50), at(95), at(99), s.maximum,
                static_cast<unsigned long long>(lock_misses));
        }
    }
};
inline thread_local ThreadSamples samples;
inline void value(Metric m, uint32_t v) { samples.series[m].add(v); }
inline void elapsed(Metric m, Clock::time_point start) {
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
    value(m, static_cast<uint32_t>(std::max<int64_t>(0, us)));
}
struct Scope {
    Metric metric;
    Clock::time_point start = Clock::now();
    explicit Scope(Metric m) : metric(m) {}
    ~Scope() { elapsed(metric, start); }
};
}
#endif
