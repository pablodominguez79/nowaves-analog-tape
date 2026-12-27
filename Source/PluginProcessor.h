#pragma once
#include <JuceHeader.h>
#include "DSP/Saturation.h"

class NowavesAnalogTapeAudioProcessor : public juce::AudioProcessor
{
public:
    NowavesAnalogTapeAudioProcessor();
    ~NowavesAnalogTapeAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "NOWAVES ANALOG TAPE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    float getMeterLevel (int channel) const noexcept;

private:
    std::atomic<float> meterL { 0.0f }, meterR { 0.0f };
    NowavesSaturation saturation[2];
    juce::SmoothedValue<float> smoothed[6];
    std::atomic<float>* values[6] {};
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NowavesAnalogTapeAudioProcessor)
};
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
