#include "PluginEditor.h"

static constexpr juce::Colour bg(0xff2a2438), panel(0xff352f44), accent(0xff5c5470), text(0xffdbd8e3);

XRSaturateAudioProcessorEditor::XRSaturateAudioProcessorEditor(XRSaturateAudioProcessor& p) : AudioProcessorEditor(p), processor(p)
{
    setSize(900, 560);
    drive.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    drive.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 90, 22);
    drive.setRange(0, 100, 0.1); drive.setValue(0); drive.setColour(juce::Slider::rotarySliderFillColourId, accent); drive.setColour(juce::Slider::textBoxTextColourId, text);
    drive.setComponentID("drive");
    drive.onValueChange = [this] { processor.state.getParameter("drive")->setValueNotifyingHost(processor.state.getParameterRange("drive").convertTo0to1((float) drive.getValue())); };
    addAndMakeVisible(drive);
    oversampling.addItemList({ "Off", "2x", "4x", "8x" }, 1); oversampling.setSelectedId(3);
    oversampling.onChange = [this] { processor.state.getParameter("oversampling")->setValueNotifyingHost((float) (oversampling.getSelectedId() - 1) / 3.f); };
    addAndMakeVisible(oversampling);
    style.setButtonText("TAPE  •  click to switch"); style.setColour(juce::TextButton::buttonColourId, panel); style.setColour(juce::TextButton::textColourOffId, text); style.onClick = [this] { const bool tube = processor.state.getRawParameterValue("style")->load() < 0.5f; processor.state.getParameter("style")->setValueNotifyingHost(tube ? 1.f : 0.f); style.setButtonText(tube ? "TUBE  •  click to switch" : "TAPE  •  click to switch"); }; addAndMakeVisible(style);
    latency.setColour(juce::Label::textColourId, text); latency.setJustificationType(juce::Justification::centredRight); addAndMakeVisible(latency);
    startTimerHz(30);
}
void XRSaturateAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(bg); g.setColour(text); g.setFont(24.f); g.drawText("XR SATURATE", 28, 20, 300, 30, juce::Justification::left);
    g.setFont(12.f); g.setColour(accent); g.drawText("MULTIBAND / NONLINEAR", 30, 49, 250, 18, juce::Justification::left);
    auto graph = getLocalBounds().withTrimmedTop(82).withTrimmedBottom(130).reduced(24); g.setColour(panel); g.fillRoundedRectangle(graph.toFloat(), 10.f);
    g.setColour(accent); g.drawHorizontalLine(graph.getBottom() - 30, (float)graph.getX(), (float)graph.getRight());
    juce::Path path; for (int i = 0; i < (int)spectrum.size(); ++i) { const float x = juce::jmap((float)i, 0.f, 95.f, (float)graph.getX(), (float)graph.getRight()); const float y = juce::jmap(spectrum[(size_t)i], 0.f, 1.f, (float)graph.getBottom() - 32.f, (float)graph.getY() + 25.f); if (i == 0) path.startNewSubPath(x, y); else path.lineTo(x, y); } g.setColour(text.withAlpha(0.7f)); g.strokePath(path, juce::PathStrokeType(2.f));
    for (int i = 0; i < crossoverCount; ++i) { const float x = xForFrequency(crossovers[(size_t)i]); g.setColour(accent); g.drawVerticalLine((int)x, (float)graph.getY(), (float)graph.getBottom()); g.setColour(text); g.fillEllipse(x - 5.f, (float)graph.getY() + 12.f, 10.f, 10.f); g.setFont(11.f); g.drawText(juce::String((int)crossovers[(size_t)i]) + " Hz", (int)x - 32, graph.getBottom() - 24, 64, 16, juce::Justification::centred);
    }
    g.setColour(text); g.setFont(11.f); g.drawText("20 Hz", graph.getX(), graph.getBottom() - 18, 50, 16, juce::Justification::left); g.drawText("20 kHz", graph.getRight() - 55, graph.getBottom() - 18, 55, 16, juce::Justification::right);
    g.setColour(text); g.setFont(12.f); g.drawText("OVERSAMPLING", 28, getHeight() - 91, 130, 18, juce::Justification::left); g.drawText("REAL LATENCY", 680, getHeight() - 91, 100, 18, juce::Justification::left);
}
void XRSaturateAudioProcessorEditor::resized() { drive.setBounds(350, getHeight() - 128, 200, 110); oversampling.setBounds(28, getHeight() - 65, 130, 28); style.setBounds(650, 25, 210, 32); latency.setBounds(780, getHeight() - 65, 90, 28); }
float XRSaturateAudioProcessorEditor::frequencyForX(float x) const { auto graph = getLocalBounds().withTrimmedTop(82).withTrimmedBottom(130).reduced(24); return 20.f * std::pow(1000.f, juce::jlimit(0.f, 1.f, (x - graph.getX()) / (float)graph.getWidth())); }
float XRSaturateAudioProcessorEditor::xForFrequency(float f) const { auto graph = getLocalBounds().withTrimmedTop(82).withTrimmedBottom(130).reduced(24); return graph.getX() + graph.getWidth() * std::log(f / 20.f) / std::log(1000.f); }
bool XRSaturateAudioProcessorEditor::mouseDown(const juce::MouseEvent& e)
{
    for (int i = 0; i < crossoverCount; ++i)
        if (std::abs(e.position.x - xForFrequency(crossovers[(size_t) i])) < 12)
        {
            dragging = i;
            return true;
        }

    auto graph = getLocalBounds().withTrimmedTop(82).withTrimmedBottom(130).reduced(24);
    if (graph.contains(e.getPosition()) && crossoverCount < 5)
    {
        const float frequency = frequencyForX((float) e.position.x);
        if (frequency > 20.f && frequency < 20000.f)
        {
            crossovers[(size_t) crossoverCount++] = frequency;
            std::sort(crossovers.begin(), crossovers.begin() + crossoverCount);
            repaint();
        }
        return true;
    }
    return false;
}
bool XRSaturateAudioProcessorEditor::mouseDrag(const juce::MouseEvent& e)
{
    if (dragging < 0)
        return false;
    const float f = frequencyForX((float) e.position.x);
    const float lo = dragging == 0 ? 20.f : crossovers[(size_t) dragging - 1] + 1.f;
    const float hi = dragging == crossoverCount - 1 ? 20000.f : crossovers[(size_t) dragging + 1] - 1.f;
    crossovers[(size_t) dragging] = juce::jlimit(lo, hi, f);
    repaint();
    return true;
}

void XRSaturateAudioProcessorEditor::mouseUp(const juce::MouseEvent&)
{
    dragging = -1;
}
void XRSaturateAudioProcessorEditor::timerCallback() { for (auto& v : spectrum) v = juce::jlimit(0.f, 1.f, v * 0.94f + juce::Random::getSystemRandom().nextFloat() * 0.08f); latency.setText(juce::String(processor.getLatencySeconds() * 1000.0, 2) + " ms", juce::dontSendNotification); repaint(); }
