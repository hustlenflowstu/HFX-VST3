#pragma once
#include <JuceHeader.h>

namespace HFXColours
{
    // HFX Dark Industrial design tokens.
    static const juce::Colour bg          { 0xff09090b };
    static const juce::Colour panel       { 0xff121216 };
    static const juce::Colour panel2      { 0xff19191f };
    static const juce::Colour panelRaised { 0xff202027 };
    static const juce::Colour grid        { 0xff292930 };
    static const juce::Colour orange      { 0xffff6b00 };
    static const juce::Colour orangeHot   { 0xffff8a24 };
    static const juce::Colour white       { 0xfff4f4f5 };
    static const juce::Colour muted       { 0xff85858f };
    static const juce::Colour dim         { 0xff55555f };
}

class HFXLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    HFXLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override;
    void drawComboBox(juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
};
