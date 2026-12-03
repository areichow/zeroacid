/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#include "base_viewmodel.h"

#include <cstdio>

namespace viewmodel {

lv_subject_t* BaseViewModel::title_subject() {
    return title_subject_.native();
}

lv_subject_t* BaseViewModel::status_subject() {
    return status_subject_.native();
}

lv_subject_t* BaseViewModel::dark_mode_subject() {
    return dark_mode_subject_.native();
}

lv_subject_t* BaseViewModel::quit_requested_subject() {
    return quit_requested_subject_.native();
}

bool BaseViewModel::is_dark_mode() const {
    return model_.dark_mode();
}

void BaseViewModel::set_dark_mode(bool enabled) {
    model_.set_dark_mode(enabled);
    dark_mode_subject_.set(enabled);
}

void BaseViewModel::toggle_dark_mode() {
    set_dark_mode(!is_dark_mode());
}

void BaseViewModel::toggle_playback() {
    const bool playing = with_engine([](MiniAcid& engine) {
        if (engine.isPlaying()) engine.stop();
        else engine.start();
        return engine.isPlaying();
    });
    set_playing(playing);
}

void BaseViewModel::set_playing(bool playing) {
    if (!playing) recording_.stop();
    if (!playing) pattern_.midi.transport(false);
    const auto needs = with_engine([](MiniAcid& engine) { return engine.needsAudio(); });
    playback_->set_playing(needs);
}

void BaseViewModel::configure_external(const model::ExternalSettings& settings) {
    io_->configure(settings);
    playback_->set_external_sink(settings.usb_audio ? settings.audio_sink : "");
}

platform::PlaybackState BaseViewModel::refresh_playback_status() {
    const auto needs = with_engine([](MiniAcid& engine) { return engine.needsAudio(); });
    if (last_status_ != platform::PlaybackState::Error || !needs)
        playback_->set_playing(needs);
    const auto state = playback_->state();
    if (state == last_status_) return state;

    last_status_ = state;
    using platform::PlaybackState;
    switch (state) {
        case PlaybackState::Stopped: status_subject_.set("Stopped"); break;
        case PlaybackState::Opening: status_subject_.set("Opening audio..."); break;
        case PlaybackState::Playing: status_subject_.set("Playing"); break;
        case PlaybackState::Stopping: status_subject_.set("Stopping..."); break;
        case PlaybackState::Error:
            recording_.stop();
            with_engine([](MiniAcid& engine) { if (engine.isPlaying()) engine.stop(); });
#if USE_DESKTOP
            status_subject_.set("Audio unavailable. Check the default output, then press Space to retry.");
#else
            status_subject_.set("Audio unavailable. Check the sound session (pactl info), then press Space to retry.");
#endif
            break;
    }
    return state;
}

void BaseViewModel::request_quit() {
    quit_requested_subject_.set(true);
}

void BaseViewModel::shutdown_audio() {
    recording_.stop();
    pattern_.midi.transport(false);
    playback_.reset();
    io_.reset();
    recording_.finish();
    if (const auto result = recording_result()) {
        std::fprintf(stderr, "%s\n", result->message.c_str());
    }
}

} // namespace viewmodel
