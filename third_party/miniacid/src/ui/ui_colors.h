#pragma once

#include "display.h"

inline constexpr IGfxColor COLOR_BACKGROUND{0x171922};
inline constexpr IGfxColor COLOR_PANEL{0x232632};
inline constexpr IGfxColor COLOR_DIVIDER{0x363949};
inline constexpr IGfxColor COLOR_TEXT{0xECEAF0};
inline constexpr IGfxColor COLOR_LABEL{0xA9A9BB};
inline constexpr IGfxColor COLOR_MUTED{0x828497};
inline constexpr IGfxColor COLOR_INK{0x171922};
inline constexpr IGfxColor COLOR_BASS_A{0xC5B5F4};
inline constexpr IGfxColor COLOR_BASS_B{0xA9CAEF};
inline constexpr IGfxColor COLOR_DRUM{0xF2BC9F};
inline constexpr IGfxColor COLOR_PLAY{0x9CDEC4};
inline constexpr IGfxColor COLOR_PLAY_SURFACE{0x293F3D};
inline constexpr IGfxColor COLOR_RECORD{0xF3A6B8};
inline constexpr IGfxColor COLOR_ACCENT{0xF2BC9F};
inline constexpr IGfxColor COLOR_SLIDE{0xA9CAEF};
inline constexpr IGfxColor COLOR_FOCUS{0xECEAF0};
inline constexpr IGfxColor COLOR_MUTED_HIT{0x645854};

inline constexpr IGfxColor bassColor(int voice) {
  return voice == 0 ? COLOR_BASS_A : COLOR_BASS_B;
}

// Shared upstream widget roles.
inline constexpr auto COLOR_WHITE = COLOR_TEXT;
inline constexpr auto COLOR_BLACK = COLOR_BACKGROUND;
inline constexpr auto COLOR_GRAY = COLOR_PANEL;
inline constexpr auto COLOR_LIGHT_GRAY = COLOR_DIVIDER;
inline constexpr auto COLOR_LIGHTER_GRAY = COLOR_LABEL;
inline constexpr auto COLOR_DARKER = COLOR_BACKGROUND;
inline constexpr auto COLOR_WAVE = COLOR_PLAY;
inline constexpr auto COLOR_303_NOTE = COLOR_BASS_A;
inline constexpr auto COLOR_STEP_HILIGHT = COLOR_PLAY;
inline constexpr auto COLOR_GRAY_DARKER = COLOR_BACKGROUND;
inline constexpr auto COLOR_KNOB_1 = COLOR_BASS_A;
inline constexpr auto COLOR_KNOB_2 = COLOR_BASS_B;
inline constexpr auto COLOR_KNOB_3 = COLOR_DRUM;
inline constexpr auto COLOR_KNOB_4 = COLOR_PLAY;
inline constexpr auto COLOR_KNOB_5 = COLOR_BASS_B;
inline constexpr auto COLOR_KNOB_6 = COLOR_RECORD;
inline constexpr auto COLOR_KNOB_CONTROL = COLOR_LABEL;
inline constexpr auto COLOR_STEP_SELECTED = COLOR_FOCUS;
inline constexpr auto COLOR_PATTERN_SELECTED_FILL = COLOR_BASS_A;
inline constexpr IGfxColor WAVE_COLORS[] = {COLOR_PLAY, COLOR_BASS_A, COLOR_BASS_B, COLOR_DRUM, COLOR_RECORD};
inline constexpr int NUM_WAVE_COLORS = sizeof(WAVE_COLORS) / sizeof(WAVE_COLORS[0]);
