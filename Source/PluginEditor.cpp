#include "PluginEditor.h"
#include <cmath>
SpectraEditor::SpectraEditor(SpectraProcessor& p):AudioProcessorEditor(&p),proc(p){
 setSize(1150,720);
 for(auto* b:{&hold,&peaks,&reset})addAndMakeVisible(*b);
 hold.onClick=[this]{frozen=!frozen;hold.setToggleState(frozen,juce::dontSendNotification);};
 peaks.onClick=[this]{peakVisible=!peakVisible;peaks.setToggleState(peakVisible,juce::dontSendNotification);repaint();};
 peaks.setToggleState(true,juce::dontSendNotification);
 reset.onClick=[this]{current.fill(-100.f);held.fill(-100.f);proc.peakL=0;proc.peakR=0;};
 addAndMakeVisible(decay);
 decay.addItem("FAST 96 dB/s",1);decay.addItem("MEDIUM 48 dB/s",2);decay.addItem("SLOW 18 dB/s",3);
 decay.setSelectedId(2);decay.onChange=[this]{fall=decay.getSelectedId()==1?96.f:decay.getSelectedId()==3?18.f:48.f;};
 current.fill(-100.f);held.fill(-100.f);startTimerHz(30);
}
void SpectraEditor::resized(){auto row=getLocalBounds().removeFromTop(70);decay.setBounds(row.removeFromRight(185).reduced(8));reset.setBounds(row.removeFromRight(100).reduced(8));peaks.setBounds(row.removeFromRight(130).reduced(8));hold.setBounds(row.removeFromRight(100).reduced(8));}
void SpectraEditor::timerCallback(){
 if(frozen)return;
 std::array<float,4096> incoming{};
 const size_t n=proc.left.pop(incoming.data(),incoming.size());
 if(n){
  std::move(window.begin()+n,window.end(),window.begin());
  std::copy_n(incoming.begin(),n,window.end()-n);
 }
 // Recompute even when no new samples; explicit silence allows the display to fall.
 fftBuf.fill(0.f);
 for(int i=0;i<4096;++i){float w=0.5f-0.5f*std::cos(juce::MathConstants<float>::twoPi*i/4095.f);fftBuf[(size_t)i]=window[(size_t)i]*w;}
 fft.performFrequencyOnlyForwardTransform(fftBuf.data());
 for(int k=0;k<=2048;++k){
  float mag=fftBuf[(size_t)k]/1023.75f;
  float d=juce::Decibels::gainToDecibels(mag,-100.f);
  current[(size_t)k]=spectra::approach(current[(size_t)k],d,1.f/30.f,fall);
  held[(size_t)k]=spectra::approach(held[(size_t)k],d,1.f/30.f,12.f);
 }
 repaint();
}
void SpectraEditor::paint(juce::Graphics& g){
 g.fillAll(juce::Colour(0xff14191d));
 g.setColour(juce::Colour(0xff273137));g.fillRect(0,0,getWidth(),70);
 g.setColour(juce::Colours::white);g.setFont(28);g.drawText("HEBERIX SPECTRA",20,8,460,36,juce::Justification::centredLeft);
 g.setColour(juce::Colour(0xffa8bdc0));g.setFont(13);g.drawText("v0.2  |  FFT 4096  |  Live spectrum",22,44,420,18,juce::Justification::centredLeft);
 auto plot=juce::Rectangle<float>(25.f,100.f,float(getWidth()-165),float(getHeight()-225));
 g.setColour(juce::Colour(0xff0b1013));g.fillRoundedRectangle(plot,5);
 g.setColour(juce::Colour(0xff29383e));
 for(int d=-90;d<=0;d+=10){float y=plot.getY()+(-float(d)/90.f)*plot.getHeight();g.drawHorizontalLine(int(y),plot.getX(),plot.getRight());}
 for(float f:{20.f,40.f,60.f,100.f,200.f,400.f,1000.f,2000.f,4000.f,10000.f,20000.f}){
  float x=plot.getX()+plot.getWidth()*std::log(f/20.f)/std::log(1000.f);
  g.drawVerticalLine(int(x),plot.getY(),plot.getBottom());
  g.setColour(juce::Colour(0xffaab5b8));g.setFont(11);g.drawText(f>=1000?juce::String(int(f/1000))+"k":juce::String(int(f)),int(x)-16,int(plot.getBottom())+4,36,20,juce::Justification::centred);
  g.setColour(juce::Colour(0xff29383e));
 }
 auto makePath=[&](const std::array<float,2049>& values){juce::Path path;path.startNewSubPath(plot.getX(),plot.getBottom());double sr=std::max(1.,proc.sampleRate.load());for(int px=0;px<int(plot.getWidth());++px){float f=20.f*std::pow(1000.f,float(px)/plot.getWidth());int bin=juce::jlimit(0,2048,int(std::round(f*4096./sr)));float db=juce::jlimit(-90.f,0.f,values[(size_t)bin]);float y=plot.getY()-db/90.f*plot.getHeight();path.lineTo(plot.getX()+float(px),y);}path.lineTo(plot.getRight(),plot.getBottom());path.closeSubPath();return path;};
 auto path=makePath(current);
 g.setColour(juce::Colour(0x99618c12));g.fillPath(path);
 g.setColour(juce::Colour(0xffa0d529));g.strokePath(path,juce::PathStrokeType(1.4f));
 if(peakVisible){g.setColour(juce::Colour(0xffdfb75a));g.strokePath(makePath(held),juce::PathStrokeType(1.f));}
 auto meters=juce::Rectangle<float>(float(getWidth()-112),100.f,80.f,plot.getHeight());
 g.setColour(juce::Colour(0xff293238));g.fillRoundedRectangle(meters,5);
 auto bar=[&](float val,float x){float d=juce::Decibels::gainToDecibels(val,-60.f);float fraction=juce::jlimit(0.f,1.f,(d+60.f)/66.f);g.setColour(juce::Colour(0xff9ccc20));g.fillRect(juce::Rectangle<float>(x,meters.getBottom()-10-(meters.getHeight()-20)*fraction,22,(meters.getHeight()-20)*fraction));};
 bar(proc.rmsL.load(),meters.getX()+12);bar(proc.rmsR.load(),meters.getX()+46);
 g.setColour(juce::Colours::white);g.setFont(13);g.drawText("L",int(meters.getX()+12),int(meters.getBottom()+2),22,20,juce::Justification::centred);g.drawText("R",int(meters.getX()+46),int(meters.getBottom()+2),22,20,juce::Justification::centred);
 auto stats=juce::Rectangle<int>(25,getHeight()-85,getWidth()-50,65);
 g.setColour(juce::Colour(0xff273137));g.fillRoundedRectangle(stats.toFloat(),6);
 g.setColour(juce::Colours::white);g.setFont(15);
 g.drawText("RMS L: "+juce::String(juce::Decibels::gainToDecibels(proc.rmsL.load(),-100.f),1)+" dBFS",stats.getX()+12,stats.getY()+12,235,38,juce::Justification::centredLeft);
 g.drawText("RMS R: "+juce::String(juce::Decibels::gainToDecibels(proc.rmsR.load(),-100.f),1)+" dBFS",stats.getX()+250,stats.getY()+12,235,38,juce::Justification::centredLeft);
 g.drawText(proc.stereo.load()?"Correlation: "+juce::String(proc.correlation.load(),2):"Correlation: MONO",stats.getX()+510,stats.getY()+12,300,38,juce::Justification::centredLeft);
}
