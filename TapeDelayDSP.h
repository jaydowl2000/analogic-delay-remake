// Analogic Delay Remake - DSP core (framework-free C++17).
// Re-creation of the freeware SynthEdit tape delay "Analogic Delay" 1.2 from its
// readme and screenshot (the original DLL is packed and has no source), so the
// internals are my own design: tempo-synced delay, groove, feedback, high/low cut
// in the feedback loop, flutter + slow LFO time modulation, smoothing, tape saturation.
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace TapeDelay {

struct Params {
    float groove = 50, feedback = 36, mix = 70, highCut = 80, lowCut = 15;  // 0..100
    int   note = 0;                                                         // 0 1/4, 1 1/8., 2 1/8, 3 1/16
    float flutterRate = 50, flutterInt = 20, lfoRate = 30, lfoInt = 25, smooth = 30;  // 0..100
    double bpm = 120.0;
};

inline float flush(float x) { return std::fabs(x) < 1e-20f ? 0.0f : x; }
inline float tapeSat(float x) { return std::tanh(x * 1.4f) / 1.4f * 1.15f; }  // soft tape-style limiting

class Channel {
public:
    void prepare(float sampleRate, float phaseOffset) {
        fs = sampleRate;
        buf.assign((size_t)(4.0f * fs) + 8, 0.0f); w = 0;
        lp = hp = lpState2 = 0; delaySm = -1; phF = phaseOffset; phL = phaseOffset * 0.5f; phF2 = phaseOffset * 0.3f;
    }
    void reset() { std::fill(buf.begin(), buf.end(), 0.0f); lp = hp = lpState2 = 0; delaySm = -1; }

    float process(float x, const Params& p) {
        static const float beats[4] = { 1.0f, 0.75f, 0.5f, 0.25f };
        const float bpm = (float)std::max(30.0, std::min(300.0, p.bpm));
        const float baseSec = beats[std::max(0, std::min(3, p.note))] * 60.0f / bpm;
        float targetSamp = baseSec * (0.5f + p.groove / 100.0f) * fs;      // groove 50 = exact sync, 0..100 = x0.5..x1.5
        targetSamp = std::min(targetSamp, 3.6f * fs);
        if (delaySm < 0) delaySm = targetSamp;
        // smooth: 5 ms .. ~1 s slew for delay-time changes (the tape "glide")
        const float smSec = 0.005f + (p.smooth / 100.0f) * (p.smooth / 100.0f) * 1.0f;
        const float a = std::exp(-1.0f / (smSec * fs));
        delaySm = targetSamp + a * (delaySm - targetSamp);

        // modulation: flutter (fast, tiny, two incommensurate sines) + wow-style slow LFO
        const float fHz = 3.0f + p.flutterRate / 100.0f * 17.0f, lHz = 0.1f + p.lfoRate / 100.0f * 5.0f;
        phF = wrap(phF + fHz / fs); phF2 = wrap(phF2 + fHz * 1.618f / fs); phL = wrap(phL + lHz / fs);
        const float flutter = 0.5f * (std::sin(6.2831853f * phF) + std::sin(6.2831853f * phF2)) * (p.flutterInt / 100.0f) * 0.002f * fs;
        const float wow = std::sin(6.2831853f * phL) * (p.lfoInt / 100.0f) * 0.022f * fs;
        float d = std::min(std::max(delaySm + flutter + wow, 2.0f), 3.9f * fs - 4.0f);

        float tap = readInterp(d);
        // filters in the loop: low cut (HP) 20 Hz..1 kHz, high cut (LP, 2 poles) 1 kHz..18 kHz (log)
        const float lcHz = 20.0f * std::pow(50.0f, p.lowCut / 100.0f);
        const float hcHz = 1000.0f * std::pow(18.0f, p.highCut / 100.0f);
        const float ah = onePoleCoef(lcHz), al = onePoleCoef(std::min(hcHz, 0.45f * fs));
        hp += ah * (tap - hp);           float t1 = tap - hp;
        lp += al * (t1 - lp);            lpState2 += al * (lp - lpState2);
        float wet = flush(lpState2);

        // curve lifts mid settings (36 -> ~0.47) and reaches self-oscillation at max; the tape saturation keeps it bounded
        const float fb = std::pow(std::min(1.0f, p.feedback / 100.0f), 0.75f);
        buf[(size_t)w] = flush(tapeSat(x + fb * wet));
        if (++w >= (int)buf.size()) w = 0;

        const float m = p.mix / 100.0f;
        return x * (1.0f - m) + wet * m;
    }
private:
    static float wrap(float p) { return p >= 1.0f ? p - 1.0f : p; }
    float onePoleCoef(float hz) const { return 1.0f - std::exp(-6.2831853f * hz / fs); }
    float readInterp(float delay) const {
        float rp = (float)w - 1.0f - delay; const int n = (int)buf.size();
        while (rp < 0) rp += (float)n;
        int i0 = (int)rp; float f = rp - (float)i0; if (i0 >= n) i0 -= n;
        int i1 = i0 + 1; if (i1 >= n) i1 -= n;
        return buf[(size_t)i0] * (1 - f) + buf[(size_t)i1] * f;
    }
    float fs = 44100; std::vector<float> buf; int w = 0;
    float lp = 0, hp = 0, lpState2 = 0, delaySm = -1, phF = 0, phF2 = 0, phL = 0;
};

class Processor {
public:
    void prepare(float sr) { c[0].prepare(sr, 0.0f); c[1].prepare(sr, 0.25f); }
    void reset() { c[0].reset(); c[1].reset(); }
    void process(float* l, float* r, int n, const Params& p) {
        for (int i = 0; i < n; ++i) { l[i] = c[0].process(l[i], p); r[i] = c[1].process(r[i], p); }
    }
private:
    Channel c[2];
};
}  // namespace TapeDelay
