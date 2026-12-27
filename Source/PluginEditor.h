#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class NowavesAnalogTapeAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit NowavesAnalogTapeAudioProcessorEditor (NowavesAnalogTapeAudioProcessor&);
    ~NowavesAnalogTapeAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    void drawMeter (juce::Graphics&, juce::Rectangle<float>, float, const juce::String&);
    NowavesAnalogTapeAudioProcessor& tapeProcessor;
    float shownLevel[2] { 0.0f, 0.0f };
    juce::Slider input, drive, tape, bias, mix, output;
    juce::Label title, subtitle;
    juce::Label labels[6];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachments[6];
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NowavesAnalogTapeAudioProcessorEditor)
};
