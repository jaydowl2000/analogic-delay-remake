#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout DelayProcessor::layout() {
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    auto f = [&](const char* id, const char* name, float def) {
        l.add(std::make_unique<AudioParameterFloat>(ParameterID{ id, 1 }, name, NormalisableRange<float>(0.0f, 100.0f, 0.01f), def)); };
    f("groove", "Groove", 50); f("feedback", "Feedback", 36); f("mix", "Mix", 70);
    f("highcut", "High Cut", 80); f("lowcut", "Low Cut", 15);
    f("flutterRate", "Flutter Rate", 50); f("flutterInt", "Flutter Intensity", 10);
    f("lfoRate", "LFO Rate", 30); f("lfoInt", "LFO Intensity", 10); f("smooth", "Smooth", 30);
    l.add(std::make_unique<AudioParameterChoice>(ParameterID{ "note", 1 }, "Note", StringArray{ "1/4", "1/8 dotted", "1/8", "1/16" }, 0));
    return l;
}

DelayProcessor::DelayProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", layout()) {}

void DelayProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    juce::ScopedNoDenormals nd;
    if (b.getNumChannels() < 2) return;
    TapeDelay::Params p;
    auto v = [&](const char* id) { return apvts.getRawParameterValue(id)->load(); };
    p.groove = v("groove"); p.feedback = v("feedback"); p.mix = v("mix"); p.highCut = v("highcut"); p.lowCut = v("lowcut");
    p.flutterRate = v("flutterRate"); p.flutterInt = v("flutterInt"); p.lfoRate = v("lfoRate"); p.lfoInt = v("lfoInt"); p.smooth = v("smooth");
    p.note = (int)v("note");
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition()) if (auto bpm = pos->getBpm()) p.bpm = *bpm;
    dsp.process(b.getWritePointer(0), b.getWritePointer(1), b.getNumSamples(), p);
}

juce::AudioProcessorEditor* DelayProcessor::createEditor() { return new DelayEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DelayProcessor(); }
