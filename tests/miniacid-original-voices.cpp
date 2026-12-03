// SPDX-License-Identifier: MIT
#ifdef MINIACID_REFERENCE
#include "mini_drumvoices.h"
#else
#include "original_drumvoices.h"
#endif
#include <cstdio>
#include <cstdlib>
#include <memory>

int main() {
    using Trigger = void (DrumSynthVoice::*)(bool);
    using Process = float (DrumSynthVoice::*)();
    const Trigger triggers[] = {&DrumSynthVoice::triggerKick, &DrumSynthVoice::triggerSnare,
        &DrumSynthVoice::triggerHat, &DrumSynthVoice::triggerOpenHat, &DrumSynthVoice::triggerMidTom,
        &DrumSynthVoice::triggerHighTom, &DrumSynthVoice::triggerRim, &DrumSynthVoice::triggerClap};
    const Process process[] = {&DrumSynthVoice::processKick, &DrumSynthVoice::processSnare,
        &DrumSynthVoice::processHat, &DrumSynthVoice::processOpenHat, &DrumSynthVoice::processMidTom,
        &DrumSynthVoice::processHighTom, &DrumSynthVoice::processRim, &DrumSynthVoice::processClap};
    for (int kit = 0; kit < 2; ++kit) for (int lane = 0; lane < 8; ++lane) for (int accent = 0; accent < 2; ++accent) {
        std::srand(78);
        std::unique_ptr<DrumSynthVoice> voice;
#ifdef MINIACID_REFERENCE
        if (kit == 0) voice.reset(new TR606DrumSynthVoice(22050));
        else voice.reset(new TR808DrumSynthVoice(22050));
#else
        if (kit == 0) voice.reset(new OriginalTR606DrumSynthVoice(22050));
        else voice.reset(new OriginalTR808DrumSynthVoice(22050));
#endif
        (voice.get()->*triggers[lane])(accent != 0);
        for (int frame = 0; frame < 44100; ++frame) {
            float mix = 0.f;
            for (auto p : process) mix += (voice.get()->*p)();
            if (fwrite(&mix, sizeof(mix), 1, stdout) != 1) return 1;
        }
    }
}
