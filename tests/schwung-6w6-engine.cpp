// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include "midi_input.h"
#include <array>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <set>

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

static int requireHandle(const std::string& key) {
    const int handle = kitParameterHandle(key);
    assert(handle >= 0);
    return handle;
}

static void checkKitAutomation() {
    MemoryStorage storage;
    MiniAcid engine(44100, &storage);
    engine.init();
    const int decay6 = requireHandle("6w6/kick/bd_decay");
    const int decay8 = requireHandle("8w8/kick/bd_decay");
    const int delay = requireHandle("8w8/delay/dly_time");
    assert(kitParameters()[delay].control.optionCount() == 13);
    engine.setDrumEngine("6W6");
    engine.setKitParameter(decay6, 55);
    engine.setKitParameter(decay8, 77);
    engine.setKitParameter(delay, 999);
    assert(engine.kitParameterBase(delay) == 12);
    engine.setSynthControl(synthParameterDescriptor(TB303ParamId::MainVolume), .25f, 1);
    auto* bass = engine.editAutomationLane303(TB303ParamId::MainVolume, 1);
    assert(bass->ensureCapacity(1));
    bass->nodes()[0] = {0, 255};
    bass->nodeCount = 1;
    bass->enabled = true;

    constexpr AutomationNode decayNodes[] = {{0, 255}, {2, 0}};
    auto* decayLane = engine.editKitAutomationLane(decay6);
    assert(decayLane->ensureCapacity(2));
    std::copy_n(decayNodes, 2, decayLane->nodes());
    decayLane->nodeCount = 2;
    decayLane->enabled = true;
    const AutomationNode enumNodes[] = {{0, 12}, {2, 11}};
    auto* delayLane = engine.editKitAutomationLane(delay);
    assert(delayLane->replaceWithOptions(kitParameters()[delay].control, enumNodes, 2));
    assert(delayLane->nativeOption(delayLane->evaluate(1)) == 12);
    assert(delayLane->nativeOption(delayLane->evaluate(2)) == 11);
    delayLane->enabled = true;

    engine.start();
    int16_t sample{};
    engine.generateAudioBuffer(&sample, 1);
    assert(engine.kitParameterLive(decay6) == 127);
    assert(engine.parameter303(TB303ParamId::MainVolume, 1).value() == 1.f);
    assert(engine.parameter303(TB303ParamId::MainVolume, 0).value() == .8f);
    engine.setDrumEngine("8W8");
    engine.generateAudioBuffer(&sample, 1);
    assert(engine.kitParameterLive(decay8) == 77);
    assert(engine.kitParameterLive(delay) == 12);
    engine.setDrumEngine("6W6");
    assert(engine.kitParameterLive(decay6) == 55);
    // Same-step kit selection must precede the engine-specific lane.
    auto* kit = engine.editAutomationLaneDrum(DrumAutomationParamId::DrumEngine);
    const AutomationNode kitNode[] = {{0, 5}};
    assert(kit->replaceWithOptions(engine.drumParameter(DrumAutomationParamId::DrumEngine), kitNode, 1));
    kit->enabled = true;
    engine.setDrumEngine("8W8");
    engine.start();
    engine.generateAudioBuffer(&sample, 1);
    assert(engine.drumKitIndex() == 5 && engine.kitParameterLive(decay6) == 127);
    assert(engine.saveSceneAs("test"));
    assert(engine.loadSceneByName("test"));
    assert(engine.drumKitIndex() == 6 && engine.kitParameterLive(decay8) == 77);
    assert(engine.kitAutomationLane(decay6)->hasNodes());
    assert(engine.kitAutomationLane(delay)->optionCount == 13);
    assert(engine.synthParameterBase(TB303ParamId::MainVolume, 1) == .25f);
    assert(engine.synthParameterBase(TB303ParamId::MainVolume, 0) == .8f);
}

static void checkCatalogAndReturns() {
    MiniAcid engine(44100, nullptr);
    engine.init();
    const auto names = engine.getAvailableDrumEngines();
    std::set<std::string> keys;
    for (int kit = 0; kit < 8; ++kit) {
        const auto range = kitParameterRange(kit);
        assert(range.last > range.first);
        std::printf("%s: %d automatable kit controls\n", names[kit].c_str(), range.last - range.first);
        engine.setDrumEngine(names[kit]);
        for (int handle = range.first; handle < range.last; ++handle) {
            const auto& descriptor = kitParameters()[handle];
            assert(descriptor.automatable && descriptor.engine == kit && keys.insert(descriptor.key).second);
            assert(kitParameterHandle(descriptor.key) == handle);
            const auto& control = descriptor.control;
            assert(control.min() <= control.value() && control.value() <= control.max());
            assert(control.step() > 0 && control.optionCount() <= kAutomationMaxOptions);
            for (int choice = 0; choice < control.optionCount(); ++choice)
                assert(std::strlen(control.optionLabelAt(choice)) < kAutomationOptionLabelMaxLen);
            engine.setKitParameter(handle, control.max());
            assert(engine.kitParameterLive(handle) == control.max());
            engine.setKitParameter(handle, control.min());
            assert(engine.kitParameterLive(handle) == control.min());
        }
    }

    for (const char* name : {"6W6", "8W8", "9W9"}) {
        MiniAcid test(44100, nullptr);
        test.init();
        test.setDrumEngine(name);
        test.setExternalMonitor(true);
        const std::string prefix = drumParameterEngineKey(test.drumKitIndex());
        const std::string snare = prefix == "9w9" ? "/snare/sd_c_" : "/snare/sd_";
        for (const auto fx : {"reverb", "delay"}) {
            const bool reverb = std::strcmp(fx, "reverb") == 0;
            const int send = requireHandle(prefix + snare + (reverb ? "rev" : "dly"));
            const int level = requireHandle(prefix + "/" + fx + (reverb ? "/rev_level" : "/dly_level"));
            test.setKitParameter(send, 127);
            const auto measure = [&](int pot) {
                test.setKitParameter(level, pot);
                test.triggerExternalDrumVelocity(1, 127);
                std::array<int16_t, 32768> pcm{};
                test.generateAudioBuffer(pcm.data(), pcm.size());
                double energy = 0;
                for (size_t i = 18000; i < pcm.size(); ++i) energy += double(pcm[i]) * pcm[i];
                return energy;
            };
            const double dry = measure(0);
            const double wet = measure(127);
            assert(wet > dry + 1000);
            test.setKitParameter(send, 0);
            test.setKitParameter(level, 0);
        }
    }
}

static void checkUnknownAndCapacity() {
    SceneManager manager;
    manager.loadDefaultScene();
    auto& pattern = manager.editCurrentDrumPattern();
    const std::string key = "future-kit/kick/new_control";
    manager.currentScene().kitBase[key] = 81;
    pattern.kitAutomation.push_back({key, {}});
    auto& lane = pattern.kitAutomation.back().lane;
    assert(lane.ensureCapacity(1));
    lane.enabled = true;
    lane.nodeCount = 1;
    lane.nodes()[0] = {1, 211};
    auto& synth = manager.editCurrentSynthPattern(1);
    synth.unavailableAutomation.push_back({"future-synth/effect/new_control", {}});
    auto& future = synth.unavailableAutomation.back().lane;
    assert(future.ensureCapacity(1));
    future.nodeCount = 1;
    future.nodes()[0] = {2, 175};
    const auto saved = manager.dumpCurrentScene();
    assert(manager.loadScene(saved));
    assert(manager.dumpCurrentScene() == saved);

    std::vector<AutomationLane> occupied;
    while (true) {
        occupied.emplace_back();
        if (!occupied.back().ensureCapacity(1)) break;
    }
    auto& surviving = manager.editCurrentDrumPattern().kitAutomation.front().lane;
    assert(!surviving.ensureCapacity(kAutomationMaxNodes));
    assert(surviving.enabled && surviving.nodeCount == 1 && surviving.nodes()[0].y == 211);
    auto invalid = saved;
    invalid.pop_back();
    assert(!manager.loadScene(invalid));
    assert(manager.dumpCurrentScene() == saved);
    for (auto& block : occupied) block.clear();
}

int main() {
    exerciseDecay();
    checkKitAutomation();
    checkCatalogAndReturns();
    checkUnknownAndCapacity();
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
