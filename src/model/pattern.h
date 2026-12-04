// SPDX-License-Identifier: MIT
#pragma once

#include "miniacid_engine.h"
#include "midi_timeline.h"
#include "../platform/performance_trace.h"

#include <mutex>

namespace model {

class Pattern {
public:
    explicit Pattern(SceneStorage* storage = nullptr);
    void start();
    void stop();
    void render(int16_t* samples, size_t frames);
    unsigned frames_per_loop() const;

    // Entire instrument interactions are serialized, including reads that return
    // pointers into the engine. The DSP producer skips a busy lock.
    template <typename Action>
    decltype(auto) with_engine(Action action) {
#ifdef ZEROACID_PERF_TRACE
        const auto before = performance_trace::Clock::now();
#endif
        std::lock_guard lock(mutex_);
#ifdef ZEROACID_PERF_TRACE
        performance_trace::elapsed(performance_trace::LockWait, before);
        performance_trace::Scope hold(performance_trace::LockHold);
#endif
        return action(engine_);
    }
    MidiTimeline midi;
    bool try_render(int16_t* samples, size_t frames);

private:
    std::mutex mutex_;
    MiniAcid engine_;
};

} // namespace model
