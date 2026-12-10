#include "../Source/TapeDelayDSP.h"
#include <cstdio>
using namespace TapeDelay;
int main() {
    int bad = 0; const int sr = 44100;
    { // echo timing: 120 bpm, 1/4 note, groove 50 -> 0.5 s; no modulation, filters open
        Params p; p.flutterInt = 0; p.lfoInt = 0; p.mix = 100; p.feedback = 50; p.highCut = 100; p.lowCut = 0; p.smooth = 0;
        Processor pr; pr.prepare((float)sr);
        const int N = sr * 3; std::vector<float> l(N, 0.f), r(N, 0.f); l[0] = r[0] = 0.5f;
        pr.process(l.data(), r.data(), N, p);
        auto peakAt = [&](double sec) { int c = (int)(sec * sr); float m = 0; for (int i = c - 400; i < c + 400; ++i) m = std::max(m, std::fabs(l[i])); return m; };
        float e1 = peakAt(0.5), e2 = peakAt(1.0), e3 = peakAt(1.5), mid = peakAt(0.75);
        printf("echo1 %.4f echo2 %.4f echo3 %.4f (between echoes %.4f)\n", e1, e2, e3, mid);
        bad += !(e1 > 0.1f && e2 < e1 && e3 < e2 && e2 > 0.01f && mid < e1 * 0.3f);
    }
    { // 140 bpm 1/16 groove 50 -> 60/140*0.25 = 0.1071 s
        Params p; p.flutterInt = 0; p.lfoInt = 0; p.mix = 100; p.bpm = 140; p.note = 3; p.highCut = 100; p.lowCut = 0; p.smooth = 0;
        Processor pr; pr.prepare((float)sr); const int N = sr; std::vector<float> l(N, 0.f), r(N, 0.f); l[0] = 0.5f;
        pr.process(l.data(), r.data(), N, p);
        int best = 0; for (int i = 100; i < N; ++i) if (std::fabs(l[i]) > std::fabs(l[best == 0 ? 100 : best])) best = i;
        printf("1/16 @140: first echo at %.4f s (expect 0.1071)\n", (double)best / sr); bad += !(std::fabs(best / (double)sr - 0.1071) < 0.002);
    }
    { // stability: max feedback, max modulation, loud noise, extreme settings -> finite and bounded
        Params p; p.feedback = 100; p.flutterInt = 100; p.lfoInt = 100; p.lfoRate = 100; p.flutterRate = 100; p.groove = 100; p.lowCut = 0; p.highCut = 100; p.mix = 100; p.note = 0; p.bpm = 30;
        Processor pr; pr.prepare((float)sr); const int N = sr * 20; std::vector<float> l(N), r(N);
        unsigned s = 1; for (int i = 0; i < N; ++i) { s = s * 1664525u + 1013904223u; l[i] = r[i] = (i < sr * 2) ? ((float)(s >> 8) / 8388608.f - 1.f) * 0.9f : 0.f; }
        pr.process(l.data(), r.data(), N, p); float pk = 0; bool fin = true;
        for (int i = 0; i < N; ++i) { if (!std::isfinite(l[i]) || !std::isfinite(r[i])) fin = false; pk = std::max(pk, std::fabs(l[i])); }
        printf("extreme: finite %d peak %.3f\n", (int)fin, pk); bad += !(fin && pk < 2.0f);
    }
    { // mix 0 = dry passthrough
        Params p; p.mix = 0; Processor pr; pr.prepare((float)sr); std::vector<float> l(1000, 0.3f), r(1000, 0.3f);
        pr.process(l.data(), r.data(), 1000, p); printf("mix0 sample %.3f\n", l[500]); bad += !(std::fabs(l[500] - 0.3f) < 1e-4);
    }
    printf(bad ? "FAIL\n" : "OK\n"); return bad;
}
