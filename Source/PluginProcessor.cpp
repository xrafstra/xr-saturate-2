#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout XRSaturateAudioProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<juce::AudioParameterFloat>("drive", "Drive", juce::NormalisableRange<float>(0.f, 100.f), 0.f, "%"));
    p.add(std::make_unique<juce::AudioParameterChoice>("style", "Style", juce::StringArray { "Tape", "Tube" }, 0));
    p.add(std::make_unique<juce::AudioParameterChoice>("oversampling", "Oversampling", juce::StringArray { "Off", "2x", "4x", "8x" }, 2));
    p.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", 0.f, 1.f, 1.f));
    for (int i = 0; i < 5; ++i)
        p.add(std::make_unique<juce::AudioParameterFloat>("cross" + juce::String(i), "Crossover " + juce::String(i), juce::NormalisableRange<float>(20.f, 20000.f, 0.01f, 0.35f), 20.f));
    return p;
}

XRSaturateAudioProcessor::XRSaturateAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)), state(*this, nullptr, "PARAMETERS", createLayout())
{}

void XRSaturateAudioProcessor::prepareToPlay(double sr, int block)
{
    currentSampleRate = sr;
    updateOversampling();
    oversampling->initProcessing(static_cast<size_t>(block));
}
void XRSaturateAudioProcessor::releaseResources() {}
bool XRSaturateAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const { return l.getMainInputChannelSet() == juce::AudioChannelSet::stereo() && l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }

void XRSaturateAudioProcessor::updateOversampling()
{
    const int choice = juce::jlimit(0, 3, juce::roundToInt(state.getRawParameterValue("oversampling")->load() * 3.0f));
    const size_t factor = choice == 0 ? 1 : static_cast<size_t>(1u << choice);
    oversampling = std::make_unique<juce::dsp::Oversampling<float>>(2, factor == 1 ? 0 : static_cast<size_t>(choice), juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
    latencySamples = factor == 1 ? 0 : static_cast<int>(oversampling->getLatencyInSamples());
}

void XRSaturateAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midi);
    const float drive = state.getRawParameterValue("drive")->load() / 100.f;
    const int style = static_cast<int>(state.getRawParameterValue("style")->load());
    const float mix = state.getRawParameterValue("mix")->load();
    const int selectedOversampling = juce::jlimit(0, 3, juce::roundToInt(state.getRawParameterValue("oversampling")->load() * 3.0f));
    const int activeOversampling = oversampling != nullptr && oversampling->getOversamplingFactor() > 1
        ? juce::roundToInt(std::log2((double) oversampling->getOversamplingFactor())) : 0;
    if (selectedOversampling != activeOversampling)
        updateOversampling();
    auto shaper = [drive, style](float x)
    {
        const float amount = 1.f + drive * 18.f;
        return style == 0 ? std::tanh(x * amount) / std::tanh(amount)
                          : (2.f / juce::MathConstants<float>::pi) * std::atan(x * amount);
    };

    auto processBlockAtRate = [&shaper, mix](juce::dsp::AudioBlock<float> audio)
    {
        for (size_t ch = 0; ch < audio.getNumChannels(); ++ch)
            for (size_t i = 0; i < audio.getNumSamples(); ++i)
            {
                const float dry = audio.getSample(ch, i);
                audio.setSample(ch, i, dry + mix * (shaper(dry) - dry));
            }
    };

    juce::dsp::AudioBlock<float> audio(buffer);
    if (oversampling != nullptr && oversampling->getOversamplingFactor() > 1)
    {
        auto upsampled = oversampling->processSamplesUp(audio);
        processBlockAtRate(upsampled);
        oversampling->processSamplesDown(audio);
    }
    else
    {
        processBlockAtRate(audio);
    }
}

void XRSaturateAudioProcessor::getStateInformation(juce::MemoryBlock& dest) { juce::MemoryOutputStream out(dest, false); state.state.writeToStream(out); }
void XRSaturateAudioProcessor::setStateInformation(const void* data, int size) { if (auto tree = juce::ValueTree::readFromData(data, static_cast<size_t>(size)); tree.isValid()) state.replaceState(tree); }
juce::AudioProcessorEditor* XRSaturateAudioProcessor::createEditor() { return new XRSaturateAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new XRSaturateAudioProcessor(); }
