#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AetherDelayAudioProcessorEditor::AetherDelayAudioProcessorEditor (AetherDelayAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // ------------------------
    // Delay Time Knob
    // ------------------------
    delayTimeKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    delayTimeKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    delayTimeKnob.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                                      juce::MathConstants<float>::pi * 2.75f, true);
    delayTimeKnob.setSkewFactorFromMidPoint(0.5f); // center around default
    delayTimeKnob.setVelocityBasedMode(true);
    addAndMakeVisible(delayTimeKnob);

    // Label
    delayLabel.setText("Delay", juce::dontSendNotification);
    delayLabel.setJustificationType(juce::Justification::centred);
    delayLabel.attachToComponent(&delayTimeKnob, false);
    addAndMakeVisible(delayLabel);

    // Attachment
    delayTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "delayTime", delayTimeKnob);

    // ------------------------
    // Feedback Knob
    // ------------------------
    feedbackKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    feedbackKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    feedbackKnob.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                                     juce::MathConstants<float>::pi * 2.75f, true);
    feedbackKnob.setSkewFactorFromMidPoint(0.5f);
    feedbackKnob.setVelocityBasedMode(true);
    addAndMakeVisible(feedbackKnob);

    // Label
    feedbackLabel.setText("Feedback", juce::dontSendNotification);
    feedbackLabel.setJustificationType(juce::Justification::centred);
    feedbackLabel.attachToComponent(&feedbackKnob, false);
    addAndMakeVisible(feedbackLabel);

    // Attachment
    feedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "feedback", feedbackKnob);

    // ------------------------
    // Dry/Wet Knob
    // ------------------------
    dryWetKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    dryWetKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    dryWetKnob.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                                   juce::MathConstants<float>::pi * 2.75f, true);
    dryWetKnob.setSkewFactorFromMidPoint(0.5f);
    dryWetKnob.setVelocityBasedMode(true);
    addAndMakeVisible(dryWetKnob);

    // Label
    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    mixLabel.attachToComponent(&dryWetKnob, false);
    addAndMakeVisible(mixLabel);

    // Attachment
    dryWetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "dryWet", dryWetKnob);

    setSize (400, 200);
}

AetherDelayAudioProcessorEditor::~AetherDelayAudioProcessorEditor() {}

void AetherDelayAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Background
    g.fillAll(juce::Colours::black);

    // Title
    g.setColour(juce::Colours::white);
    g.setFont(24.0f);
    g.drawFittedText("Aether Delay", getLocalBounds(), juce::Justification::centredTop, 1);
}

void AetherDelayAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    int knobWidth = 100;
    int knobHeight = 100;

    delayTimeKnob.setBounds(20, 60, knobWidth, knobHeight);
    feedbackKnob.setBounds(140, 60, knobWidth, knobHeight);
    dryWetKnob.setBounds(260, 60, knobWidth, knobHeight);
}
