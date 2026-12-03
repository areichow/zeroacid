// SPDX-License-Identifier: MIT
#include "schwung_909.h"
#include <cassert>
#include <cmath>
int main(int argc, char** argv) {
    assert(argc == 2);
    Schwung909Voice actual(44100, argv[1]), hatOnly(44100, argv[1]);
    bool mute[8]{};
    bool none[8]{};
    actual.triggerOpenHat(true);
    hatOnly.triggerOpenHat(true);
    actual.triggerSnare(true);
    bool audibleHat = false;
    for (int frame = 0; frame < 12000; ++frame) {
        mute[1] = frame >= 500 && frame < 510;
        const float a = actual.renderFrame(mute);
        const float b = hatOnly.renderFrame(none);
        if (frame >= 510) {
            assert(a == b); // unmuting during the fade must not restore the snare tail
            if (frame < 6000 && std::abs(a) > 1e-6f) audibleHat = true;
        }
    }
    assert(audibleHat);
}
