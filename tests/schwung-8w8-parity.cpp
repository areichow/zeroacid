// SPDX-License-Identifier: MIT
#include "w8_engine.h"
#ifndef REFERENCE_CORE
#include "schwung_808.h"
#endif
#include <cstdio>
#include <cstdlib>

int main() {
#ifdef REFERENCE_CORE
    w8_engine_t* core = w8_create(44100.f);
    if (!core) return 1;
#else
    Schwung808Voice core(44100.f);
    core.reset();
    const bool muted[8]{};
#endif
    const int mapping[] = {W8_BD, W8_SD, W8_CH, W8_OH,
                           W8_MT, W8_HT, W8_RS, W8_CP};
    for (int frame = 0; frame < 176400; ++frame) {
        // Isolated voices, velocity variation, rapid kick, hats, and overlap.
        for (int lane = 0; lane < 8; ++lane) {
            bool hit = frame == lane * 11025;
            if (frame >= 88200) {
                const int t = frame - 88200;
                hit |= lane == 0 && (t % 5512 == 0 || t % 5512 == 100);
                hit |= lane == 1 && t % 11025 == 2756;
                hit |= lane == 2 && t % 2756 == 1378;
                hit |= lane == 3 && t % 11025 == 0;
                hit |= lane >= 4 && t % 11025 == lane * 400;
            }
            if (!hit) continue;
            const int velocity = 35 + ((frame / 100 + lane * 23) % 93);
#ifdef REFERENCE_CORE
            w8_trigger(core, mapping[lane], velocity);
#else
            core.triggerVelocity(lane, velocity);
#endif
        }
        float sample;
#ifdef REFERENCE_CORE
        w8_render(core, &sample, 1);
#else
        sample = core.renderFrame(muted);
#endif
        if (fwrite(&sample, sizeof sample, 1, stdout) != 1) return 2;
    }
#ifdef REFERENCE_CORE
    w8_destroy(core);
#endif
}
