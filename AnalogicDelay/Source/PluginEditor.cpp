#include "PluginEditor.h"

void DelayEditor::add(Ctl& c, const char* id, const char* label, juce::Slider::SliderStyle style) {
    c.s.setSliderStyle(style);
    c.s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    c.s.setColour(juce::Slider::thumbColourId, juce::Colour(0xfffff3d6));
    c.s.setColour(juce::Slider::trackColourId, juce::Colour(0xff7a3b00));
    c.s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff7a3b00));
    c.s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::black);
    c.s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::white);
    c.l.setText(label, juce::dontSendNotification); c.l.setJustificationType(juce::Justification::centred);
    c.l.setColour(juce::Label::textColourId, juce::Colour(0xff3b1a00)); c.l.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    addAndMakeVisible(c.s); addAndMakeVisible(c.l);
    c.a = std::make_unique<SA>(proc.apvts, id, c.s);
}

DelayEditor::DelayEditor(DelayProcessor& p) : AudioProcessorEditor(&p), proc(p) {
    using S = juce::Slider;
    add(groove, "groove", "GROOVE", S::LinearHorizontal);
    add(feedback, "feedback", "FEEDB", S::LinearVertical);
    add(mix, "mix", "MIX", S::LinearVertical);
    add(highcut, "highcut", "HIGH CUT", S::LinearHorizontal);
    add(lowcut, "lowcut", "LOW CUT", S::LinearHorizontal);
    add(flutterRate, "flutterRate", "FLUTTER RATE", S::RotaryHorizontalVerticalDrag);
    add(flutterInt, "flutterInt", "FLUTTER INT", S::RotaryHorizontalVerticalDrag);
    add(smooth, "smooth", "SMOOTH", S::RotaryHorizontalVerticalDrag);
    add(lfoRate, "lfoRate", "LFO RATE", S::RotaryHorizontalVerticalDrag);
    add(lfoInt, "lfoInt", "LFO INT", S::RotaryHorizontalVerticalDrag);
    note.addItemList(juce::StringArray{ "1/4", "1/8 dotted", "1/8", "1/16" }, 1);
    addAndMakeVisible(note);
    noteA = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.apvts, "note", note);
    setSize(420, 520);
}

void DelayEditor::paint(juce::Graphics& g) {
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xffffa31a), 0, 0, juce::Colour(0xffe07800), 0, (float)getHeight(), false));
    g.fillAll();
    g.setColour(juce::Colour(0xff3b1a00)); g.setFont(juce::FontOptions(20.0f, juce::Font::bold));
    g.drawText("ANALOGIC DELAY  (remake)", 0, 4, getWidth(), 24, juce::Justification::centred);
    g.setFont(juce::FontOptions(12.0f)); g.drawText("NOTE (tempo sync)", 150, 160, 120, 16, juce::Justification::centred);
}

void DelayEditor::resized() {
    auto place = [](Ctl& c, juce::Rectangle<int> r) { c.l.setBounds(r.removeFromTop(16)); c.s.setBounds(r); };
    place(groove, { 100, 34, 220, 64 });
    place(feedback, { 14, 104, 80, 270 });
    place(mix, { 326, 104, 80, 270 });
    note.setBounds(150, 180, 120, 26);
    place(highcut, { 110, 230, 200, 64 });
    place(lowcut, { 110, 300, 200, 64 });
    const int y = 390, w = 80, h = 110;
    place(flutterRate, { 10, y, w, h });   place(flutterInt, { 92, y, w, h });
    place(smooth, { 170, y, w, h });
    place(lfoRate, { 248, y, w, h });      place(lfoInt, { 330, y, w, h });
}
