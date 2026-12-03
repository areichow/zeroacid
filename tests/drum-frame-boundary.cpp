// SPDX-License-Identifier: MIT
#include "mini_drumvoices.h"
#include <array>
#include <cassert>
#include <cstdlib>
#include <cstring>

static std::array<float, 44100> render(bool boundary) {
    std::srand(78);
    TR909DrumSynthVoice kit(44100);
    std::array<float, 44100> result{};
    bool mutes[8]{};
    for (int frame = 0; frame < 44100; ++frame) {
        if (frame % 5512 == 0) {
            kit.triggerKick(frame % 11024 == 0);
            kit.triggerHat(false);
        }
        if (frame == 4000) kit.triggerOpenHat(true);
        if (frame == 8000) kit.triggerSnare(true);
        mutes[1] = frame >= 8100 && frame < 12000;
        if (boundary) {
            result[frame] = kit.renderFrame(mutes);
        } else {
            const float voices[] = {kit.processKick(), kit.processSnare(), kit.processHat(),
                kit.processOpenHat(), kit.processMidTom(), kit.processHighTom(),
                kit.processRim(), kit.processClap()};
            for (int lane = 0; lane < 8; ++lane)
                if (!mutes[lane]) result[frame] += voices[lane];
        }
    }
    return result;
}

int main() {
    const auto expected = render(false);
    const auto actual = render(true);
    assert(std::memcmp(expected.data(), actual.data(), sizeof(expected)) == 0);
}
