// MiniAcid voices as carried by ZeroAcid 3784740.
#include "original_drumvoices.h"
#include "rate_scaling.h"
#include <math.h>
#include <stdlib.h>

OriginalTR808DrumSynthVoice::OriginalTR808DrumSynthVoice(float sampleRate, Clap clap)
  : clap_(clap),
    sampleRate(sampleRate),
    invSampleRate(0.0f) {
  setSampleRate(sampleRate);
  reset();
}

void OriginalTR808DrumSynthVoice::reset() {
  kickPhase = 0.0f;
  kickFreq = 60.0f;
  kickEnvAmp = 0.0f;
  kickEnvPitch = 0.0f;
  kickActive = false;
  kickAccentGain = 1.0f;
  kickAccentDistortion = false;
  kickAmpDecay = kickNormalDecay;
  kickBaseFreq = 42.0f;

  snareEnvAmp = 0.0f;
  snareToneEnv = 0.0f;
  snareActive = false;
  snareBp = 0.0f;
  snareLp = 0.0f;
  snareTonePhase = 0.0f;
  snareTonePhase2 = 0.0f;
  snareAccentGain = 1.0f;
  snareToneGain = 1.0f;
  snareAccentDistortion = false;

  hatEnvAmp = 0.0f;
  hatToneEnv = 0.0f;
  hatActive = false;
  hatHp = 0.0f;
  hatPrev = 0.0f;
  hatPhaseA = 0.0f;
  hatPhaseB = 0.0f;
  hatAccentGain = 1.0f;
  hatBrightness = 1.0f;
  hatAccentDistortion = false;

  openHatEnvAmp = 0.0f;
  openHatToneEnv = 0.0f;
  openHatActive = false;
  openHatHp = 0.0f;
  openHatPrev = 0.0f;
  openHatPhaseA = 0.0f;
  openHatPhaseB = 0.0f;
  openHatAccentGain = 1.0f;
  openHatBrightness = 1.0f;
  openHatAccentDistortion = false;

  midTomPhase = 0.0f;
  midTomEnv = 0.0f;
  midTomActive = false;
  midTomAccentGain = 1.0f;
  midTomAccentDistortion = false;

  highTomPhase = 0.0f;
  highTomEnv = 0.0f;
  highTomActive = false;
  highTomAccentGain = 1.0f;
  highTomAccentDistortion = false;

  rimPhase = 0.0f;
  rimEnv = 0.0f;
  rimActive = false;
  rimAccentGain = 1.0f;
  rimAccentDistortion = false;

  clapEnv = 0.0f;
  clapTrans = 0.0f;
  clapNoise = 0.0f;
  clapActive = false;
  clapDelay = 0.0f;
  clapTime = 0.0f;
  clapAccentAmount = 0.0f;
  clapAccentGain = 1.0f;
  clapAccentDistortion = false;
  clapBandpass.reset();

  cymbalEnv = 0.0f;
  cymbalToneEnv = 0.0f;
  cymbalActive = false;
  cymbalHp = 0.0f;
  cymbalPrev = 0.0f;
  cymbalPhaseA = 0.0f;
  cymbalPhaseB = 0.0f;
  cymbalAccentGain = 1.0f;
  cymbalBrightness = 1.0f;
  cymbalAccentDistortion = false;
  clapLowpass.reset();

  cymbalEnv = 0.0f;
  cymbalToneEnv = 0.0f;
  cymbalActive = false;
  cymbalHp = 0.0f;
  cymbalPrev = 0.0f;
  cymbalPhaseA = 0.0f;
  cymbalPhaseB = 0.0f;
  cymbalAccentGain = 1.0f;
  cymbalBrightness = 1.0f;
  cymbalAccentDistortion = false;

  accentDistortion.setEnabled(true);
  accentDistortion.setDrive(3.0f);

  params[static_cast<int>(DrumParamId::MainVolume)] = Parameter("vol", "", 0.0f, 1.0f, 0.8f, 1.0f / 128);

  updateClapFilters(clapAccentAmount);
}

void OriginalTR808DrumSynthVoice::setSampleRate(float sampleRateHz) {
  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
  sampleRate = sampleRateHz;
  invSampleRate = 1.0f / sampleRate;
  openHatEnvAmpDecay = scaleDecay(0.9993f, sampleRate);
  kickEnvPitchDecay = scaleDecay(0.997f, sampleRate);
  snareEnvAmpDecay = scaleDecay(0.9985f, sampleRate);
  snareToneEnvDecay = scaleDecay(0.99999f, sampleRate);
  hatEnvAmpDecay = scaleDecay(0.998f, sampleRate);
  hatToneEnvDecay = scaleDecay(0.92f, sampleRate);
  openHatToneEnvDecay = scaleDecay(0.94f, sampleRate);
  midTomEnvDecay = scaleDecay(0.99925f, sampleRate);
  highTomEnvDecay = scaleDecay(0.99915f, sampleRate);
  rimEnvDecay = scaleDecay(0.9985f, sampleRate);
  clapEnvDecay = scaleDecay(clap_ == Clap::Early ? 0.99992f : 0.9992f, sampleRate);
  clapTransDecay = scaleDecay(0.9985f, sampleRate);
  cymbalEnvDecay = scaleDecay(0.99945f, sampleRate);
  cymbalToneEnvDecay = scaleDecay(0.975f, sampleRate);
  hatHighpass = scaleDecay(0.92f, sampleRate);
  openHatHighpass = scaleDecay(0.93f, sampleRate);
  cymbalHighpass = scaleDecay(0.94f, sampleRate);
  snareFilterFrequency = scaleStateVariableFrequency(0.28f, sampleRate);
  kickAccentDecay = scaleDecay(0.99965f, sampleRate);
  kickNormalDecay = scaleDecay(0.9995f, sampleRate);
  updateClapFilters(clapAccentAmount);
}

void OriginalTR808DrumSynthVoice::triggerKick(bool accent) {
  kickActive = true;
  kickPhase = 0.0f;
  kickEnvAmp = accent ? 1.4f : 1.2f;
  kickEnvPitch = 1.0f;
  kickFreq = 55.0f;
  kickAccentGain = accent ? 1.15f : 1.0f;
  kickAccentDistortion = accent;
  kickAmpDecay = accent ? kickAccentDecay : kickNormalDecay;
  kickBaseFreq = accent ? 36.0f : 42.0f;
}

void OriginalTR808DrumSynthVoice::triggerSnare(bool accent) {
  snareActive = true;
  snareEnvAmp = accent ? 1.4f : 1.0f;
  snareToneEnv = accent ? 1.35f : 1.0f;
  snareTonePhase = 0.0f;
  snareTonePhase2 = 0.0f;
  snareAccentGain = accent ? 1.15f : 1.0f;
  snareToneGain = accent ? 1.2f : 1.0f;
  snareAccentDistortion = accent;
}

void OriginalTR808DrumSynthVoice::triggerHat(bool accent) {
  hatActive = true;
  hatEnvAmp = accent ? 0.7f : 0.5f;
  hatToneEnv = 1.0f;
  hatPhaseA = 0.0f;
  hatPhaseB = 0.25f;
  hatAccentGain = accent ? 1.4f : 1.0f;
  hatBrightness = accent ? 1.45f : 1.0f;
  hatAccentDistortion = accent;
  // closing the hat chokes any ringing open-hat tail
  openHatEnvAmp *= 0.3f;
}

void OriginalTR808DrumSynthVoice::triggerOpenHat(bool accent) {
  openHatActive = true;
  openHatEnvAmp = accent ? 0.999f : 0.9f;
  openHatToneEnv = 1.0f;
  openHatPhaseA = 0.0f;
  openHatPhaseB = 0.37f;
  openHatAccentGain = accent ? 1.3f : 1.0f;
  openHatBrightness = accent ? 1.25f : 1.0f;
  openHatAccentDistortion = accent;
}

void OriginalTR808DrumSynthVoice::triggerMidTom(bool accent) {
  midTomActive = true;
  midTomEnv = 1.0f;
  midTomPhase = 0.0f;
  midTomAccentGain = accent ? 1.45f : 1.0f;
  midTomAccentDistortion = accent;
}

void OriginalTR808DrumSynthVoice::triggerHighTom(bool accent) {
  highTomActive = true;
  highTomEnv = 1.0f;
  highTomPhase = 0.0f;
  highTomAccentGain = accent ? 1.45f : 1.0f;
  highTomAccentDistortion = accent;
}

void OriginalTR808DrumSynthVoice::triggerRim(bool accent) {
  rimActive = true;
  rimEnv = 1.0f;
  rimPhase = 0.0f;
  rimAccentGain = accent ? 1.4f : 1.0f;
  rimAccentDistortion = accent;
}

void OriginalTR808DrumSynthVoice::triggerClap(bool accent) {
  clapActive = true;
  clapEnv = 1.0f;
  clapTrans = 1.0f;
  clapNoise = frand();
  clapDelay = 0.0f;
  clapTime = 0.0f;
  clapAccentAmount = accent ? 0.2f: 0.0f;
  clapAccentGain = accent ? 1.45f : 1.0f;
  clapAccentDistortion = accent;
  clapBandpass.reset();
  clapLowpass.reset();
  updateClapFilters(clapAccentAmount);
}

void OriginalTR808DrumSynthVoice::triggerCymbal(bool accent) {
  cymbalActive = true;
  cymbalEnv = accent ? 0.85f : 0.7f;
  cymbalToneEnv = 1.0f;
  cymbalPhaseA = 0.0f;
  cymbalPhaseB = 0.35f;
  cymbalAccentGain = accent ? 1.25f : 1.0f;
  cymbalBrightness = accent ? 1.4f : 1.0f;
  cymbalAccentDistortion = accent;
}

float OriginalTR808DrumSynthVoice::frand() {
  return (float)rand() / (float)RAND_MAX * 2.0f - 1.0f;
}

float OriginalTR808DrumSynthVoice::applyAccentDistortion(float input, bool accent) {
  if (!accent) {
    return input;
  }
  return accentDistortion.process(input);
}

void OriginalTR808DrumSynthVoice::updateClapFilters(float accentAmount) {
  float bpFreq = 1200.0f + 700.0f * accentAmount;
  float bpQ = 0.6f;
  float bpW0 = 2.0f * 3.14159265f * bpFreq * invSampleRate;
  float bpAlpha = sinf(bpW0) / (2.0f * bpQ);
  float bpCos = cosf(bpW0);

  float bpB0 = bpAlpha;
  float bpB1 = 0.0f;
  float bpB2 = -bpAlpha;
  float bpA0 = 1.0f + bpAlpha;
  float bpA1 = -2.0f * bpCos;
  float bpA2 = 1.0f - bpAlpha;

  clapBandpass.a0 = bpB0 / bpA0;
  clapBandpass.a1 = bpB1 / bpA0;
  clapBandpass.a2 = bpB2 / bpA0;
  clapBandpass.b1 = bpA1 / bpA0;
  clapBandpass.b2 = bpA2 / bpA0;

  float lpFreq = 4500.0f + 2000.0f * accentAmount;
  float lpQ = 0.7f;
  float lpW0 = 2.0f * 3.14159265f * lpFreq * invSampleRate;
  float lpAlpha = sinf(lpW0) / (2.0f * lpQ);
  float lpCos = cosf(lpW0);

  float lpB0 = (1.0f - lpCos) * 0.5f;
  float lpB1 = 1.0f - lpCos;
  float lpB2 = (1.0f - lpCos) * 0.5f;
  float lpA0 = 1.0f + lpAlpha;
  float lpA1 = -2.0f * lpCos;
  float lpA2 = 1.0f - lpAlpha;

  clapLowpass.a0 = lpB0 / lpA0;
  clapLowpass.a1 = lpB1 / lpA0;
  clapLowpass.a2 = lpB2 / lpA0;
  clapLowpass.b1 = lpA1 / lpA0;
  clapLowpass.b2 = lpA2 / lpA0;
}

float OriginalTR808DrumSynthVoice::processKick() {
  if (!kickActive)
    return 0.0f;

  // Longer amp tail with faster pitch drop for a punchy thump
  kickEnvAmp *= kickAmpDecay;
  kickEnvPitch *= kickEnvPitchDecay;
  if (kickEnvAmp < 0.0008f) {
    kickActive = false;
    return 0.0f;
  }

  float pitchFactor = kickEnvPitch * kickEnvPitch;
  float f = kickBaseFreq + 170.0f * pitchFactor;
  kickFreq = f;
  kickPhase += kickFreq * invSampleRate;
  if (kickPhase >= 1.0f)
    kickPhase -= 1.0f;

  float body = sinf(2.0f * 3.14159265f * kickPhase);
  float transient = sinf(2.0f * 3.14159265f * kickPhase * 3.0f) * pitchFactor * 0.25f;
  float driven = tanhf(body * (2.8f + 0.6f * kickEnvAmp));

  float out = (driven * 0.85f + transient) * kickEnvAmp * kickAccentGain;
  return applyAccentDistortion(out, kickAccentDistortion);
}


float OriginalTR808DrumSynthVoice::processSnare() {
  if (!snareActive)
    return 0.0f;

  // --- ENVELOPES ---
  // 808: Long noise decay, short tone decay
  snareEnvAmp *= snareEnvAmpDecay;   // slow decay, long tail
  snareToneEnv *= snareToneEnvDecay;    // short tone "tick"

  if (snareEnvAmp < 0.0002f) {
    snareActive = false;
    return 0.0f;
  }

  // --- NOISE PROCESSING ---
  float n = frand(); // assume 0.0–1.0 random

  // 808: Noise is brighter with a bit of highpass emphasis
  // simple bandpass around ~1–2 kHz
  const float f = snareFilterFrequency;
  snareBp += f * (n - snareLp - 0.20f * snareBp);
  snareLp += f * snareBp;

  // high fizz (808 has a lot of it)
  float noiseHP = n - snareLp;    // crude highpass
  float noiseOut = snareBp * 0.35f + noiseHP * 0.65f;

  // --- TONE (two sines, tuned to classic 808) ---
  // ~330 Hz + ~180 Hz slight mix, short decay
  snareTonePhase += 330.0f * invSampleRate;
  if (snareTonePhase >= 1.0f) snareTonePhase -= 1.0f;
  snareTonePhase2 += 180.0f * invSampleRate;
  if (snareTonePhase2 >= 1.0f) snareTonePhase2 -= 1.0f;

  float toneA = sinf(2.0f * 3.14159265f * snareTonePhase);
  float toneB = sinf(2.0f * 3.14159265f * snareTonePhase2);
  float tone = (toneA * 0.55f + toneB * 0.45f) * snareToneEnv * snareToneGain;

  // --- MIX ---
  // 808: tone only supports transient, noise dominates sustain
  float out = noiseOut * 0.75f + tone * 0.65f;
  out *= snareEnvAmp * snareAccentGain;
  return applyAccentDistortion(out, snareAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processHat() {
  if (!hatActive)
    return 0.0f;

  hatEnvAmp *= hatEnvAmpDecay;   // slower decay for a longer hat tail
  hatToneEnv *= hatToneEnvDecay;
  if (hatEnvAmp < 0.0005f) {
    hatActive = false;
    return 0.0f;
  }

  float n = frand();
  // crude highpass
  hatHp = hatHighpass * (hatHp + n - hatPrev);
  hatPrev = n;

  // Simple metallic partials on top of noise
  hatPhaseA += 6200.0f * invSampleRate;
  if (hatPhaseA >= 1.0f)
    hatPhaseA -= 1.0f;
  hatPhaseB += 7400.0f * invSampleRate;
  if (hatPhaseB >= 1.0f)
    hatPhaseB -= 1.0f;
  float tone = (sinf(2.0f * 3.14159265f * hatPhaseA) + sinf(2.0f * 3.14159265f * hatPhaseB)) *
               0.5f * hatToneEnv * hatBrightness;

  float out = hatHp * 0.65f + tone * 0.7f;
  out *= hatEnvAmp * 0.6f * hatAccentGain;
  return applyAccentDistortion(out, hatAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processOpenHat() {
  if (!openHatActive)
    return 0.0f;

  openHatEnvAmp *= openHatEnvAmpDecay;
  openHatToneEnv *= openHatToneEnvDecay;
  if (openHatEnvAmp < 0.0004f) {
    openHatActive = false;
    return 0.0f;
  }

  float n = frand();
  openHatHp = openHatHighpass * (openHatHp + n - openHatPrev);
  openHatPrev = n;

  openHatPhaseA += 5100.0f * invSampleRate;
  if (openHatPhaseA >= 1.0f)
    openHatPhaseA -= 1.0f;
  openHatPhaseB += 6600.0f * invSampleRate;
  if (openHatPhaseB >= 1.0f)
    openHatPhaseB -= 1.0f;
  float tone =
    (sinf(2.0f * 3.14159265f * openHatPhaseA) + sinf(2.0f * 3.14159265f * openHatPhaseB)) *
    0.5f * openHatToneEnv * openHatBrightness;

  float out = openHatHp * 0.55f + tone * 0.95f;
  out *= openHatEnvAmp * 0.7f * openHatAccentGain;
  return applyAccentDistortion(out, openHatAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processMidTom() {
  if (!midTomActive)
    return 0.0f;

  midTomEnv *= midTomEnvDecay;
  if (midTomEnv < 0.0003f) {
    midTomActive = false;
    return 0.0f;
  }

  float freq = 180.0f;
  midTomPhase += freq * invSampleRate;
  if (midTomPhase >= 1.0f)
    midTomPhase -= 1.0f;

  float tone = sinf(2.0f * 3.14159265f * midTomPhase);
  float slightNoise = frand() * 0.05f;
  float out = (tone * 0.9f + slightNoise) * midTomEnv * 0.8f * midTomAccentGain;
  return applyAccentDistortion(out, midTomAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processHighTom() {
  if (!highTomActive)
    return 0.0f;

  highTomEnv *= highTomEnvDecay;
  if (highTomEnv < 0.0003f) {
    highTomActive = false;
    return 0.0f;
  }

  float freq = 240.0f;

  highTomPhase += freq * invSampleRate;
  if (highTomPhase >= 1.0f)
    highTomPhase -= 1.0f;

  float tone = sinf(2.0f * 3.14159265f * highTomPhase);
  float slightNoise = frand() * 0.04f;
  float out = (tone * 0.88f + slightNoise) * highTomEnv * 0.75f * highTomAccentGain;
  return applyAccentDistortion(out, highTomAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processRim() {
  if (!rimActive)
    return 0.0f;

  rimEnv *= rimEnvDecay;
  if (rimEnv < 0.0004f) {
    rimActive = false;
    return 0.0f;
  }

  rimPhase += 900.0f * invSampleRate;
  if (rimPhase >= 1.0f)
    rimPhase -= 1.0f;
  float tone = sinf(2.0f * 3.14159265f * rimPhase);
  float click = (frand() * 0.6f + 0.4f) * rimEnv;
  float out = (tone * 0.5f + click) * rimEnv * 0.8f * rimAccentGain;
  return applyAccentDistortion(out, rimAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processClap() {
  if (!clapActive)
    return 0.0f;

  clapEnv *= clapEnvDecay;
  clapTrans *= clapTransDecay;
  clapDelay += invSampleRate;
  clapTime += invSampleRate;
  if (clapEnv < 0.0002f) {
    clapActive = false;
    return 0.0f;
  }

  if (clap_ == Clap::Early) {
    // simple three-burst clap feel
    float burst = 0.0f;
    if (clapDelay < 0.024f) burst = 1.0f;
    else if (clapDelay < 0.048f) burst = 0.8f;
    else if (clapDelay < 0.072f) burst = 0.6f;

    float noise = frand() * 0.7f + clapNoise * 0.3f;
    float tone = sinf(2.0f * 3.14159265f * 1100.0f * clapDelay);
    float out = (noise * 0.7f + tone * 0.3f) * clapTrans * burst;
    out *= clapEnv * clapAccentGain;
    return applyAccentDistortion(out, clapAccentDistortion);
  }

  float decayScale = 1.0f + 0.5f * clapAccentAmount;
  float accentGain = 1.0f + 0.6f * clapAccentAmount;

  float env1 = clapTime < 0.0f ? 0.0f : expf(-(clapTime - 0.0f) / (0.007f * decayScale));
  float env2 = clapTime < 0.008f ? 0.0f : expf(-(clapTime - 0.008f) / (0.011f * decayScale));
  float env3 = clapTime < 0.015f ? 0.0f : expf(-(clapTime - 0.015f) / (0.015f * decayScale));
  float body = frand() * (env1 + env2 + env3);

  float tail = 0.0f;
  if (clapTime >= 0.02f) {
    tail = frand() * expf(-(clapTime - 0.02f) / (0.120f * decayScale));
  }

  float out = (body + tail) * accentGain;
  out = clapBandpass.process(out);
  out = clapLowpass.process(out);
  out *= (clapEnv * clapAccentGain) * 0.8f;
  return applyAccentDistortion(out, clapAccentDistortion);
}

float OriginalTR808DrumSynthVoice::processCymbal() {
  if (!cymbalActive)
    return 0.0f;

  cymbalEnv *= cymbalEnvDecay;
  cymbalToneEnv *= cymbalToneEnvDecay;
  if (cymbalEnv < 0.0003f) {
    cymbalActive = false;
    return 0.0f;
  }

  float n = frand();
  cymbalHp = cymbalHighpass * (cymbalHp + n - cymbalPrev);
  cymbalPrev = n;

  cymbalPhaseA += 5200.0f * invSampleRate;
  if (cymbalPhaseA >= 1.0f)
    cymbalPhaseA -= 1.0f;
  cymbalPhaseB += 7900.0f * invSampleRate;
  if (cymbalPhaseB >= 1.0f)
    cymbalPhaseB -= 1.0f;
  float tone =
    (sinf(2.0f * 3.14159265f * cymbalPhaseA) + sinf(2.0f * 3.14159265f * cymbalPhaseB)) *
    0.5f * cymbalToneEnv * cymbalBrightness;

  float out = cymbalHp * 0.6f + tone * 0.9f;
  out *= cymbalEnv * cymbalAccentGain;
  return applyAccentDistortion(out, cymbalAccentDistortion);
}

const Parameter& OriginalTR808DrumSynthVoice::parameter(DrumParamId id) const {
  return params[static_cast<int>(id)];
}

void OriginalTR808DrumSynthVoice::setParameter(DrumParamId id, float value) {
  params[static_cast<int>(id)].setValue(value);
}

OriginalTR606DrumSynthVoice::OriginalTR606DrumSynthVoice(float sampleRate)
  : sampleRate(sampleRate),
    invSampleRate(0.0f) {
  setSampleRate(sampleRate);
  reset();
}

void OriginalTR606DrumSynthVoice::reset() {
  kickPhase = 0.0f;
  kickAmpEnv = 0.0f;
  kickFmEnv = 0.0f;
  kickActive = false;
  kickAmpDecay = decayCoeff(0.180f);
  kickFmDecay = decayCoeff(0.012f);

  snareTonePhaseA = 0.0f;
  snareTonePhaseB = 0.0f;
  snareToneEnv = 0.0f;
  snareNoiseEnv = 0.0f;
  snareActive = false;
  snareToneDecay = decayCoeff(0.075f);
  snareNoiseDecay = decayCoeff(0.115f);
  snareNoiseLp.reset();
  snareNoiseLpCoeff = onePoleCoeff(2200.0f);

  midTomPhase = 0.0f;
  midTomAmpEnv = 0.0f;
  midTomFmEnv = 0.0f;
  midTomActive = false;
  midTomAmpDecay = decayCoeff(0.120f);
  midTomFmDecay = decayCoeff(0.010f);

  highTomPhase = 0.0f;
  highTomAmpEnv = 0.0f;
  highTomFmEnv = 0.0f;
  highTomActive = false;
  highTomAmpDecay = decayCoeff(0.095f);
  highTomFmDecay = decayCoeff(0.009f);

  hatEnv = 0.0f;
  openHatEnv = 0.0f;
  hatActive = false;
  openHatActive = false;
  hatDecay = decayCoeff(0.040f);
  openHatDecay = decayCoeff(0.280f);
  hatNoiseLp.reset();
  hatMetalLp.reset();
  hatNoiseLpCoeff = onePoleCoeff(8000.0f);
  hatMetalLpCoeff = onePoleCoeff(6000.0f);

  cymbalEnv = 0.0f;
  cymbalActive = false;
  cymbalDecay = decayCoeff(0.600f);
  cymbalBandpass.reset();

  accentEnv = 0.35f;
  accentDecay = decayCoeff(0.110f);

  for (int i = 0; i < 6; ++i) {
    metalPhases[i] = 0.0f;
  }
  metalSignal = 0.0f;

  params[static_cast<int>(DrumParamId::MainVolume)] =
    Parameter("vol", "", 0.0f, 1.0f, 0.8f, 1.0f / 128);

  updateHatFilters(accentEnv);
  updateCymbalFilter(accentEnv, cymbalBandpass);
}

void OriginalTR606DrumSynthVoice::setSampleRate(float sampleRateHz) {
  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
  sampleRate = sampleRateHz;
  invSampleRate = 1.0f / sampleRate;
  kickAmpDecay = decayCoeff(0.180f);
  kickFmDecay = decayCoeff(0.012f);
  snareToneDecay = decayCoeff(0.075f);
  snareNoiseDecay = decayCoeff(0.115f);
  snareNoiseLpCoeff = onePoleCoeff(2200.0f);
  midTomAmpDecay = decayCoeff(0.120f);
  midTomFmDecay = decayCoeff(0.010f);
  highTomAmpDecay = decayCoeff(0.095f);
  highTomFmDecay = decayCoeff(0.009f);
  hatDecay = decayCoeff(0.040f);
  openHatDecay = decayCoeff(0.280f);
  hatNoiseLpCoeff = onePoleCoeff(8000.0f);
  hatMetalLpCoeff = onePoleCoeff(6000.0f);
  cymbalDecay = decayCoeff(0.600f);
  accentDecay = decayCoeff(0.110f);
  updateHatFilters(accentEnv);
  updateCymbalFilter(accentEnv, cymbalBandpass);
}

void OriginalTR606DrumSynthVoice::triggerKick(bool accent) {
  setAccent(accent);
  kickActive = true;
  kickPhase = 0.0f;
  kickAmpEnv = 1.0f + accentEnv * 0.7f;
  kickFmEnv = 1.0f + accentEnv * 0.4f;
}

void OriginalTR606DrumSynthVoice::triggerSnare(bool accent) {
  setAccent(accent);
  snareActive = true;
  snareToneEnv = 1.0f + accentEnv * 0.4f;
  snareNoiseEnv = 1.0f + accentEnv * 0.8f;
  snareTonePhaseA = 0.0f;
  snareTonePhaseB = 0.0f;
}

void OriginalTR606DrumSynthVoice::triggerHat(bool accent) {
  setAccent(accent);
  hatActive = true;
  hatEnv = 1.0f + accentEnv * 0.6f;
  updateHatFilters(accentEnv);
  openHatEnv *= 0.25f;
}

void OriginalTR606DrumSynthVoice::triggerOpenHat(bool accent) {
  setAccent(accent);
  openHatActive = true;
  openHatEnv = 1.0f + accentEnv * 0.6f;
  updateHatFilters(accentEnv);
}

void OriginalTR606DrumSynthVoice::triggerMidTom(bool accent) {
  setAccent(accent);
  midTomActive = true;
  midTomPhase = 0.0f;
  midTomAmpEnv = 1.0f + accentEnv * 0.5f;
  midTomFmEnv = 1.0f;
}

void OriginalTR606DrumSynthVoice::triggerHighTom(bool accent) {
  setAccent(accent);
  highTomActive = true;
  highTomPhase = 0.0f;
  highTomAmpEnv = 1.0f + accentEnv * 0.5f;
  highTomFmEnv = 1.0f;
}

void OriginalTR606DrumSynthVoice::triggerRim(bool accent) {
  triggerCymbal(accent);
}

void OriginalTR606DrumSynthVoice::triggerCymbal(bool accent) {
  setAccent(accent);
  cymbalActive = true;
  cymbalEnv = 1.0f + accentEnv * 0.5f;
  cymbalDecay = decayCoeff(0.600f * (1.0f + accentEnv * 0.5f));
  updateCymbalFilter(accentEnv, cymbalBandpass);
}

void OriginalTR606DrumSynthVoice::triggerClap(bool accent) {
  setAccent(accent);
}

float OriginalTR606DrumSynthVoice::processKick() {
  accentEnv *= accentDecay;
  updateMetalBank();

  if (!kickActive)
    return 0.0f;

  kickAmpEnv *= kickAmpDecay;
  kickFmEnv *= kickFmDecay;
  if (kickAmpEnv < 0.0003f) {
    kickActive = false;
    return 0.0f;
  }

  float baseFreq = 58.0f;
  float fmHz = 120.0f * kickFmEnv;
  kickPhase += (baseFreq + fmHz) * invSampleRate;
  if (kickPhase >= 1.0f) kickPhase -= 1.0f;

  float out = sinf(2.0f * 3.14159265f * kickPhase) * kickAmpEnv;
  return out;
}

float OriginalTR606DrumSynthVoice::processSnare() {
  if (!snareActive)
    return 0.0f;

  snareToneEnv *= snareToneDecay;
  snareNoiseEnv *= snareNoiseDecay;
  if (snareNoiseEnv < 0.0002f) {
    snareActive = false;
    return 0.0f;
  }

  snareTonePhaseA += 180.0f * invSampleRate;
  if (snareTonePhaseA >= 1.0f) snareTonePhaseA -= 1.0f;
  snareTonePhaseB += 330.0f * invSampleRate;
  if (snareTonePhaseB >= 1.0f) snareTonePhaseB -= 1.0f;

  float tone =
    (sinf(2.0f * 3.14159265f * snareTonePhaseA) +
     sinf(2.0f * 3.14159265f * snareTonePhaseB)) * 0.5f * snareToneEnv;

  float noise = frand();
  snareNoiseLp.a = snareNoiseLpCoeff;
  float noiseHp = noise - snareNoiseLp.process(noise);
  float noiseOut = noiseHp * snareNoiseEnv;

  return tone * 0.45f + noiseOut * 0.55f;
}

float OriginalTR606DrumSynthVoice::processHat() {
  if (!hatActive)
    return 0.0f;

  hatEnv *= hatDecay;
  if (hatEnv < 0.0002f) {
    hatActive = false;
    return 0.0f;
  }

  float noise = frand();
  hatNoiseLp.a = hatNoiseLpCoeff;
  float noiseHp = noise - hatNoiseLp.process(noise);
  hatMetalLp.a = hatMetalLpCoeff;
  float metalHp = metalSignal - hatMetalLp.process(metalSignal);

  float out = (noiseHp * 0.6f + metalHp * 0.4f) * hatEnv;
  return out;
}

float OriginalTR606DrumSynthVoice::processOpenHat() {
  if (!openHatActive)
    return 0.0f;

  openHatEnv *= openHatDecay;
  if (openHatEnv < 0.0002f) {
    openHatActive = false;
    return 0.0f;
  }

  float noise = frand();
  hatNoiseLp.a = hatNoiseLpCoeff;
  float noiseHp = noise - hatNoiseLp.process(noise);
  hatMetalLp.a = hatMetalLpCoeff;
  float metalHp = metalSignal - hatMetalLp.process(metalSignal);

  float out = (noiseHp * 0.6f + metalHp * 0.4f) * openHatEnv;
  return out;
}

float OriginalTR606DrumSynthVoice::processMidTom() {
  if (!midTomActive)
    return 0.0f;

  midTomAmpEnv *= midTomAmpDecay;
  midTomFmEnv *= midTomFmDecay;
  if (midTomAmpEnv < 0.0002f) {
    midTomActive = false;
    return 0.0f;
  }

  float baseFreq = 110.0f * (1.0f + accentEnv * 0.07f);
  float fmHz = 60.0f * midTomFmEnv;
  midTomPhase += (baseFreq + fmHz) * invSampleRate;
  if (midTomPhase >= 1.0f) midTomPhase -= 1.0f;

  return sinf(2.0f * 3.14159265f * midTomPhase) * midTomAmpEnv;
}

float OriginalTR606DrumSynthVoice::processHighTom() {
  if (!highTomActive)
    return 0.0f;

  highTomAmpEnv *= highTomAmpDecay;
  highTomFmEnv *= highTomFmDecay;
  if (highTomAmpEnv < 0.0002f) {
    highTomActive = false;
    return 0.0f;
  }

  float baseFreq = 170.0f * (1.0f + accentEnv * 0.07f);
  float fmHz = 70.0f * highTomFmEnv;
  highTomPhase += (baseFreq + fmHz) * invSampleRate;
  if (highTomPhase >= 1.0f) highTomPhase -= 1.0f;

  return sinf(2.0f * 3.14159265f * highTomPhase) * highTomAmpEnv;
}

float OriginalTR606DrumSynthVoice::processRim() {
  return processCymbal();
}

float OriginalTR606DrumSynthVoice::processCymbal() {
  if (!cymbalActive)
    return 0.0f;

  cymbalEnv *= cymbalDecay;
  if (cymbalEnv < 0.0002f) {
    cymbalActive = false;
    return 0.0f;
  }

  float clipped = tanhf(metalSignal * 2.2f);
  float out = cymbalBandpass.process(clipped) * cymbalEnv;
  return out;
}

float OriginalTR606DrumSynthVoice::processClap() {
  return 0.0f;
}

const Parameter& OriginalTR606DrumSynthVoice::parameter(DrumParamId id) const {
  return params[static_cast<int>(id)];
}

void OriginalTR606DrumSynthVoice::setParameter(DrumParamId id, float value) {
  params[static_cast<int>(id)].setValue(value);
}

float OriginalTR606DrumSynthVoice::frand() {
  return (float)rand() / (float)RAND_MAX * 2.0f - 1.0f;
}

float OriginalTR606DrumSynthVoice::decayCoeff(float timeSeconds) const {
  return expf(-1.0f / (timeSeconds * sampleRate));
}

float OriginalTR606DrumSynthVoice::onePoleCoeff(float cutoffHz) const {
  float omega = 2.0f * 3.14159265f * cutoffHz * invSampleRate;
  return 1.0f - expf(-omega);
}

float OriginalTR606DrumSynthVoice::square(float phase) const {
  return phase < 0.5f ? 1.0f : -1.0f;
}

void OriginalTR606DrumSynthVoice::setAccent(bool accent) {
  accentEnv = accent ? 1.0f : 0.35f;
}

void OriginalTR606DrumSynthVoice::updateMetalBank() {
  float sum = 0.0f;
  for (int i = 0; i < 6; ++i) {
    metalPhases[i] += metalFreqs[i] * invSampleRate;
    if (metalPhases[i] >= 1.0f)
      metalPhases[i] -= 1.0f;
    sum += square(metalPhases[i]);
  }
  metalSignal = sum / 6.0f;
}

void OriginalTR606DrumSynthVoice::updateHatFilters(float accent) {
  float noiseCutoff = 8000.0f * (1.0f + 0.4f * accent);
  float metalCutoff = 6000.0f * (1.0f + 0.4f * accent);
  hatNoiseLpCoeff = onePoleCoeff(noiseCutoff);
  hatMetalLpCoeff = onePoleCoeff(metalCutoff);
}

void OriginalTR606DrumSynthVoice::updateCymbalFilter(float accent, Biquad& filter) {
  float freq = 8000.0f * (1.0f + 0.2f * accent);
  float q = 0.9f;
  float w0 = 2.0f * 3.14159265f * freq * invSampleRate;
  float alpha = sinf(w0) / (2.0f * q);
  float cosw = cosf(w0);

  float b0 = alpha;
  float b1 = 0.0f;
  float b2 = -alpha;
  float a0 = 1.0f + alpha;
  float a1 = -2.0f * cosw;
  float a2 = 1.0f - alpha;

  filter.a0 = b0 / a0;
  filter.a1 = b1 / a0;
  filter.a2 = b2 / a0;
  filter.b1 = a1 / a0;
  filter.b2 = a2 / a0;
}
