/* SPDX-License-Identifier: MIT */
#include "9w9_engine.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    const w9_trigger_t voices[] = {W9_BD, W9_SD, W9_LT, W9_MT, W9_HT, W9_RS, W9_HC};
    for (unsigned v = 0; v < sizeof voices / sizeof *voices; ++v) {
        for (int velocity = 80; velocity <= 127; velocity += 47) {
            w9_engine_t *e = calloc(1, sizeof *e);
            if (!e) return 2;
            w9_engine_init(e, 44100.f, argv[1]);
            if (!e->sample_data[0] || !e->sample_data[1] || !e->sample_data[2]) return 3;
            w9_engine_trigger(e, voices[v], velocity);
            for (int frame = 0; frame < 44100; ++frame) {
                float sample;
                w9_engine_render(e, &sample, 1);
                if (fwrite(&sample, sizeof sample, 1, stdout) != 1) return 4;
            }
            w9_engine_free(e);
            free(e);
        }
    }
}
