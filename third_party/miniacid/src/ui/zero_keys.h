// SPDX-License-Identifier: MIT
#pragma once

#include <cctype>
#include <functional>
#include <string>
#include <vector>
#include "../dsp/miniacid_engine.h"

namespace zero_keys {

struct HelpBinding {
  std::string action;
  std::string description;
  std::string binding;
};
inline std::function<std::vector<HelpBinding>(const std::string&)> help_bindings;

inline std::function<std::string(const std::string&, const char*)> shortcut_label;
inline std::string label(const std::string& action, const char* fallback) {
  return shortcut_label ? shortcut_label(action, fallback) : fallback;
}
inline std::string pairLabel(const std::string& positive, const char* up,
                             const std::string& negative, const char* down) {
  return label(positive, up) + "/" + label(negative, down);
}

struct Pair {
  char label[4];
  char increase_alias = 0;

  int direction(char key) const {
    const int upper = std::toupper(static_cast<unsigned char>(key));
    if (upper == label[0] || (increase_alias && upper == increase_alias)) return 1;
    return upper == label[2] ? -1 : 0;
  }
};

// The first key is physically above the second on the Zero.
inline constexpr Pair drumSettingsPairs[] = {{"A/Z"}, {"S/X"}, {"D/C"}, {"F/V"}, {"G/B"}};
inline constexpr const char* drumSettingsActions[] = {"drive", "compression", "sustain", "reverb", "tail"};
inline std::string drumSettingsPairLabel(int row) {
  std::string action = std::string("drum_settings.") + drumSettingsActions[row];
  const auto& keys = drumSettingsPairs[row].label;
  const char up[] = {keys[0], '\0'};
  return pairLabel(action + "_up", up, action + "_down", keys + 2);
}
inline constexpr Pair cutoff{"D/Z", 'A'};
inline constexpr Pair resonance{"F/X", 'S'};
inline constexpr Pair envelope{"G/C"};
inline constexpr Pair decay{"H/V"};
inline constexpr Pair semitone = cutoff;
inline constexpr Pair octave = resonance;
inline constexpr char previous_subpage = 'l';
inline constexpr char next_subpage = 'm';
inline constexpr char subpage_label[] = "ALT+L/M";

inline PatternEdit patternEdit(char key, bool alt) {
  if (!alt) return key == '\'' ? PatternEdit::RepeatHalf : PatternEdit::None;
  switch (std::tolower(static_cast<unsigned char>(key))) {
    case 'd': return PatternEdit::Up;
    case 'c': return PatternEdit::Down;
    case 'f': return PatternEdit::Right;
    case 'v': return PatternEdit::Left;
    case 'r': return PatternEdit::RepeatHalf;
    default: return PatternEdit::None;
  }
}

} // namespace zero_keys
