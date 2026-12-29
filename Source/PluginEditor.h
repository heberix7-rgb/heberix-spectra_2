#pragma once
#include "PluginProcessor.h"
#include <juce_dsp/juce_dsp.h>
class SpectraEditor final: public juce::AudioProcessorEditor, private juce::Timer {
public:
 explicit SpectraEditor(SpectraProcessor&);
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 void timerCallback() override;
 SpectraProcessor& proc;
 juce::dsp::FFT fft{12};
 std::array<float,4096> window{};
 std::array<float,8192> fftBuf{};
 std::array<float,2049> current{},held{};
 juce::TextButton hold{"HOLD"},peaks{"PEAK HOLD"},reset{"RESET"};
 juce::ComboBox decay;
 bool frozen=false,peakVisible=true;
 float fall=48.f;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectraEditor)
};
