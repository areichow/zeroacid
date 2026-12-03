// SPDX-License-Identifier: MIT
#pragma once

#include <cstdlib>
#include <filesystem>

namespace model {

inline std::filesystem::path data_home() {
    if (const char* data = std::getenv("XDG_DATA_HOME"); data && std::filesystem::path(data).is_absolute()) {
        return std::filesystem::path(data) / "zeroacid";
    }
#if defined(_WIN32)
    if (const char* data = std::getenv("LOCALAPPDATA"); data && *data) {
        return std::filesystem::path(data) / "zeroacid";
    }
#endif
    if (const char* home = std::getenv("HOME"); home && std::filesystem::path(home).is_absolute()) {
        return std::filesystem::path(home) / ".local" / "share" / "zeroacid";
    }
    return {};
}

} // namespace model
