// ZeroAcid port of 8W8 by A Thousand Details - https://github.com/athousanddetails/schwung-8W8
// Modified port; not endorsed by A Thousand Details. See third_party/schwung-8w8/NOTICE.
#pragma once
#include <cstdio>
#include "mini_drumvoices.h"
#include "w8_engine.h"

class Schwung808Voice final : public DrumSynthVoice {
public:
  explicit Schwung808Voice(float rate) : engine_(w8_create(rate)) {}
  ~Schwung808Voice() override { w8_destroy(engine_); }
  Schwung808Voice(const Schwung808Voice&) = delete;
  Schwung808Voice& operator=(const Schwung808Voice&) = delete;
  void reset() override { if (engine_) w8_silence(engine_); mask_ = 0; }
  void setSampleRate(float) override {} // fixed at construction
  void triggerVelocity(int lane, int velocity) override {
    static constexpr int map[] = {W8_BD, W8_SD, W8_CH, W8_OH,
                                  W8_MT, W8_HT, W8_RS, W8_CP};
    if (engine_ && lane >= 0 && lane < 8) w8_trigger(engine_, map[lane], velocity);
  }
#define ZA_TRIGGER(method, lane) void method(bool a) override { triggerVelocity(lane, a ? 127 : 100); }
  ZA_TRIGGER(triggerKick, 0) ZA_TRIGGER(triggerSnare, 1)
  ZA_TRIGGER(triggerHat, 2) ZA_TRIGGER(triggerOpenHat, 3)
  ZA_TRIGGER(triggerMidTom, 4) ZA_TRIGGER(triggerHighTom, 5)
  ZA_TRIGGER(triggerRim, 6) ZA_TRIGGER(triggerClap, 7)
#undef ZA_TRIGGER
  void triggerCymbal(bool a) override { if (engine_) w8_trigger(engine_, W8_CY, a ? 127 : 100); }
#define ZA_UNUSED_PROCESS(method) float method() override { return 0.f; }
  ZA_UNUSED_PROCESS(processKick) ZA_UNUSED_PROCESS(processSnare)
  ZA_UNUSED_PROCESS(processHat) ZA_UNUSED_PROCESS(processOpenHat)
  ZA_UNUSED_PROCESS(processMidTom) ZA_UNUSED_PROCESS(processHighTom)
  ZA_UNUSED_PROCESS(processRim) ZA_UNUSED_PROCESS(processClap) ZA_UNUSED_PROCESS(processCymbal)
#undef ZA_UNUSED_PROCESS
  float renderFrame(const bool* mutes) override {
    static constexpr int map[] = {W8_BD, W8_SD, W8_CH, W8_OH,
                                  W8_MT, W8_HT, W8_RS, W8_CP};
    unsigned mask = 0;
    for (int lane = 0; lane < 8; ++lane) if (mutes[lane]) mask |= 1u << map[lane];
    if (!engine_) return 0.f;
    if (mask != mask_) { w8_set_mutes(engine_, mask); mask_ = mask; }
    float sample = 0.f;
    w8_render(engine_, &sample, 1);
    return sample;
  }
  const Parameter& parameter(DrumParamId) const override { return volume_; }
  void setParameter(DrumParamId, float value) override { volume_.setValue(value); }
  void setBpm(float bpm) {
    char value[24];
    std::snprintf(value, sizeof(value), "%.6g", bpm);
    if (engine_) w8_set_param(engine_, "dly_bpm", value);
  }
  bool setKitParameter(int handle, int value) {
    return engine_ && w8_set_control(engine_, handle, value);
  }
private:
  w8_engine_t* engine_;
  unsigned mask_ = 0;
  Parameter volume_{"Vol", "", 0.f, 1.f, 1.f, .01f};
};
