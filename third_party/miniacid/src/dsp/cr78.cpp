// SPDX-License-Identifier: MIT
#include "cr78.h"
#include <cmath>

namespace {
struct VoiceSpec {
  float hz[3];
  float bodySeconds, transientSeconds, level;
};
constexpr VoiceSpec specs[] = {
  {{61, 122, 290}, .048f, .005f, .64f},
  {{182, 315, 545}, .026f, .009f, .46f},
  {{3087, 4564, 6591}, .011f, .004f, .27f},
  {{1864, 3323, 5186}, .145f, .034f, .27f},
  {{355, 602, 971}, .009f, .003f, .57f},
  {{516, 807, 1249}, .014f, .003f, .51f},
  {{745, 1229, 1783}, .009f, .003f, .49f},
  {{2527, 4289, 6817}, .095f, .020f, .35f}
};
constexpr float tau = 6.28318530718f;
// A short scrape, with asymmetrical tooth spacings. Accent extends the scrape.
constexpr float toothTimes[] = {0, .013f, .027f, .043f, .061f, .083f, .110f, .145f,
                               .185f, .233f, .290f};
}

CR78DrumSynthVoice::CR78DrumSynthVoice(float rate) { setSampleRate(rate); }
void CR78DrumSynthVoice::reset() { voices_ = {}; noiseState_ = 0x78ee1958u; }
void CR78DrumSynthVoice::setSampleRate(float rate) {
  rate_ = rate > 0 ? rate : 44100;
  dt_ = 1 / rate_;
  retriggerDecay_ = std::exp(-dt_ / .0009f);
  for (int i = 0; i < 8; ++i) {
    decay_[i] = std::exp(-dt_ / specs[i].bodySeconds);
    transient_[i] = std::exp(-dt_ / specs[i].transientSeconds);
  }
}

float CR78DrumSynthVoice::noise() {
  noiseState_ ^= noiseState_ << 13;
  noiseState_ ^= noiseState_ >> 17;
  noiseState_ ^= noiseState_ << 5;
  return (noiseState_ >> 8) * (2.f / 16777216.f) - 1.f;
}

void CR78DrumSynthVoice::trigger(int lane, bool accent) {
  auto& v = voices_[lane];
  const float previous = v.previous;
  v = {};
  v.residual = previous;
  v.body = v.strike = 1.f;
  v.gain = specs[lane].level * (accent ? 1.24f : 1.f);
  v.accent = accent;
}

float CR78DrumSynthVoice::process(int lane) {
  auto& v = voices_[lane];
  const auto& spec = specs[lane];
  if (lane == 6 && v.gain > 0 && v.nextTooth < (v.accent ? std::size(toothTimes) : 8u) &&
      v.frame >= toothTimes[v.nextTooth] * rate_) {
    v.body = 1.f - .064f * v.nextTooth++;
    v.strike = 1.f;
  }
  if (v.body < .0005f && std::abs(v.residual) < .0001f && lane != 6) {
    v.previous = 0;
    return 0;
  }
  if (lane == 6 && (v.gain == 0 || v.frame > .4f * rate_)) return 0;
  if (lane == 7 && ((v.nextTooth == 0 && v.frame >= .011f * rate_) ||
                     (v.nextTooth == 1 && v.frame >= .027f * rate_))) {
    v.strike += v.nextTooth == 0 ? .55f : .32f;
    ++v.nextTooth;
  }
  const float n = noise();
  v.low += .072f * (n - v.low);
  v.band += .36f * ((n - v.low) - v.band);
  float wave[3];
  for (int mode = 0; mode < 3; ++mode) {
    const float sweep = lane == 0 || lane == 1 || lane == 4 || lane == 5
                      ? 1.f + (v.accent ? .20f : .12f) * v.strike : 1.f;
    v.phase[mode] += spec.hz[mode] * dt_ * sweep;
    if (v.phase[mode] >= 1) v.phase[mode] -= 1;
    wave[mode] = std::sin(tau * v.phase[mode]);
  }
  const float metal = .44f * wave[0] + .31f * wave[1] + .25f * wave[2];
  float body;
  switch (lane) {
    case 0: body = wave[0] * .84f + wave[1] * .13f * v.strike + v.band * .26f * v.strike; break;
    case 1: body = v.band * 1.15f + wave[0] * .21f * v.strike + wave[1] * .12f * v.strike; break;
    case 2: body = (n - v.low) * .53f + metal * .36f * v.strike; break;
    case 3: body = v.band * .65f + metal * (.16f + .34f * v.strike); break;
    case 4:
    case 5: body = wave[0] * .72f + (wave[1] * .28f + wave[2] * .18f + .26f * v.band) * v.strike; break;
    case 6: body = v.band * (1.1f + .5f * metal) + .28f * metal * v.strike; break;
    default: body = (n - v.low) * .30f + metal * (.35f + .49f * v.strike); break;
  }
  const float attack = v.frame < rate_ * .00045f ? v.frame / (rate_ * .00045f) : 1.f;
  v.previous = v.gain * body * v.body * attack + v.residual;
  v.residual *= retriggerDecay_;
  v.body *= decay_[lane];
  v.strike *= transient_[lane];
  ++v.frame;
  return v.previous;
}
