#include "filter.h"
#include "rate_scaling.h"

#include <math.h>

ChamberlinFilterBase::ChamberlinFilterBase(float sampleRate) 
    : _lp(0.0f), _bp(0.0f), _hp(0.0f) {
  setSampleRate(sampleRate);
}

void ChamberlinFilterBase::reset() {
  _lp = 0.0f;
  _bp = 0.0f;
  _hp = 0.0f;
}

void ChamberlinFilterBase::setSampleRate(float sr) {
  if (sr <= 0.0f) sr = 44100.0f;
  _sampleRate = sr;
  // Match the small-signal growth of the upstream saturating feedback per second.
  _saturationStep = (scaleDecay(1.3f, sr) - 1.0f) / (1.3f - 1.0f);
}

void ChamberlinFilterBase::processInternal(float input, float cutoffHz, float resonance) {
  float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
  if (!isfinite(f))
    f = 0.0f;
  float q = 1.0f / (1.0f + resonance * 4.0f);
  if (q < 0.06f)
    q = 0.06f;

  _hp = input - _lp - q * _bp;
  _bp += f * _hp;
  _lp += f * _bp;

  _bp += _saturationStep * (tanhf(_bp * 1.3f) - _bp);

  // Keep states bounded to avoid numeric blowups
  const float kStateLimit = 50.0f;
  if (_lp > kStateLimit) _lp = kStateLimit;
  if (_lp < -kStateLimit) _lp = -kStateLimit;
  if (_bp > kStateLimit) _bp = kStateLimit;
  if (_bp < -kStateLimit) _bp = -kStateLimit;
  if (_hp > kStateLimit) _hp = kStateLimit;
  if (_hp < -kStateLimit) _hp = -kStateLimit;
}

float ChamberlinFilterLp::process(float input, float cutoffHz, float resonance) {
  processInternal(input, cutoffHz, resonance);
  return _lp;
}

float ChamberlinFilterBp::process(float input, float cutoffHz, float resonance) {
  processInternal(input, cutoffHz, resonance);
  return _bp;
}

float ChamberlinFilterHp::process(float input, float cutoffHz, float resonance) {
  processInternal(input, cutoffHz, resonance);
  return _hp;
}

AjrLowpass::AjrLowpass(float sampleRate) : ChamberlinFilterBase(sampleRate) {
  setSampleRate(sampleRate);
}

void AjrLowpass::setSampleRate(float sr) {
  ChamberlinFilterBase::setSampleRate(sr);
  constexpr float drive = 1.1f;
  // Match the tagged feedback's small-signal growth per second.
  _saturationStep = (scaleDecay(drive, _sampleRate) - 1.0f) / (drive - 1.0f);
}

// ajrAcid ajracid-20260116. The tagged signal path feeds the raw oscillator
// to this filter; the experimental input drive and LP gain were unused.
float AjrLowpass::process(float input, float cutoffHz, float resonance) {
  // tuning coefficient (chamberlin filter): f = 2*sin(pi*fc/fs); clamp to safe range
  float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
  if (!isfinite(f))
    f = 0.0f;
  if (f > 1.9f) f = 1.9f; // avoid extreme integrator gain
  if (f < 0.0f) f = 0.0f;

  // Larger q gives more damping.
  float r = resonance;
  if (r < 0.0f) r = 0.0f;
  if (r > 0.995f) r = 0.995f; // keep some margin from self-oscillation
  float q = 1.0f - (r * 0.96f); // r=0 -> q≈1.0 (flat), r≈1 -> q≈0.04 (high resonance)
  if (q < 0.01f) q = 0.01f;

  float hp = input - _lp - q * _bp;
  _bp += f * hp;
  _lp += f * _bp;

  const float saturated = tanhf(_bp * 1.1f);
  if (_sampleRate == kReferenceSampleRate) {
    _bp = saturated;
  } else {
    _bp += _saturationStep * (saturated - _bp);
  }
  const float kStateLimit = 20.0f;
  if (_lp > kStateLimit) _lp = kStateLimit;
  if (_lp < -kStateLimit) _lp = -kStateLimit;
  if (_bp > kStateLimit) _bp = kStateLimit;
  if (_bp < -kStateLimit) _bp = -kStateLimit;

  return _lp;
}
