cmake_minimum_required(VERSION 3.22)
project(AetherDelay VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(/home/rhumba/Documents/Projects/Plugins/JUCE JUCE) # importing JUCE from my local machine, you can change this to your own path

add_compile_definitions(JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1) # This is a hack to ignore the warning about mismatched parameter IDs in VST3 plugins. You can remove this if you want to see the warning.

juce_add_plugin(AetherDelay # Defining some garbage
    COMPANY_NAME "name"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    JUCE_VST3_CAN_REPLACE_VST2 FALSE
    LV2URI "urn:aether-delay:v1" #I have no clue what this is don't ask me
    PRODUCT_NAME "Aether Delay"
    FORMATS Standalone VST3 LV2# Formats built
)

target_sources(AetherDelay PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_link_libraries(AetherDelay # Pulling libraries from JUCE modules
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_devices
        juce::juce_audio_basics
        juce::juce_audio_processors
        juce::juce_core
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_audio_plugin_client
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

juce_generate_juce_header(AetherDelay)