// SPDX-License-Identifier: MIT
extern "C" {
#include "9w9_engine.h"
}
#ifndef REFERENCE_CORE
#include "schwung_909.h"
#endif
#include <cstdio>
#include <cstdlib>
#include <memory>

int main(int argc, char** argv) {
    if (argc != 2) return 1;
#ifdef REFERENCE_CORE
    auto core = std::make_unique<w9_engine_t>();
    w9_engine_init(core.get(), 44100.f, argv[1]);
    if (!core->sample_data[W9_SAMP_OHH] || !core->sample_data[W9_SAMP_RC] ||
        !core->sample_data[W9_SAMP_CR]) return 2;
#else
    Schwung909Voice core(44100.f, argv[1]);
    if (!core.hasSamples()) return 2;
    core.reset();
    const bool muted[8]{};
#endif
    const w9_trigger_t mapping[] = {W9_BD, W9_SD, W9_CHH, W9_OHH,
                                    W9_MT, W9_HT, W9_RS, W9_HC};
    for (int frame = 0; frame < 176400; ++frame) {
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
            w9_engine_trigger(core.get(), mapping[lane], velocity);
#else
            core.triggerVelocity(lane, velocity);
#endif
        }
        float sample;
#ifdef REFERENCE_CORE
        w9_engine_render(core.get(), &sample, 1);
#else
        sample = core.renderFrame(muted);
#endif
        if (fwrite(&sample, sizeof sample, 1, stdout) != 1) return 3;
    }
#ifdef REFERENCE_CORE
    w9_engine_free(core.get());
#endif
}
