// ZeroAcid port of 6W6 by A Thousand Details - https://github.com/athousanddetails/schwung-6W6
// Modified port; not endorsed by A Thousand Details. See third_party/schwung-6w6/NOTICE.
#pragma once
#include <cstdio>
#include "mini_drumvoices.h"
#include "sd606_engine.h"

class Schwung606Voice final : public DrumSynthVoice {
public:
  explicit Schwung606Voice(float rate) : engine_(sd606_create(rate)) {}
  ~Schwung606Voice() override { sd606_destroy(engine_); }
  Schwung606Voice(const Schwung606Voice&) = delete;
  Schwung606Voice& operator=(const Schwung606Voice&) = delete;
  void reset() override { if (engine_) sd606_silence(engine_); mask_ = 0; }
  void setSampleRate(float) override {} // fixed at construction
  void triggerVelocity(int lane, int velocity) override {
    static constexpr int map[] = {SD606_BD, SD606_SD, SD606_CH, SD606_OH,
                                  SD606_LT, SD606_HT, SD606_CY, SD606_CP};
    if (engine_ && lane >= 0 && lane < 8) sd606_trigger(engine_, map[lane], velocity);
  }
#define ZA_TRIGGER(method, lane) void method(bool a) override { triggerVelocity(lane, a ? 127 : 100); }
  ZA_TRIGGER(triggerKick, 0) ZA_TRIGGER(triggerSnare, 1)
  ZA_TRIGGER(triggerHat, 2) ZA_TRIGGER(triggerOpenHat, 3)
  ZA_TRIGGER(triggerMidTom, 4) ZA_TRIGGER(triggerHighTom, 5)
  ZA_TRIGGER(triggerRim, 6) ZA_TRIGGER(triggerClap, 7) ZA_TRIGGER(triggerCymbal, 6)
#undef ZA_TRIGGER
#define ZA_UNUSED_PROCESS(method) float method() override { return 0.f; }
  ZA_UNUSED_PROCESS(processKick) ZA_UNUSED_PROCESS(processSnare)
  ZA_UNUSED_PROCESS(processHat) ZA_UNUSED_PROCESS(processOpenHat)
  ZA_UNUSED_PROCESS(processMidTom) ZA_UNUSED_PROCESS(processHighTom)
  ZA_UNUSED_PROCESS(processRim) ZA_UNUSED_PROCESS(processClap) ZA_UNUSED_PROCESS(processCymbal)
#undef ZA_UNUSED_PROCESS
  float renderFrame(const bool* mutes) override {
    static constexpr int map[] = {SD606_BD, SD606_SD, SD606_CH, SD606_OH,
                                  SD606_LT, SD606_HT, SD606_CY, SD606_CP};
    unsigned mask = 0;
    for (int lane = 0; lane < 8; ++lane) if (mutes[lane]) mask |= 1u << map[lane];
    if (!engine_) return 0.f;
    if (mask != mask_) { sd606_set_mutes(engine_, mask); mask_ = mask; }
    float sample = 0.f;
    sd606_render(engine_, &sample, 1);
    return sample;
  }
  const Parameter& parameter(DrumParamId) const override { return volume_; }
  void setParameter(DrumParamId, float value) override { volume_.setValue(value); }
  void setBpm(float bpm) {
    char value[24];
    std::snprintf(value, sizeof(value), "%.6g", bpm);
    if (engine_) sd606_set_param(engine_, "dly_bpm", value);
  }
  bool setKitParameter(int handle, int value) {
    return engine_ && sd606_set_control(engine_, handle, value);
  }
private:
  sd606_engine_t* engine_;
  unsigned mask_ = 0;
  Parameter volume_{"Vol", "", 0.f, 1.f, 1.f, .01f};
};
