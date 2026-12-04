// SPDX-License-Identifier: MIT
#include "pattern.h"

#include <cmath>

namespace model {

Pattern::Pattern(SceneStorage* storage) : engine_(SAMPLE_RATE, storage) {
    engine_.init();
    engine_.setStepObserver([](void* context, uint32_t frame, const SynthStep* notes, uint8_t hits, bool accent) {
        auto& timeline = *static_cast<MidiTimeline*>(context);
        if (!timeline.playing.load(std::memory_order_relaxed)) return;
        timeline.push({frame, {notes[0].note, notes[1].note}, {notes[0].accent, notes[1].accent},
                       {notes[0].slide, notes[1].slide}, hits, accent});
    }, &midi);
}

void Pattern::start() {
    engine_.start();
}

void Pattern::stop() {
    engine_.stop();
}

void Pattern::render(int16_t* samples, size_t frames) {
    engine_.generateAudioBuffer(samples, frames);
}

bool Pattern::try_render(int16_t* samples, size_t frames) {
    std::unique_lock lock(mutex_, std::try_to_lock);
    if (!lock.owns_lock()) {
#ifdef ZEROACID_PERF_TRACE
        ++performance_trace::samples.lock_misses;
#endif
        return false;
    }
    if (!engine_.needsAudio()) return false;
    midi.transport(engine_.isPlaying());
#ifdef ZEROACID_PERF_TRACE
    performance_trace::Scope render_time(performance_trace::Render);
#endif
    engine_.generateAudioBuffer(samples, frames);
    midi.rendered.fetch_add(static_cast<uint32_t>(frames));
    return true;
}

unsigned Pattern::frames_per_loop() const {
    return static_cast<unsigned>(std::ceil(SEQ_STEPS * SAMPLE_RATE * 60.0 / (engine_.bpm() * 4.0)));
}

} // namespace model
