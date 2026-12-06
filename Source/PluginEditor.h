#pragma once

#include "PluginProcessor.h"

class MyEffectPluginEditor : public juce::AudioProcessorEditor
{
public:
    explicit MyEffectPluginEditor (MyEffectPluginProcessor&);
    ~MyEffectPluginEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MyEffectPluginProcessor& processorRef;

    juce::Slider inputGainSlider;
    juce::Label inputGainLabel;
    juce::AudioProcessorValueTreeState::SliderAttachment inputGainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyEffectPluginEditor)
};
