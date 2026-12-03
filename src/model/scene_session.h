// SPDX-License-Identifier: MIT
#pragma once

#include "scene_storage.h"

#include <filesystem>
#include <map>
#include <set>

namespace model {

// Cache accessed by the editor under the engine lock. Flush on the GUI thread
// after releasing that lock.
class SceneSession final : public SceneStorage {
public:
    void initializeStorage() override;
    void onStartupLoadFailure() override;
    bool recovered_at_startup() const { return recovered_at_startup_; }
    enum class Flush { Idle, Selected, Saved, Failed };
    Flush flush();
    bool readScene(std::string& out) override;
    bool writeScene(const std::string& data) override;
    bool readScene(SceneManager& manager) override;
    bool writeScene(const SceneManager& manager) override;
    std::vector<std::string> getAvailableSceneNames() const override;
    std::string getCurrentSceneName() const override { return current_; }
    bool setCurrentSceneName(const std::string& name) override;

private:
    std::filesystem::path directory_;
    std::set<std::string> dirty_;
    std::string last_observed_ = "default";
    std::string persisted_ = "default";
    bool recovered_at_startup_ = false;
    bool flush_requested_ = false;
    std::string current_ = "default";
    std::map<std::string, std::string> scenes_;
};

} // namespace model
