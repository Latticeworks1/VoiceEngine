#define _USE_MATH_DEFINES
// Each mechanism is given an input known to trigger it.
#include "Engine.h"

#include <cmath>
#include <cstdio>
#include <vector>

namespace {
int failures = 0;
void check(const char* name, bool ok, double value) {
    std::printf("%s %s: %.3f\n", ok ? "pass" : "FAIL", name, value);
    failures += !ok;
}

void tone(std::vector<float>& v, double sr, double f, double seconds, double amp) {
    for (int i = 0; i < (int) (seconds * sr); ++i) {
        double y = 0;
        for (int k = 1; k < 12; ++k) y += std::sin(2 * M_PI * f * k * i / sr) / k;
        v.push_back((float) (amp * y / 2));
    }
}

struct Run { std::vector<float> l, r, tuned; std::vector<Engine::Frame> frames; };

Run run(Engine& e, const std::vector<float>& x, int block) {
    Run out;
    out.l.resize(x.size()); out.r.resize(x.size());
    for (size_t s = 0; s < x.size(); s += block) {
        const int n = (int) std::min<size_t>(block, x.size() - s);
        e.process(x.data() + s, out.l.data() + s, out.r.data() + s, n);
        if (block == 1) { out.tuned.push_back(e.lastTuned); out.frames.push_back(e.current); }
    }
    return out;
}

// Mean period of the strongest autocorrelation peak.
double pitch(const std::vector<float>& v, size_t from, size_t len, double sr) {
    auto corr = [&](int t) { double s = 0; for (size_t i = from; i < from + len; ++i) s += (double) v[i] * v[i + t]; return s; };
    int best = 0; double top = 0;
    for (int t = (int) (sr / 400); t < (int) (sr / 120); ++t) if (corr(t) > top) { top = corr(t); best = t; }
    const double a = corr(best - 1), b = top, c = corr(best + 1);
    return sr / (best + 0.5 * (a - c) / (a - 2 * b + c));
}
}  // namespace

int main() {
    const double sr = 48000;
    {
        std::vector<float> x; tone(x, sr, 230, 2, 0.2);
        Engine e; e.prepare(sr); e.settings.tune = 0;
        const Run a = run(e, x, 1);
        double err = 0, ref = 0;
        for (size_t i = 24000; i < 72000; ++i) {
            const double d = a.tuned[i + e.latency()] - x[i];
            err += d * d; ref += (double) x[i] * x[i];
        }
        const double db = 10 * std::log10(err / ref + 1e-20);
        check("tuner at zero strength is transparent (dB)", db < -60, db);

        Engine t; t.prepare(sr);
        const Run b = run(t, x, 1);
        const double hz = pitch(b.tuned, 48000, 24000, sr);
        check("230 Hz tunes to A3 (Hz)", std::abs(1200 * std::log2(hz / 220)) < 15, hz);
    }

    std::vector<float> cal(24000, 0);
    for (auto [f, amp] : {std::pair{150.0, 0.05}, {170.0, 0.12}, {200.0, 0.3}}) {
        tone(cal, sr, f, 1, amp);
        cal.insert(cal.end(), 24000, 0);
    }
    Profile learned;
    {
        Engine e; e.prepare(sr); e.startLearn();
        run(e, cal, 512);
        const bool ok = e.finishLearn();
        learned = e.getProfile();
        check("learn accepts three levels (normal dB)", ok && learned.normal > -30 && learned.normal < -18, learned.normal);
        check("learned levels are ordered (loud - quiet dB)", learned.loud - learned.quiet > 8, learned.loud - learned.quiet);
        Engine s; s.prepare(sr); s.startLearn();
        run(s, std::vector<float>(48000, 0), 512);
        check("learn rejects silence", !s.finishLearn(), 0);
    }

    for (auto [name, amp, index] : {std::tuple{"held note selects wide", 0.12, 1}, {"pushed note selects broken", 0.6, 2}}) {
        std::vector<float> x; tone(x, sr, 180, 1.5, amp);
        Engine e; e.prepare(sr); e.setProfile(learned);
        const Run a = run(e, x, 1);
        const auto& f = a.frames[48000];
        const float w = index == 1 ? f.wide : f.broken;
        check(name, w > 0.8f, w);
    }

    {
        Engine a, b; a.prepare(sr); b.prepare(sr);
        a.setProfile(learned); b.setProfile(learned);
        const Run x = run(a, cal, 1), y = run(b, cal, 4096);
        double diff = 0;
        for (size_t i = 0; i < cal.size(); ++i) diff = std::max(diff, (double) std::abs(x.l[i] - y.l[i]));
        check("block size 1 equals block size 4096 (max difference)", diff < 1e-6, diff);
    }

    for (double rate : {44100.0, 96000.0, 192000.0}) {
        std::vector<float> x; tone(x, rate, 180, 1, 0.8);
        x[100] = NAN;
        Engine e; e.prepare(rate);
        const Run a = run(e, x, 333);
        double peak = 0; bool finite = true;
        for (float v : a.l) { finite = finite && std::isfinite(v); peak = std::max(peak, (double) std::abs(v)); }
        check("finite, bounded output at this rate (peak)", finite && peak > 0.001 && peak < 2, peak);
    }
    std::printf("%d failure(s)\n", failures);
    return failures != 0;
}
