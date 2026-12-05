#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class XRSaturateAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit XRSaturateAudioProcessorEditor(XRSaturateAudioProcessor&);
    ~XRSaturateAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
    bool mouseDown(const juce::MouseEvent&) override;
    bool mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
private:
    void timerCallback() override;
    float frequencyForX(float x) const;
    float xForFrequency(float f) const;
    XRSaturateAudioProcessor& processor;
    juce::Slider drive;
    juce::ComboBox oversampling;
    juce::Label latency;
    juce::TextButton style;
    std::array<float, 5> crossovers { 120.f, 560.f, 2400.f, 7000.f, 14000.f };
    int crossoverCount = 2;
    int dragging = -1;
    std::array<float, 96> spectrum {};
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(XRSaturateAudioProcessorEditor)
};
