// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <atomic>
#include <cstdint>

namespace model {
struct MidiStep {
    std::uint32_t frame = 0;
    std::array<int,2> note{-1,-1};
    std::array<bool,2> accent{}, slide{};
    std::uint8_t drums = 0;
    bool drum_accent = false;
};

struct MidiTimeline {
    std::atomic<uint32_t> rendered{0}, presented{0}, generation{0};
    std::atomic<bool> playing{false};
    std::atomic<bool> overflow{false};

    void push(const MidiStep& step) {
        const auto w = write.load(std::memory_order_relaxed);
        if (w - read.load(std::memory_order_acquire) >= steps.size()) {
            overflow.store(true);
            return;
        }
        steps[w % steps.size()] = {step, generation.load()};
        write.store(w + 1, std::memory_order_release);
    }
    bool pop(MidiStep& step) {
        auto r = read.load(std::memory_order_relaxed);
        const auto w = write.load(std::memory_order_acquire);
        while (r != w) {
            const auto& item = steps[r % steps.size()];
            if (item.generation == generation.load() && playing.load()) {
                if (static_cast<int32_t>(presented.load() - item.step.frame) < 0) return false;
                step = item.step;
                read.store(r + 1, std::memory_order_release);
                return true;
            }
            read.store(++r, std::memory_order_release);
        }
        return false;
    }
    void transport(bool on) {
        if (playing.exchange(on) != on) generation.fetch_add(1);
    }
private:
    struct Entry { MidiStep step; uint32_t generation; };
    std::array<Entry,128> steps{};
    std::atomic<uint32_t> read{0}, write{0};
};
}
