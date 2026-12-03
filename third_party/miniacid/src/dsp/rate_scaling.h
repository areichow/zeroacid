// SPDX-License-Identifier: MIT
#pragma once

#include <cmath>

// Rate of the upstream ADV implementation whose timing these coefficients encode.
inline constexpr float kReferenceSampleRate = 22050.0f;

inline float scaleDecay(float coefficient, float rate) {
  return std::pow(coefficient, kReferenceSampleRate / rate);
}

inline float scaleSmoothing(float coefficient, float rate) {
  if (rate == kReferenceSampleRate) return coefficient;
  return 1.0f - scaleDecay(1.0f - coefficient, rate);
}

inline float scaleStateVariableFrequency(float coefficient, float rate) {
  return 2.0f * std::sin(std::asin(coefficient * 0.5f) * kReferenceSampleRate / rate);
}
