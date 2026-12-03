/* SPDX-License-Identifier: MIT */
#include "9w9_engine.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    w9_engine_t *engine = calloc(1, sizeof(*engine));
    if (!engine) return 1;
    w9_engine_init(engine, 44100.f, argv[1]);
    if (!engine->sample_data[W9_SAMP_OHH] || !engine->sample_data[W9_SAMP_RC] ||
        !engine->sample_data[W9_SAMP_CR]) return 2;
    double energy = 0;
    for (int frame = 0; frame < 88200; ++frame) {
        if (frame % 5512 == 0) {
            int step = frame / 5512;
            w9_engine_trigger(engine, (w9_trigger_t)(step % W9_NUM_TRIGGERS), step % 2 ? 80 : 127);
        }
        float sample;
        w9_engine_render(engine, &sample, 1);
        if (!isfinite(sample) || fwrite(&sample, sizeof(sample), 1, stdout) != 1) return 3;
        energy += sample * sample;
    }
    w9_engine_free(engine);
    free(engine);
    return energy > 1.0 ? 0 : 4;
}
