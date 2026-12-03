// SPDX-License-Identifier: MIT
#pragma once

#include "linux_input.h"
#include <algorithm>
#include <cctype>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace app {

class Hotkeys {
    struct Binding {
        const char* context;
        const char* action;
        const char* factory;
    };
    static constexpr Binding bindings_[] = {
        {"global", "setup", "Ctrl+U"}, {"global", "quit", "Ctrl+Q"},
        {"global", "record", "Ctrl+R"}, {"global", "save", "Ctrl+S"},
        {"global", "play", "Space"}, {"global", "song_mode", "Ctrl+P"},
        {"global", "help", "Esc"}, {"global", "previous_subpage", "Alt+L"},
        {"global", "next_subpage", "Alt+M"},
        {"global", "previous_page", "["}, {"global", "next_page", "]"},
        {"global", "tempo_down", "K"}, {"global", "tempo_up", "L"},
        {"global", "master_down", "-"}, {"global", "master_up", "="},
        {"global", "mute_303a", "1"}, {"global", "mute_303b", "2"},
        {"global", "mute_kick", "3"}, {"global", "mute_snare", "4"},
        {"global", "mute_hat", "5"}, {"global", "mute_open_hat", "6"},
        {"global", "mute_mid_tom", "7"}, {"global", "mute_high_tom", "8"},
        {"global", "mute_rim", "9"}, {"global", "mute_clap", "0"},
        {"global", "randomize_303a", "Alt+I"}, {"global", "randomize_303b", "Alt+O"},
        {"global", "randomize_drums", "Alt+P"},
        {"global", "copy", "Ctrl+C"}, {"global", "paste", "Ctrl+V"},
        {"song", "cut", "Ctrl+X"}, {"song", "undo", "Ctrl+Z"}, {"song", "loop", "Ctrl+L"},
        {"automation", "toggle_point", "Enter"}, {"automation", "delete_point", "Backspace"},
        {"automation", "jump_left", "Alt+Left"}, {"automation", "jump_right", "Alt+Right"},
        {"dialog", "close", "Esc"}, {"dialog", "confirm", "Enter"},
        {"dialog", "previous", "Up"}, {"dialog", "next", "Down"},
        {"bass", "transpose_up", "Alt+D"}, {"bass", "transpose_down", "Alt+C"},
        {"bass", "rotate_right", "Alt+F"}, {"bass", "rotate_left", "Alt+V"},
        {"bass", "repeat_half", "Alt+R"},
        {"drums", "rows_up", "Alt+D"}, {"drums", "rows_down", "Alt+C"},
        {"drums", "rotate_right", "Alt+F"}, {"drums", "rotate_left", "Alt+V"},
        {"drums", "repeat_half", "Alt+R"},
        {"bass", "semitone_up", "D"}, {"bass", "semitone_down", "Z"},
        {"bass", "octave_up", "F"}, {"bass", "octave_down", "X"},
        {"params", "cutoff_up", "D"}, {"params", "cutoff_down", "Z"},
        {"params", "resonance_up", "F"}, {"params", "resonance_down", "X"},
        {"params", "envelope_up", "G"}, {"params", "envelope_down", "C"},
        {"params", "decay_up", "H"}, {"params", "decay_down", "V"},
    };

    static std::string lower(std::string value) {
        for (auto& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return value;
    }
    static std::optional<platform::KeyboardEvent> parse(std::string value) {
        platform::KeyboardEvent key{};
        value = lower(value);
        for (;;) {
            const auto split = value.find('+');
            if (split == std::string::npos) break;
            const auto modifier = value.substr(0, split);
            if (modifier == "ctrl" && !key.ctrl) key.ctrl = true;
            else if (modifier == "alt" && !key.alt) key.alt = true;
            else if (modifier == "shift" && !key.shift) key.shift = true;
            else if (modifier == "meta" && !key.meta) key.meta = true;
            else return {};
            value.erase(0, split + 1);
        }
        if (value == "space") key.key = ' ';
        else if (value == "esc") key.key = LV_KEY_ESC;
        else if (value == "backspace") key.key = LV_KEY_BACKSPACE;
        else if (value == "enter") key.key = LV_KEY_ENTER;
        else if (value == "left") key.key = LV_KEY_LEFT;
        else if (value == "right") key.key = LV_KEY_RIGHT;
        else if (value == "up") key.key = LV_KEY_UP;
        else if (value == "down") key.key = LV_KEY_DOWN;
        else if (value == "apostrophe") key.key = 39;
        else if (value.size() == 1 && value[0] >= 33 && value[0] <= 126) key.key = value[0];
        else return {};
        return key;
    }
    static bool equal(platform::KeyboardEvent a, platform::KeyboardEvent b) {
        if (a.key <= 127) a.key = std::tolower(static_cast<unsigned char>(a.key));
        return a.key == b.key && a.ctrl == b.ctrl && a.shift == b.shift && a.alt == b.alt && a.meta == b.meta;
    }

public:
    explicit Hotkeys(const std::map<std::string,std::string>& overrides) {
        for (const auto& [name, value] : overrides) {
            const auto match = std::find_if(std::begin(bindings_), std::end(bindings_), [&](const auto& item) {
                return name == std::string(item.context) + "." + item.action;
            });
            const auto new_key = parse(value);
            bool conflict = false;
            if (match != std::end(bindings_) && new_key) {
                for (const auto& item : bindings_) {
                    const bool modal_pair = (std::string(item.context) == "dialog") !=
                                            (std::string(match->context) == "dialog");
                    if (&item == match || (modal_pair && std::string(item.action) != "quit" &&
                        std::string(match->action) != "quit") || (std::string(item.context) != match->context &&
                        std::string(item.context) != "global" && std::string(match->context) != "global")) continue;
                    const auto chosen = labels_.find(std::string(item.context) + "." + item.action);
                    if (equal(*new_key, *parse(chosen == labels_.end() ? item.factory : chosen->second))) {
                        conflict = true;
                        break;
                    }
                }
            }
            if (match == std::end(bindings_) || !new_key || conflict ||
                ((std::string(match->context) == "global" || std::string(match->context) == "dialog") && !new_key->ctrl && !new_key->alt &&
                 !new_key->meta && new_key->key >= 33 && new_key->key <= 126 &&
                 !equal(*new_key, *parse(match->factory)))) {
                if (!errors.empty()) errors += ", ";
                errors += name;
            } else labels_[name] = value;
        }
    }

    bool resolve(const std::string& context, platform::KeyboardEvent& key) const {
        bool original = false;
        for (const auto& item : bindings_) {
            const std::string scope = item.context;
            if (scope != context && scope != "global") continue;
            // Keep modal typing, Escape and existing dialog controls intact.
            if (context == "dialog" && scope != "dialog" && std::string(item.action) != "quit") continue;
            const auto found = labels_.find(scope + "." + item.action);
            if (found == labels_.end()) continue;
            auto canonical = *parse(item.factory);
            if (equal(key, *parse(found->second))) {
                canonical.repeat = key.repeat;
                key = canonical;
                return true;
            }
            original |= equal(key, canonical);
        }
        return !original;
    }

    std::string label(const std::string& name, const char* factory) const {
        const auto found = labels_.find(name);
        return found == labels_.end() ? factory : found->second;
    }

    std::string errors;
private:
    std::map<std::string,std::string> labels_;
};
}
