#include "drum_pattern_automation_page.h"

#include <cctype>
#include <utility>

#include "../ui_colors.h"

namespace {
constexpr int kKitHandleOffset = static_cast<int>(DrumAutomationParamId::Count);
}

DrumPatternAutomationPage::DrumPatternAutomationPage(IGfx &gfx,
                                                     MiniAcid &mini_acid,
                                                     AudioGuard &audio_guard)
    : gfx_(gfx),
      mini_acid_(mini_acid),
      audio_guard_(audio_guard),
      pattern_row_cursor_(0),
      bank_index_(0),
      bank_cursor_(0)
{
    int idx = mini_acid_.currentDrumPatternIndex();
    if (idx < 0 || idx >= Bank<DrumPatternSet>::kPatterns)
        idx = 0;
    pattern_row_cursor_ = idx;
    bank_index_ = mini_acid_.currentDrumBankIndex();
    bank_cursor_ = bank_index_;
    title_ = "DRUM AUTOMATION";
    pattern_label_ = std::make_shared<LabelComponent>("PATTERNS");
    pattern_label_->setTextColor(COLOR_LABEL);
    pattern_bar_ = std::make_shared<PatternSelectionBarComponent>("PATTERNS");
    bank_bar_ = std::make_shared<BankSelectionBarComponent>("BANK", "ABCD");
    PatternSelectionBarComponent::Callbacks pattern_callbacks;
    pattern_callbacks.onSelect = [this](int index)
    {
        if (mini_acid_.songModeEnabled())
            return;
        setPatternCursor(index);
        withAudioGuard([&]()
                       { mini_acid_.setDrumPatternIndex(index); });
    };
    pattern_callbacks.onCursorMove = [this](int index)
    {
        if (mini_acid_.songModeEnabled())
            return;
        setPatternCursor(index);
    };
    pattern_bar_->setCallbacks(std::move(pattern_callbacks));
    BankSelectionBarComponent::Callbacks bank_callbacks;
    bank_callbacks.onSelect = [this](int index)
    {
        if (mini_acid_.songModeEnabled())
            return;
        bank_cursor_ = index;
        setBankIndex(index);
    };
    bank_callbacks.onCursorMove = [this](int index)
    {
        if (mini_acid_.songModeEnabled())
            return;
        bank_cursor_ = index;
    };
    bank_bar_->setCallbacks(std::move(bank_callbacks));
    // Add bars as focusable children for keyboard navigation
    bank_bar_->setFocusable(true);
    addChild(bank_bar_);
    pattern_bar_->setFocusable(true);
    addChild(pattern_bar_);
    group_box_ = std::make_shared<ComboBoxComponent>(std::vector<std::string>{});
    combo_box_ = std::make_shared<ComboBoxComponent>(std::vector<std::string>{});
    group_box_->setCompact(true);
    combo_box_->setCompact(true);
    group_box_->setFocusable(true);
    combo_box_->setFocusable(true);
    addChild(group_box_);
    addChild(combo_box_);
    AutomationLaneAccess access;
    access.isDrumKit = [](int id) { return id == static_cast<int>(DrumAutomationParamId::DrumEngine); };
    access.parameter = [this](int param_id) -> const Parameter& {
        if (param_id >= kKitHandleOffset) return kitParameters()[param_id - kKitHandleOffset].control;
        return mini_acid_.drumParameter(static_cast<DrumAutomationParamId>(param_id));
    };
    access.lane = [this](int param_id) -> const AutomationLane* {
        if (param_id >= kKitHandleOffset) return mini_acid_.kitAutomationLane(param_id - kKitHandleOffset);
        return mini_acid_.automationLaneDrum(static_cast<DrumAutomationParamId>(param_id));
    };
    access.editLane = [this](int param_id) -> AutomationLane* {
        if (param_id >= kKitHandleOffset) return mini_acid_.editKitAutomationLane(param_id - kKitHandleOffset);
        return mini_acid_.editAutomationLaneDrum(static_cast<DrumAutomationParamId>(param_id));
    };
    access.currentStep = [this]() { return mini_acid_.currentStep(); };
    access.isPlaying = [this]() { return mini_acid_.isPlaying(); };
    access.currentStepProgress = [this]() { return mini_acid_.currentStepProgress(); };
    automation_editor_ = std::make_shared<AutomationLaneEditor>(
        audio_guard_, std::move(access), static_cast<int>(DrumAutomationParamId::DrumEngine));
    automation_editor_->setFocusable(true);
    addChild(automation_editor_);
}

int DrumPatternAutomationPage::clampCursor(int cursorIndex) const
{
    int cursor = cursorIndex;
    if (cursor < 0)
        cursor = 0;
    if (cursor >= Bank<DrumPatternSet>::kPatterns)
        cursor = Bank<DrumPatternSet>::kPatterns - 1;
    return cursor;
}

int DrumPatternAutomationPage::activeBankCursor() const
{
    int cursor = bank_cursor_;
    if (cursor < 0)
        cursor = 0;
    if (cursor >= kBankCount)
        cursor = kBankCount - 1;
    return cursor;
}

int DrumPatternAutomationPage::patternIndexFromKey(char key) const
{
    switch (std::tolower(static_cast<unsigned char>(key)))
    {
    case 'q':
        return 0;
    case 'w':
        return 1;
    case 'e':
        return 2;
    case 'r':
        return 3;
    case 't':
        return 4;
    case 'y':
        return 5;
    case 'u':
        return 6;
    case 'i':
        return 7;
    default:
        return -1;
    }
}

int DrumPatternAutomationPage::bankIndexFromKey(char key) const
{
    switch (key)
    {
    case '1':
        return 0;
    case '2':
        return 1;
    case '3':
        return 2;
    case '4':
        return 3;
    default:
        return -1;
    }
}

int DrumPatternAutomationPage::selectedParamId() const {
    return groups_[group_].handles[combo_box_->selectedIndex()];
}

void DrumPatternAutomationPage::syncTargets() {
    const int kit = mini_acid_.drumKitIndex();
    if (kit == kit_) return;
    kit_ = kit;
    title_ = mini_acid_.currentDrumEngineName() + " DRUM AUTOMATION";
    std::string selectedGroup = group_ >= 0 ? groups_[group_].label : "";
    const int previous = group_ >= 0 ? combo_box_->selectedIndex() : 0;
    groups_.clear();
    groups_.push_back({"ZeroAcid Drum Bus", {}});
    for (int id = 0; id < kKitHandleOffset; ++id) groups_.back().handles.push_back(id);
    const auto range = kitParameterRange(kit);
    const auto& catalog = kitParameters();
    for (int handle = range.first; handle < range.last; ++handle) {
        if (!catalog[handle].automatable) continue;
        if (groups_.back().label != catalog[handle].group)
            groups_.push_back({catalog[handle].group, {}});
        groups_.back().handles.push_back(kKitHandleOffset + handle);
    }
    std::vector<std::string> names;
    int selected = 0;
    for (const auto& group : groups_) {
        if (group.label == selectedGroup) selected = static_cast<int>(names.size());
        names.push_back(group.label);
    }
    group_box_->setOptions(std::move(names));
    group_box_->setSelectedIndex(selected);
    selectGroup();
    if (groups_[selected].label == selectedGroup) combo_box_->setSelectedIndex(previous);
    automation_editor_->setParamId(selectedParamId());
}

void DrumPatternAutomationPage::selectGroup() {
    static constexpr const char* busLabels[] = {"Kit", "Drive", "Compression", "Attack",
                                                "Sustain", "Reverb mix", "Reverb decay", "Volume"};
    group_ = group_box_->selectedIndex();
    std::vector<std::string> names;
    for (int handle : groups_[group_].handles) {
        if (handle < kKitHandleOffset) names.emplace_back(busLabels[handle]);
        else names.emplace_back(kitParameters()[handle - kKitHandleOffset].control.label());
    }
    combo_box_->setOptions(std::move(names));
    combo_box_->setSelectedIndex(0);
}

void DrumPatternAutomationPage::setBankIndex(int bankIndex)
{
    if (bankIndex < 0)
        bankIndex = 0;
    if (bankIndex >= kBankCount)
        bankIndex = kBankCount - 1;
    if (bank_index_ == bankIndex)
        return;
    bank_index_ = bankIndex;
    withAudioGuard([&]()
                   { mini_acid_.setDrumBankIndex(bank_index_); });
}

void DrumPatternAutomationPage::setPatternCursor(int cursorIndex)
{
    pattern_row_cursor_ = clampCursor(cursorIndex);
}

void DrumPatternAutomationPage::withAudioGuard(const std::function<void()> &fn)
{
    if (audio_guard_)
    {
        audio_guard_(fn);
        return;
    }
    fn();
}

int DrumPatternAutomationPage::activePatternCursor() const
{
    return clampCursor(pattern_row_cursor_);
}

bool DrumPatternAutomationPage::handleEvent(UIEvent &ui_event)
{
    syncTargets();
    // Handle keyboard shortcuts for pattern selection
    if (ui_event.event_type == MINIACID_KEY_DOWN)
    {
        char key = ui_event.key;
        if (key)
        {
            int patternIdx = ui_event.alt || ui_event.ctrl || ui_event.meta ? -1 : patternIndexFromKey(key);
            if (patternIdx >= 0)
            {
                bool patternRowFocused = (focusedChild() == pattern_bar_.get());
                char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
                bool patternKeyReserved = (lowerKey == 'q' || lowerKey == 'w');
                if (!patternKeyReserved || patternRowFocused)
                {
                    if (!mini_acid_.songModeEnabled())
                    {
                        setPatternCursor(patternIdx);
                        withAudioGuard([&]()
                                       { mini_acid_.setDrumPatternIndex(patternIdx); });
                        return true;
                    }
                }
            }

            if (key == '\n' || key == '\r')
            {
                if (focusedChild() == combo_box_.get()) {
                    const int target = selectedParamId();
                    withAudioGuard([&] {
                        if (target < kKitHandleOffset) {
                            mini_acid_.toggleAutomationLaneEnabledDrum(static_cast<DrumAutomationParamId>(target));
                        } else if (const auto* lane = mini_acid_.kitAutomationLane(target - kKitHandleOffset);
                                   lane && lane->hasNodes()) {
                            mini_acid_.editKitAutomationLane(target - kKitHandleOffset)->enabled = !lane->enabled;
                        }
                    });
                    return true;
                }
                if (focusedChild() == bank_bar_.get())
                {
                    if (!mini_acid_.songModeEnabled())
                    {
                        setBankIndex(activeBankCursor());
                        return true;
                    }
                }
                if (focusedChild() == pattern_bar_.get())
                {
                    if (!mini_acid_.songModeEnabled())
                    {
                        int cursor = activePatternCursor();
                        setPatternCursor(cursor);
                        withAudioGuard([&]()
                                       { mini_acid_.setDrumPatternIndex(cursor); });
                        return true;
                    }
                }
            }
        }

        // handle key up down to navigate focus on pattern or bank bar
        // with alternate key gesture than tab / shift+tab
        if (ui_event.scancode == MINIACID_DOWN || ui_event.scancode == MINIACID_UP) {
            bool shouldAskToHandleVerticalArrows = focusedChild() == pattern_bar_.get() || focusedChild() == bank_bar_.get();
            if (shouldAskToHandleVerticalArrows) {
                auto handledByChild = focusedChild()->handleEvent(ui_event);
                if (!handledByChild) {
                    if (ui_event.scancode == MINIACID_DOWN) {
                        focusNext();
                        return true;
                    } else if (ui_event.scancode == MINIACID_UP) {
                        focusPrev();
                        return true;
                    }
                }
            }
        }
    }

    // Let Container handle the rest (including mouse clicks and focus navigation)
    const bool handled = Container::handleEvent(ui_event);
    if (group_ != group_box_->selectedIndex()) selectGroup();
    automation_editor_->setParamId(selectedParamId());
    return handled;
}

void DrumPatternAutomationPage::draw(IGfx &gfx)
{
    syncTargets();
    bank_index_ = mini_acid_.currentDrumBankIndex();
    const Rect &bounds = getBoundaries();
    int x = bounds.x;
    int y = bounds.y;
    int w = bounds.w;
    int h = bounds.h;

    int body_y = y + 2;
    int body_h = h - 2;
    if (body_h <= 0)
        return;

    int selectedPattern = mini_acid_.displayDrumPatternIndex();
    bool songMode = mini_acid_.songModeEnabled();
    bool patternFocus = !songMode && pattern_bar_ && pattern_bar_->isFocused();
    bool bankFocus = !songMode && bank_bar_ && bank_bar_->isFocused();
    int patternCursor = songMode && selectedPattern >= 0 ? selectedPattern : activePatternCursor();
    int bankCursor = activeBankCursor();
    int label_h = gfx.fontHeight();
    if (pattern_label_)
    {
        pattern_label_->setBoundaries(Rect{x, body_y, w, label_h});
        pattern_label_->draw(gfx);
    }
    int pattern_bar_y = body_y + label_h + 1;

    PatternSelectionBarComponent::State pattern_state;
    pattern_state.pattern_count = Bank<DrumPatternSet>::kPatterns;
    pattern_state.selected_index = selectedPattern;
    pattern_state.cursor_index = patternCursor;
    pattern_state.show_cursor = patternFocus;
    pattern_state.song_mode = songMode;
    pattern_state.tint = COLOR_DRUM;
    pattern_bar_->setState(pattern_state);
    pattern_bar_->setBoundaries(Rect{x, pattern_bar_y, w, 0});
    int pattern_bar_h = pattern_bar_->barHeight(gfx);
    pattern_bar_->setBoundaries(Rect{x, pattern_bar_y, w, pattern_bar_h});

    BankSelectionBarComponent::State bank_state;
    bank_state.bank_count = kBankCount;
    bank_state.selected_index = bank_index_;
    bank_state.cursor_index = bankCursor;
    bank_state.show_cursor = bankFocus;
    bank_state.song_mode = songMode;
    bank_state.tint = COLOR_DRUM;
    bank_bar_->setState(bank_state);
    bank_bar_->setBoundaries(Rect{x, body_y - 1, w, 0});
    int bank_bar_h = bank_bar_->barHeight(gfx);
    bank_bar_->setBoundaries(Rect{x, body_y - 1, w, bank_bar_h});

    // Draw pattern bar first, then bank bar on top
    pattern_bar_->draw(gfx);
    bank_bar_->draw(gfx);

    const int pickerY = pattern_bar_y + pattern_bar_h + 3;
    const int pickerHeight = gfx.fontHeight() + 2;
    const int half = w / 2;
    group_box_->setBoundaries(Rect{x, pickerY, half - 3, pickerHeight});
    combo_box_->setBoundaries(Rect{x + half, pickerY, w - half, pickerHeight});
    group_box_->draw(gfx);
    combo_box_->draw(gfx);
    const int target = selectedParamId();
    const auto* lane = target < kKitHandleOffset
        ? mini_acid_.automationLaneDrum(static_cast<DrumAutomationParamId>(target))
        : mini_acid_.kitAutomationLane(target - kKitHandleOffset);
    if (lane && lane->hasNodes()) {
        const auto state = Rect{x + w - 9, pickerY + 3, 5, 5};
        if (lane->enabled) gfx.fillRect(state.x, state.y, state.w, state.h, COLOR_DRUM);
        else gfx.drawRect(state.x, state.y, state.w, state.h, COLOR_DRUM);
    }

    const int editorY = pickerY + pickerHeight + 2;
    automation_editor_->setBoundaries(Rect{x, editorY, w, y + h - editorY});
    automation_editor_->setParamId(selectedParamId());
    automation_editor_->draw(gfx);
}
