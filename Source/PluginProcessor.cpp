#include "PluginProcessor.h"
#include "PluginEditor.h"

static const char* const parameterIds[] = { "input", "drive", "tape", "bias", "mix", "output" };

static juce::AudioProcessorValueTreeState::ParameterLayout makeParameters()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back (std::make_unique<juce::AudioParameterFloat>("input", "INPUT", -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("drive", "DRIVE", 0.0f, 1.0f, 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("tape", "TAPE", 0.0f, 1.0f, 0.45f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("bias", "BIAS", -1.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("mix", "MIX", 0.0f, 1.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("output", "OUTPUT", -18.0f, 18.0f, 0.0f));
    return { p.begin(), p.end() };
}

NowavesAnalogTapeAudioProcessor::NowavesAnalogTapeAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", makeParameters())
{
    for (int i = 0; i < 6; ++i)
        values[i] = parameters.getRawParameterValue (parameterIds[i]);
}

void NowavesAnalogTapeAudioProcessor::prepareToPlay (double sampleRate, int)
{
    for (auto& s : saturation)
        s.prepare (sampleRate);

    for (int i = 0; i < 6; ++i)
    {
        smoothed[i].reset (sampleRate, 0.02);
        smoothed[i].setCurrentAndTargetValue (values[i]->load());
    }
}

bool NowavesAnalogTapeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}
void NowavesAnalogTapeAudioProcessor::releaseResources() {}

void NowavesAnalogTapeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (2, buffer.getNumChannels());
    const int samples = buffer.getNumSamples();
    float peaks[2] = { 0.0f, 0.0f };

    for (int i = 0; i < 6; ++i)
        smoothed[i].setTargetValue (values[i]->load());

    for (int i = 0; i < samples; ++i)
    {
        const float inputGain  = juce::Decibels::decibelsToGain (smoothed[0].getNextValue());
        const float drive      = smoothed[1].getNextValue();
        const float tape       = smoothed[2].getNextValue();
        const float bias       = smoothed[3].getNextValue();
        const float mix        = smoothed[4].getNextValue();
        const float outputGain = juce::Decibels::decibelsToGain (smoothed[5].getNextValue());

        for (int ch = 0; ch < channels; ++ch)
        {
            auto* data = buffer.getWritePointer (ch);
            const float dry = data[i];
            const float wet = saturation[ch].process (dry * inputGain, drive, tape, bias);
            data[i] = (dry * (1.0f - mix) + wet * mix) * outputGain;
            peaks[ch] = juce::jmax (peaks[ch], std::abs (data[i]));
        }
    }
    meterL.store (peaks[0]);
    meterR.store (channels > 1 ? peaks[1] : peaks[0]);
}

float NowavesAnalogTapeAudioProcessor::getMeterLevel (int ch) const noexcept
{
    return juce::jlimit (0.0f, 1.0f, ch == 0 ? meterL.load() : meterR.load());
}

juce::AudioProcessorEditor* NowavesAnalogTapeAudioProcessor::createEditor()
{
    return new NowavesAnalogTapeAudioProcessorEditor (*this);
}
void NowavesAnalogTapeAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}
void NowavesAnalogTapeAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NowavesAnalogTapeAudioProcessor();
}
