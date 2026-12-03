// SPDX-License-Identifier: MIT
#include "scene_session.h"

#include "scenes.h"
#include "data_home.h"

#include <cerrno>
#include <cstdio>
#include <fstream>
#include <utility>

namespace model {
namespace fs = std::filesystem;

namespace {
bool valid_name(const std::string& name) {
    return !name.empty() && name.size() <= 64 &&
           name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") == std::string::npos;
}

std::string read_file(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

bool replace_file(const fs::path& path, const std::string& data) {
    fs::path temporary;
    FILE* output = nullptr;
    for (unsigned suffix = 0; suffix < 1000; ++suffix) {
        temporary = path;
        temporary += suffix ? ".tmp-" + std::to_string(suffix) : ".tmp";
        output = std::fopen(temporary.string().c_str(), "wbx");
        if (output || errno != EEXIST) break;
    }
    if (!output) return false;

    const bool written = std::fwrite(data.data(), 1, data.size(), output) == data.size();
    const bool closed = std::fclose(output) == 0;
    std::error_code error;
    if (written && closed) {
        fs::rename(temporary, path, error);
        if (!error) return true;
    }
    fs::remove(temporary, error);
    return false;
}
}

void SceneSession::initializeStorage() {
    directory_ = data_home();
    if (directory_.empty()) return;

    std::error_code error;
    // Discover imports first. A native save with the same name wins,
    // independent of directory iteration order. Never modify imports here.
    for (const auto* extension : {".json", ".adv"}) {
        error.clear();
        for (fs::directory_iterator it(directory_, error), end; !error && it != end; it.increment(error)) {
            const auto& path = it->path();
            const auto name = path.stem().string();
            std::error_code entry_error;
            if (path.extension() == extension && valid_name(name) && it->is_regular_file(entry_error)) {
                scenes_.insert_or_assign(name, read_file(path));
            }
        }
    }
    const auto selected = read_file(directory_ / "current");
    if (scenes_.count(selected)) current_ = last_observed_ = persisted_ = selected;
}

void SceneSession::onStartupLoadFailure() {
    if (!scenes_.count(current_)) return;
    recovered_at_startup_ = true;
    current_ = "recovery";
    for (unsigned suffix = 1; scenes_.count(current_); ++suffix) {
        current_ = "recovery-" + std::to_string(suffix);
    }
    last_observed_ = current_;
}

SceneSession::Flush SceneSession::flush() {
    const bool selected = current_ != last_observed_;
    last_observed_ = current_;
    if (!std::exchange(flush_requested_, false) && !selected) return Flush::Idle;
    if (dirty_.empty() && current_ == persisted_) return Flush::Idle;
    if (directory_.empty()) return Flush::Failed;

    std::error_code error;
    fs::create_directories(directory_, error);
    if (error) return Flush::Failed;
    const bool saving = !dirty_.empty();
    for (auto it = dirty_.begin(); it != dirty_.end();) {
        if (!replace_file(directory_ / (*it + ".adv"), scenes_.at(*it))) return Flush::Failed;
        it = dirty_.erase(it);
    }
    if (current_ != persisted_) {
        if (!replace_file(directory_ / "current", current_)) return Flush::Failed;
        persisted_ = current_;
    }
    return saving ? Flush::Saved : Flush::Selected;
}


bool SceneSession::readScene(std::string& out) {
    const auto scene = scenes_.find(current_);
    if (scene == scenes_.end()) return false;
    out = scene->second;
    return true;
}

bool SceneSession::writeScene(const std::string& data) {
    scenes_.insert_or_assign(current_, data);
    dirty_.insert(current_);
    flush_requested_ = true;
    return true;
}

bool SceneSession::readScene(SceneManager& manager) {
    const auto scene = scenes_.find(current_);
    return scene != scenes_.end() && manager.loadScene(scene->second);
}

bool SceneSession::writeScene(const SceneManager& manager) {
    return writeScene(manager.dumpCurrentScene());
}

std::vector<std::string> SceneSession::getAvailableSceneNames() const {
    std::vector<std::string> names;
    for (const auto& scene : scenes_) names.push_back(scene.first);
    return names;
}

bool SceneSession::setCurrentSceneName(const std::string& name) {
    if (!valid_name(name)) return false;
    current_ = name;
    return true;
}

} // namespace model
