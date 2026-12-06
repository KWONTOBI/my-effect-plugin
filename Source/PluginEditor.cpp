#include "PluginEditor.h"

MyEffectPluginEditor::MyEffectPluginEditor (MyEffectPluginProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p),
      inputGainAttachment (p.apvts, "inputGain", inputGainSlider)
{
    inputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible (inputGainSlider);

    inputGainLabel.setText ("Input Gain", juce::dontSendNotification);
    inputGainLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (inputGainLabel);

    setSize (320, 220);
}

void MyEffectPluginEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1b1d22));
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (18.0f));
    g.drawText ("My Effect Plugin", getLocalBounds().removeFromTop (40), juce::Justification::centred);
}

void MyEffectPluginEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (40);

    inputGainLabel.setBounds (area.removeFromTop (24));
    inputGainSlider.setBounds (area.reduced (30));
}
