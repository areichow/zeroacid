// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>

static void checkHats(DrumSynthVoice& voice) {
    using Trigger = void (DrumSynthVoice::*)(bool);
    using Process = float (DrumSynthVoice::*)();
    constexpr Trigger triggers[] = {&DrumSynthVoice::triggerKick, &DrumSynthVoice::triggerSnare,
        &DrumSynthVoice::triggerHat, &DrumSynthVoice::triggerOpenHat, &DrumSynthVoice::triggerMidTom,
        &DrumSynthVoice::triggerHighTom, &DrumSynthVoice::triggerRim, &DrumSynthVoice::triggerClap};
    constexpr Process process[] = {&DrumSynthVoice::processKick, &DrumSynthVoice::processSnare,
        &DrumSynthVoice::processHat, &DrumSynthVoice::processOpenHat, &DrumSynthVoice::processMidTom,
        &DrumSynthVoice::processHighTom, &DrumSynthVoice::processRim, &DrumSynthVoice::processClap};
    for (int frame = 0; frame < 22050; ++frame) {
        if (frame % 1764 == 0) for (auto trigger : triggers) (voice.*trigger)(true);
        if (frame % 1764 == 882) voice.triggerHat(false);
        for (auto sample : process) assert(std::isfinite((voice.*sample)()));
    }
}

int main() {
    OriginalTR606DrumSynthVoice tr606(44100);
    OriginalTR808DrumSynthVoice tr808(44100);
    TR808DrumSynthVoice early(44100, TR808DrumSynthVoice::Clap::Early);
    TR909DrumSynthVoice tr909(44100);
    CR78DrumSynthVoice cr78(44100);
    for (auto* kit : std::array<DrumSynthVoice*,5>{&tr606, &tr808, &early, &tr909, &cr78}) checkHats(*kit);
    MiniAcid engine(44100, nullptr);
    engine.init();
    engine.setBpm(160);
    engine.setParameter(MiniAcidParamId::MainVolume, 1.f);
    engine.setParameter(MiniAcidParamId::DrumReverbMix, .15f);
    const bool* hits[] = {engine.patternKickSteps(), engine.patternSnareSteps(), engine.patternHatSteps(),
        engine.patternOpenHatSteps(), engine.patternMidTomSteps(), engine.patternHighTomSteps(),
        engine.patternRimSteps(), engine.patternClapSteps()};
    for (int step = 0; step < 16; ++step) {
        for (int lane = 0; lane < 8; ++lane)
            if (!hits[lane][step]) engine.toggleDrumStep(lane, step);
        engine.setDrumAccentStep(step, true);
        engine.adjust303StepNote(0, step, step % 7);
        engine.adjust303StepNote(1, step, 7 - step % 7);
    }
    auto* lane = engine.editAutomationLaneDrum(DrumAutomationParamId::DrumEngine);
    const char* labels[]{"808","909","606","808 Early","CR-78","6W6","8W8","9W9"};
    lane->setOptions(labels, 8);
    assert(lane->ensureCapacity(16));
    lane->enabled = true;
    for (int i = 0; i < 16; ++i) lane->nodes()[i] = {static_cast<uint8_t>(i), static_cast<uint8_t>(i % 8)};
    lane->nodeCount = 16;
    engine.start();
    std::array<int16_t,256> pcm;
    std::array<bool,8> kits{};
    int peak = 0, clipped = 0, maxJump = 0, previous = 0;
    const auto start = std::chrono::steady_clock::now();
    for (int block = 0; block < 2000; ++block) {
        engine.generateAudioBuffer(pcm.data(), pcm.size());
        kits[engine.drumParameter(DrumAutomationParamId::DrumEngine).optionIndex()] = true;
        for (int sample : pcm) {
            peak = std::max(peak, std::abs(sample));
            if (std::abs(sample) >= 32760) ++clipped;
            maxJump = std::max(maxJump, std::abs(sample - previous));
            previous = sample;
        }
    }
    for (const bool played : kits) assert(played);
    std::printf("512000 master frames in %.3f s, peak %d, clipped %d, max adjacent delta %d\n",
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count(), peak, clipped, maxJump);
    // The original 606/808 bus intentionally retains its pre-redesign gain.
    // This extreme all-voices-accented pattern clips; guard against a major increase.
    assert(peak > 1000 && clipped < 40000);
    MiniAcid transition(44100, nullptr);
    transition.init();
    transition.setDrumEngine("909");
    transition.setExternalMonitor(true);
    transition.setParameter(MiniAcidParamId::DrumReverbMix, 0.f);
    transition.triggerExternalDrum(0, false);
    std::array<int16_t,100> first{};
    transition.generateAudioBuffer(first.data(), first.size());
    transition.setDrumEngine("CR-78");
    transition.generateAudioBuffer(pcm.data(), pcm.size());
    assert(std::abs(first.back()) > 1000 && std::abs(first.back() - pcm.front()) <= 2);
    // Float outputs are checked before the saturating PCM conversion.
    cr78.reset();
    cr78.triggerRim(false);
    cr78.triggerClap(true);
    for (int i = 0; i < 44100; ++i) {
        const auto guiro = cr78.processRim(), tambourine = cr78.processClap();
        assert(std::isfinite(guiro) && std::isfinite(tambourine));
        if (i > 33075) assert(std::abs(guiro) + std::abs(tambourine) < .001);
    }
}
