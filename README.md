# VoiceEngine

VoiceEngine is a VST3 vocal processor for rap that calibrates itself to a performer from a few spoken and rapped lines. It measures level, pitch range, brightness, sibilance and resonance, and then moves between a close voice, a wide tuned voice and a driven voice according to how each phrase is delivered. The chain includes pitch correction, parallel compression, de-essing, room reverb and ducked delay.

## Installation

Windows users can run `VoiceEngine-windows-setup.exe` from the [latest release](https://github.com/Latticeworks1/VoiceEngine/releases/latest). The file is unsigned, so SmartScreen may require "More info" followed by "Run anyway". On macOS, `VoiceEngine.vst3` from the zip belongs in `~/Library/Audio/Plug-Ins/VST3`, and `xattr -cr` on that bundle removes the download quarantine. Rescan plugins in the host afterwards (in FL Studio, Options, then Manage plugins, then Find installed plugins).

## Use

Place the plugin on the vocal track, switch on Learn voice, speak and rap a few lines at normal, quiet and loud levels, and switch it off. Set Key and Scale to match the beat. The plugin reports 50 ms of latency, so performers should monitor their direct signal while recording.

## Building

CMake 3.22 or later and a C++17 compiler are required. JUCE is downloaded during configuration. The Faust compiler is optional because the generated chain is committed in `plugin/generated`.

```bash
cmake -S plugin -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --config Release --target VoiceEngine_VST3
```

## License

The source is released under the MIT license. Binaries link JUCE under its AGPLv3 terms.
