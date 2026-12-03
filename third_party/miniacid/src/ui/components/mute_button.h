#pragma once

#include <functional>
#include "../ui_core.h"
#include "../ui_colors.h"
#include "../ui_utils.h"

class MuteButton : public Component {
 public:
  MuteButton(std::function<const char*()> label, std::function<bool()> is_muted, std::function<void()> toggle_callback, IGfxColor tint)
      : label_(label), tint_(tint), is_muted_(is_muted), toggle_callback_(toggle_callback) {}

  void draw(IGfx& gfx) override {
    const bool muted = is_muted_();
    gfx.fillRect(dx(), dy() + 2, width() - 2, height() - 4, COLOR_PANEL);
    gfx.setTextColor(muted ? COLOR_MUTED : tint_);
    const auto* label = label_();
    const int labelWidth = textWidth(gfx, label);
    const int labelX = dx() + (width() - 2 - labelWidth) / 2;
    const int labelY = dy() + (height() - gfx.fontHeight()) / 2;
    gfx.drawText(labelX, labelY, label);
    if (muted) {
      gfx.drawLine(dx() + 2, dy() + 4, dx() + 6, dy() + 8);
      gfx.drawLine(dx() + 2, dy() + 8, dx() + 6, dy() + 4);
    } else {
      gfx.fillRect(labelX, dy() + height() - 4, labelWidth, 1, tint_);
    }
  }

  bool handleEvent(UIEvent& ui_event) override {
    if (ui_event.event_type == MINIACID_MOUSE_DOWN && ui_event.button == MOUSE_BUTTON_LEFT) {
      if (contains(ui_event.x, ui_event.y)) {
        toggle_callback_();
        return true;
      }
    }
    return false;
  }

  bool isFocusable() const override { return false; }

 private:
  std::function<const char*()> label_;
  IGfxColor tint_;
  std::function<bool()> is_muted_;
  std::function<void()> toggle_callback_;
};
