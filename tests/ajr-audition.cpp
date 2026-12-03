// SPDX-License-Identifier: MIT
#include "mini_tb303.h"
#include "mini_drumvoices.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

void render_voice(int rate, int osc, int filter, const char* passage) {
    TB303Voice voice(rate);
    voice.setParameter(TB303ParamId::Oscillator, osc);
#if !defined(AJR_TAG_REFERENCE)
    voice.setParameter(TB303ParamId::FilterType, filter);
#endif
    voice.setParameter(TB303ParamId::MainVolume, 1.0f);
    voice.setParameter(TB303ParamId::Cutoff, 830.0f);
    voice.setParameter(TB303ParamId::EnvAmount, 460.0f);
    voice.setParameter(TB303ParamId::EnvDecay, 330.0f);
    const bool sweep = std::strcmp(passage, "sweep") == 0;
    const bool release = std::strcmp(passage, "release") == 0;
    const bool low = std::strcmp(passage, "low") == 0;
    voice.setParameter(TB303ParamId::Resonance, release ? 0.82f : low ? 0.12f : 0.40f);

    constexpr float notes[] = {110.0f, 164.8138f, 220.0f, 130.8128f};
    const int noteFrames = rate * 2 / 5;
    // Use integer wall-clock landmarks shared by both sample rates.
    const int total = release ? rate : 4 * noteFrames;
    for (int i = 0; i < total; ++i) {
        if (release) {
            if (i == 0) voice.startNote(notes[0], true, false);
            if (i == rate / 10) voice.release();
        } else {
            if (i % noteFrames == 0) voice.startNote(notes[i / noteFrames], (i / noteFrames) % 2 != 0, false);
            if (i % noteFrames == noteFrames * 4 / 5) voice.release();
        }
        if (sweep) {
            voice.setParameter(TB303ParamId::Resonance, 0.05f + 0.50f * i / total + 0.30f * (i >= 2 * noteFrames));
        }
        const float sample = voice.process();
        std::fwrite(&sample, sizeof(sample), 1, stdout);
    }
}

void render_hit(int sampleRate, bool early, int lane, bool accent) {
#if defined(EARLY_REFERENCE)
    DrumSynthVoice drums(sampleRate);
#elif defined(STOCK_REFERENCE)
    TR808DrumSynthVoice drums(sampleRate);
#else
    TR808DrumSynthVoice drums(sampleRate, early ? TR808DrumSynthVoice::Clap::Early
                                                : TR808DrumSynthVoice::Clap::Filtered);
#endif
    using Kit = decltype(drums);
    constexpr void (Kit::*trigger[])(bool) = {
        &Kit::triggerKick, &Kit::triggerSnare, &Kit::triggerHat, &Kit::triggerOpenHat,
        &Kit::triggerMidTom, &Kit::triggerHighTom, &Kit::triggerRim, &Kit::triggerClap,
    };
    constexpr float (Kit::*process[])() = {
        &Kit::processKick, &Kit::processSnare, &Kit::processHat, &Kit::processOpenHat,
        &Kit::processMidTom, &Kit::processHighTom, &Kit::processRim, &Kit::processClap,
    };
    std::srand(12345);
    (drums.*trigger[lane])(accent);
    for (int i = 0; i < sampleRate / 2; ++i) {
        const float sample = (drums.*process[lane])();
        std::fwrite(&sample, sizeof(sample), 1, stdout);
    }
}

int main(int argc, char** argv) {
    if (argc == 6 && std::strcmp(argv[1], "osc") == 0) {
        const int rate = std::atoi(argv[2]);
        const int osc = std::atoi(argv[3]);
        const int filter = std::atoi(argv[4]);
        if (rate <= 0 || osc < 0 || osc > 5 || filter < 0 || filter > 3 ||
            (std::strcmp(argv[5], "phrase") && std::strcmp(argv[5], "low") &&
             std::strcmp(argv[5], "sweep") && std::strcmp(argv[5], "release"))) return 2;
        render_voice(rate, osc, filter, argv[5]);
    } else if (argc == 6 && std::strcmp(argv[1], "hit") == 0) {
        const int lane = std::atoi(argv[4]);
        if (lane < 0 || lane >= 8) return 2;
        render_hit(std::atoi(argv[2]), std::atoi(argv[3]), lane, std::atoi(argv[5]));
    } else {
        return 2;
    }
}
