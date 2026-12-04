// SPDX-License-Identifier: MIT
// Create the deterministic physical performance workload in XDG_DATA_HOME.
#include "miniacid_engine.h"
#include "scene_session.h"
#include <cassert>
#include <cstdint>

int main() {
    model::SceneSession storage;
    MiniAcid engine(44100, &storage);
    engine.init();
    engine.setBpm(160);
    const bool* hits[] = {engine.patternKickSteps(), engine.patternSnareSteps(), engine.patternHatSteps(),
        engine.patternOpenHatSteps(), engine.patternMidTomSteps(), engine.patternHighTomSteps(),
        engine.patternRimSteps(), engine.patternClapSteps()};
    for (int step = 0; step < 16; ++step) {
        for (int lane = 0; lane < 8; ++lane) if (!hits[lane][step]) engine.toggleDrumStep(lane, step);
        engine.setDrumAccentStep(step, true);
        for (int synth = 0; synth < 2; ++synth) engine.adjust303StepNote(synth, step, 1 + synth);
    }
    auto* lane = engine.editAutomationLaneDrum(DrumAutomationParamId::DrumEngine);
    const char* labels[] = {"808", "909", "606", "808 Early", "CR-78", "6W6", "8W8", "9W9"};
    lane->setOptions(labels, 8);
    assert(lane->ensureCapacity(16));
    lane->enabled = true;
    lane->nodeCount = 16;
    for (int i = 0; i < 16; ++i) lane->nodes()[i] = {static_cast<uint8_t>(i), static_cast<uint8_t>(i % 8)};
    assert(engine.saveSceneAs("baseline-busy"));
    assert(storage.flush() == model::SceneSession::Flush::Saved);
}
