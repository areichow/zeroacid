// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include "scene_session.h"
#include "components/automation_lane_editor.h"

#include <algorithm>
#include <array>
#include <memory>

#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {
using model::SceneSession;
using T = TB303ParamId;
using D = DrumAutomationParamId;

void node(AutomationLane& lane, int value) {
    assert(lane.ensureCapacity(1));
    lane.nodeCount = 1;
    lane.enabled = true;
    lane.nodes()[0] = {0, static_cast<uint8_t>(value)};
}

bool has_label(const AutomationLane& lane, const std::string& name) {
    for (int i = 0; i < lane.optionCount; ++i) {
        if (const char* label = lane.optionLabelAt(i); label && name == label) return true;
    }
    return false;
}

int option(MiniAcid& engine, T id, int voice) {
    return engine.parameter303(id, voice).optionIndex();
}

void check_independent_voices() {
    const auto setup = [](TB303Voice& voice, int oscillator, int filter, float pitch) {
        voice.setParameter(T::Oscillator, oscillator);
        voice.setParameter(T::FilterType, filter);
        voice.startNote(pitch, true, false);
    };
    TB303Voice a(SAMPLE_RATE), b(SAMPLE_RATE);
    TB303Voice referenceA(SAMPLE_RATE), referenceB(SAMPLE_RATE);
    setup(a, 3, 3, 110);
    setup(referenceA, 3, 3, 110);
    setup(b, 5, 0, 164.8138f);
    setup(referenceB, 5, 0, 164.8138f);
    std::vector<float> expectedA(8192), expectedB(8192);
    for (auto& sample : expectedA) sample = referenceA.process();
    for (auto& sample : expectedB) sample = referenceB.process();
    assert(expectedA != expectedB);
    for (size_t i = 0; i < expectedA.size(); ++i) {
        assert(a.process() == expectedA[i]);
        assert(b.process() == expectedB[i]);
    }
}

void render(MiniAcid& engine) {
    int16_t pcm[AUDIO_BUFFER_SAMPLES];
    engine.start();
    engine.generateAudioBuffer(pcm, AUDIO_BUFFER_SAMPLES);
}
std::array<std::string, SEQ_STEPS> played_kits(MiniAcid& engine) {
    std::array<std::string, SEQ_STEPS> names;
    engine.start();
    int seen = 0;
    for (int i = 0; i < SAMPLE_RATE * 8 && seen < SEQ_STEPS; ++i) {
        int16_t sample;
        engine.generateAudioBuffer(&sample, 1);
        if (engine.currentStep() == seen) names[seen++] = engine.currentDrumEngineName();
    }
    assert(seen == SEQ_STEPS);
    engine.stop();
    return names;
}

void check_full_pool(const std::filesystem::path& folder) {
    constexpr std::array<AutomationNode, 4> legacy{{{0,0}, {5,255}, {10,0}, {15,255}}};
    const std::array<std::string, SEQ_STEPS> expected{{
        "808", "808", "909", "909", "606", "606", "606", "909",
        "909", "808", "808", "808", "909", "909", "606", "606",
    }};
    {
        SceneManager scene;
        scene.loadDefaultScene();
        auto& kit = scene.editCurrentDrumPattern().automation[static_cast<int>(D::DrumEngine)];
        assert(kit.ensureCapacity(legacy.size()));
        kit.enabled = true;
        kit.nodeCount = legacy.size();
        std::copy(legacy.begin(), legacy.end(), kit.nodes());
        std::ofstream(folder / "pressure.adv") << scene.dumpCurrentScene();
        kit.clear();
    }

    // Leave room to parse the four normalized nodes, but none to migrate
    // their discrete changes or add a point to the graph.
    std::vector<std::unique_ptr<AutomationLane>> blockers;
    for (int free = kAutomationPoolNodes - static_cast<int>(legacy.size()); free > 0;) {
        const int count = std::min(free, kAutomationMaxNodes);
        auto lane = std::make_unique<AutomationLane>();
        assert(lane->ensureCapacity(count));
        free -= count;
        blockers.push_back(std::move(lane));
    }

    const auto unchanged = [&](MiniAcid& engine) {
        const auto* kit = engine.automationLaneDrum(D::DrumEngine);
        assert(kit->enabled && !kit->hasOptions() && kit->nodeCount == legacy.size());
        assert(kit->capacity == legacy.size());
        for (size_t i = 0; i < legacy.size(); ++i) {
            assert(kit->nodes()[i].x == legacy[i].x && kit->nodes()[i].y == legacy[i].y);
        }
    };
    const auto edit = [](MiniAcid& engine) {
        const int id = static_cast<int>(D::DrumEngine);
        AutomationLaneAccess access;
        access.isDrumKit = [id](int param) { return param == id; };
        access.parameter = [&](int) -> const Parameter& { return engine.drumParameter(D::DrumEngine); };
        access.lane = [&](int) { return engine.automationLaneDrum(D::DrumEngine); };
        access.editLane = [&](int) { return engine.editAutomationLaneDrum(D::DrumEngine); };
        AudioGuard guard;
        AutomationLaneEditor editor(guard, access, id);
        editor.setFocused(true);
        UIEvent event{};
        event.event_type = MINIACID_KEY_DOWN;
        event.scancode = MINIACID_UP;
        for (int i = 0; i < 3; ++i) assert(editor.handleEvent(event));
        event.scancode = MINIACID_RIGHT;
        for (int i = 0; i < 15; ++i) assert(editor.handleEvent(event));
        event.scancode = MINIACID_NO_SCANCODE;
        event.key = '\n';
        return editor.handleEvent(event);
    };
    {
        SceneSession storage;
        MiniAcid engine(SAMPLE_RATE, &storage);
        engine.init();
        assert(engine.loadSceneByName("pressure"));
        unchanged(engine);
        assert(played_kits(engine) == expected);
        assert(!edit(engine));
        unchanged(engine);
        assert(played_kits(engine) == expected);
        assert(engine.saveSceneAs("pressure"));
        assert(storage.flush() == SceneSession::Flush::Saved);
        engine.editAutomationLaneDrum(D::DrumEngine)->clear();
    }
    {
        SceneSession storage;
        MiniAcid reopened(SAMPLE_RATE, &storage);
        reopened.init();
        assert(reopened.currentSceneName() == "pressure");
        unchanged(reopened);
        assert(played_kits(reopened) == expected);
        blockers.back()->clear();
        assert(edit(reopened));
        const auto* kit = reopened.automationLaneDrum(D::DrumEngine);
        assert(kit->hasOptions() && has_label(*kit, "808 Early"));
        auto edited = expected;
        edited.back() = "808 Early";
        assert(played_kits(reopened) == edited);
        assert(storage.flush() == SceneSession::Flush::Saved);
        reopened.editAutomationLaneDrum(D::DrumEngine)->clear();
    }
    for (auto& lane : blockers) lane->clear();
    {
        SceneSession storage;
        MiniAcid reopened(SAMPLE_RATE, &storage);
        reopened.init();
        auto edited = expected;
        edited.back() = "808 Early";
        assert(played_kits(reopened) == edited);
        reopened.editAutomationLaneDrum(D::DrumEngine)->clear();
    }
}
}

int main(int argc, char** argv) {
    assert(argc == 2);
    check_independent_voices();
    const auto folder = std::filesystem::path(argv[1]) / "zeroacid";
    std::filesystem::create_directories(folder);
    check_full_pool(folder);
    std::filesystem::remove(folder / "current");

    {
        SceneManager rev4;
        rev4.loadDefaultScene();
        auto& synth = rev4.editCurrentSynthPattern(0);
        auto& osc = synth.automation[static_cast<int>(T::Oscillator)];
        const char* labels[] = {"saw", "sqr", "supr"};
        osc.setOptions(labels, 3);
        node(osc, 2);
        node(synth.automation[static_cast<int>(T::FilterType)], 255);
        auto& kit = rev4.editCurrentDrumPattern().automation[static_cast<int>(D::DrumEngine)];
        node(kit, 0);
        assert(kit.ensureCapacity(2));
        kit.nodeCount = 2;
        kit.nodes()[1] = {8, 255};
        std::string serialized = rev4.dumpCurrentScene();
        const std::string field = ",\"filterType\":0";
        for (auto pos = serialized.find(field); pos != std::string::npos; pos = serialized.find(field)) {
            serialized.erase(pos, field.size());
        }
        std::ofstream(folder / "legacy.adv") << serialized;
    }

    SceneSession initial;
    MiniAcid engine(SAMPLE_RATE, &initial);
    engine.init();
    assert(engine.getAvailableDrumEngines() == (std::vector<std::string>{"808", "909", "606", "808 Early", "CR-78", "6W6", "8W8", "9W9"}));
    assert(engine.parameter303(T::Oscillator).optionCount() == 6);
    assert(engine.parameter303(T::FilterType).optionCount() == 4);
    engine.set303Parameter(T::FilterType, 3, 0);
    assert(engine.loadSceneByName("legacy"));
    assert(option(engine, T::FilterType, 0) == 0);
    render(engine);
    assert(option(engine, T::Oscillator, 0) == 2);
    assert(option(engine, T::FilterType, 0) == 2);
    assert(engine.currentDrumEngineName() == "808");
    const auto* legacyKit = engine.automationLaneDrum(D::DrumEngine);
    assert(legacyKit->optionCount == 8);
    assert(legacyKit->evaluate(0) == 0 && legacyKit->evaluate(4) == 1);
    assert(legacyKit->evaluate(8) == 2 && legacyKit->evaluate(15) == 2);

    engine.stop();
    engine.clearAutomationLane303(T::Oscillator, 0);
    engine.clearAutomationLane303(T::FilterType, 0);
    auto* drum = engine.editAutomationLaneDrum(D::DrumEngine);
    drum->clear();
    const char* kits[] = {"808", "909", "606", "808 Early"};
    drum->setOptions(kits, 4);
    node(*drum, 3);

    engine.set303Parameter(T::Oscillator, 3, 0);
    engine.set303Parameter(T::Oscillator, 5, 1);
    engine.set303Parameter(T::FilterType, 3, 0);
    engine.set303Parameter(T::FilterType, 0, 1);
    engine.setDrumEngine("808 Early");
    auto* osc = engine.editAutomationLane303(T::Oscillator, 0);
    const char* oscLabels[] = {"saw", "sqr", "supr", "juno", "analog", "pwm"};
    osc->setOptions(oscLabels, 6);
    node(*osc, 4);
    auto* filter = engine.editAutomationLane303(T::FilterType, 0);
    const char* filterLabels[] = {"lp", "bp", "hp", "AJR LP"};
    filter->setOptions(filterLabels, 4);
    node(*filter, 3);
    assert(engine.saveSceneAs("ajr"));
    assert(initial.flush() == SceneSession::Flush::Saved);

    SceneSession restored;
    MiniAcid reopened(SAMPLE_RATE, &restored);
    reopened.init();
    assert(reopened.currentSceneName() == "ajr");
    assert(option(reopened, T::Oscillator, 0) == 3 && option(reopened, T::Oscillator, 1) == 5);
    assert(option(reopened, T::FilterType, 0) == 3 && option(reopened, T::FilterType, 1) == 0);
    assert(reopened.currentDrumEngineName() == "808 Early");
    assert(has_label(*reopened.automationLane303(T::Oscillator), "analog"));
    assert(has_label(*reopened.automationLane303(T::FilterType), "AJR LP"));
    assert(has_label(*reopened.automationLaneDrum(D::DrumEngine), "808 Early"));
    render(reopened);
    assert(option(reopened, T::Oscillator, 0) == 4 && option(reopened, T::Oscillator, 1) == 5);
    assert(option(reopened, T::FilterType, 0) == 3 && option(reopened, T::FilterType, 1) == 0);
    assert(reopened.currentDrumEngineName() == "808 Early");
    reopened.stop();
    auto* kitLane = reopened.editAutomationLaneDrum(D::DrumEngine);
    const char* extended[] = {"808", "909", "606", "808 Early", "CR-78"};
    kitLane->clear();
    kitLane->setOptions(extended, 5);
    assert(kitLane->ensureCapacity(2));
    kitLane->nodeCount = 2;
    kitLane->nodes()[0] = {0, 4};
    kitLane->nodes()[1] = {8, 1};
    kitLane->enabled = true;
    reopened.setDrumEngine("CR-78");
    assert(reopened.saveSceneAs("cr78"));
    assert(restored.flush() == SceneSession::Flush::Saved);
    SceneSession finalSession;
    MiniAcid finalEngine(SAMPLE_RATE, &finalSession);
    finalEngine.init();
    assert(finalEngine.isCR78());
    const auto played = played_kits(finalEngine);
    for (int i = 0; i < 16; ++i) assert(played[i] == (i < 8 ? "CR-78" : "909"));
    finalEngine.stop();
    auto* six = finalEngine.editAutomationLaneDrum(D::DrumEngine);
    const char* sixLabels[] = {"808", "909", "606", "808 Early", "CR-78", "6W6"};
    six->clear();
    six->setOptions(sixLabels, 6);
    assert(six->ensureCapacity(2));
    six->nodeCount = 2;
    six->nodes()[0] = {0, 5};
    six->nodes()[1] = {8, 1};
    six->enabled = true;
    finalEngine.setDrumEngine("6W6");
    assert(finalEngine.saveSceneAs("sixw6"));
    assert(finalSession.flush() == SceneSession::Flush::Saved);
    SceneSession sixSession;
    MiniAcid sixEngine(SAMPLE_RATE, &sixSession);
    sixEngine.init();
    assert(sixEngine.is6W6());
    const auto sixPlayed = played_kits(sixEngine);
    for (int i = 0; i < 16; ++i) assert(sixPlayed[i] == (i < 8 ? "6W6" : "909"));
    sixEngine.stop();
    auto* eight = sixEngine.editAutomationLaneDrum(D::DrumEngine);
    const char* sevenLabels[] = {"808", "909", "606", "808 Early", "CR-78", "6W6", "8W8"};
    eight->clear();
    eight->setOptions(sevenLabels, 7);
    assert(eight->ensureCapacity(2));
    eight->nodeCount = 2;
    eight->nodes()[0] = {0, 6};
    eight->nodes()[1] = {8, 5};
    eight->enabled = true;
    sixEngine.setDrumEngine("8W8");
    assert(sixEngine.saveSceneAs("eightw8"));
    assert(sixSession.flush() == SceneSession::Flush::Saved);
    SceneSession eightSession;
    MiniAcid eightEngine(SAMPLE_RATE, &eightSession);
    eightEngine.init();
    assert(eightEngine.is8W8());
    const auto eightPlayed = played_kits(eightEngine);
    for (int i = 0; i < 16; ++i) assert(eightPlayed[i] == (i < 8 ? "8W8" : "6W6"));
    eightEngine.stop();
    auto* all = eightEngine.editAutomationLaneDrum(D::DrumEngine);
    const char* allLabels[] = {"808", "909", "606", "808 Early", "CR-78", "6W6", "8W8", "9W9"};
    all->clear();
    all->setOptions(allLabels, 8);
    assert(all->ensureCapacity(8));
    all->nodeCount = 8;
    for (int i = 0; i < 8; ++i) all->nodes()[i] = {static_cast<uint8_t>(i * 2), static_cast<uint8_t>(i)};
    all->enabled = true;
    eightEngine.setDrumEngine("9W9");
    assert(eightEngine.saveSceneAs("allkits"));
    assert(eightSession.flush() == SceneSession::Flush::Saved);
    SceneSession allSession;
    MiniAcid allEngine(SAMPLE_RATE, &allSession);
    allEngine.init();
    assert(allEngine.is9W9());
    const auto allPlayed = played_kits(allEngine);
    for (int i = 0; i < 16; ++i) assert(allPlayed[i] == allLabels[i / 2]);
    // Kit selection must keep lane contents, and song playback must honor the
    // same saved eight-option automation as pattern playback.
    std::array<bool, SEQ_STEPS> kick{};
    std::copy_n(allEngine.patternKickSteps(), SEQ_STEPS, kick.begin());
    for (const char* label : allLabels) {
        allEngine.setDrumEngine(label);
        assert(std::equal(kick.begin(), kick.end(), allEngine.patternKickSteps()));
    }
    const int drumPattern = songPatternFromBank(allEngine.currentDrumBankIndex(),
                                                allEngine.currentDrumPatternIndex());
    allEngine.setSongPattern(0, SongTrack::Drums, drumPattern);
    allEngine.setSongPosition(0);
    allEngine.setSongMode(true);
    const auto songPlayed = played_kits(allEngine);
    for (int i = 0; i < 16; ++i) assert(songPlayed[i] == allLabels[i / 2]);
}
