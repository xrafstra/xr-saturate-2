#pragma once
#include <JuceHeader.h>

class XRSaturateAudioProcessor : public juce::AudioProcessor
{
public:
    XRSaturateAudioProcessor();
    ~XRSaturateAudioProcessor() override = default;
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "XR Saturate"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState state;
    double getLatencySeconds() const { return latencySamples / currentSampleRate; }
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void updateOversampling();
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    double currentSampleRate = 44100.0;
    int latencySamples = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(XRSaturateAudioProcessor)
};
