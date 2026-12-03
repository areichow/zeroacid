#include "zero_keys.h"
#include "tb303_params_page.h"

#include <cstdarg>
#include <cstdio>
#include <functional>

#include "../components/knob_component.h"
#include "../help_dialog_frames.h"

namespace {
inline constexpr IGfxColor kFocusColor = COLOR_FOCUS;

int automationIndicatorSize(int font_height) {
  int size = 5;
  if (size > font_height - 2) size = font_height - 2;
  if (size < 2) return 0;
  return size;
}

void drawAutomationIndicator(IGfx& gfx, int x, int y, int size, bool enabled) {
  IGfxColor square_color = COLOR_DRUM;
  if (enabled) {
    gfx.fillRect(x, y, size, size, square_color);
  } else {
    gfx.drawRect(x, y, size, size, square_color);
  }
}
} // namespace

class Synth303ParamsPage::LabelValueComponent : public FocusableComponent {
 public:
  LabelValueComponent(const char* label, IGfxColor label_color,
                      IGfxColor value_color)
      : label_(label ? label : ""),
        label_color_(label_color),
        value_color_(value_color) {}

  void setValue(const char* value) { value_ = value ? value : ""; }
  void setAutomationLane(MiniAcid& mini_acid, TB303ParamId param_id, int voice_index) {
    mini_acid_ = &mini_acid;
    param_id_ = param_id;
    voice_index_ = voice_index;
  }

  void draw(IGfx& gfx) override {
    const Rect& bounds = getBoundaries();
    if (gfx.width() >= 280) {
      const bool focused = isFocused();
      gfx.fillRect(bounds.x, bounds.y, bounds.w, bounds.h, COLOR_PANEL);
      if (focused) gfx.drawRect(bounds.x, bounds.y, bounds.w, bounds.h, COLOR_FOCUS);
      gfx.setTextColor(COLOR_LABEL);
      gfx.drawText(bounds.x + 6, bounds.y + 2, label_);
      if (mini_acid_) {
        if (const auto* lane = mini_acid_->automationLane303(param_id_, voice_index_);
            lane && lane->hasNodes()) {
          drawAutomationIndicator(gfx, bounds.x + bounds.w - 10, bounds.y + 5, 4, lane->enabled);
        }
      }
      gfx.setFont(focused ? GfxFont::kDinaBold : GfxFont::kDinaRegular);
      gfx.setTextColor(value_color_);
      gfx.drawText(bounds.x + 6, bounds.y + 12, value_);
      gfx.setFont(GfxFont::kDinaCompact);
      return;
    }
    gfx.setTextColor(label_color_);
    gfx.drawText(bounds.x, bounds.y, label_);
    int label_w = textWidth(gfx, label_);
    gfx.setTextColor(value_color_);
    int label_value_gap = 3;
    int value_x = bounds.x + label_w + label_value_gap;
    if (mini_acid_) {
      const AutomationLane* lane = mini_acid_->automationLane303(param_id_, voice_index_);
      if (lane && lane->hasNodes()) {
        int size = automationIndicatorSize(gfx.fontHeight());
        if (size > 0) {
          int square_x = bounds.x + label_w + label_value_gap;
          int square_y = bounds.y + (gfx.fontHeight() - size) / 2;
          drawAutomationIndicator(gfx, square_x, square_y, size, lane->enabled);
          value_x = square_x + size + label_value_gap;
        }
      }
    }
    gfx.drawText(value_x, bounds.y, value_);

    if (isFocused()) {
      int pad = 2;
      gfx.drawRect(bounds.x - pad, bounds.y - pad,
                   bounds.w + pad * 2, bounds.h + pad * 2, kFocusColor);
    }
  }

 private:
  const char* label_ = "";
  const char* value_ = "";
  IGfxColor label_color_;
  IGfxColor value_color_;
  MiniAcid* mini_acid_ = nullptr;
  TB303ParamId param_id_ = TB303ParamId::Count;
  int voice_index_ = 0;
};

Synth303ParamsPage::Synth303ParamsPage(IGfx& gfx, MiniAcid& mini_acid, AudioGuard& audio_guard, int voice_index) :
    gfx_(gfx),
    mini_acid_(mini_acid),
    audio_guard_(audio_guard),
    voice_index_(voice_index)
{
  title_ = voice_index_ == 0 ? "303A PARAMS" : "303B PARAMS";
}

void Synth303ParamsPage::setBoundaries(const Rect& rect) {
  Frame::setBoundaries(rect);
  if (!initialized_) {
    initComponents();
  }
}

void Synth303ParamsPage::initComponents() {
  const Parameter& pCut = mini_acid_.parameter303(TB303ParamId::Cutoff, voice_index_);
  const Parameter& pRes = mini_acid_.parameter303(TB303ParamId::Resonance, voice_index_);
  const Parameter& pEnv = mini_acid_.parameter303(TB303ParamId::EnvAmount, voice_index_);
  const Parameter& pDec = mini_acid_.parameter303(TB303ParamId::EnvDecay, voice_index_);

  KnobAutomationAccess automation_access;
  automation_access.lane = [this](int param_id) -> const AutomationLane* {
    return mini_acid_.automationLane303(static_cast<TB303ParamId>(param_id), voice_index_);
  };

  cutoff_knob_ = std::make_shared<KnobComponent>(
      pCut, bassColor(voice_index_), bassColor(voice_index_),
      [this](int direction) {
        int steps = 5;
        withAudioGuard([&]() {
          const auto& descriptor = synthParameterDescriptor(TB303ParamId::Cutoff);
          const auto base = mini_acid_.synthParameterBase(TB303ParamId::Cutoff, voice_index_);
          mini_acid_.setSynthControl(descriptor, base + descriptor.control.step() * steps * direction,
                                     voice_index_);
        });
      },
      automation_access, static_cast<int>(TB303ParamId::Cutoff));
  resonance_knob_ = std::make_shared<KnobComponent>(
      pRes, bassColor(voice_index_), bassColor(voice_index_),
      [this](int direction) {
        int steps = 5;
        withAudioGuard([&]() {
          mini_acid_.adjust303Parameter(TB303ParamId::Resonance, steps * direction, voice_index_);
        });
      },
      automation_access, static_cast<int>(TB303ParamId::Resonance));
  env_amount_knob_ = std::make_shared<KnobComponent>(
      pEnv, bassColor(voice_index_), bassColor(voice_index_),
      [this](int direction) {
        int steps = 5;
        withAudioGuard([&]() {
          mini_acid_.adjust303Parameter(TB303ParamId::EnvAmount, steps * direction, voice_index_);
        });
      },
      automation_access, static_cast<int>(TB303ParamId::EnvAmount));
  env_decay_knob_ = std::make_shared<KnobComponent>(
      pDec, bassColor(voice_index_), bassColor(voice_index_),
      [this](int direction) {
        int steps = 5;
        withAudioGuard([&]() {
          mini_acid_.adjust303Parameter(TB303ParamId::EnvDecay, steps * direction, voice_index_);
        });
      },
      automation_access, static_cast<int>(TB303ParamId::EnvDecay));
  osc_control_ = std::make_shared<LabelValueComponent>("OSC:", COLOR_WHITE,
                                                       bassColor(voice_index_));
  filter_control_ = std::make_shared<LabelValueComponent>("FLT:", COLOR_WHITE,
                                                          bassColor(voice_index_));
  delay_control_ = std::make_shared<LabelValueComponent>("DLY:", COLOR_WHITE,
                                                         bassColor(voice_index_));
  distortion_control_ = std::make_shared<LabelValueComponent>("DST:", COLOR_WHITE,
                                                              bassColor(voice_index_));

  osc_control_->setAutomationLane(mini_acid_, TB303ParamId::Oscillator, voice_index_);
  filter_control_->setAutomationLane(mini_acid_, TB303ParamId::FilterType, voice_index_);
  delay_control_->setAutomationLane(mini_acid_, TB303ParamId::Delay, voice_index_);
  distortion_control_->setAutomationLane(mini_acid_, TB303ParamId::Distortion, voice_index_);

  cutoff_knob_->setCaption("Cutoff");
  resonance_knob_->setCaption("Resonance");
  env_amount_knob_->setCaption("Envelope");
  env_decay_knob_->setCaption("Decay");

  addChild(cutoff_knob_);
  addChild(resonance_knob_);
  addChild(env_amount_knob_);
  addChild(env_decay_knob_);
  addChild(osc_control_);
  addChild(filter_control_);
  addChild(distortion_control_);
  addChild(delay_control_);

  // setting boundaries really belongs in a layout pass, but for now do it here
  int x_margin = -15;
  int usable_w = width() - x_margin * 2;

  int radius = 18;
  int text_gap = 2;
  int knob_text_h = gfx_.fontHeight() * 2 + text_gap * 2;
  int knob_bounds_h = radius * 2 + knob_text_h + 8;
  int spacing = usable_w / 5;
  
  int cx1 = dx() + x_margin + spacing * 1;
  int cx2 = dx() + x_margin + spacing * 2;
  int cx3 = dx() + x_margin + spacing * 3;
  int cx4 = dx() + x_margin + spacing * 4;
  int center_y_for_knobs = dy() + height() / 2 - 13;

  int knob_y = center_y_for_knobs - knob_bounds_h / 2;
  cutoff_knob_->setBoundaries(Rect(cx1 - radius, knob_y,
                                     radius * 2, knob_bounds_h));
  resonance_knob_->setBoundaries(Rect(cx2 - radius, knob_y,
                                      radius * 2, knob_bounds_h));
  env_amount_knob_->setBoundaries(Rect(cx3 - radius, knob_y,
                                      radius * 2, knob_bounds_h));
  env_decay_knob_->setBoundaries(Rect(cx4 - radius, knob_y,
                                      radius * 2, knob_bounds_h));


  initialized_ = true;
}

void Synth303ParamsPage::adjustFocusedElement(int direction) {
  if (cutoff_knob_ && cutoff_knob_->isFocused()) {
    cutoff_knob_->setValue(direction);
    return;
  }
  if (resonance_knob_ && resonance_knob_->isFocused()) {
    resonance_knob_->setValue(direction);
    return;
  }
  if (env_amount_knob_ && env_amount_knob_->isFocused()) {
    env_amount_knob_->setValue(direction);
    return;
  }
  if (env_decay_knob_ && env_decay_knob_->isFocused()) {
    env_decay_knob_->setValue(direction);
    return;
  }
  if (osc_control_ && osc_control_->isFocused()) {
    withAudioGuard([&]() {
      mini_acid_.adjust303Parameter(TB303ParamId::Oscillator, direction, voice_index_);
    });
    return;
  }
  if (filter_control_ && filter_control_->isFocused()) {
    withAudioGuard([&]() {
      mini_acid_.adjust303Parameter(TB303ParamId::FilterType, direction, voice_index_);
    });
    return;
  }
  if (delay_control_ && delay_control_->isFocused()) {
    bool enabled = mini_acid_.is303DelayEnabled(voice_index_);
    if ((direction > 0 && !enabled) || (direction < 0 && enabled)) {
      withAudioGuard([&]() {
        mini_acid_.toggleDelay303(voice_index_);
      });
    }
  }
  if (distortion_control_ && distortion_control_->isFocused()) {
    bool enabled = mini_acid_.is303DistortionEnabled(voice_index_);
    if ((direction > 0 && !enabled) || (direction < 0 && enabled)) {
      withAudioGuard([&]() {
        mini_acid_.toggleDistortion303(voice_index_);
      });
    }
  }
}

void Synth303ParamsPage::draw(IGfx& gfx) {
  (void)gfx;
  if (!initialized_) {
    initComponents();
  }

  char buf[128];
  auto print = [&](int px, int py, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    gfx_.drawText(px, py, buf);
  };

  if (gfx_.width() >= 280) {
    KnobComponent* knobs[] = {cutoff_knob_.get(), resonance_knob_.get(),
                              env_amount_knob_.get(), env_decay_knob_.get()};
    const std::string hints[] = {
        zero_keys::pairLabel("params.cutoff_up", "D", "params.cutoff_down", "Z"),
        zero_keys::pairLabel("params.resonance_up", "F", "params.resonance_down", "X"),
        zero_keys::pairLabel("params.envelope_up", "G", "params.envelope_down", "C"),
        zero_keys::pairLabel("params.decay_up", "H", "params.decay_down", "V")};
    const int top = dy() + 8;
    for (int i = 0; i < 4; ++i) {
      const int left = dx() + i * width() / 4;
      const int right = dx() + (i + 1) * width() / 4 - 4;
      knobs[i]->setBoundaries(Rect(left, top, right - left, 58));
      gfx_.setTextColor(knobs[i]->isFocused() ? bassColor(voice_index_) : COLOR_LABEL);
      gfx_.drawText(left + (right - left - gfx_.textWidth(hints[i].c_str())) / 2, top + 63, hints[i].c_str());
    }
    const auto& osc = mini_acid_.parameter303(TB303ParamId::Oscillator, voice_index_);
    const auto& filter = mini_acid_.parameter303(TB303ParamId::FilterType, voice_index_);
    osc_control_->setValue(osc.optionLabel());
    filter_control_->setValue(filter.optionLabel());
    distortion_control_->setValue(mini_acid_.is303DistortionEnabled(voice_index_) ? "on" : "off");
    delay_control_->setValue(mini_acid_.is303DelayEnabled(voice_index_) ? "on" : "off");
    LabelValueComponent* switches[] = {osc_control_.get(), filter_control_.get(),
                                      distortion_control_.get(), delay_control_.get()};
    for (int i = 0; i < 4; ++i) {
      const int left = dx() + i * width() / 4;
      const int right = dx() + (i + 1) * width() / 4 - 4;
      switches[i]->setBoundaries(Rect(left, dy() + height() - 32, right - left, 29));
    }
    Container::draw(gfx_);
    return;
  }

  int center_y_for_knobs = dy() + height() / 2 - 13;

  // int x_margin = -10;
  int x_margin = -15;
  int usable_w = width() - x_margin * 2;

  int radius = 18;
  int spacing = usable_w / 5;
  
  int cx1 = dx() + x_margin + spacing * 1;
  int cx2 = dx() + x_margin + spacing * 2;
  int cx3 = dx() + x_margin + spacing * 3;
  int cx4 = dx() + x_margin + spacing * 4;

  int delta_y_for_controls = 35;
  int delta_x_for_controls = -9;
  int rowLeft = dx() + 6;
  int labelValueGap = 2;
  int controlGap = gfx_.width() >= 280 ? 9 : 5;

  // oscillator type control
  const Parameter& pOsc = mini_acid_.parameter303(TB303ParamId::Oscillator, voice_index_);
  const Parameter& pFilter = mini_acid_.parameter303(TB303ParamId::FilterType, voice_index_);

  const char* oscLabel = pOsc.optionLabel();
  if (!oscLabel) oscLabel = "";
  int oscLabelX = rowLeft;
  int oscSwitchesY = dy() + height() - 13;
  int oscLabelW = textWidth(gfx_, "OSC:");
  int oscValueW = textWidth(gfx_, oscLabel);
  int oscValueMaxW = 0;
  for (int i = 0; i < pOsc.optionCount(); ++i) {
    oscValueMaxW = std::max(oscValueMaxW, textWidth(gfx_, pOsc.optionLabelAt(i)));
  }
  int oscValueX = oscLabelX + oscLabelW + labelValueGap;
  if (osc_control_) {
    osc_control_->setValue(oscLabel);
    int oscFocusW = oscLabelW + labelValueGap + oscValueW;
    const AutomationLane* osc_lane =
        mini_acid_.automationLane303(TB303ParamId::Oscillator, voice_index_);
    if (osc_lane && osc_lane->hasNodes()) {
      int size = automationIndicatorSize(gfx_.fontHeight());
      if (size > 0) {
        oscFocusW += labelValueGap + size;
      }
    }
    int oscFocusH = gfx_.fontHeight();
    osc_control_->setBoundaries(Rect(oscLabelX, oscSwitchesY,
                                     oscFocusW, oscFocusH));
  }

  // filter type control
  const char* filterLabel = pFilter.optionLabel();
  if (!filterLabel) filterLabel = "";
  int filterLabelX = oscValueX + oscValueMaxW + controlGap;
  int filterLabelW = textWidth(gfx_, "FLT:");
  int filterValueW = textWidth(gfx_, filterLabel);
  int filterValueMaxW = 0;
  for (int i = 0; i < pFilter.optionCount(); ++i) {
    filterValueMaxW = std::max(filterValueMaxW, textWidth(gfx_, pFilter.optionLabelAt(i)));
  }
  int filterValueX = filterLabelX + filterLabelW + labelValueGap;
  if (filter_control_) {
    filter_control_->setValue(filterLabel);
    int filterFocusW = filterLabelW + labelValueGap + filterValueW;
    const AutomationLane* filter_lane =
        mini_acid_.automationLane303(TB303ParamId::FilterType, voice_index_);
    if (filter_lane && filter_lane->hasNodes()) {
      int size = automationIndicatorSize(gfx_.fontHeight());
      if (size > 0) {
        filterFocusW += labelValueGap + size;
      }
    }
    int filterFocusH = gfx_.fontHeight();
    filter_control_->setBoundaries(Rect(filterLabelX, oscSwitchesY,
                                        filterFocusW, filterFocusH));
  }

  // distortion toggle control
  bool distortionEnabled = mini_acid_.is303DistortionEnabled(voice_index_);
  int distLabelX = filterValueX + filterValueMaxW + controlGap;
  int distLabelW = textWidth(gfx_, "DST:");
  int distLabelMaxW = textWidth(gfx_, "off");
  const char* distortionValue = distortionEnabled ? "on" : "off";
  int delayLabelX = distLabelX + distLabelW + labelValueGap + distLabelMaxW + controlGap;
  int delayLabelW = textWidth(gfx_, "DLY:");
  if (distortion_control_) {
    distortion_control_->setValue(distortionValue);
    int distortionValueW = textWidth(gfx_, distortionValue);
    int distortionFocusW = distLabelW + labelValueGap + distortionValueW;
    int distortionFocusH = gfx_.fontHeight();
    distortion_control_->setBoundaries(Rect(distLabelX, oscSwitchesY,
                                            distortionFocusW, distortionFocusH));
  }

  // delay toggle control
  bool delayEnabled = mini_acid_.is303DelayEnabled(voice_index_);
  const char* delayValue = delayEnabled ? "on" : "off";
  // int delayLabelW = textWidth(gfx_, "DLY:");
  // int delayValueMaxW = textWidth(gfx_, "off");
  if (delay_control_) {
    delay_control_->setValue(delayValue);
    int delayValueW = textWidth(gfx_, delayValue);
    int delayFocusW = delayLabelW + labelValueGap + delayValueW;
    int delayFocusH = gfx_.fontHeight();
    delay_control_->setBoundaries(Rect(delayLabelX, oscSwitchesY,
                                       delayFocusW, delayFocusH));
  }

  // draw knob keyboard shortcuts
  gfx_.setTextColor(COLOR_KNOB_CONTROL);
  print(cx1 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, zero_keys::cutoff.label);
  print(cx2 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, zero_keys::resonance.label);
  print(cx3 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, zero_keys::envelope.label);
  print(cx4 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, zero_keys::decay.label);
  
  // finally draw all child components
  Container::draw(gfx_);
}

void Synth303ParamsPage::withAudioGuard(const std::function<void()>& fn) {
  if (audio_guard_) {
    audio_guard_(fn);
    return;
  }
  fn();
}

const std::string& Synth303ParamsPage::getTitle() const
{
  return title_;
}

bool Synth303ParamsPage::handleEvent(UIEvent& ui_event) 
{
  if (ui_event.event_type != MINIACID_KEY_DOWN) {
    return Container::handleEvent(ui_event);
  }

  switch (ui_event.scancode) {
    case MINIACID_LEFT:
      focusPrev();
      return true;
    case MINIACID_RIGHT:
      focusNext();
      return true;
    case MINIACID_UP:
      adjustFocusedElement(1);
      return true;
    case MINIACID_DOWN:
      adjustFocusedElement(-1);
      return true;
    default:
      break;
  }

  if (ui_event.alt || ui_event.ctrl || ui_event.meta) return false;
  const auto adjust = [&](const auto& knob, const zero_keys::Pair& pair) {
    const int direction = pair.direction(ui_event.key);
    if (knob && direction) knob->setValue(direction);
    return direction != 0;
  };
  if (adjust(cutoff_knob_, zero_keys::cutoff) ||
      adjust(resonance_knob_, zero_keys::resonance) ||
      adjust(env_amount_knob_, zero_keys::envelope) ||
      adjust(env_decay_knob_, zero_keys::decay)) return true;

  switch (std::tolower(static_cast<unsigned char>(ui_event.key))) {
    case 't':
      withAudioGuard([&]() {
        mini_acid_.adjust303Parameter(TB303ParamId::Oscillator, ui_event.shift ? -1 : 1, voice_index_);
      });
      return true;
    case 'm':
      withAudioGuard([&]() { 
        mini_acid_.toggleDelay303(voice_index_);
      });
      break;
    case 'n':
      withAudioGuard([&]() {
        mini_acid_.toggleDistortion303(voice_index_);
      });
      break;
    default:
      break;
  }
  return Container::handleEvent(ui_event);
}


std::unique_ptr<MultiPageHelpDialog> Synth303ParamsPage::getHelpDialog() {
  auto dialog = std::make_unique<MultiPageHelpDialog>(*this);
  return dialog;
}

int Synth303ParamsPage::getHelpFrameCount() const {
  return 1;
}

void Synth303ParamsPage::drawHelpFrame(IGfx& gfx, int frameIndex, Rect bounds) const {
  if (bounds.w <= 0 || bounds.h <= 0) return;
  switch (frameIndex) {
    case 0:
      drawHelpPage303(gfx, bounds.x, bounds.y, bounds.w, bounds.h);
      break;
    default:
      break;
  }
}

namespace {
class SynthOutputPage final : public IPage, public IMultiHelpFramesProvider {
 public:
  SynthOutputPage(MiniAcid& engine, AudioGuard& guard, int voice)
      : engine_(engine), guard_(guard), voice_(voice),
        title_(voice == 0 ? "303 A / Output" : "303 B / Output") {}

  const std::string& getTitle() const override { return title_; }
  const char* inputContext() const override { return "synth_output"; }
  bool handleEvent(UIEvent& event) override {
    if (event.event_type != MINIACID_KEY_DOWN || event.alt || event.ctrl || event.meta) return false;
    const int delta = zero_keys::drumSettingsPairs[0].direction(event.key);
    if (!delta) return false;
    const auto change = [&] {
      constexpr auto id = TB303ParamId::MainVolume;
      const auto& descriptor = synthParameterDescriptor(id);
      engine_.setSynthControl(descriptor, engine_.synthParameterBase(id, voice_) +
                              delta * descriptor.control.step(), voice_);
    };
    if (guard_) guard_(change);
    else change();
    return true;
  }

  int getHelpFrameCount() const override { return 1; }
  std::unique_ptr<MultiPageHelpDialog> getHelpDialog() override {
    return std::make_unique<MultiPageHelpDialog>(*this);
  }
  void drawHelpFrame(IGfx& gfx, int, Rect bounds) const override {
    const auto keys = zero_keys::pairLabel("synth_output.volume_up", "A", "synth_output.volume_down", "Z");
    drawHelpItem(gfx, bounds.x + 5, bounds.y + 8, keys.c_str(), "Volume", COLOR_LABEL);
  }
  void draw(IGfx& gfx) override {
    const Rect bounds = getBoundaries();
    drawHelpFrame(gfx, 0, bounds);
    char value[24];
    std::snprintf(value, sizeof(value), "%.3f", engine_.synthParameterBase(TB303ParamId::MainVolume, voice_));
    gfx.setTextColor(voice_ == 0 ? COLOR_BASS_A : COLOR_BASS_B);
    gfx.drawText(bounds.x + 180, bounds.y + 8, value);
  }

 private:
  MiniAcid& engine_;
  AudioGuard& guard_;
  int voice_;
  std::string title_;
};
}

SynthControlsPage::SynthControlsPage(IGfx& gfx, MiniAcid& engine, AudioGuard& guard, int voice) {
  addPage(std::make_shared<Synth303ParamsPage>(gfx, engine, guard, voice));
  addPage(std::make_shared<SynthOutputPage>(engine, guard, voice));
}
