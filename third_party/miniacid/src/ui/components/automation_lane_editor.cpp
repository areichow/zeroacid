#include "automation_lane_editor.h"

#include <algorithm>
#include <utility>

#include "../ui_colors.h"
#include "../ui_utils.h"

namespace {
int clampIndex(int value, int maxValue) {
  if (value < 0) return 0;
  if (value > maxValue) return maxValue;
  return value;
}
}

AutomationLaneEditor::AutomationLaneEditor(AudioGuard& audio_guard,
                                           AutomationLaneAccess access,
                                           int param_id)
  : audio_guard_(audio_guard),
    access_(std::move(access)),
    param_id_(param_id),
    cursor_x_(0),
    cursor_y_(0) {}

void AutomationLaneEditor::setParamId(int id) {
  param_id_ = id;
}

void AutomationLaneEditor::withAudioGuard(const std::function<void()>& fn) {
  if (audio_guard_) {
    audio_guard_(fn);
    return;
  }
  fn();
}

void AutomationLaneEditor::clampCursor() {
  cursor_x_ = clampIndex(cursor_x_, kXSteps - 1);
  cursor_y_ = clampIndex(cursor_y_, ySteps() - 1);
}

void AutomationLaneEditor::setCursorFromPoint(int x, int y) {
  Rect bounds = graphBounds();
  if (bounds.w <= 1 || bounds.h <= 1) return;
  int rel_x = x - bounds.x;
  int rel_y = y - bounds.y;
  int span_x = bounds.w - 1;
  int span_y = bounds.h - 1;
  if (span_x < 1 || span_y < 1) return;
  int steps_y = ySteps();
  if (steps_y < 1) steps_y = 1;
  int xi = (rel_x * (kXSteps - 1) + span_x / 2) / span_x;
  int yi = ((span_y - rel_y) * (steps_y - 1) + span_y / 2) / span_y;
  cursor_x_ = clampIndex(xi, kXSteps - 1);
  cursor_y_ = clampIndex(yi, steps_y - 1);
}

uint8_t AutomationLaneEditor::cursorValue() const {
  int steps_y = ySteps();
  if (steps_y <= 1) return 0;
  const Parameter& param = access_.parameter(param_id_);
  const AutomationLane* lane = access_.lane(param_id_);
  bool option_lane = param.hasOptions() || (lane && lane->hasOptions());
  if (option_lane) {
    return static_cast<uint8_t>(clampIndex(cursor_y_, steps_y - 1));
  }
  int value = (cursor_y_ * 255 + (steps_y - 1) / 2) / (steps_y - 1);
  return static_cast<uint8_t>(clampIndex(value, 255));
}

int AutomationLaneEditor::valueToYIndex(uint8_t value) const {
  int steps_y = ySteps();
  if (steps_y <= 1) return 0;
  const Parameter& param = access_.parameter(param_id_);
  const AutomationLane* lane = access_.lane(param_id_);
  bool option_lane = param.hasOptions() || (lane && lane->hasOptions());
  if (option_lane) {
    return clampIndex(static_cast<int>(value), steps_y - 1);
  }
  int idx = (static_cast<int>(value) * (steps_y - 1) + 127) / 255;
  return clampIndex(idx, steps_y - 1);
}

int AutomationLaneEditor::ySteps() const {
  const Parameter& param = access_.parameter(param_id_);
  const AutomationLane* lane = access_.lane(param_id_);
  if (param.hasOptions() || (lane && lane->hasOptions())) {
    int count = lane && lane->hasOptions() ? lane->optionCount : param.optionCount();
    if (count < 1) count = 1;
    return count;
  }
  return kDefaultYSteps;
}

int AutomationLaneEditor::xToPixel(int x) const {
  Rect bounds = graphBounds();
  if (bounds.w <= 1) return bounds.x;
  return bounds.x + (x * (bounds.w - 1)) / (kXSteps - 1);
}

int AutomationLaneEditor::yIndexToPixel(int yIndex) const {
  Rect bounds = graphBounds();
  if (bounds.h <= 1) return bounds.y;
  int steps_y = ySteps();
  if (steps_y <= 1) return bounds.y + (bounds.h - 1) / 2;
  return bounds.y + (bounds.h - 1) - (yIndex * (bounds.h - 1)) / (steps_y - 1);
}

Rect AutomationLaneEditor::graphBounds() const {
  Rect bounds = getBoundaries();
  if (bounds.w <= kGraphPadding * 2 || bounds.h <= kGraphPadding * 2) {
    return bounds;
  }
  bounds.x += kGraphPadding;
  bounds.y += kGraphPadding;
  bounds.w -= kGraphPadding * 2;
  bounds.h -= kGraphPadding * 2;
  return bounds;
}

bool AutomationLaneEditor::usesLegacyDrumKit(const AutomationLane& lane) const {
  return lane.nodeCount && !lane.hasOptions() && access_.isDrumKit && access_.isDrumKit(param_id_);
}

const AutomationNode* AutomationLaneEditor::displayNodes(const AutomationLane* lane, AutomationNode* scratch,
                                                         int& count) const {
  count = lane ? lane->nodeCount : 0;
  if (!count) return nullptr;
  if (usesLegacyDrumKit(*lane)) {
    count = sampleLegacyDrumKit(*lane, scratch);
    return scratch;
  }
  return lane->nodes();
}

bool AutomationLaneEditor::editNodeAtCursor(bool addIfMissing) {
  AutomationLane* lane = access_.editLane(param_id_);
  if (!lane) return false;

  AutomationNode staged[std::max(kAutomationMaxNodes, kSequencerSteps)];
  int count = lane->nodeCount;
  if (usesLegacyDrumKit(*lane)) {
    count = sampleLegacyDrumKit(*lane, staged);
  } else if (count > 0) {
    std::copy_n(lane->nodes(), count, staged);
  }

  const auto targetY = cursorValue();
  auto* first = std::find_if(staged, staged + count, [&](const auto& node) {
    return node.x >= cursor_x_;
  });
  auto* end = first;
  while (end != staged + count && end->x == cursor_x_) ++end;
  auto* match = std::find_if(first, end, [targetY](const auto& node) {
    return node.y == targetY;
  });
  if (match != end) {
    std::move(match + 1, staged + count, match);
    --count;
  } else {
    if (!addIfMissing || count >= kAutomationMaxNodes || end - first >= 2) return false;
    std::move_backward(end, staged + count, staged + count + 1);
    *end = {static_cast<uint8_t>(cursor_x_), targetY};
    ++count;
  }

  const Parameter& param = access_.parameter(param_id_);
  if (param.hasOptions() && !lane->hasOptions()) {
    return lane->replaceWithOptions(param, staged, count);
  }
  if (!lane->ensureCapacity(count)) return false;
  if (count > 0) std::copy_n(staged, count, lane->nodes());
  lane->nodeCount = static_cast<uint8_t>(count);
  return true;
}

bool AutomationLaneEditor::toggleNodeAtCursor() {
  bool changed = false;
  withAudioGuard([&]() { changed = editNodeAtCursor(true); });
  return changed;
}

bool AutomationLaneEditor::handleEvent(UIEvent& ui_event) {
  if (ui_event.event_type == MINIACID_MOUSE_DOWN) {
    if (!contains(ui_event.x, ui_event.y)) return false;
    setCursorFromPoint(ui_event.x, ui_event.y);
    return toggleNodeAtCursor();
  }
  if (ui_event.event_type == MINIACID_MOUSE_DRAG) {
    if (!contains(ui_event.x, ui_event.y)) return false;
    setCursorFromPoint(ui_event.x, ui_event.y);
    return true;
  }
  if (ui_event.event_type != MINIACID_KEY_DOWN) return false;
  if (!isFocused()) return false;

  if (ui_event.alt &&
      (ui_event.scancode == MINIACID_LEFT || ui_event.scancode == MINIACID_RIGHT)) {
    const AutomationLane* lane = access_.lane(param_id_);
    AutomationNode scratch[kSequencerSteps];
    int count;
    const auto* nodes = displayNodes(lane, scratch, count);
    if (!nodes) return false;

    int current_idx = -1;
    uint8_t current_value = cursorValue();
    for (int i = 0; i < count; ++i) {
      if (nodes[i].x == cursor_x_ && nodes[i].y == current_value) {
        current_idx = i;
        break;
      }
    }

    int target_idx = -1;
    if (current_idx >= 0) {
      if (ui_event.scancode == MINIACID_RIGHT) {
        target_idx = (current_idx + 1) % count;
      } else {
        target_idx = (current_idx - 1 + count) % count;
      }
    } else if (ui_event.scancode == MINIACID_RIGHT) {
      for (int i = 0; i < count; ++i) {
        if (nodes[i].x > cursor_x_) {
          target_idx = i;
          break;
        }
      }
      if (target_idx < 0) target_idx = 0;
    } else {
      for (int i = count - 1; i >= 0; --i) {
        if (nodes[i].x < cursor_x_) {
          target_idx = i;
          break;
        }
      }
      if (target_idx < 0) target_idx = count - 1;
    }

    cursor_x_ = nodes[target_idx].x;
    cursor_y_ = valueToYIndex(nodes[target_idx].y);
    return true;
  }

  int dx = 0;
  int dy = 0;
  switch (ui_event.scancode) {
    case MINIACID_LEFT:
      dx = -1;
      break;
    case MINIACID_RIGHT:
      dx = 1;
      break;
    case MINIACID_UP:
      dy = 1;
      break;
    case MINIACID_DOWN:
      dy = -1;
      break;
    default:
      break;
  }
  if (dx != 0 || dy != 0) {
    int new_x = cursor_x_ + dx;
    int new_y = cursor_y_ + dy;
    
    // Check if movement would go out of bounds
    bool out_of_bounds = false;
    if (new_x < 0 || new_x >= kXSteps) out_of_bounds = true;
    if (new_y < 0 || new_y >= ySteps()) out_of_bounds = true;
    
    // If out of bounds, let parent handle focus navigation
    if (out_of_bounds) {
      return false;
    }
    
    // Move cursor within bounds
    cursor_x_ = new_x;
    cursor_y_ = new_y;
    return true;
  }

  if (ui_event.key == '\n' || ui_event.key == '\r') {
    return toggleNodeAtCursor();
  }
  if (ui_event.key == '\b') {
    bool removed = false;
    withAudioGuard([&]() { removed = editNodeAtCursor(false); });
    return removed;
  }

  return false;
}

void AutomationLaneEditor::draw(IGfx& gfx) {
  const Rect& bounds = getBoundaries();
  if (bounds.w <= 0 || bounds.h <= 0) return;
  Rect graph_bounds = graphBounds();

  gfx.fillRect(bounds.x, bounds.y, bounds.w, bounds.h, COLOR_PANEL);

  for (int x = 0; x < kXSteps; ++x) {
    int px = xToPixel(x);
    drawLineColored(gfx, px, graph_bounds.y, px, graph_bounds.y + graph_bounds.h - 1, COLOR_GRAY_DARKER);
  }
  gfx.drawRect(bounds.x, bounds.y, bounds.w, bounds.h,
    isFocused() ? COLOR_STEP_SELECTED : COLOR_LIGHT_GRAY);

  int current_step = access_.currentStep();
  if (access_.isPlaying() && current_step >= 0) {
    float progress = access_.currentStepProgress();
    float play_pos = static_cast<float>(current_step) + progress;
    if (play_pos < 0.0f) play_pos = 0.0f;
    float max_pos = static_cast<float>(kXSteps - 1);
    if (play_pos > max_pos) play_pos = max_pos;
    int play_x = bounds.x;
    if (graph_bounds.w > 1) {
      play_x = graph_bounds.x + static_cast<int>(play_pos * (graph_bounds.w - 1) / max_pos + 0.5f);
    }
    drawLineColored(gfx, play_x, graph_bounds.y, play_x,
                    graph_bounds.y + graph_bounds.h - 1, COLOR_STEP_HILIGHT);
  }

  const Parameter& param = access_.parameter(param_id_);
  const AutomationLane* lane = access_.lane(param_id_);
  AutomationNode scratch[kSequencerSteps];
  int count;
  const auto* nodes = displayNodes(lane, scratch, count);
  bool option_lane = param.hasOptions() || (lane && lane->hasOptions());
  bool lane_enabled = lane && lane->enabled;
  if (nodes) {
    IGfxColor lane_color = lane_enabled ? COLOR_WAVE : COLOR_LIGHTER_GRAY;
    for (int i = 1; i < count; ++i) {
      const AutomationNode& prev = nodes[i - 1];
      const AutomationNode& next = nodes[i];
      int x0 = xToPixel(prev.x);
      int x1 = xToPixel(next.x);
      int y0 = yIndexToPixel(valueToYIndex(prev.y));
      if (option_lane) {
        if (prev.x == next.x) {
          int y1 = yIndexToPixel(valueToYIndex(next.y));
          drawLineColored(gfx, x0, y0, x1, y1, COLOR_GRAY_DARKER);
        } else {
          drawLineColored(gfx, x0, y0, x1, y0, lane_color);
        }
      } else {
        int y1 = yIndexToPixel(valueToYIndex(next.y));
        IGfxColor color = prev.x == next.x ? COLOR_GRAY_DARKER : lane_color;
        drawLineColored(gfx, x0, y0, x1, y1, color);
      }
    }
    const AutomationNode& last = nodes[count - 1];
    if (last.x < kXSteps - 1) {
      int x0 = xToPixel(last.x);
      int x1 = xToPixel(kXSteps - 1);
      int y0 = yIndexToPixel(valueToYIndex(last.y));
      drawLineColored(gfx, x0, y0, x1, y0, lane_color);
    }
    for (int i = 0; i < count; ++i) {
      const AutomationNode& node = nodes[i];
      int x = xToPixel(node.x);
      int y = yIndexToPixel(valueToYIndex(node.y));
      IGfxColor node_color = lane_enabled ? COLOR_WAVE : COLOR_LIGHTER_GRAY;
      gfx.fillRect(x - 1, y - 1, 3, 3, node_color);
      gfx.drawRect(x - 2, y - 2, 5, 5, node_color);
    }
  }

  if (option_lane) {
    int option_count = lane && lane->hasOptions() ? lane->optionCount : param.optionCount();
    if (option_count > 0) {
      int font_h = gfx.fontHeight();
      int max_text_y = bounds.y + bounds.h - font_h;
      if (max_text_y < bounds.y) max_text_y = bounds.y;
      gfx.setTextColor(COLOR_LIGHTER_GRAY);
      for (int i = 0; i < option_count; ++i) {
        const char* label = lane && lane->hasOptions() ? lane->optionLabelAt(i) : param.optionLabelAt(i);
        if (!label || !label[0]) continue;
        int y_index = 0;
        if (option_count <= 1) {
          y_index = 0;
        } else {
          y_index = valueToYIndex(static_cast<uint8_t>(i));
        }
        int text_y = yIndexToPixel(y_index) - font_h / 2;
        if (text_y < bounds.y) text_y = bounds.y;
        if (text_y > max_text_y) text_y = max_text_y;
        int text_w = textWidth(gfx, label);
        int text_x = bounds.x + bounds.w - text_w - 2;
        if (text_x < bounds.x + 1) text_x = bounds.x + 1;
        gfx.drawText(text_x, text_y, label);
      }
    }
  }

  int cursor_px = xToPixel(cursor_x_);
  int cursor_py = yIndexToPixel(cursor_y_);
  gfx.drawRect(cursor_px - 3, cursor_py - 3, 7, 7,
               isFocused() ? COLOR_STEP_SELECTED : COLOR_GRAY);
}
