// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include "scene_session.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;
using Flush = model::SceneSession::Flush;

std::string read_file(const fs::path& path) {
    std::ifstream stream(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
}

void write_file(const fs::path& path, const std::string& bytes) {
    std::ofstream stream(path, std::ios::binary);
    stream << bytes;
    stream.close();
    assert(stream);
}

int main(int argc, char** argv) {
    assert(argc == 4);
    const fs::path directory = fs::path(argv[1]) / "zeroacid";
    const auto original = read_file(argv[2]);
    const auto rev3 = read_file(argv[3]);
    assert(!original.empty() && !rev3.empty());
    fs::create_directories(directory);
    const auto file = [&](const char* name) { return directory / name; };
    write_file(file("original.json"), original);
    write_file(file("both.json"), original);
    write_file(file("both.adv"), rev3);
    write_file(file("legacy.adv"), rev3);
    write_file(file("broken.adv"), "{");
    write_file(file("partial.json"), original.substr(0, original.size() - 1));
    write_file(file("foreign.json"), "{}");

    model::SceneSession storage;
    MiniAcid engine(SAMPLE_RATE, &storage);
    engine.init();
    assert(engine.loadSceneByName("original"));
    assert(engine.bpm() == 120);
    assert(engine.pattern303Steps()[1] == 60);
    const auto* lane = engine.automationLane303(TB303ParamId::Cutoff);
    assert(lane && lane->nodeCount == 3 && lane->nodes()[1].y == 96);
    assert(storage.flush() == Flush::Selected);
    assert(engine.saveSceneAs("good"));
    assert(storage.flush() == Flush::Saved);
    auto before = read_file(file("good.adv"));
    assert(!before.empty());

    for (const auto* invalid : {"broken", "partial", "foreign"}) {
        assert(!engine.loadSceneByName(invalid));
        assert(engine.currentSceneName() == "good");
        assert(engine.bpm() == 120 && engine.pattern303Steps()[1] == 60);
        assert(lane->nodeCount == 3 && lane->nodes()[1].y == 96);
        assert(storage.flush() == Flush::Idle);
        assert(read_file(file("current")) == "good");
        assert(read_file(file("good.adv")) == before);
    }
    assert(read_file(file("broken.adv")) == "{");
    assert(read_file(file("partial.json")) == original.substr(0, original.size() - 1));
    assert(engine.saveSceneAs("good"));
    assert(storage.flush() == Flush::Saved);
    assert(read_file(file("good.adv")) == before);

    {
        model::SceneSession restored;
        MiniAcid reopened(SAMPLE_RATE, &restored);
        reopened.init();
        assert(reopened.currentSceneName() == "good");
        assert(reopened.saveSceneAs("good"));
        assert(restored.flush() == Flush::Saved);
        assert(read_file(file("good.adv")) == before);
    }

    assert(engine.loadSceneByName("legacy"));
    const float old_bpm = engine.bpm();
    assert(engine.loadSceneByName("both"));
    assert(engine.bpm() == old_bpm && old_bpm != 120);
    assert(read_file(file("both.adv")) == rev3);
    assert(read_file(file("both.json")) == original);

    fs::create_directory(file("retry.adv"));
    assert(engine.saveSceneAs("retry"));
    assert(storage.flush() == Flush::Failed);
    assert(read_file(file("current")) == "good");
    fs::remove(file("retry.adv"));
    assert(engine.saveSceneAs(engine.currentSceneName()));
    assert(storage.flush() == Flush::Saved);
    assert(read_file(file("current")) == "retry");

    write_file(file("current"), "broken");
    model::SceneSession recovery;
    MiniAcid fallback(SAMPLE_RATE, &recovery);
    fallback.init();
    assert(recovery.recovered_at_startup());
    assert(fallback.currentSceneName() == "recovery");
    assert(recovery.flush() == Flush::Idle);
    assert(read_file(file("current")) == "broken");
    fallback.start();
    fallback.stop();
    assert(recovery.flush() == Flush::Saved);
    assert(read_file(file("broken.adv")) == "{");
    assert(read_file(file("current")) == "recovery");
    assert(read_file(file("original.json")) == original);
}
