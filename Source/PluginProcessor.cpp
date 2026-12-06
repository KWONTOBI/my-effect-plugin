#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    const juce::String kInputGainId = "inputGain";
}

MyEffectPluginProcessor::MyEffectPluginProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    inputGain = dynamic_cast<juce::AudioParameterFloat*> (apvts.getParameter (kInputGainId));
}

juce::AudioProcessorValueTreeState::ParameterLayout MyEffectPluginProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { kInputGainId, 1 }, "Input Gain",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    return { params.begin(), params.end() };
}

void MyEffectPluginProcessor::prepareToPlay (double, int)
{
}

bool MyEffectPluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& mainOut = layouts.getMainOutputChannelSet();
    const auto& mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainIn == mainOut;
}

void MyEffectPluginProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (auto i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    const float gain = juce::Decibels::decibelsToGain (inputGain != nullptr ? inputGain->get() : 0.0f);
    buffer.applyGain (gain);
}

juce::AudioProcessorEditor* MyEffectPluginProcessor::createEditor()
{
    return new MyEffectPluginEditor (*this);
}

void MyEffectPluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MyEffectPluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

// 플러그인 생성 진입점 (JUCE 템플릿 규칙)
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MyEffectPluginProcessor();
}
