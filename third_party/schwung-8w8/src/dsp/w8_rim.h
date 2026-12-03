/* Copyright (C) 2026 A Thousand Details. GPL-3.0 with additional terms: see NOTICE. */
/*
 * w8_rim.h — the rim shot / claves lane.
 */
#ifndef W8_RIM_H
#define W8_RIM_H

#include "w8_dsp.h"

namespace w8 {

using namespace dsp;

/* Every voice reports when it has gone quiet so the engine can stop calling
 * it: an explicit envelope-done flag plus a decayed-output test, because a
 * filter tail can outlive its envelope and cutting it dead would click. */
class VoiceBase {
public:
    bool active() const { return active_; }
protected:
    /* Silence gate: 200 consecutive samples under -90 dBFS ends the note.
     * A single sample under threshold is just a zero crossing. */
    void gate(const float _y)
    {
        if(_y > 3.2e-5f || _y < -3.2e-5f) quiet_ = 0;
        else if(++quiet_ > 200) active_ = false;
    }
    void arm() { active_ = true; quiet_ = 0; }
    bool active_ = false;
    int  quiet_  = 0;
};

/*
 * Rim shot and claves in one lane.
 *
 * They share a pad because they share a channel on the hardware: the 808's
 * front panel has one RS/CL selector, and you cannot have both in a pattern.
 * Mode picks which graph runs.
 *
 * Rim shot: a triangle and an 80%-duty pulse, a detuned pair 1.1x above their
 * nominal notes, plus a noise transient, through a fat +8 dB peak at 464 Hz —
 * that peak is the "tock".
 * Claves: one sine, one envelope.
 */
class RimLane : public VoiceBase {
public:
    void init(const double _sr)
    {
        sr_ = _sr;
        rng_.seed(0x8081DDAu);
        tock_.setPeakEQ(464.0, 0.44, 8.0, sr_);
    }

    /* mode 0 = rim shot, 1 = claves. */
    void trigger(const int _mode, const double _freqHz, const float _decay,
                 const double _hpfHz, const double _lpfHz)
    {
        mode_ = _mode;
        if(mode_ == 0)
        {
            const EnvSeg a[2] = { { 1.0f, 0.00272f, -42.0f },
                                  { 0.0f, _decay,   -42.0f } };
            env_.set(1.0f, a, 2, sr_);
            toneHz_ = _freqHz * 1.1;
            /* detune = -22 semitones on the pulse, then the same 1.1 lift. */
            pulseHz_ = _freqHz * powf(2.0f, -22.0f / 12.0f) * 1.1;
            tone_.reset(1.0);
            pulse_.reset(0.0);
            hp_.set(_hpfHz, sr_);
            lp_.set(_lpfHz, sr_);
        }
        else
        {
            const EnvSeg a[2] = { { 1.0f, 0.0f,   -20.0f },
                                  { 0.0f, _decay, -20.0f } };
            env_.set(1.0f, a, 2, sr_);
            /* Claves sit far above the rim shot (note 99 against the rim's
             * 92), so the lane's Tune pot moves both and the offset is
             * applied here. */
            claveHz_ = _freqHz * powf(2.0f, 7.0f / 12.0f);
            clave_.set(claveHz_, sr_);
            clave_.reset(kPi * 0.5);
        }
        arm();
    }

    float process()
    {
        if(!active_) return 0.0f;
        const float env = env_.next();
        float sig;

        if(mode_ == 0)
        {
            const float tone  = tone_.process(toneHz_, sr_) * env;
            const float body  = pulse_.process(pulseHz_, 0.8, sr_) * env;
            const float punch = rng_.white() * env * 0.46f;
            sig = tock_.process(tone + body + punch);
            sig = lp_.process(hp_.process(sig));
        }
        else
        {
            sig = clave_.process() * env;
        }

        if(env_.done()) gate(sig);
        return sig;
    }

private:
    double sr_ = 44100.0;
    int    mode_ = 0;
    double toneHz_ = 1827.0, pulseHz_ = 512.0, claveHz_ = 2489.0;
    Env    env_;
    TriOsc  tone_;
    PulseOsc pulse_;
    SineOsc clave_;
    Biquad tock_;
    HPF    hp_;
    LPF    lp_;
    NoiseGen   rng_;
};

} /* namespace w8 */

#endif /* W8_RIM_H */
