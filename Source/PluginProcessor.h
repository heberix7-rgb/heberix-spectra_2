#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Analysis.h"
class SpectraProcessor final: public juce::AudioProcessor {
public:
 SpectraProcessor();
 void prepareToPlay(double,int) override;
 void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 void processBlock(juce::AudioBuffer<double>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override;
 bool hasEditor() const override {return true;}
 const juce::String getName() const override {return "HEBERIX SPECTRA";}
 bool acceptsMidi() const override {return false;}
 bool producesMidi() const override {return false;}
 double getTailLengthSeconds() const override {return 0;}
 int getNumPrograms() override {return 1;}
 int getCurrentProgram() override {return 0;}
 void setCurrentProgram(int) override {}
 const juce::String getProgramName(int) override {return "Default";}
 void changeProgramName(int,const juce::String&) override {}
 void getStateInformation(juce::MemoryBlock&) override;
 void setStateInformation(const void*,int) override;
 spectra::Ring<65536> left,right;
 std::atomic<double> sampleRate{44100};
 std::atomic<float> peakL{0},peakR{0},rmsL{0},rmsR{0},correlation{0};
 std::atomic<bool> stereo{true};
private:
 template<class T> void process(juce::AudioBuffer<T>&);
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectraProcessor)
};
