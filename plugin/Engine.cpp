#include "Engine.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <string>

#define FAUSTFLOAT float
namespace {
struct Meta { void declare(const char*, const char*) {} };
struct UI {
    std::map<std::string, float*> zones;
    void openVerticalBox(const char*) {}
    void openHorizontalBox(const char*) {}
    void closeBox() {}
    void declare(float*, const char*, const char*) {}
    void addNumEntry(const char* l, float* z, float, float, float, float) { zones[l] = z; }
};
struct dsp { virtual ~dsp() {} };
#include "chain.hpp"

constexpr float kPi = 3.14159265358979f;

void fft(std::vector<float>& re, std::vector<float>& im, int n) {
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j |= bit;
        if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); }
    }
    for (int len = 2; len <= n; len <<= 1) {
        const float a = -2 * kPi / len, wr = std::cos(a), wi = std::sin(a);
        for (int i = 0; i < n; i += len) {
            float cr = 1, ci = 0;
            for (int k = 0; k < len / 2; ++k) {
                const int p = i + k, q = p + len / 2;
                const float vr = re[q] * cr - im[q] * ci, vi = re[q] * ci + im[q] * cr;
                re[q] = re[p] - vr; im[q] = im[p] - vi;
                re[p] += vr; im[p] += vi;
                const float t = cr * wr - ci * wi;
                ci = cr * wi + ci * wr; cr = t;
            }
        }
    }
}

float percentile(std::vector<float>& v, float p) {
    const auto k = (size_t) (p * (v.size() - 1));
    std::nth_element(v.begin(), v.begin() + k, v.end());
    return v[k];
}
}  // namespace

struct FaustChain {
    mydsp d;
    UI ui;
};

Engine::Engine() = default;
Engine::~Engine() = default;

void Engine::prepare(double sampleRate) {
    sr = sampleRate;
    hop = (int) std::lround(sr * 0.005);
    delay = (int) std::lround(sr * 0.05);
    centre = (int) std::lround(sr * 0.025);
    decim = std::max(1, (int) std::lround(sr / 12000));
    input.assign(kSize, 0); ola.assign(kSize, 0); norm.assign(kSize, 0); low.assign(kFrames * 4, 0);
    frames.assign(kFrames, {});
    semis.clear(); semis.reserve(64);
    scratch.assign(1024, 0); re.assign(2048, 0); im.assign(2048, 0);
    count = frameCount = lowCount = 0;
    lp1 = lp2 = acc = 0; accN = 0;
    marks.assign(kMarks, 0);
    markCount = 1;
    nextGrain = 0;
    sBroken = sWide = sGain = gainTarget = 0;
    for (auto* v : {&lLevel, &lF0, &lBright, &lSib}) { v->clear(); v->reserve(12000); }
    voicedSpec.assign(1025, 0); sibSpec.assign(1025, 0);
    chain = std::make_unique<FaustChain>();
    chain->d.init((int) sr);
    chain->d.buildUserInterface(&chain->ui);
    for (auto* v : {&bx, &bc, &bw, &bb, &bd}) v->assign(kBlock, 0);
}

void Engine::startLearn() {
    for (auto* v : {&lLevel, &lF0, &lBright, &lSib}) v->clear();
    std::fill(voicedSpec.begin(), voicedSpec.end(), 0.0);
    std::fill(sibSpec.begin(), sibSpec.end(), 0.0);
    learning = true;
}

bool Engine::finishLearn() {
    learning = false;
    if (lLevel.size() < 100) return false;
    scratch.assign(lLevel.begin(), lLevel.begin() + std::min(lLevel.size(), scratch.size()));
    auto all = lLevel;
    Profile p;
    p.floor = percentile(all, 0.05f);
    const float top = *std::max_element(lLevel.begin(), lLevel.end());
    const float gate = std::max(p.floor + 12, top - 45);
    std::vector<float> level, bright, f0;
    for (size_t i = 0; i < lLevel.size(); ++i)
        if (lLevel[i] > gate && lF0[i] > 0 && lSib[i] < 0.3f) {
            level.push_back(lLevel[i]); bright.push_back(lBright[i]); f0.push_back(lF0[i]);
        }
    if (level.size() < 100) return false;
    p.quiet = percentile(level, 0.2f);
    p.normal = percentile(level, 0.5f);
    p.loud = percentile(level, 0.9f);
    p.bright = percentile(bright, 0.5f);
    p.brightHi = percentile(bright, 0.9f);
    p.f0Low = percentile(f0, 0.05f);
    p.f0High = percentile(f0, 0.95f);

    const double bin = sr / 2048;
    double num = 0, den = 0;
    for (int k = (int) (3500 / bin); k <= std::min(1024, (int) (12000 / bin)); ++k) {
        num += sibSpec[k] * k * bin; den += sibSpec[k];
    }
    if (den > 0) p.sibFreq = (float) (num / den);

    // Resonance: largest excess of 1/6-octave smoothing over 1-octave smoothing.
    auto smoothDb = [&](double g, double octaves) {
        const int a = (int) std::ceil(g * std::pow(2.0, -octaves / 2) / bin);
        const int b = std::max(a, (int) (g * std::pow(2.0, octaves / 2) / bin));
        double sum = 0;
        for (int k = a; k <= b; ++k) sum += 10 * std::log10(voicedSpec[k] + 1e-12);
        return sum / (b - a + 1);
    };
    double best = 0;
    for (double g = 200; g < 5000; g *= std::pow(2.0, 1.0 / 24)) {
        const double excess = smoothDb(g, 1.0 / 6) - smoothDb(g, 1.0);
        if (excess > best) { best = excess; p.resFreq = (float) g; }
    }
    p.resCut = (float) std::min(4.0, best * 0.5);
    profile = p;
    return true;
}

void Engine::analyseFrame() {
    Frame f;
    const long long c = count - centre;
    double e = 0;
    for (long long i = c - 2 * hop; i < c + 2 * hop; ++i) e += (double) input[i & kMask] * input[i & kMask];
    f.level = (float) (10 * std::log10(e / (4 * hop) + 1e-12));

    for (int i = 0; i < 1024; ++i) {
        re[i] = input[(c - 512 + i) & kMask] * (0.5f - 0.5f * std::cos(2 * kPi * i / 1023));
        im[i] = 0;
    }
    fft(re, im, 1024);
    double total = 1e-12, weighted = 0, high = 0;
    for (int k = 0; k <= 512; ++k) {
        const double pw = (double) re[k] * re[k] + (double) im[k] * im[k], hz = k * sr / 1024;
        total += pw; weighted += pw * hz;
        if (hz > 4500) high += pw;
    }
    f.bright = (float) (weighted / total);
    f.sib = (float) (high / total);

    // YIN on the decimated, low-passed signal.
    const double dsr = sr / decim;
    const int tmax = (int) (dsr / 70), tmin = (int) (dsr / 600), w = 384, span = w + tmax;
    const long long start = c / decim - span / 2;
    if (f.level > -60 && start >= 0 && start + span <= lowCount) {
        const long long mask = (long long) low.size() - 1;
        float sum = 0, prev = 1, prev2 = 1;
        bool dipping = false;
        for (int t = 1; t <= tmax; ++t) {
            float d = 0;
            for (int i = 0; i < w; ++i) {
                const float diff = low[(start + i) & mask] - low[(start + i + t) & mask];
                d += diff * diff;
            }
            sum += d;
            const float nd = sum > 0 ? d * t / sum : 1;
            if (dipping && nd >= prev) {
                const float curve = prev2 - 2 * prev + nd;
                const float shift = curve > 1e-9f ? 0.5f * (prev2 - nd) / curve : 0;
                f.f0 = (float) (dsr / (t - 1 + shift));
                break;
            }
            if (t >= tmin && nd < 0.15f) dipping = true;
            prev2 = prev; prev = nd;
        }
    }

    // Controller.
    const Profile& p = profile;
    const bool active = f.level > std::max(p.floor + 12, p.quiet - 18);
    const float span1 = std::max(p.loud - p.normal, 3.0f), bspan = std::max(p.brightHi - p.bright, 200.0f);
    const float effort = 0.75f * (f.level - p.normal) / span1
                       + 0.25f * std::clamp((f.bright - p.bright) / bspan, -1.0f, 1.0f);
    const float broken = active ? std::clamp((effort - 0.5f) / 0.6f, 0.0f, 1.0f) : 0;
    float still = 0;
    if (active && f.f0 > 0) {
        if (semis.size() == 48) semis.erase(semis.begin());
        semis.push_back(12 * std::log2(f.f0 / 55));
        if (semis.size() > 24) {
            float mean = 0, var = 0;
            for (float s : semis) mean += s;
            mean /= semis.size();
            for (float s : semis) var += (s - mean) * (s - mean);
            still = std::clamp((1 - std::sqrt(var / semis.size())) / 0.6f, 0.0f, 1.0f);
        }
    } else {
        semis.clear();
    }
    auto follow = [](float& s, float target, float seconds) { s += (target - s) * (1 - std::exp(-0.005f / seconds)); };
    follow(sBroken, broken, broken > sBroken ? 0.025f : 0.08f);
    follow(sWide, still, 0.1f);
    if (active) gainTarget = std::clamp((p.normal - f.level) * 0.6f, -8.0f, 8.0f);
    follow(sGain, gainTarget, 0.04f);
    f.broken = std::clamp(sBroken * settings.mutate, 0.0f, 1.0f);
    f.wide = sWide * (1 - f.broken);
    f.close = 1 - f.broken - f.wide;
    f.gain = sGain;
    frames[frameCount % kFrames] = f;
    ++frameCount;

    if (learning && lLevel.size() < 12000) {
        lLevel.push_back(f.level); lF0.push_back(f.f0); lBright.push_back(f.bright); lSib.push_back(f.sib);
        const bool isVoiced = f.level > -55 && f.f0 > 0 && f.sib < 0.3f;
        const bool isSib = f.level > -55 && f.sib > 0.5f;
        if (isVoiced || isSib) {
            for (int i = 0; i < 2048; ++i) {
                re[i] = input[(c - 1024 + i) & kMask] * (0.5f - 0.5f * std::cos(2 * kPi * i / 2047));
                im[i] = 0;
            }
            fft(re, im, 2048);
            auto& s = isVoiced ? voicedSpec : sibSpec;
            for (int k = 0; k <= 1024; ++k) s[k] += (double) re[k] * re[k] + (double) im[k] * im[k];
        }
    }
}

// The frame centred nearest input time t, clamped to what has been analysed.
Engine::Frame Engine::frameAt(long long t) const {
    if (frameCount == 0) return {};
    long long i = (t + centre) / hop - 1;
    i = std::clamp(i, std::max(0LL, frameCount - kFrames), frameCount - 1);
    return frames[i % kFrames];
}

float Engine::ratioFor(const Frame& f) const {
    if (f.f0 <= 0) return 1;
    static const int scales[3][12] = {{1,0,1,0,1,1,0,1,0,1,0,1}, {1,0,1,1,0,1,0,1,1,0,1,0},
                                      {1,1,1,1,1,1,1,1,1,1,1,1}};
    const float midi = 69 + 12 * std::log2(f.f0 / 440);
    float best = midi, dist = 100;
    for (int m = (int) midi - 2; m <= (int) midi + 3; ++m)
        if (scales[settings.scale][((m - settings.key) % 12 + 12) % 12] && std::abs(m - midi) < dist) {
            dist = std::abs(m - midi); best = (float) m;
        }
    const float strength = settings.tune * std::clamp(0.35f * f.close + f.wide + 0.35f * f.broken, 0.0f, 1.0f);
    return std::pow(2.0f, (best - midi) * strength / 12);
}

void Engine::makeGrain() {
    const long long at = std::llround(nextGrain);
    auto mark = [&](long long j) -> long long& { return marks[j % kMarks]; };
    // Extend the pitch marks until at least two lie beyond the grain position.
    while (markCount < 3 || mark(markCount - 2) <= at) {
        const long long last = mark(markCount - 1);
        const Frame f = frameAt(last);
        const bool voiced = f.f0 > 0;
        const int period = (int) std::lround(voiced ? sr / f.f0 : sr * 256 / 48000);
        long long next = last + period;
        if (voiced) {
            float peak = -1e30f;
            for (long long i = last + (int) (0.85f * period); i <= last + (int) (1.15f * period); ++i)
                if (input[i & kMask] > peak) { peak = input[i & kMask]; next = i; }
        }
        mark(markCount) = next;
        ++markCount;
    }
    // Nearest mark that has a successor.
    long long j = markCount - 2;
    while (j > std::max(0LL, markCount - kMarks + 1) && std::llabs(mark(j - 1) - at) <= std::llabs(mark(j) - at)) --j;
    const long long m = mark(j), after = mark(j + 1) - m, before = j > 0 ? m - mark(j - 1) : after;
    const int half = (int) std::max(before, after);
    for (int k = -half; k <= half; ++k) {
        const long long dst = at + k, src = m + k;
        if (dst < 0 || src < 0 || dst < count - 1 - delay) continue;
        const float w = 0.5f + 0.5f * std::cos(kPi * k / (half + 1));
        ola[dst & kMask] += input[src & kMask] * w;
        norm[dst & kMask] += w;
    }
    // At ratio 1 the next grain lands exactly on the next mark.
    nextGrain += after / ratioFor(frameAt(at));
}

float Engine::tunedSample(long long t) {
    const int reach = (int) (sr / 70) + 1;
    while (nextGrain <= (double) (t + reach)) makeGrain();
    const float n = norm[t & kMask];
    const float y = n > 0.1f ? ola[t & kMask] / n : input[t & kMask];
    ola[t & kMask] = 0;
    norm[t & kMask] = 0;
    return y;
}

void Engine::process(const float* in, float* outL, float* outR, int n) {
    auto& z = chain->ui.zones;
    *z.at("level") = profile.normal;
    *z.at("sib_freq") = profile.sibFreq;
    *z.at("res_freq") = profile.resFreq;
    *z.at("res_cut") = profile.resCut;
    *z.at("hpf") = std::clamp(profile.f0Low * 0.8f, 50.0f, 150.0f);
    *z.at("dirt") = settings.dirt;
    *z.at("space") = settings.space;

    const long long mask = (long long) low.size() - 1;
    const float a = 1 - std::exp(-2 * kPi * 1800 / (float) sr);
    for (int done = 0; done < n;) {
        const int len = std::min(kBlock, n - done);
        for (int i = 0; i < len; ++i) {
            const float x = in[done + i];
            input[count & kMask] = std::isfinite(x) ? x : 0;
            lp1 += a * (input[count & kMask] - lp1);
            lp2 += a * (lp1 - lp2);
            acc += lp2;
            if (++accN == decim) { low[lowCount++ & mask] = acc / decim; acc = 0; accN = 0; }
            ++count;
            if (count % hop == 0 && count > centre) analyseFrame();

            const long long t = count - 1 - delay;
            float y = 0;
            if (t >= 0) {
                current = frameAt(t);
                lastTuned = tunedSample(t);
                y = lastTuned * std::pow(10.0f, current.gain / 20);
            }
            // Ramp the weights across a frame so that state changes do not step.
            bx[i] = y;
            const float k = 1.0f / hop;
            bc[i] = (i ? bc[i - 1] : bc[kBlock - 1]);
            bw[i] = (i ? bw[i - 1] : bw[kBlock - 1]);
            bb[i] = (i ? bb[i - 1] : bb[kBlock - 1]);
            bc[i] += (current.close - bc[i]) * k;
            bw[i] += (current.wide - bw[i]) * k;
            bb[i] += (current.broken - bb[i]) * k;
            bd[i] = 1;
        }
        float* ins[5] = {bx.data(), bc.data(), bw.data(), bb.data(), bd.data()};
        float* outs[2] = {outL + done, outR + done};
        chain->d.compute(len, ins, outs);
        // Carry the ramp state across blocks of any size.
        bc[kBlock - 1] = bc[len - 1];
        bw[kBlock - 1] = bw[len - 1];
        bb[kBlock - 1] = bb[len - 1];
        done += len;
    }
}
