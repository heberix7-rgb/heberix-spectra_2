#include "PluginProcessor.h"
#include "PluginEditor.h"
SpectraProcessor::SpectraProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)){}
void SpectraProcessor::prepareToPlay(double sr,int){sampleRate.store(sr);peakL=peakR=rmsL=rmsR=correlation=0;}
bool SpectraProcessor::isBusesLayoutSupported(const BusesLayout& b)const{auto x=b.getMainInputChannelSet();return (x==juce::AudioChannelSet::mono()||x==juce::AudioChannelSet::stereo())&&x==b.getMainOutputChannelSet();}
template<class T>void SpectraProcessor::process(juce::AudioBuffer<T>& b){
 const int n=b.getNumSamples(),nc=b.getNumChannels();if(n<=0||nc<1)return;
 stereo.store(nc==2,std::memory_order_relaxed);
 const auto* l=b.getReadPointer(0);const auto* r=b.getReadPointer(nc==2?1:0);
 double aa=0,bb=0,ab=0;float pl=0,pr=0;
 for(int i=0;i<n;++i){
  float x=std::isfinite(double(l[i]))?float(l[i]):0.f;
  float y=std::isfinite(double(r[i]))?float(r[i]):0.f;
  left.push(x);right.push(y);pl=std::max(pl,std::abs(x));pr=std::max(pr,std::abs(y));
  aa+=double(x)*x;bb+=double(y)*y;ab+=double(x)*y;
 }
 auto maxAtomic=[](std::atomic<float>& a,float v){auto old=a.load();while(v>old&&!a.compare_exchange_weak(old,v)){};};
 maxAtomic(peakL,pl);maxAtomic(peakR,pr);
 rmsL.store(float(std::sqrt(aa/n)));rmsR.store(float(std::sqrt(bb/n)));
 correlation.store(nc==2&&aa*bb>1e-24?float(std::clamp(ab/std::sqrt(aa*bb),-1.,1.)):0.f);
 // No writes to the audio buffer: bit-transparent passthrough.
}
void SpectraProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){process(b);}
void SpectraProcessor::processBlock(juce::AudioBuffer<double>& b,juce::MidiBuffer&){process(b);}
void SpectraProcessor::getStateInformation(juce::MemoryBlock& dest){juce::MemoryOutputStream s(dest,false);s.writeInt(2);}
void SpectraProcessor::setStateInformation(const void*,int){}
juce::AudioProcessorEditor* SpectraProcessor::createEditor(){return new SpectraEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new SpectraProcessor();}
