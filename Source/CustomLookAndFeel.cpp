#include "CustomLookAndFeel.h"

HFXLookAndFeel::HFXLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, HFXColours::white);
    setColour(juce::Slider::textBoxBackgroundColourId, HFXColours::panel2);
    setColour(juce::Slider::textBoxOutlineColourId, HFXColours::grid);
    setColour(juce::ComboBox::textColourId, HFXColours::white);
    setColour(juce::ComboBox::backgroundColourId, HFXColours::panel2);
    setColour(juce::ComboBox::outlineColourId, HFXColours::grid);
    setColour(juce::ComboBox::arrowColourId, HFXColours::orange);
    setColour(juce::Label::textColourId, HFXColours::white);
    setColour(juce::PopupMenu::backgroundColourId, HFXColours::panel);
    setColour(juce::PopupMenu::textColourId, HFXColours::white);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, HFXColours::orange.withAlpha(0.22f));
    setColour(juce::PopupMenu::highlightedTextColourId, HFXColours::orangeHot);
}

void HFXLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                      float pos, float start, float end, juce::Slider&)
{
    auto bounds = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h).reduced(7.0f);
    const float diameter = juce::jmin(bounds.getWidth(), bounds.getHeight());
    auto dial = bounds.withSizeKeepingCentre(diameter, diameter);
    const auto centre = dial.getCentre();
    const float radius = diameter * 0.5f;
    const float angle = start + pos * (end - start);

    // Subtle machined body and recessed inner face.
    g.setColour(juce::Colours::black.withAlpha(0.58f));
    g.fillEllipse(dial.translated(0.0f, 3.0f));
    g.setColour(HFXColours::panelRaised);
    g.fillEllipse(dial);
    g.setColour(HFXColours::grid);
    g.drawEllipse(dial, 1.0f);
    g.setColour(juce::Colour(0xff08080a));
    g.fillEllipse(dial.reduced(5.0f));

    juce::Path baseArc;
    baseArc.addCentredArc(centre.x, centre.y, radius - 5.0f, radius - 5.0f,
                          0.0f, start, end, true);
    g.setColour(juce::Colour(0xff35353d));
    g.strokePath(baseArc, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    juce::Path activeArc;
    activeArc.addCentredArc(centre.x, centre.y, radius - 5.0f, radius - 5.0f,
                            0.0f, start, angle, true);
    g.setColour(HFXColours::orange.withAlpha(0.16f));
    g.strokePath(activeArc, juce::PathStrokeType(8.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));
    g.setColour(HFXColours::orange);
    g.strokePath(activeArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.5f, -radius * 0.66f, 3.0f, radius * 0.24f, 1.2f);
    g.setColour(HFXColours::orangeHot);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));

    g.setColour(juce::Colour(0xff24242b));
    g.fillEllipse(centre.x - radius * 0.43f, centre.y - radius * 0.43f,
                  radius * 0.86f, radius * 0.86f);
    g.setColour(HFXColours::grid.withAlpha(0.8f));
    g.drawEllipse(centre.x - radius * 0.43f, centre.y - radius * 0.43f,
                  radius * 0.86f, radius * 0.86f, 1.0f);
}

void HFXLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                          const juce::Colour&, bool over, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced(1.0f);
    const bool active = button.getToggleState() || down;
    const bool isEnabled = button.isEnabled();

    if (active)
    {
        g.setColour(HFXColours::orange.withAlpha(0.10f));
        g.fillRoundedRectangle(r.expanded(2.0f), 7.0f);
    }

    const auto fill = active ? HFXColours::orange.withAlpha(0.17f)
        : (over ? HFXColours::panelRaised : HFXColours::panel2);
    g.setColour(isEnabled ? fill : HFXColours::panel.withAlpha(0.7f));
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(active ? HFXColours::orange : (over ? HFXColours::dim : HFXColours::grid));
    g.drawRoundedRectangle(r, 6.0f, active ? 1.4f : 1.0f);
}

void HFXLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& button,
                                    bool, bool)
{
    const bool active = button.getToggleState();
    g.setColour(button.isEnabled()
        ? (active ? HFXColours::orangeHot : HFXColours::white)
        : HFXColours::muted);
    g.setFont(juce::Font(12.5f, juce::Font::bold));
    g.drawFittedText(button.getButtonText(), button.getLocalBounds().reduced(5),
                     juce::Justification::centred, 1);
}

void HFXLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                                  int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float>(0.5f, 0.5f, (float)width - 1.0f, (float)height - 1.0f);
    g.setColour(box.isEnabled() ? HFXColours::panel2 : HFXColours::panel);
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(isButtonDown ? HFXColours::orange : HFXColours::grid);
    g.drawRoundedRectangle(r, 6.0f, isButtonDown ? 1.4f : 1.0f);

    juce::Path arrow;
    arrow.startNewSubPath((float)width - 19.0f, (float)height * 0.43f);
    arrow.lineTo((float)width - 13.0f, (float)height * 0.57f);
    arrow.lineTo((float)width - 7.0f, (float)height * 0.43f);
    g.setColour(box.isEnabled() ? HFXColours::orange : HFXColours::dim);
    g.strokePath(arrow, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));
}
