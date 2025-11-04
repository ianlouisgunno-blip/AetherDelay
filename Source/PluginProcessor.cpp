/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AetherDelayAudioProcessor::AetherDelayAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
    apvts(*this, nullptr, "Parameters", createParameters())
#endif
{
}

AetherDelayAudioProcessor::~AetherDelayAudioProcessor()
{
}

//Create parameters method
juce::AudioProcessorValueTreeState::ParameterLayout
AetherDelayAudioProcessor::createParameters()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Create Delay Time parameter (0 to 2 seconds, default 0.5)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayTime",    // ID - how you reference it in code
        "Delay Time",   // Name - what users see
        0.0f,           // Minimum value
        2.0f,           // Maximum value
        0.5f));         // Default value

    // Create Feedback parameter (0% to 95%, default 50%)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "feedback",
        "Feedback",
        0.0f,      // 0% feedback (no repeats)
        0.95f,     // 95% feedback (lots of repeats)
        0.5f));    // 50% default

    // Create Dry/Wet parameter (0% to 100%, default 50%)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "dryWet",
        "Dry/Wet",
        0.0f,      // 0% = all dry (original signal)
        1.0f,      // 100% = all wet (delayed signal)
        0.5f));    // 50/50 mix

    return { params.begin(), params.end() };
}

//==============================================================================
const juce::String AetherDelayAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AetherDelayAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool AetherDelayAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool AetherDelayAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double AetherDelayAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AetherDelayAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int AetherDelayAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AetherDelayAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String AetherDelayAudioProcessor::getProgramName (int index)
{
    return {};
}

void AetherDelayAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void AetherDelayAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    // 
    // Allocate delay buffers (2 seconds + safety margin)
    int bufferSize = static_cast<int>(sampleRate * 2.0) + samplesPerBlock;
    delayBufferLeft.resize(bufferSize, 0.0f);
    delayBufferRight.resize(bufferSize, 0.0f);
    writePosition = 0;
}

void AetherDelayAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AetherDelayAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void AetherDelayAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that didn't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // GET CURRENT PARAMETER VALUES
    auto delayTime = apvts.getRawParameterValue("delayTime")->load();
    auto feedback = apvts.getRawParameterValue("feedback")->load();
    auto dryWet = apvts.getRawParameterValue("dryWet")->load();

    // Convert delay time to samples
    int delaySamples = static_cast<int>(delayTime * getSampleRate());
    int bufferLength = static_cast<int>(delayBufferLeft.size());

    // PROCESS EACH SAMPLE
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        // Calculate read position (where to read delayed audio from)
        int readPos = writePosition - delaySamples;
        if (readPos < 0)
            readPos += bufferLength;  // Wrap around for circular buffer

        // PROCESS LEFT CHANNEL
        if (totalNumInputChannels > 0)
        {
            float drySignal = buffer.getSample(0, sample);        // Current input
            float delayedSignal = delayBufferLeft[readPos];       // Delayed audio

            // Write to delay buffer: input + feedback
            delayBufferLeft[writePosition] = drySignal + (delayedSignal * feedback);

            // Mix dry and wet signals
            float output = (drySignal * (1.0f - dryWet)) + (delayedSignal * dryWet);
            buffer.setSample(0, sample, output);
        }

        // PROCESS RIGHT CHANNEL
        if (totalNumInputChannels > 1)
        {
            float drySignal = buffer.getSample(1, sample);
            float delayedSignal = delayBufferRight[readPos];

            // Write to delay buffer: input + feedback
            delayBufferRight[writePosition] = drySignal + (delayedSignal * feedback);

            // Mix dry and wet signals
            float output = (drySignal * (1.0f - dryWet)) + (delayedSignal * dryWet);
            buffer.setSample(1, sample, output);
        }

        // Move write position forward (circular)
        writePosition++;
        if (writePosition >= bufferLength)
            writePosition = 0;  // Wrap back to start
    }
}

//==============================================================================
bool AetherDelayAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* AetherDelayAudioProcessor::createEditor()
{
    return new AetherDelayAudioProcessorEditor(*this);
}

//==============================================================================
void AetherDelayAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AetherDelayAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AetherDelayAudioProcessor();
}
