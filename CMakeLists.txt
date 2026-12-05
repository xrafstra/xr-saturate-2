cmake_minimum_required(VERSION 3.22)
project(XRSaturate VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(XRSaturate
    COMPANY_NAME "XR Audio"
    BUNDLE_ID com.xraudio.xrsaturate
    PLUGIN_MANUFACTURER_CODE XrAu
    PLUGIN_CODE XrSt
    FORMATS VST3 Standalone
    PRODUCT_NAME "XR Saturate"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

target_sources(XRSaturate PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_features(XRSaturate PRIVATE cxx_std_17)
target_compile_definitions(XRSaturate PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(XRSaturate PRIVATE juce::juce_audio_utils juce::juce_dsp)

if (MSVC)
  target_compile_options(XRSaturate PRIVATE /W4)
else()
  target_compile_options(XRSaturate PRIVATE -Wall -Wextra -Wpedantic)
endif()
