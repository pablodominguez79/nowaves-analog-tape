#include "PluginEditor.h"

NowavesAnalogTapeAudioProcessorEditor::NowavesAnalogTapeAudioProcessorEditor (NowavesAnalogTapeAudioProcessor& p)
    : AudioProcessorEditor (&p), tapeProcessor (p)
{
    setSize (760, 430);
    title.setText ("NOWAVES", juce::dontSendNotification);
    title.setFont (juce::Font ("Avenir Next", 30.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, juce::Colour (0xffe9dfc5));
    title.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (title);
    subtitle.setText ("ANALOG TAPE  /  TROPICAL RECORDING SYSTEM", juce::dontSendNotification);
    subtitle.setFont (juce::Font ("Avenir Next", 10.0f, juce::Font::plain));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffd27a42));
    subtitle.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (subtitle);

    juce::Slider* sliders[] = { &input, &drive, &tape, &bias, &mix, &output };
    const char* names[] = { "INPUT", "DRIVE", "TAPE", "BIAS", "MIX", "OUTPUT" };
    const char* ids[] = { "input", "drive", "tape", "bias", "mix", "output" };
    for (int i = 0; i < 6; ++i)
    {
        sliders[i]->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        sliders[i]->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
        sliders[i]->setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffd27a42));
        sliders[i]->setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff526d65));
        sliders[i]->setColour (juce::Slider::thumbColourId, juce::Colour (0xffeadfc6));
        sliders[i]->setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffeadfc6));
        sliders[i]->setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff203b36));
        addAndMakeVisible (*sliders[i]);
        labels[i].setText (names[i], juce::dontSendNotification);
        labels[i].setFont (juce::Font ("Avenir Next", 11.0f, juce::Font::bold));
        labels[i].setColour (juce::Label::textColourId, juce::Colour (0xffeadfc6));
        labels[i].setJustificationType (juce::Justification::centred);
        addAndMakeVisible (labels[i]);
        attachments[i].reset (new juce::AudioProcessorValueTreeState::SliderAttachment (tapeProcessor.parameters, ids[i], *sliders[i]));
    }
    startTimerHz (30);
}
void NowavesAnalogTapeAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff142d29));
    auto panel = getLocalBounds().toFloat().reduced (12.0f);
    g.setColour (juce::Colour (0xff382c22)); g.fillRoundedRectangle (panel, 12.0f);
    g.setColour (juce::Colour (0xffb78b58)); g.drawRoundedRectangle (panel, 12.0f, 2.0f);
    g.setColour (juce::Colour (0xff203b36)); g.fillRoundedRectangle (panel.reduced (8.0f), 8.0f);
    g.setColour (juce::Colour (0xffd27a42)); g.drawLine (28.0f, 94.0f, 732.0f, 94.0f, 1.0f);
    drawMeter (g, { 80.0f, 112.0f, 270.0f, 72.0f }, shownLevel[0], "LEFT");
    drawMeter (g, { 410.0f, 112.0f, 270.0f, 72.0f }, shownLevel[1], "RIGHT");
    g.setColour (juce::Colour (0xffb78b58));
    g.setFont (11.0f);
    g.drawFittedText (juce::String (juce::CharPointer_UTF8 ("STEREO TAPE PROCESSOR  \xe2\x80\xa2  1970s COASTAL STUDIO EDITION")), 20, 397, 720, 18, juce::Justification::centred, 1);
}
void NowavesAnalogTapeAudioProcessorEditor::drawMeter (juce::Graphics& g, juce::Rectangle<float> r, float level, const juce::String& name)
{
    g.setColour (juce::Colour (0xffe8ddc1)); g.fillRoundedRectangle (r, 7.0f);
    g.setColour (juce::Colour (0xff3d342a)); g.drawRoundedRectangle (r, 7.0f, 1.0f);
    g.setColour (juce::Colour (0xff3d342a)); g.setFont (juce::Font ("Avenir Next", 10.0f, juce::Font::bold));
    g.drawText (name, r.removeFromTop (17.0f), juce::Justification::centred);
    auto bar = r.reduced (12.0f, 10.0f);
    g.setColour (juce::Colour (0xffb8ad91)); g.fillRoundedRectangle (bar, 3.0f);
    bar.setWidth (bar.getWidth() * level);
    g.setColour (level > 0.92f ? juce::Colour (0xffb84b32) : juce::Colour (0xffc8793e));
    g.fillRoundedRectangle (bar, 3.0f);
}
void NowavesAnalogTapeAudioProcessorEditor::resized()
{
    title.setBounds (20, 18, 720, 42);
    subtitle.setBounds (20, 59, 720, 22);
    juce::Slider* sliders[] = { &input, &drive, &tape, &bias, &mix, &output };
    for (int i = 0; i < 6; ++i)
    {
        const int x = 34 + i * 118;
        labels[i].setBounds (x, 250, 104, 20);
        sliders[i]->setBounds (x, 270, 104, 112);
    }
}
void NowavesAnalogTapeAudioProcessorEditor::timerCallback()
{
    // Instant attack, gradual release.
    for (int ch = 0; ch < 2; ++ch)
        shownLevel[ch] = juce::jmax (tapeProcessor.getMeterLevel (ch), shownLevel[ch] * 0.85f);

    repaint();
}
