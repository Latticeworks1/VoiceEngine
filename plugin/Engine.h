// Real-time vocal engine: causal analysis, controller, pitch-synchronous tuner, Faust chain.
// No JUCE dependency. All memory is allocated in prepare().
#pragma once
#include <memory>
#include <vector>

struct Profile {
    float floor = -90, quiet = -28, normal = -20, loud = -11, bright = 800, brightHi = 1800;
    float f0Low = 100, f0High = 300, sibFreq = 6500, resFreq = 400, resCut = 0;
};

struct Settings {
    int key = 9, scale = 1;  // A, minor (0 major, 1 minor, 2 chromatic)
    float tune = 1, mutate = 1, dirt = 0.5f, space = 1;
};

struct FaustChain;

class Engine {
public:
    Engine();
    ~Engine();
    void prepare(double sampleRate);
    int latency() const { return delay; }
    void setProfile(const Profile& p) { profile = p; }
    const Profile& getProfile() const { return profile; }
    Settings settings;

    void startLearn();
    bool finishLearn();  // false when too little voiced sound was heard

    void process(const float* in, float* outL, float* outR, int n);

    // State of the most recently emitted sample, for tests and metering.
    struct Frame { float level = -120, f0 = 0, bright = 0, sib = 0, close = 1, wide = 0, broken = 0, gain = 0; };
    Frame current;
    float lastTuned = 0;

private:
    static constexpr int kSize = 1 << 17, kMask = kSize - 1, kFrames = 1024, kBlock = 256;

    void analyseFrame();
    Frame frameAt(long long t) const;
    float tunedSample(long long t);
    void makeGrain();
    float ratioFor(const Frame&) const;

    double sr = 48000;
    int hop = 240, delay = 2400, centre = 1200, decim = 4;
    long long count = 0, frameCount = 0;
    Profile profile;

    std::vector<float> input, ola, norm, low;
    long long lowCount = 0;
    float lp1 = 0, lp2 = 0, acc = 0;
    int accN = 0;
    std::vector<Frame> frames;
    std::vector<float> semis;
    std::vector<float> scratch, re, im;
    static constexpr int kMarks = 64;
    std::vector<long long> marks;
    long long markCount = 1;
    double nextGrain = 0;
    float sBroken = 0, sWide = 0, sGain = 0, gainTarget = 0;

    bool learning = false;
    std::vector<float> lLevel, lF0, lBright, lSib;
    std::vector<double> voicedSpec, sibSpec;

    std::unique_ptr<FaustChain> chain;
    std::vector<float> bx, bc, bw, bb, bd;
};
