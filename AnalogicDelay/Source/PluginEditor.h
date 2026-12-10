#pragma once
#include "PluginProcessor.h"

class DelayEditor : public juce::AudioProcessorEditor {
public:
    explicit DelayEditor(DelayProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    struct Ctl { juce::Slider s; juce::Label l; std::unique_ptr<SA> a; };
    void add(Ctl& c, const char* id, const char* label, juce::Slider::SliderStyle style);
    DelayProcessor& proc;
    Ctl groove, feedback, mix, highcut, lowcut, flutterRate, flutterInt, lfoRate, lfoInt, smooth;
    juce::ComboBox note; std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> noteA;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DelayEditor)
};
