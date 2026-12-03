#pragma once
#ifndef MINIACID_DSP_MINI_TB303_H_
#define MINIACID_DSP_MINI_TB303_H_

#include <stdint.h>
#include <variant>

#include "filter.h"
#include "mini_dsp_params.h"

enum class TB303ParamId : uint8_t {
  Cutoff = 0,
  Resonance,
  EnvAmount,
  EnvDecay,
  Oscillator,
  FilterType,
  MainVolume,
  Delay,
  Distortion,
  Count
};

inline const char* synthParameterKey(TB303ParamId id) {
  static constexpr const char* keys[] = {
      "303/track/cutoff", "303/track/resonance", "303/track/env_amount", "303/track/env_decay",
      "303/track/oscillator", "303/track/filter_type", "303/track/volume",
      "303/effect/delay", "303/effect/distortion"
  };
  static_assert(sizeof(keys) / sizeof(*keys) == static_cast<int>(TB303ParamId::Count));
  return keys[static_cast<int>(id)];
}

class TB303Voice {
public:
  explicit TB303Voice(float sampleRate);

  void reset();
  void setSampleRate(float sampleRate);
  void startNote(float freqHz, bool accent, bool slideFlag);
  void release();
  void silence() { release(); env = 0; }
  float process();
  const Parameter& parameter(TB303ParamId id) const;
  void setParameter(TB303ParamId id, float value);
  void adjustParameter(TB303ParamId id, int steps);
  float parameterValue(TB303ParamId id) const;
  int oscillatorIndex() const;

private:
  float oscSaw();
  float oscSquare(float saw);
  float oscSuperSaw();
  float oscJunoSaw();
  float oscAnalogSaw();
  float oscPWM();
  float oscillatorSample();
  float svfProcess(float input);
  void initParameters();
  void createFilter(int filterTypeIndex);

  static constexpr int kSuperSawOscCount = 6;

  static constexpr int kAjrFilterIndex = 3;
  float phase;
  float junoPhaseA;
  float junoPhaseB;
  float junoModPhase;
  float superPhases[kSuperSawOscCount];
  float freq;       // current frequency (Hz)
  float targetFreq; // slide target
  float slideSpeed; // how fast we slide toward target
  float env;        // filter envelope value
  bool accented;
  bool gate;        // note on/off
  bool slide;       // slide flag for next note
  float amp;        // amplitude

  float sampleRate;
  float invSampleRate;
  float nyquist;
  int currentFilterTypeIndex;

  Parameter params[static_cast<int>(TB303ParamId::Count)];
  std::variant<ChamberlinFilterLp, ChamberlinFilterBp, ChamberlinFilterHp, AjrLowpass> filter;
};

#endif  // MINIACID_DSP_MINI_TB303_H_
