#pragma once

#include "../help_dialog_frames.h"
#include <cstdio>
#include "../ui_core.h"

class IMultiHelpFramesProvider {
    public:
        virtual int getHelpFrameCount() const = 0;
        virtual void drawHelpFrame(IGfx& gfx, int frameIndex, Rect bounds) const = 0;
};

class MultiPageHelpDialog : public Frame, public EventHandler {
 public:
    using ContextFrame = void (*)(IGfx&, int, int, int, int);
    explicit MultiPageHelpDialog(const IMultiHelpFramesProvider& provider) : provider_(&provider) {}
    explicit MultiPageHelpDialog(ContextFrame context = nullptr) : context_(context) {}
    ~MultiPageHelpDialog() = default;
    
    void setExitRequestedCallback(std::function<void()> callback) {
        exit_requested_callback_ = std::move(callback);
    }

    void setBindings(std::vector<zero_keys::HelpBinding> bindings) { bindings_ = std::move(bindings); }

    void draw(IGfx& gfx) override {
        const Rect& bounds = getBoundaries();
        int x = bounds.x;
        int y = bounds.y;
        int w = bounds.w;
        int h = bounds.h;
        if (w <= 4 || h <= 4) return;

        int totalFrames = frameCount();
        if (totalFrames <= 0) return;

        int dialog_margin = 2;
        int dialog_x = x + dialog_margin;
        int dialog_y = y + dialog_margin;
        int dialog_w = w - dialog_margin * 2;
        int dialog_h = h - dialog_margin * 2;
        if (dialog_w <= 4 || dialog_h <= 4) return;

        gfx.fillRect(x, y, w, h, COLOR_BACKGROUND);
        gfx.fillRect(dialog_x, dialog_y, dialog_w, dialog_h, COLOR_PANEL);
        gfx.drawRect(dialog_x, dialog_y, dialog_w, dialog_h, COLOR_DIVIDER);

        int legend_h = gfx.fontHeight() + 4;
        if (legend_h < 10) legend_h = 10;
        int legend_y = dialog_y + dialog_h - legend_h;
        if (legend_y <= dialog_y + 2) return;

        gfx.setTextColor(COLOR_DIVIDER);
        gfx.drawLine(dialog_x + 2, legend_y, dialog_x + dialog_w - 3, legend_y);

        gfx.setTextColor(COLOR_LABEL);
        char legend[40];
        std::snprintf(legend, sizeof(legend), "%s Close   %d/%d",
                      zero_keys::label("dialog.close", "Esc").c_str(),
                      current_frame_index_ + 1, totalFrames);
        int legend_x = dialog_x + (dialog_w - textWidth(gfx, legend)) / 2;
        if (legend_x < dialog_x + 4) legend_x = dialog_x + 4;
        int legend_text_y = legend_y + (legend_h - gfx.fontHeight()) / 2;
        gfx.drawText(legend_x, legend_text_y, legend);
        gfx.setTextColor(COLOR_WHITE);

        int body_x = dialog_x + 4;
        int body_y = dialog_y + 4;
        int body_w = dialog_w - 8;
        int body_h = legend_y - body_y - 2;
        if (body_w <= 0 || body_h <= 0) return;

        const int local = localFrameCount();
        if (current_frame_index_ < local) {
            if (provider_) provider_->drawHelpFrame(gfx, current_frame_index_, Rect(body_x, body_y, body_w, body_h));
            else context_(gfx, body_x, body_y, body_w, body_h);
        } else if (current_frame_index_ < local + bindingFrameCount()) {
            const size_t start = (current_frame_index_ - local) * kRowsPerFrame;
            for (size_t index = start; index < bindings_.size() && index < start + kRowsPerFrame; ++index) {
                const auto& item = bindings_[index];
                const int row = body_y + static_cast<int>(index - start) * (gfx.fontHeight() + 2);
                gfx.setTextColor(COLOR_LABEL);
                gfx.drawText(body_x + 2, row, item.description.c_str());
                gfx.setTextColor(COLOR_PLAY);
                gfx.drawText(body_x + body_w / 2, row, item.binding.c_str());
            }
        } else if (current_frame_index_ == totalFrames - 2) {
            drawHelpPageDesktop(gfx, body_x, body_y, body_w, body_h);
        } else {
            drawHelpPageSetup(gfx, body_x, body_y, body_w, body_h);
        }
        drawHelpScrollbar(gfx, body_x, body_y, body_w, body_h, current_frame_index_, totalFrames);
    }
    
    bool handleEvent(UIEvent& ui_event) override {
        if (ui_event.event_type != MINIACID_KEY_DOWN) return false;
        int totalFrames = frameCount();
        if (totalFrames <= 0) return false;

        int next = current_frame_index_;
        switch (ui_event.scancode) {
            case MINIACID_LEFT:
            case MINIACID_UP:
                next -= 1;
                break;
            case MINIACID_RIGHT:
            case MINIACID_DOWN:
                next += 1;
                break;
            
            case MINIACID_ESCAPE:
                if (exit_requested_callback_) {
                    exit_requested_callback_();
                    return true;
                }
                break;
            default:
                return false;
        }
        if (next < 0) next = 0;
        if (next >= totalFrames) next = totalFrames - 1;
        current_frame_index_ = next;
        return true;
    };
    
 private:
    static constexpr int kRowsPerFrame = 8;
    int bindingFrameCount() const {
        return static_cast<int>((bindings_.size() + kRowsPerFrame - 1) / kRowsPerFrame);
    }
    int frameCount() const { return localFrameCount() + bindingFrameCount() + 2; }
    std::vector<zero_keys::HelpBinding> bindings_;
    int localFrameCount() const { return provider_ ? provider_->getHelpFrameCount() : context_ ? 1 : 0; }
    const IMultiHelpFramesProvider* provider_ = nullptr;
    ContextFrame context_ = nullptr;
    int current_frame_index_ = 0;
    std::function<void()> exit_requested_callback_;
};
