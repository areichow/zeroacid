#include "zero_keys.h"
#include "miniacid_display.h"

#include <algorithm>
#include <cstdarg>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <utility>
#include <string>
#if defined(ARDUINO)
#include <Arduino.h>
#else
#include <chrono>
#endif

#include "../audio/audio_recorder.h"
#include "ui_colors.h"
#include "ui_utils.h"
#include "pages/drum_sequencer_page.h"
#include "pages/help_page.h"
#include "pages/help_dialog.h"
#include "pages/pattern_edit_page.h"
#include "pages/project_page.h"
#include "pages/song_page.h"
#include "pages/tb303_params_page.h"
#include "pages/waveform_page.h"
#include "components/mute_button.h"
#include "components/multipage_title_indicator.h"
#include "components/page_hint.h"

namespace {
unsigned long nowMillis() {
#if defined(ARDUINO)
  return millis();
#else
  using clock = std::chrono::steady_clock;
  static const auto start = clock::now();
  auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start);
  return static_cast<unsigned long>(elapsed.count());
#endif
}
bool canRepeat(const UIEvent& event) {
  if (event.ctrl || event.meta) return false;
  if (event.scancode != MINIACID_NO_SCANCODE)
    return event.scancode != MINIACID_ESCAPE;
  if (event.alt) {
    const auto edit = zero_keys::patternEdit(event.key, true);
    return edit != PatternEdit::None && edit != PatternEdit::RepeatHalf;
  }

  // Continuous adjustments and cell clearing may repeat. Transport, mutes,
  // pattern slots and other toggles remain one action per press.
  const auto key = std::tolower(static_cast<unsigned char>(event.key));
  for (const auto& pair : zero_keys::drumSettingsPairs) if (pair.direction(event.key)) return true;
  return zero_keys::cutoff.direction(event.key) ||
         zero_keys::resonance.direction(event.key) ||
         zero_keys::envelope.direction(event.key) ||
         zero_keys::decay.direction(event.key) ||
         (key != 0 && std::strchr("bkl-=\b", key) != nullptr);
}
} // namespace

class PageHintNavigator : public Container {
 public:
  PageHintNavigator(std::function<int()> page_index,
                    std::function<int()> page_count,
                    std::function<void()> previous,
                    std::function<void()> next)
      : page_index_(std::move(page_index)),
        page_count_(std::move(page_count)),
        previous_(std::move(previous)),
        next_(std::move(next)) {}

  void updateLayout(IGfx& gfx, int x, int y, int w) {
    if (!hint_) {
      hint_ = std::make_shared<PageHint>(page_index_, page_count_, previous_, next_);
      addChild(hint_);
    }
    hint_->setBoundaries(Rect(x, y, w, gfx.fontHeight()));
  }

 private:
  std::shared_ptr<PageHint> hint_;
  std::function<int()> page_index_;
  std::function<int()> page_count_;
  std::function<void()> previous_;
  std::function<void()> next_;
};

class TransportBpmHeader : public Container {
 public:
  explicit TransportBpmHeader(MiniAcid& mini_acid) : mini_acid_(mini_acid) {}

  void updateLayout(int x, int y, int w, int h) {
    setBoundaries(Rect(x, y, w, h));
  }

  void draw(IGfx& gfx) override {
    const bool playing = mini_acid_.isPlaying();
    const int center = dy() + height() / 2;
    gfx.fillRect(dx(), dy() + 2, width() - 3, height() - 4,
                 playing ? COLOR_PLAY_SURFACE : COLOR_BACKGROUND);
    if (playing) {
      for (int column = 0; column < 4; ++column) {
        gfx.fillRect(dx() + 4 + column, center - 3 + column, 1, 7 - 2 * column, COLOR_PLAY);
      }
    } else {
      gfx.fillRect(dx() + 5, center - 2, 4, 4, COLOR_MUTED);
    }
    char bpm[16];
    snprintf(bpm, sizeof(bpm), "%3.0f BPM", mini_acid_.bpm());
    gfx.setTextColor(playing ? COLOR_PLAY : COLOR_LABEL);
    gfx.drawText(dx() + 12, dy() + (height() - gfx.fontHeight()) / 2, bpm);
  }

 private:
  MiniAcid& mini_acid_;
};

MiniAcidDisplay::MiniAcidDisplay(IGfx& gfx, MiniAcid& mini_acid)
    : gfx_(gfx), mini_acid_(mini_acid) {
  splash_start_ms_ = nowMillis();
  gfx_.setFont(GfxFont::kFont5x7);

  pages_.push_back(std::make_unique<SynthControlsPage>(gfx_, mini_acid_, audio_guard_, 0));
  pages_.push_back(std::make_unique<PatternEditPage>(gfx_, mini_acid_, audio_guard_, 0));
  pages_.push_back(std::make_unique<SynthControlsPage>(gfx_, mini_acid_, audio_guard_, 1));
  pages_.push_back(std::make_unique<PatternEditPage>(gfx_, mini_acid_, audio_guard_, 1));
  pages_.push_back(std::make_unique<DrumSequencerPage>(gfx_, mini_acid_, audio_guard_));
  pages_.push_back(std::make_unique<SongPage>(gfx_, mini_acid_, audio_guard_));
  pages_.push_back(std::make_unique<ProjectPage>(gfx_, mini_acid_, audio_guard_));
  pages_.push_back(std::make_unique<WaveformPage>(gfx_, mini_acid_, audio_guard_));
  pages_.push_back(std::make_unique<HelpPage>());

  multipage_indicator_ = std::make_unique<MultiPageTitleIndicator>(
      [this]() { dispatchMultiPageEvent(MINIACID_APP_EVENT_MULTIPAGE_UP); },
      [this]() { dispatchMultiPageEvent(MINIACID_APP_EVENT_MULTIPAGE_DOWN); });

  page_hint_navigator_ = std::make_unique<PageHintNavigator>(
      [this]() { return page_index_; },
      [this]() { return static_cast<int>(pages_.size()); },
      [this]() { previousPage(); },
      [this]() { nextPage(); });

  transport_bpm_header_ = std::make_unique<TransportBpmHeader>(mini_acid_);

}

MiniAcidDisplay::~MiniAcidDisplay() = default;

void MiniAcidDisplay::setAudioGuard(AudioGuard guard) {
  audio_guard_ = std::move(guard);
}

void MiniAcidDisplay::setAudioRecorder(IAudioRecorder* recorder) {
  audio_recorder_ = recorder;
}

void MiniAcidDisplay::dismissSplash() {
  splash_active_ = false;
}

void MiniAcidDisplay::nextPage() {
  page_index_ = (page_index_ + 1) % static_cast<int>(pages_.size());
  if (auto* cards = pages_[page_index_]->asMultiPage()) cards->enter();
  help_dialog_visible_ = false;
  help_dialog_.reset();
}

void MiniAcidDisplay::previousPage() {
  page_index_ = (page_index_ - 1 + static_cast<int>(pages_.size())) % static_cast<int>(pages_.size());
  if (auto* cards = pages_[page_index_]->asMultiPage()) cards->enter();
  help_dialog_visible_ = false;
  help_dialog_.reset();
}

void MiniAcidDisplay::update() {
  if (MINIACID_UI_MIN_FRAME_MS > 0) {
    unsigned long now = nowMillis();
    if (now - last_update_ms_ < static_cast<unsigned long>(MINIACID_UI_MIN_FRAME_MS)) {
      return;
    }
    last_update_ms_ = now;
  }
  if (splash_active_) {
    unsigned long now = nowMillis();
    if (now - splash_start_ms_ >= 1200UL) splash_active_ = false;
  }
  if (splash_active_) {
    drawSplashScreen();
    return;
  }

  const bool native = gfx_.width() >= 280;
  const auto compact = native ? GfxFont::kDinaCompact : GfxFont::kFont5x7;
  gfx_.setFont(compact);
  gfx_.startWrite();
  gfx_.clear(COLOR_BACKGROUND);
  const int margin = native ? 8 : 4;
  const int footerHeight = native ? 22 : 18;
  const int footerY = gfx_.height() - footerHeight;
  const int titleHeight = native ? 21 : 15;
  const int contentW = gfx_.width() - margin * 2;

  if (pages_[page_index_]) {
    gfx_.fillRect(0, 0, gfx_.width(), titleHeight, COLOR_PANEL);
    gfx_.fillRect(0, titleHeight - 1, gfx_.width(), 1, COLOR_DIVIDER);
    Rect header(margin, 0, contentW, titleHeight);
    const auto centerTextY = [&]() { return (titleHeight - gfx_.fontHeight()) / 2; };

    if (native) {
      const auto caption = zero_keys::label("global.help", "Esc") + " Help";
      const auto hint = header.removeFromRight(gfx_.textWidth(caption.c_str()));
      gfx_.setTextColor(COLOR_LABEL);
      gfx_.drawText(hint.x, centerTextY(), caption.c_str());
      header.removeFromRight(7);
    }
    if (page_hint_navigator_) {
      const auto hint = header.removeFromRight(gfx_.textWidth("< 0/0 >"));
      page_hint_navigator_->updateLayout(gfx_, hint.x, centerTextY(), hint.w);
      page_hint_navigator_->draw(gfx_);
      header.removeFromRight(6);
    }
    if (transport_bpm_header_) {
      const auto transport = header.removeFromRight(gfx_.textWidth("100 BPM") + 17);
      transport_bpm_header_->setBoundaries(transport);
      transport_bpm_header_->draw(gfx_);
    }

    if ((recordingIndicator_ && recordingIndicator_()) ||
        (audio_recorder_ && audio_recorder_->isRecording())) {
      const auto rec = header.removeFromRight(gfx_.textWidth("REC") + 8);
      gfx_.fillRect(rec.x + 1, titleHeight / 2 - 2, 4, 4, COLOR_RECORD);
      gfx_.setTextColor(COLOR_RECORD);
      gfx_.drawText(rec.x + 7, centerTextY(), "REC");
    }

    if (auto* drums = dynamic_cast<DrumSequencerPage*>(pages_[page_index_].get())) drums->syncCards();
    MultiPage* multiPage = pages_[page_index_]->asMultiPage();
    const bool hasSubpages = multiPage && multiPage->pageCount() > 1;
    multipage_indicator_->setVisible(hasSubpages);
    if (hasSubpages) {
      multipage_indicator_->setBoundaries(header.removeFromRight(13));
      multipage_indicator_->draw(gfx_);
    }

    const auto tint = page_index_ <= 1 ? COLOR_BASS_A :
                      page_index_ <= 3 ? COLOR_BASS_B :
                      page_index_ == 4 ? COLOR_DRUM : COLOR_LABEL;
    gfx_.fillRect(margin, 5, 2, titleHeight - 10, tint);
    if (native) gfx_.setFont(GfxFont::kDinaBold);
    gfx_.setTextColor(COLOR_TEXT);
    const auto& title = pages_[page_index_]->getTitle();
    if (gfx_.textWidth(title.c_str()) + 10 > header.w) gfx_.setFont(compact);
    gfx_.drawText(header.x + 7, centerTextY(), title.c_str());
    gfx_.setFont(compact);
    gfx_.setTextColor(COLOR_TEXT);

    const Rect body(margin, titleHeight + 3, contentW, footerY - titleHeight - 4);
    Rect editor = body;
    if (hasSubpages) editor.w -= 5;
    pages_[page_index_]->setBoundaries(editor);
    pages_[page_index_]->draw(gfx_);
    if (hasSubpages) {
      const int count = multiPage->pageCount();
      for (int index = 0; index < count; ++index) {
        const int top = body.y + index * body.h / count;
        const int bottom = body.y + (index + 1) * body.h / count;
        gfx_.fillRect(gfx_.width() - 3, top, 3, std::max(1, bottom - top - 1),
                      index == multiPage->activePageIndex() ? tint : COLOR_MUTED);
      }
    }
    if (help_dialog_visible_ && help_dialog_) {
      help_dialog_->setBoundaries(body);
      help_dialog_->draw(gfx_);
    }
  }

  gfx_.setFont(compact);
  gfx_.fillRect(margin, footerY, contentW, 1, COLOR_DIVIDER);
  drawMutesSection(margin, footerY, contentW, footerHeight);

  gfx_.flush();
  gfx_.endWrite();
}

void MiniAcidDisplay::drawSplashScreen() {
  gfx_.startWrite();
  gfx_.clear(COLOR_BLACK);

  // A small sequencer motif echoes the instrument without delaying startup.
  const int cx = gfx_.width() / 2;
  const int cy = gfx_.height() / 2;
  const int barWidth = 8;
  const int gap = 4;
  const int bars[] = {6, 13, 9, 20, 12, 16, 7, 11};
  const IGfxColor colors[] = {COLOR_BASS_A, COLOR_BASS_B, COLOR_DRUM, COLOR_PLAY};
  const int left = cx - (8 * barWidth + 7 * gap) / 2;
  for (int i = 0; i < 8; ++i) {
    gfx_.fillRect(left + i * (barWidth + gap), cy - 20 - bars[i],
                  barWidth, bars[i], colors[i % 4]);
  }
  gfx_.fillRect(left, cy - 17, 8 * barWidth + 7 * gap, 1, COLOR_DIVIDER);

  gfx_.setFont(gfx_.width() >= 280 ? GfxFont::kDinaBold : GfxFont::kFont5x7);
  const char* title = "ZeroAcid";
  gfx_.setTextColor(COLOR_TEXT);
  gfx_.drawText(cx - gfx_.textWidth(title) / 2, cy - 4, title);

  gfx_.flush();
  gfx_.endWrite();
}

void MiniAcidDisplay::initMuteButtons(int x, int y, int w, int h) {

  
  struct MuteButtonConfig {
    const char* label;
    std::function<bool()> is_muted;
    std::function<void()> toggle;
    int index;
  };
  
  std::vector<MuteButtonConfig> configs = {
    {"1 A", [this]() { return mini_acid_.is303Muted(0); }, [this]() { mini_acid_.toggleMute303(0); }, 0},
    {"2 B", [this]() { return mini_acid_.is303Muted(1); }, [this]() { mini_acid_.toggleMute303(1); }, 1},
    {"3 BD", [this]() { return mini_acid_.isKickMuted(); }, [this]() { mini_acid_.toggleMuteKick(); }, 2},
    {"4 SD", [this]() { return mini_acid_.isSnareMuted(); }, [this]() { mini_acid_.toggleMuteSnare(); }, 3},
    {"5 CH", [this]() { return mini_acid_.isHatMuted(); }, [this]() { mini_acid_.toggleMuteHat(); }, 4},
    {"6 OH", [this]() { return mini_acid_.isOpenHatMuted(); }, [this]() { mini_acid_.toggleMuteOpenHat(); }, 5},
    {"7 MT", [this]() { return mini_acid_.isMidTomMuted(); }, [this]() { mini_acid_.toggleMuteMidTom(); }, 6},
    {"8 HT", [this]() { return mini_acid_.isHighTomMuted(); }, [this]() { mini_acid_.toggleMuteHighTom(); }, 7},
    {"9 RS", [this]() { return mini_acid_.isRimMuted(); }, [this]() { mini_acid_.toggleMuteRim(); }, 8},
    {"0 CP", [this]() { return mini_acid_.isClapMuted(); }, [this]() { mini_acid_.toggleMuteClap(); }, 9},
  };
  
  for (const auto& config : configs) {
    const auto tint = config.index < 2 ? bassColor(config.index) : COLOR_DRUM;
    static constexpr const char* crLabels[] = {"1 A", "2 B", "3 BD", "4 SD", "5 CH",
                                              "6 CY", "7 LB", "8 HB", "9 GUI", "0 TAM"};
    auto button = std::make_shared<MuteButton>([this, label = config.label, index = config.index]() {
      if (mini_acid_.isCR78()) return crLabels[index];
      if (mini_acid_.is6W6() && index == 6) return "7 LT";
      if (mini_acid_.is6W6() && index == 8) return "9 CY";
      return label;
    }, config.is_muted, config.toggle, tint);
    const int left = w * config.index / 10;
    const int right = w * (config.index + 1) / 10;
    button->setBoundaries(Rect(x + left, y, right - left, h));
    mute_buttons_container_.addChild(button);
  }
  
  mute_buttons_initialized_ = true;
}

void MiniAcidDisplay::drawMutesSection(int x, int y, int w, int h) {
  if (!mute_buttons_initialized_) {
    initMuteButtons(x, y, w, h);
  }
  
  gfx_.setTextColor(COLOR_WHITE);
  mute_buttons_container_.draw(gfx_);
}

bool MiniAcidDisplay::dispatchMultiPageEvent(ApplicationEventType type) {
  if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_]) {
    UIEvent event;
    event.event_type = MINIACID_APPLICATION_EVENT;
    event.app_event_type = type;
    return pages_[page_index_]->handleEvent(event);
  }
  return false;
}

bool MiniAcidDisplay::translateToApplicationEvent(UIEvent& event) {
  if (event.event_type == MINIACID_KEY_DOWN) {
    const int key = std::tolower(static_cast<unsigned char>(event.key));
    if (event.alt && !event.ctrl && !event.meta &&
        (key == zero_keys::previous_subpage || key == zero_keys::next_subpage)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = key == zero_keys::previous_subpage
        ? MINIACID_APP_EVENT_MULTIPAGE_UP : MINIACID_APP_EVENT_MULTIPAGE_DOWN;
      return true;
    }
    if ((event.ctrl || event.meta) && event.scancode == MINIACID_DOWN) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_DOWN;
      return true;
    } else if ((event.ctrl || event.meta) && event.scancode == MINIACID_UP) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_UP;
      return true;
    }
    if (key == 'c' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_COPY;
      return true;
    } else if (key == 'v' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_PASTE;
      return true;
    } else if (key == 'x' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_CUT;
      return true;
    } else if (key == 'z' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_UNDO;
      return true;
    } else if (key == 'p' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_TOGGLE_SONG_MODE;
      return true;
    } else if (key == 's' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      event.app_event_type = MINIACID_APP_EVENT_SAVE_SCENE;
      return true;
    } else if (key == 'j' && (event.ctrl || event.meta)) {
      event.event_type = MINIACID_APPLICATION_EVENT;
      if (audio_recorder_ && audio_recorder_->isRecording()) {
        event.app_event_type = MINIACID_APP_EVENT_STOP_RECORDING;
      } else {
        event.app_event_type = MINIACID_APP_EVENT_START_RECORDING;
      }
      return true;
    }
  }
  return false;
}

bool MiniAcidDisplay::_handleGlobalKeyEvent(UIEvent& event) {
  // handle global key events
  auto withAudioGuard = [this](const std::function<void()>& fn) {
    if (audio_guard_) {
      audio_guard_(fn);
    } else {
      fn();
    }
  };
  if (event.event_type == MINIACID_KEY_DOWN)
  {
    if (event.ctrl || event.meta) {
      if (event.scancode == MINIACID_LEFT) {
        previousPage();
        return true;
      }
      if (event.scancode == MINIACID_RIGHT) {
        nextPage();
        return true;
      }
    }

    char key = event.key;
    if (!key)
      return false;

    if (key == '\n' || key == '\r')
    {
      dismissSplash();
      // do not consume this specific event so that pages can also handle it
      return false;
    }
    if (key == '[')
    {
      previousPage();
      return true;
    }
    if (key == ']')
    {
      nextPage();
      return true;
    }
    if (key == ' ')
    {
      withAudioGuard([this]()
                     {
        if (mini_acid_.isPlaying()) {
          mini_acid_.stop();
        } else {
          mini_acid_.start();
        } });
      return true;
    }

    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    if (event.alt)
    {
      if (lowerKey == 'i')
      {
        withAudioGuard([this]()
                       { mini_acid_.randomize303Pattern(0); });
        return true;
      }
      if (lowerKey == 'o')
      {
        withAudioGuard([this]()
                       { mini_acid_.randomize303Pattern(1); });
        return true;
      }
      if (lowerKey == 'p')
      {
        withAudioGuard([this]()
                       { mini_acid_.randomizeDrumPattern(); });
        return true;
      }
    }

    if (lowerKey == 'k' && !(event.alt || event.ctrl || event.meta))
    {
      withAudioGuard([this]()
                     { mini_acid_.setBpm(mini_acid_.bpm() - 5.0f); });
      return true;
    }
    if (lowerKey == 'l' && !(event.alt || event.ctrl || event.meta))
    {
      withAudioGuard([this]()
                     { mini_acid_.setBpm(mini_acid_.bpm() + 5.0f); });
      return true;
    }

    switch (key)
    {
    case '-':
      withAudioGuard([this]()
                     { mini_acid_.adjustParameter(MiniAcidParamId::MainVolume, -5); });
      return true;
    case '=':
      withAudioGuard([this]()
                     { mini_acid_.adjustParameter(MiniAcidParamId::MainVolume, 5); });
      return true;
    case '1':
      withAudioGuard([this]()
                     { mini_acid_.toggleMute303(0); });
      return true;
    case '2':
      withAudioGuard([this]()
                     { mini_acid_.toggleMute303(1); });
      return true;
    case '3':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteKick(); });
      return true;
    case '4':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteSnare(); });
      return true;
    case '5':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteHat(); });
      return true;
    case '6':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteOpenHat(); });
      return true;
    case '7':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteMidTom(); });
      return true;
    case '8':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteHighTom(); });
      return true;
    case '9':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteRim(); });
      return true;
    case '0':
      withAudioGuard([this]()
                     { mini_acid_.toggleMuteClap(); });
      return true;
    default:
      break;
    }
  }

  return false;
}

std::string MiniAcidDisplay::hotkeyContext() const {
  auto& page = *pages_[page_index_];
  if (help_dialog_visible_ || page.hasModalInput()) return "dialog";
  if (const char* context = page.inputContext()) return context;
  if (page_index_ == 5) return "song";
  return "global";
}

bool MiniAcidDisplay::handleEvent(UIEvent event) {
  if (!help_dialog_visible_ && event.event_type == MINIACID_KEY_DOWN &&
      event.scancode != MINIACID_ESCAPE && pages_[page_index_]->hasModalInput()) {
    return pages_[page_index_]->handleEvent(event);
  }
  if (event.repeat && !canRepeat(event)) return true;
  if (help_dialog_visible_) {
    if (help_dialog_) {
      help_dialog_->handleEvent(event);
      if (!help_dialog_visible_) help_dialog_.reset();
    }
    return true;
  }

  translateToApplicationEvent(event);

  // handle any global application events first
  if (event.event_type == MINIACID_APPLICATION_EVENT) {
    switch (event.app_event_type) {
      case MINIACID_APP_EVENT_TOGGLE_SONG_MODE:
        mini_acid_.toggleSongMode();
        return true;
      case MINIACID_APP_EVENT_SAVE_SCENE:
        mini_acid_.saveSceneAs(mini_acid_.currentSceneName());
        return true;
      case MINIACID_APP_EVENT_START_RECORDING:
#if defined(ARDUINO)
        Serial.println("Handling START_RECORDING event");
#endif
        if (audio_recorder_ && !audio_recorder_->isRecording()) {
          if (audio_guard_) {
            audio_guard_([this]() {
              if (audio_recorder_->start(static_cast<int>(mini_acid_.sampleRate()), 1)) {
#if defined(ARDUINO)
                Serial.println("Recording started successfully");
#endif
                // Recording started successfully
              } else {
#if defined(ARDUINO)
                Serial.println("Failed to start recording");
#endif
              }
            });
          }
        }
        return true;
      case MINIACID_APP_EVENT_STOP_RECORDING:
#if defined(ARDUINO)
        Serial.println("Handling STOP_RECORDING event");
#endif
        if (audio_recorder_ && audio_recorder_->isRecording()) {
          if (audio_guard_) {
            audio_guard_([this]() {
              audio_recorder_->stop();
#if defined(ARDUINO)
              Serial.println("Recording stopped");
#endif
            });
          }
        }
        return true;
      default:
        break;
    }
  }

  // Handle mute button clicks (only mouse events, not keyboard)
  if (mute_buttons_initialized_ && event.event_type != MINIACID_KEY_DOWN) {
    if (mute_buttons_container_.handleEvent(event)) {
      return true;
    }
  }

  // Handle multipage indicator clicks (only mouse events, not keyboard)
  if (multipage_indicator_ && event.event_type != MINIACID_KEY_DOWN) {
    if (multipage_indicator_->handleEvent(event)) {
      return true;
    }
  }

  // Handle page hint clicks (only mouse events, not keyboard)
  if (page_hint_navigator_ && event.event_type != MINIACID_KEY_DOWN) {
    if (page_hint_navigator_->handleEvent(event)) {
      return true;
    }
  }


  if (event.event_type == MINIACID_KEY_DOWN && event.scancode == MINIACID_ESCAPE) {
    if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_]) {
      auto dialog = pages_[page_index_]->getHelpDialog();
      if (!dialog) {
        const MultiPageHelpDialog::ContextFrame context = page_index_ == 6 ? drawHelpPageProject :
                                                         page_index_ == 7 ? drawHelpPageWaveform : nullptr;
        dialog = std::make_unique<MultiPageHelpDialog>(context);
      }
      if (dialog) {
        if (zero_keys::help_bindings) dialog->setBindings(zero_keys::help_bindings(hotkeyContext()));
        help_dialog_ = std::move(dialog);
        help_dialog_visible_ = true;
        help_dialog_->setExitRequestedCallback([this]() {
          help_dialog_visible_ = false;
        });
        return true;
      }
    }
  }

  if (_handleGlobalKeyEvent(event)) {
    return true;
  }

  // dispatch event to current page
  if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_])
  {
    bool handled = pages_[page_index_]->handleEvent(event);
      return true;
  }

  return false;
}
