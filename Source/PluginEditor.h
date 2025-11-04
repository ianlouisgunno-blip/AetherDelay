#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class AetherDelayAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    AetherDelayAudioProcessorEditor (AetherDelayAudioProcessor&);
    ~AetherDelayAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    AetherDelayAudioProcessor& audioProcessor;

    // Knobs
    juce::Slider delayTimeKnob;
    juce::Slider feedbackKnob;
    juce::Slider dryWetKnob;

    // Labels
    juce::Label delayLabel;
    juce::Label feedbackLabel;
    juce::Label mixLabel;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> feedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dryWetAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AetherDelayAudioProcessorEditor)
};
