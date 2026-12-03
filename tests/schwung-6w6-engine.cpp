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
class MemoryStorage final : public SceneStorage {
public:
    void initializeStorage() override {}
    bool readScene(std::string& out) override { out = json; return !json.empty(); }
    bool writeScene(const std::string& data) override { json = data; return true; }
    bool readScene(SceneManager& manager) override { return !json.empty() && manager.loadScene(json); }
    bool writeScene(const SceneManager& manager) override { return writeScene(manager.dumpCurrentScene()); }
    std::vector<std::string> getAvailableSceneNames() const override { return {"test"}; }
    std::string getCurrentSceneName() const override { return "test"; }
    bool setCurrentSceneName(const std::string& name) override { return name == "test"; }
    std::string json;
};

static double lateKick(MiniAcid& engine, int handle, float decay) {
    engine.setKitParameter(handle, decay);
    engine.setExternalMonitor(true);
    engine.triggerExternalDrumVelocity(0, 127);
    std::array<int16_t, 16384> pcm{};
    engine.generateAudioBuffer(pcm.data(), pcm.size());
    engine.releaseExternalDrums();
    double energy = 0.0;
    for (size_t i = 8820; i < pcm.size(); ++i) energy += double(pcm[i]) * pcm[i];
    return energy;
}

static void exerciseDecay() {
    MemoryStorage storage;
    const int handle = kitParameterHandle("6w6/kick/bd_decay");
    assert(handle >= 0);
    {
        MiniAcid engine(44100, &storage);
        engine.init();
        engine.setDrumEngine("6W6");
        assert(engine.kitParameterBase(handle) == kitParameters()[handle].control.value());
        const double shortEnergy = lateKick(engine, handle, 0);
        engine.stop();
        const double longEnergy = lateKick(engine, handle, 127);
        assert(longEnergy > shortEnergy + 100000.0);
        engine.stop();

        const auto& cutoff = synthParameterDescriptor(TB303ParamId::Cutoff);
        engine.setSynthControl(cutoff, 321, 0);
        engine.setSynthControl(cutoff, 654, 1);
        assert(engine.parameter303(TB303ParamId::Cutoff, 0).value() == 321);
        assert(engine.parameter303(TB303ParamId::Cutoff, 1).value() == 654);
        engine.setKitParameter(handle, 44);
        engine.setDrumBankIndex(2);
        engine.setDrumPatternIndex(3);
        auto* lane = engine.editKitAutomationLane(handle);
        assert(lane && lane->ensureCapacity(2));
        lane->nodes()[0] = {0, 255};
        lane->nodes()[1] = {2, 0};
        lane->nodeCount = 2;
        lane->enabled = true;
        engine.start();
        int16_t sample{};
        engine.generateAudioBuffer(&sample, 1);
        assert(engine.kitParameterLive(handle) == 127);
        assert(engine.saveSceneAs("test"));
    }
    MiniAcid reopened(44100, &storage);
    reopened.init();
    assert(reopened.currentDrumEngineName() == "6W6");
    assert(reopened.kitParameterBase(handle) == 44);
    assert(reopened.kitParameterLive(handle) == 44);
    assert(reopened.kitAutomationLane(handle)->evaluate(1) == 128);
    reopened.setDrumPatternIndex(2);
    assert(!reopened.kitAutomationLane(handle));
    reopened.setDrumPatternIndex(3);
    assert(reopened.kitAutomationLane(handle)->enabled);
    reopened.start();
    int16_t sample{};
    reopened.generateAudioBuffer(&sample, 1);
    assert(reopened.kitParameterLive(handle) == 127);
    reopened.stop();
    assert(reopened.kitParameterLive(handle) == 44);
}

int main() {
    exerciseDecay();
    MiniAcid engine(44100, nullptr);
    const auto kits = engine.getAvailableDrumEngines();
    assert(kits.size() == 8 && kits[5] == "6W6");
    for (int lane = 0; lane < 8; ++lane) {
        const auto quiet = hit(lane, 48), loud = hit(lane, 127);
        assert(std::memcmp(quiet.data(), loud.data(), sizeof quiet) != 0);
        bool audible = false;
        for (auto sample : loud) if (sample != 0) { audible = true; break; }
        assert(audible);
    }
}
