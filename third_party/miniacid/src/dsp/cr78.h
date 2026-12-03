// SPDX-License-Identifier: MIT
#pragma once
#include "mini_drumvoices.h"
#include <array>

class CR78DrumSynthVoice final : public DrumSynthVoice {
public:
  explicit CR78DrumSynthVoice(float rate);
  void reset() override;
  void setSampleRate(float rate) override;
  void triggerKick(bool a) override { trigger(0,a); }
  void triggerSnare(bool a) override { trigger(1,a); }
  void triggerHat(bool a) override { trigger(2,a); }
  void triggerOpenHat(bool a) override { trigger(3,a); }
  void triggerMidTom(bool a) override { trigger(4,a); }
  void triggerHighTom(bool a) override { trigger(5,a); }
  void triggerRim(bool a) override { trigger(6,a); }
  void triggerClap(bool a) override { trigger(7,a); }
  void triggerCymbal(bool a) override { trigger(3,a); }
  float processKick() override { return process(0); }
  float processSnare() override { return process(1); }
  float processHat() override { return process(2); }
  float processOpenHat() override { return process(3); }
  float processMidTom() override { return process(4); }
  float processHighTom() override { return process(5); }
  float processRim() override { return process(6); }
  float processClap() override { return process(7); }
  float processCymbal() override { return process(3); }
  const Parameter& parameter(DrumParamId) const override { return volume_; }
  void setParameter(DrumParamId, float value) override { volume_.setValue(value); }

private:
  struct Voice {
    float phase[3]{};
    float body = 0, strike = 0, low = 0, band = 0;
    float gain = 0, previous = 0, residual = 0;
    unsigned frame = 0, nextTooth = 0;
    bool accent = false;
  };
  void trigger(int lane, bool accent);
  float process(int lane);
  float noise();

  std::array<Voice, 8> voices_{};
  std::array<float, 8> decay_{}, transient_{};
  float rate_ = 44100, dt_ = 1.f / 44100;
  float retriggerDecay_ = 0;
  uint32_t noiseState_ = 0x78ee1958u;
  Parameter volume_{"Vol", "", 0.f, 1.f, 1.f, .01f};
};
