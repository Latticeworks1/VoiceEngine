// Loads the built VST3 as a DAW would and pushes audio through it.
#include <juce_audio_processors/juce_audio_processors.h>

#include <cstdio>

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    juce::ScopedJuceInitialiser_GUI init;
    juce::VST3PluginFormat format;
    juce::OwnedArray<juce::PluginDescription> found;
    format.findAllTypesForFile(found, argv[1]);
    if (found.isEmpty()) { std::puts("FAIL no plugin found"); return 1; }
    juce::String error;
    auto plugin = format.createInstanceFromDescription(*found[0], 48000, 512, error);
    if (!plugin) { std::printf("FAIL %s\n", error.toRawUTF8()); return 1; }
    plugin->prepareToPlay(48000, 512);

    juce::AudioBuffer<float> buffer(2, 512);
    juce::MidiBuffer midi;
    double energy = 0, peak = 0;
    for (int b = 0, t = 0; b < 200; ++b) {
        for (int i = 0; i < 512; ++i, ++t)
            for (int c = 0; c < 2; ++c) buffer.setSample(c, i, 0.1f * std::sin(2 * juce::MathConstants<float>::pi * 220 * t / 48000));
        plugin->processBlock(buffer, midi);
        energy += buffer.getRMSLevel(0, 0, 512);
        peak = juce::jmax(peak, (double) buffer.getMagnitude(0, 512));
    }
    juce::MemoryBlock saved;
    plugin->getStateInformation(saved);
    std::printf("name %s, latency %d samples, mean block rms %.4f, peak %.3f, state %d bytes\n",
                plugin->getName().toRawUTF8(), plugin->getLatencySamples(), energy / 200, peak, (int) saved.getSize());
    const bool ok = plugin->getLatencySamples() == 2400 && energy > 0.1 && peak < 2 && saved.getSize() > 100;
    std::puts(ok ? "pass VST3 loads and processes" : "FAIL");
    return ok ? 0 : 1;
}
