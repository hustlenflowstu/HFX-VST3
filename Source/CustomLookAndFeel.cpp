#include "CustomLookAndFeel.h"

HFXLookAndFeel::HFXLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, HFXColours::white);
    setColour(juce::Slider::textBoxBackgroundColourId, HFXColours::panel2);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::ComboBox::textColourId, HFXColours::white);
    setColour(juce::ComboBox::backgroundColourId, HFXColours::panel2);
    setColour(juce::ComboBox::outlineColourId, HFXColours::grid);
    setColour(juce::Label::textColourId, HFXColours::white);
}

void HFXLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                      float pos, float start, float end, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h).reduced(7.0f);
    const float diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    auto dial = bounds.withSizeKeepingCentre(diameter, diameter);
    const auto centre = dial.getCentre();
    const float radius = diameter * 0.5f;
    const float angle = start + pos * (end - start);

    // Retain the original knob footprint while refining depth, contrast and position feedback.
    g.setColour(juce::Colours::black.withAlpha(0.58f));
    g.fillEllipse(dial.translated(0.0f, 3.0f));
    g.setColour(juce::Colour(0xff1b1b20));
    g.fillEllipse(dial);
    g.setColour(juce::Colour(0xff303038));
    g.fillEllipse(dial.reduced(3.0f));
    g.setColour(juce::Colour(0xff08080a));
    g.drawEllipse(dial.reduced(3.0f), 1.1f);

    juce::Path track;
    track.addCentredArc(centre.x, centre.y, radius - 7.0f, radius - 7.0f, 0.0f, start, end, true);
    g.setColour(juce::Colour(0xff414149));
    g.strokePath(track, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path active;
    active.addCentredArc(centre.x, centre.y, radius - 7.0f, radius - 7.0f, 0.0f, start, angle, true);
    g.setColour(HFXColours::orange.withAlpha(0.12f));
    g.strokePath(active, juce::PathStrokeType(9.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(HFXColours::orange);
    g.strokePath(active, juce::PathStrokeType(2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Fine end markers improve readability without changing knob dimensions or behaviour.
    for (int i = 0; i <= 10; ++i)
    {
        const float a = start + (end - start) * (float)i / 10.0f;
        const float inner = radius - 2.0f;
        const float outer = radius + (i % 5 == 0 ? 1.0f : -1.0f);
        const juce::Point<float> p1(centre.x + std::sin(a) * inner, centre.y - std::cos(a) * inner);
        const juce::Point<float> p2(centre.x + std::sin(a) * outer, centre.y - std::cos(a) * outer);
        g.setColour(juce::Colour(0xff777780).withAlpha(i % 5 == 0 ? 0.75f : 0.35f));
        g.drawLine(juce::Line<float>(p1, p2), i % 5 == 0 ? 1.1f : 0.7f);
    }

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.35f, -radius * 0.66f, 2.7f, radius * 0.23f, 1.0f);
    g.setColour(HFXColours::orange);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));
    g.setColour(juce::Colour(0xff111115));
    g.fillEllipse(centre.x - radius * 0.43f, centre.y - radius * 0.43f,
                  radius * 0.86f, radius * 0.86f);
    g.setColour(juce::Colour(0xff3b3b43));
    g.drawEllipse(centre.x - radius * 0.43f, centre.y - radius * 0.43f,
                  radius * 0.86f, radius * 0.86f, 0.8f);
    g.setColour(juce::Colour(0xff777780).withAlpha(0.16f));
    g.drawLine(centre.x - radius * 0.22f, centre.y - radius * 0.18f,
               centre.x + radius * 0.18f, centre.y - radius * 0.22f, 1.0f);
}

void HFXLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& b,
                                          const juce::Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced(1.0f);
    const bool on = b.getToggleState() || down;
    const auto fill = on ? juce::Colour(0xffd95b08) : (over ? juce::Colour(0xff25252c) : HFXColours::panel2);
    if (on || over)
    {
        g.setColour(HFXColours::orange.withAlpha(on ? 0.16f : 0.055f));
        g.fillRoundedRectangle(r.expanded(on ? 2.0f : 1.0f), 6.0f);
    }
    g.setColour(fill);
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(on ? HFXColours::orange : (over ? juce::Colour(0xff55555e) : HFXColours::grid));
    g.drawRoundedRectangle(r, 6.0f, on ? 1.5f : 1.0f);
    if (!on)
    {
        g.setColour(juce::Colours::white.withAlpha(over ? 0.10f : 0.035f));
        g.drawHorizontalLine((int)r.getY() + 1, r.getX() + 6.0f, r.getRight() - 6.0f);
    }
}

void HFXLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    g.setColour(b.getToggleState() ? juce::Colour(0xff09090b) : HFXColours::white);
    g.setFont(juce::Font(12.5f, juce::Font::bold));
    g.drawFittedText(b.getButtonText(), b.getLocalBounds().reduced(4), juce::Justification::centred, 1);
}

void HFXLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h, bool buttonDown,
                                  int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float>(0.5f, 0.5f, (float)w - 1.0f, (float)h - 1.0f);
    const bool highlighted = buttonDown || box.isMouseOver();
    g.setColour(highlighted ? juce::Colour(0xff17171c) : HFXColours::panel2);
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(highlighted ? HFXColours::orange.withAlpha(0.72f) : HFXColours::grid);
    g.drawRoundedRectangle(r, 6.0f, highlighted ? 1.25f : 1.0f);
    g.setColour(juce::Colours::white.withAlpha(0.045f));
    g.drawHorizontalLine(1, 7.0f, (float)w - 7.0f);
    juce::Path p;
    p.startNewSubPath((float)w - 18.0f, (float)h * 0.44f);
    p.lineTo((float)w - 10.0f, (float)h * 0.44f);
    p.lineTo((float)w - 14.0f, (float)h * 0.60f);
    g.setColour(highlighted ? HFXColours::orange : HFXColours::muted);
    g.strokePath(p, juce::PathStrokeType(1.5f));
}
