// SPDX-License-Identifier: MIT
#include "schwung_606.h"
#include <cassert>
#include <cmath>
int main() {
    Schwung606Voice actual(44100), hatOnly(44100);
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
    // An unrelated mute must not interrupt the upstream hat choke ramp.
    decltype(actual) changed(44100), reference(44100);
    bool otherMute[8]{};
    for (int frame = 0; frame < 4000; ++frame) {
        if (frame == 0) { changed.triggerOpenHat(true); reference.triggerOpenHat(true); }
        if (frame == 500) { changed.triggerHat(false); reference.triggerHat(false); }
        otherMute[1] = frame >= 510;
        const float a = changed.renderFrame(otherMute);
        const float b = reference.renderFrame(none);
        assert(a == b);
    }
}
