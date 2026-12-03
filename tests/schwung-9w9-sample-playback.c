/* SPDX-License-Identifier: MIT */
#include "9w9_engine.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    const w9_trigger_t triggers[] = {W9_CHH, W9_OHH, W9_RC, W9_CR};
    const unsigned expected[] = {22998, 45287, 46119};
    for (int i = 0; i < 4; ++i) {
        w9_engine_t *engine = calloc(1, sizeof(*engine));
        if (!engine) return 2;
        w9_engine_init(engine, 44100.f, argv[1]);
        for (int k = 0; k < 3; ++k)
            if (!engine->sample_data[k] || engine->sample_len[k] != expected[k]) return 3;
        w9_engine_trigger(engine, triggers[i], 127);
        double energy = 0;
        for (int frame = 0; frame < 22050; ++frame) {
            float sample;
            w9_engine_render(engine, &sample, 1);
            if (!isfinite(sample)) return 4;
            energy += sample * sample;
        }
        if (energy <= 1e-6) return 5;
        w9_engine_free(engine);
        free(engine);
    }
    puts("9W9 closed/open hat, ride and crash load and render");
}
