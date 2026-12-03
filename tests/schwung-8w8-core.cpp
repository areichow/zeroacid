// SPDX-License-Identifier: MIT
#include "w8_engine.h"
#include <cmath>
#include <cstdio>

int main() {
    w8_engine_t* engine = w8_create(44100.f);
    if (!engine) return 1;
    double energy = 0;
    for (int frame = 0; frame < 88200; ++frame) {
        if (frame % 5512 == 0) {
            const int step = frame / 5512;
            w8_trigger(engine, step % W8_NUM_VOICES, step % 2 ? 80 : 127);
        }
        float sample;
        w8_render(engine, &sample, 1);
        if (!std::isfinite(sample) || fwrite(&sample, sizeof(sample), 1, stdout) != 1) return 2;
        energy += sample * sample;
    }
    w8_destroy(engine);
    return energy > 1.0 ? 0 : 3;
}
