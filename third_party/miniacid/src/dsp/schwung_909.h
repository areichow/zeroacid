// ZeroAcid port of 9W9 by A Thousand Details - https://github.com/athousanddetails/schwung-9W9
// Modified port; not endorsed by A Thousand Details. See third_party/schwung-9w9/NOTICE.
#pragma once
#include "mini_drumvoices.h"
extern "C" {
#include "9w9_engine.h"
}
#include <cstdlib>
#include <memory>

#ifndef ZEROACID_W9_ASSETS
#define ZEROACID_W9_ASSETS "/usr/share/zeroacid/9w9"
#endif

class Schwung909Voice final : public DrumSynthVoice {
public:
  explicit Schwung909Voice(float rate, const char* path = nullptr) : engine_(new w9_engine_t) {
    if (!path) path = std::getenv("ZEROACID_9W9_ASSETS");
    w9_engine_init(engine_.get(), rate, path && *path ? path : ZEROACID_W9_ASSETS);
  }
  ~Schwung909Voice() override { w9_engine_free(engine_.get()); }
  Schwung909Voice(const Schwung909Voice&) = delete;
  Schwung909Voice& operator=(const Schwung909Voice&) = delete;
  bool hasSamples() const {
    return engine_->sample_data[W9_SAMP_OHH] && engine_->sample_data[W9_SAMP_RC] &&
           engine_->sample_data[W9_SAMP_CR];
  }
  void reset() override { w9_engine_silence(engine_.get()); mask_ = 0; }
  void setSampleRate(float) override {} // fixed at construction
  void triggerVelocity(int lane, int velocity) override {
    static constexpr w9_trigger_t map[] = {W9_BD, W9_SD, W9_CHH, W9_OHH,
                                           W9_MT, W9_HT, W9_RS, W9_HC};
    if (lane >= 0 && lane < 8) w9_engine_trigger(engine_.get(), map[lane], velocity);
  }
#define ZA_TRIGGER(method, lane) void method(bool a) override { triggerVelocity(lane, a ? 127 : 100); }
  ZA_TRIGGER(triggerKick, 0) ZA_TRIGGER(triggerSnare, 1)
  ZA_TRIGGER(triggerHat, 2) ZA_TRIGGER(triggerOpenHat, 3)
  ZA_TRIGGER(triggerMidTom, 4) ZA_TRIGGER(triggerHighTom, 5)
  ZA_TRIGGER(triggerRim, 6) ZA_TRIGGER(triggerClap, 7)
#undef ZA_TRIGGER
  void triggerCymbal(bool a) override { w9_engine_trigger(engine_.get(), W9_CR, a ? 127 : 100); }
#define ZA_UNUSED_PROCESS(method) float method() override { return 0.f; }
  ZA_UNUSED_PROCESS(processKick) ZA_UNUSED_PROCESS(processSnare)
  ZA_UNUSED_PROCESS(processHat) ZA_UNUSED_PROCESS(processOpenHat)
  ZA_UNUSED_PROCESS(processMidTom) ZA_UNUSED_PROCESS(processHighTom)
  ZA_UNUSED_PROCESS(processRim) ZA_UNUSED_PROCESS(processClap) ZA_UNUSED_PROCESS(processCymbal)
#undef ZA_UNUSED_PROCESS
  float renderFrame(const bool* mutes) override {
    static constexpr w9_trigger_t map[] = {W9_BD, W9_SD, W9_CHH, W9_OHH,
                                           W9_MT, W9_HT, W9_RS, W9_HC};
    uint32_t mask = 0;
    for (int lane = 0; lane < 8; ++lane) if (mutes[lane]) mask |= 1u << map[lane];
    if (mask != mask_) { w9_engine_set_mutes(engine_.get(), mask); mask_ = mask; }
    float sample = 0.f;
    w9_engine_render(engine_.get(), &sample, 1);
    return sample;
  }
  const Parameter& parameter(DrumParamId) const override { return volume_; }
  void setParameter(DrumParamId, float value) override { volume_.setValue(value); }
  void setBpm(float bpm) { w9_engine_set_raw(engine_.get(), "dly_bpm", bpm); }
  bool setKitParameter(int handle, float value, bool raw) {
    return w9_engine_set_control(engine_.get(), handle, value, raw);
  }
private:
  std::unique_ptr<w9_engine_t> engine_;
  uint32_t mask_ = 0;
  Parameter volume_{"Vol", "", 0.f, 1.f, 1.f, .01f};
};
