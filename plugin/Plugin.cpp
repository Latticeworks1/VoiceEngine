#include <juce_audio_processors/juce_audio_processors.h>

#include "Engine.h"

namespace {
const char* const kProfile[] = {"floor", "quiet", "normal", "loud", "bright", "brightHi",
                                "f0Low", "f0High", "sibFreq", "resFreq", "resCut"};
float* fields(Profile& p, int i) {
    float* f[] = {&p.floor, &p.quiet, &p.normal, &p.loud, &p.bright, &p.brightHi,
                  &p.f0Low, &p.f0High, &p.sibFreq, &p.resFreq, &p.resCut};
    return f[i];
}

juce::AudioProcessorValueTreeState::ParameterLayout layout() {
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    auto knob = [&](const char* id, const char* name, float lo, float hi, float def) {
        l.add(std::make_unique<AudioParameterFloat>(ParameterID{id, 1}, name, NormalisableRange<float>(lo, hi), def));
    };
    l.add(std::make_unique<AudioParameterBool>(ParameterID{"learn", 1}, "Learn voice", false));
    l.add(std::make_unique<AudioParameterChoice>(ParameterID{"key", 1}, "Key",
          StringArray{"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}, 9));
    l.add(std::make_unique<AudioParameterChoice>(ParameterID{"scale", 1}, "Scale",
          StringArray{"Major", "Minor", "Chromatic"}, 1));
    knob("tune", "Tune", 0, 1, 1);
    knob("mutate", "Mutate", 0, 1.5f, 1);
    knob("dirt", "Dirt", 0.1f, 1, 0.5f);
    knob("space", "Space", 0, 1, 1);
    knob("output", "Output dB", -18, 18, 0);
    return l;
}
}  // namespace

class VoiceProcessor : public juce::AudioProcessor {
public:
    VoiceProcessor()
        : AudioProcessor(BusesProperties().withInput("In", juce::AudioChannelSet::stereo())
                                          .withOutput("Out", juce::AudioChannelSet::stereo())),
          state(*this, nullptr, "state", layout()) {}

    void prepareToPlay(double sr, int block) override {
        const juce::ScopedLock lock(getCallbackLock());
        const Profile keep = engine.getProfile();
        engine.prepare(sr);
        engine.setProfile(keep);
        mono.setSize(1, block);
        wasLearning = false;
        setLatencySamples(engine.latency());
    }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        const auto in = b.getMainInputChannelSet();
        return b.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
               && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
    }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override {
        juce::ScopedNoDenormals noDenormals;
        auto value = [&](const char* id) { return state.getRawParameterValue(id)->load(); };
        const bool learn = value("learn") > 0.5f;
        if (learn != wasLearning) {
            if (learn) { engine.startLearn(); status = 1; }
            else status = engine.finishLearn() ? 2 : 3;
            wasLearning = learn;
        }
        auto& s = engine.settings;
        s.key = (int) value("key");
        s.scale = (int) value("scale");
        s.tune = value("tune");
        s.mutate = value("mutate");
        s.dirt = value("dirt");
        s.space = value("space");

        const int channels = getMainBusNumInputChannels();
        const float gain = juce::Decibels::decibelsToGain(value("output"));
        const int total = buffer.getNumSamples(), capacity = mono.getNumSamples();
        for (int start = 0; start < total; start += capacity) {
            const int n = juce::jmin(capacity, total - start);
            mono.copyFrom(0, 0, buffer, 0, start, n);
            if (channels == 2) {
                mono.addFrom(0, 0, buffer, 1, start, n);
                mono.applyGain(0, 0, n, 0.5f);
            }
            engine.process(mono.getReadPointer(0), buffer.getWritePointer(0, start),
                           buffer.getWritePointer(1, start), n);
        }
        buffer.applyGain(gain);
    }

    void getStateInformation(juce::MemoryBlock& dest) override {
        auto tree = state.copyState();
        tree.setProperty("learn", false, nullptr);
        Profile p = engine.getProfile();
        for (int i = 0; i < 11; ++i) tree.setProperty(kProfile[i], *fields(p, i), nullptr);
        if (auto xml = tree.createXml()) copyXmlToBinary(*xml, dest);
    }
    void setStateInformation(const void* data, int size) override {
        auto xml = getXmlFromBinary(data, size);
        if (!xml) return;
        auto tree = juce::ValueTree::fromXml(*xml);
        Profile p;
        for (int i = 0; i < 11; ++i) *fields(p, i) = (float) tree.getProperty(kProfile[i], *fields(p, i));
        {
            const juce::ScopedLock lock(getCallbackLock());
            engine.setProfile(p);
        }
        state.replaceState(tree);
    }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "VoiceEngine"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    juce::AudioProcessorValueTreeState state;
    std::atomic<int> status{0};

private:
    Engine engine;
    juce::AudioBuffer<float> mono;
    bool wasLearning = false;
};

// Host-style parameter list with a line that reports calibration.
class VoiceEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit VoiceEditor(VoiceProcessor& p) : AudioProcessorEditor(p), processor(p), params(p) {
        addAndMakeVisible(label);
        addAndMakeVisible(params);
        label.setJustificationType(juce::Justification::centred);
        setSize(460, 360);
        timerCallback();
        startTimerHz(5);
    }
    void resized() override {
        auto r = getLocalBounds();
        label.setBounds(r.removeFromTop(48));
        params.setBounds(r);
    }
    void paint(juce::Graphics& g) override {
        g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    }

private:
    void timerCallback() override {
        static const char* text[] = {"Switch Learn voice on, play your calibration lines, switch it off",
                                     "Listening: quiet, normal, loud, then s and t sounds",
                                     "Voice learned", "Too little voice heard, try again"};
        label.setText(text[processor.status.load()], juce::dontSendNotification);
    }
    VoiceProcessor& processor;
    juce::Label label;
    juce::GenericAudioProcessorEditor params;
};

juce::AudioProcessorEditor* VoiceProcessor::createEditor() { return new VoiceEditor(*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VoiceProcessor(); }
