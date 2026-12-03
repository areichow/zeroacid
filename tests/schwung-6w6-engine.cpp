// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include "midi_input.h"
#include <array>
#include <cassert>
#include <cstdlib>
#include <cstring>

static std::array<int16_t, 4096> hit(int lane, int velocity) {
    std::srand(78);
    MiniAcid engine(44100, nullptr);
    engine.init();
    engine.setDrumEngine("6W6");
    assert(engine.currentDrumEngineName() == "6W6");
    engine.setExternalMonitor(true);
    model::ExternalSettings settings;
    model::MidiInput input;
    input.receive(engine, settings, {0x99, static_cast<uint8_t>(settings.drums[lane].receive_note), static_cast<uint8_t>(velocity)});
    std::array<int16_t, 4096> pcm{};
    engine.generateAudioBuffer(pcm.data(), pcm.size());
    return pcm;
}
int main() {
    MiniAcid engine(44100, nullptr);
    const auto kits = engine.getAvailableDrumEngines();
    assert(kits.size() == 6 && kits[5] == "6W6");
    for (int lane = 0; lane < 8; ++lane) {
        const auto quiet = hit(lane, 48), loud = hit(lane, 127);
        assert(std::memcmp(quiet.data(), loud.data(), sizeof quiet) != 0);
        bool audible = false;
        for (auto sample : loud) if (sample != 0) { audible = true; break; }
        assert(audible);
    }
}
