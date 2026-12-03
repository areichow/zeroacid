#pragma once

#include <initializer_list>

#include "zero_keys.h"
#include "ui_colors.h"
#include "ui_utils.h"

struct HelpLayout {
  int line_h;
  int col_w;
  int left_x;
  int right_x;
  int left_y;
  int right_y;
};

inline HelpLayout makeHelpLayout(IGfx& gfx, int x, int y, int w, int h) {
  (void)h;
  HelpLayout layout{};
  layout.line_h = gfx.fontHeight() + 2;
  if (layout.line_h < 10) layout.line_h = 10;
  layout.col_w = w / 2 - 6;
  if (layout.col_w < 40) layout.col_w = w - 8;
  if (layout.col_w < 10) layout.col_w = w;
  layout.left_x = x + 4;
  layout.right_x = x + layout.col_w + 10;
  layout.left_y = y + 4;
  layout.right_y = y + 4 + layout.line_h;
  return layout;
}

inline void drawHelpHeading(IGfx& gfx, int x, int y, const char* text) {
  gfx.setTextColor(COLOR_ACCENT);
  gfx.drawText(x, y, text);
  gfx.setTextColor(COLOR_WHITE);
}

inline void drawHelpItem(IGfx& gfx, int x, int y, const char* key, const char* desc, IGfxColor keyColor) {
  gfx.setTextColor(keyColor);
  gfx.drawText(x, y, key);
  gfx.setTextColor(COLOR_WHITE);
  int key_w = textWidth(gfx, key);
  gfx.drawText(x + key_w + 6, y, desc);
}

inline void drawHelpScrollbar(IGfx& gfx, int x, int y, int w, int h, int pageIndex, int totalPages) {
  if (w <= 0 || h <= 0 || totalPages <= 1) return;
  if (pageIndex < 0) pageIndex = 0;
  if (pageIndex >= totalPages) pageIndex = totalPages - 1;
  int bar_x = x + w - 2;
  gfx.setTextColor(COLOR_DIVIDER);
  gfx.drawLine(bar_x, y, bar_x, y + h - 1);
  int page_h = h / totalPages;
  if (page_h < 2) page_h = 2;
  int y1 = y + page_h * pageIndex;
  int y2 = y1 + page_h;
  if (y2 > y + h - 1) y2 = y + h - 1;
  gfx.setTextColor(COLOR_TEXT);
  gfx.drawLine(bar_x, y1, bar_x, y2);
  gfx.setTextColor(COLOR_WHITE);
}

inline void drawHelpColumns(IGfx& gfx, int x, int y, int w,
                            std::initializer_list<std::string> left,
                            std::initializer_list<std::string> right) {
  const int height = gfx.fontHeight() + 2;
  const int half = w / 2;
  for (auto column : {left, right}) {
    int row = 0;
    for (const auto& line : column) {
      gfx.setTextColor(row == 0 ? COLOR_DRUM : COLOR_TEXT);
      gfx.drawText(x + 2, y + 3 + height * row++, line.c_str());
    }
    x += half;
  }
}

inline void drawHelpPageAutomation(IGfx& gfx, int x, int y, int w, int h) {
  const auto layout = makeHelpLayout(gfx, x, y, w, h);
  const int left = layout.left_x;
  const int right = layout.right_x;
  const int top = layout.left_y;
  const int line = layout.line_h;
  drawHelpHeading(gfx, left, top, "Automation");
  drawHelpItem(gfx, left, top + line, "TAB", "move focus", COLOR_LABEL);
  drawHelpItem(gfx, left, top + line * 2, "UP/DOWN", "group or target", COLOR_LABEL);
  drawHelpItem(gfx, left, top + line * 3, zero_keys::label("automation.toggle_point", "Enter").c_str(), "toggle lane", COLOR_PLAY);
  drawHelpItem(gfx, left, top + line * 4, "Q-I", "pick pattern", COLOR_BASS_A);
  drawHelpItem(gfx, left, top + line * 5, "ENTER", "load slot/bank", COLOR_LABEL);
  drawHelpHeading(gfx, right, top, "Graph");
  drawHelpItem(gfx, right, top + line, "ARROWS", "move cursor", COLOR_LABEL);
  drawHelpItem(gfx, right, top + line * 2, zero_keys::label("automation.toggle_point", "Enter").c_str(), "toggle point", COLOR_PLAY);
  drawHelpItem(gfx, right, top + line * 3, zero_keys::label("automation.delete_point", "Backspace").c_str(), "delete point", COLOR_RECORD);
  drawHelpItem(gfx, right, top + line * 4, zero_keys::pairLabel("automation.jump_left", "Alt+Left", "automation.jump_right", "Alt+Right").c_str(), "jump", COLOR_DRUM);
}

inline void drawHelpPageTransport(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Transport", zero_keys::label("global.play", "Space") + "  Play / stop", "K/L  Tempo -/+", "-/=  Master -/+", "1/2  Bass mutes", "3-0  Drum mutes"},
      {"Navigation", "Fn+L/M  Main page", zero_keys::pairLabel("global.previous_subpage", "Alt+L", "global.next_subpage", "Alt+M") + "  Cards", "Fn+F/Z/X/C  Arrows", zero_keys::label("global.help", "Esc") + "  / Fn+H Help", "Tab / Shift+Tab", "Focus next / previous"});
}

inline void drawHelpPage303(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"303 controls", zero_keys::pairLabel("params.cutoff_up", "D", "params.cutoff_down", "Z") + "  Cutoff +/-", zero_keys::pairLabel("params.resonance_up", "F", "params.resonance_down", "X") + "  Resonance +/-", zero_keys::pairLabel("params.envelope_up", "G", "params.envelope_down", "C") + "  Envelope +/-", zero_keys::pairLabel("params.decay_up", "H", "params.decay_down", "V") + "  Decay +/-", "A/S  Cut/Res up"},
      {"Selectors", "Left/Right  Focus", "Up/Down  Adjust", "T/Shift+T  Osc +/-", "M  Toggle delay", "N  Toggle drive"});
}

inline void drawHelpPage303PatternEdit(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Pattern", "Arrows  Move focus/step", "Enter  Load slot/bank", "Q-I  Select slot", "Q/W only on slot row", "Ctrl+C/V  Copy/Paste"},
      {"Note step", zero_keys::pairLabel("bass.semitone_up", "D", "bass.semitone_down", "Z") + "  Note +/-", zero_keys::pairLabel("bass.octave_up", "F", "bass.octave_down", "X") + "  Octave +/-", "A/S  Note/Octave up", "Q/W  Slide/Accent", "Backspace  Clear note"});
}

inline void drawHelpPageDrumPatternEdit(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Pattern", "Arrows  Move focus/step", "Enter  Load slot/bank", "Q-I  Select slot", "W only on slot row", "Ctrl+C/V  Copy/Paste"},
      {"Drum step", "Enter  Toggle hit", "W  Toggle shared accent", "Tab  Move focus"});
}

inline void drawHelpPageSong(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Song grid", "Arrows  Move cell/row", "Q-I  Assign pattern", "Backspace  Clear cell", "Alt+Up/Dn  Slot +/-"},
      {"Song mode", "M  Toggle Song/Pattern", "Enter on MODE  Toggle", "Alt+Up/Dn on PLAYHEAD", "Nudge playing position"});
}

inline void drawHelpPageSongCont(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Selection", "Shift+Arrows  Extend", "Arrows  Move / clear", "Ctrl+C  Copy", "Ctrl+X  Cut"},
      {"Editing", "Ctrl+V  Paste", "Ctrl+Z  Undo", "Ctrl+L  Toggle loop", "Shift+Arrows  Resize"});
}

inline void drawHelpPageTransform(IGfx& gfx, int x, int y, int w, bool drums) {
  const std::string context = drums ? "drums." : "bass.";
  const std::string axis = drums ? "rows_" : "transpose_";
  drawHelpColumns(gfx, x, y, w,
      {"Whole pattern", zero_keys::pairLabel(context + axis + "up", "Alt+D", context + axis + "down", "Alt+C")
           + (drums ? "  Rows up/down" : "  Pitch +/-1"),
       zero_keys::pairLabel(context + "rotate_right", "Alt+F", context + "rotate_left", "Alt+V") + "  Right/left",
       zero_keys::label(context + "repeat_half", "Alt+R") + " or '  Repeat", "Steps 1-8 to 9-16"},
      {drums ? "Drum content" : "Bass content",
       drums ? "Rows wrap at ends" : "Rests stay on transpose",
       drums ? "Row shift keeps accent" : "Below C1 becomes a rest",
       drums ? "Accent rotates in time" : "Above B4 stays at B4"});
}

inline void drawHelpPageDrumSettings(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"ZeroAcid Drum Bus", zero_keys::drumSettingsPairLabel(0) + "  Drive",
       zero_keys::drumSettingsPairLabel(1) + "  Compression", zero_keys::drumSettingsPairLabel(2) + "  Sustain",
       zero_keys::drumSettingsPairLabel(3) + "  Reverb mix", zero_keys::drumSettingsPairLabel(4) + "  Reverb tail"},
      {"Navigation", "Left/Right  Focus", "Up/Down  Adjust", "KIT  Choose drum engine"});
}

inline void drawHelpPageProject(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Project / Load", "Left/Right  Focus", "Enter  Load / Save / New",
       "Up/Down  Choose scene", "Backspace  Close load"},
      {"Save As", "Type letters/digits/-/_", "Backspace  Delete text",
       "Arrows  Move focus", "Enter  Activate choice", "Randomize  New name", "Back on buttons: close"});
}

inline void drawHelpPageWaveform(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w, {"Waveform", "Up/Down  Trace color"},
      {"Transport", zero_keys::label("global.play", "Space") + "  Play / stop", zero_keys::label("global.record", "Ctrl+R") + "  Record master"});
}

inline void drawHelpPageSetup(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Setup", zero_keys::label("global.setup", "Ctrl+U") + "  Open / close",
       zero_keys::pairLabel("dialog.previous", "Up", "dialog.next", "Down") + "  Choose row",
       "Left/Right  Adjust",
       zero_keys::label("global.save", "Ctrl+S") + "  Apply"},
      {"Text and dialogs", zero_keys::label("dialog.confirm", "Enter") + "  Edit / confirm",
       "Backspace  Delete text", zero_keys::label("dialog.close", "Esc") + "  Cancel / close",
       "Left/Right  Page help"});
}

inline void drawHelpPageDesktop(IGfx& gfx, int x, int y, int w, int) {
  drawHelpColumns(gfx, x, y, w,
      {"Desktop aliases", "Page Up/Dn  Main page", "Ctrl+Left/Right  Page",
       "F1  Help", "Print Screen  Capture", "Tab / Shift+Tab  Focus"},
      {"Zero aliases", "Fn+L/M  Main page", "Fn+F/Z/X/C  Arrows",
       "Fn+H  Help", "Fn+J  Screenshot", "Sym+D  Repeat half"});
}
