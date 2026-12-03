// SPDX-License-Identifier: MIT
#include "sd606_engine.h"
#include <cmath>
#include <cstdio>

int main() {
    sd606_engine_t* engine = sd606_create(44100.f);
    if (!engine) return 1;
    double energy = 0;
    for (int frame = 0; frame < 88200; ++frame) {
        if (frame % 5512 == 0) {
            const int step = frame / 5512;
            sd606_trigger(engine, step % SD606_NUM_VOICES, step % 2 ? 80 : 127);
        }
        float sample;
        sd606_render(engine, &sample, 1);
        if (!std::isfinite(sample) || fwrite(&sample, sizeof(sample), 1, stdout) != 1) return 2;
        energy += sample * sample;
    }
    sd606_destroy(engine);
    return energy > 1.0 ? 0 : 3;
}
