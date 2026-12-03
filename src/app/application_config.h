// SPDX-License-Identifier: MIT
#pragma once

#include "external_settings.h"
#include <map>
#include <string>

namespace app {

struct ApplicationConfig {
    bool dark_mode = false;
    model::ExternalSettings external;
    std::map<std::string, std::string> hotkeys;
};

std::string user_config_path(const std::string& factory, std::string& error);
bool load_application_config(const std::string& path, ApplicationConfig& config, std::string& error);
bool save_application_config(const std::string& path, const ApplicationConfig& config, std::string& error);
}
