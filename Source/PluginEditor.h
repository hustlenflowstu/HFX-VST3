#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"

class HFXSpectrumView final : public juce::Component
{
public:
    explicit HFXSpectrumView(HFXAudioProcessor& p) : processor(p) {}
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void setDisplayMode(int mode) noexcept { displayMode = mode; repaint(); }
    void setEqModule(int module) noexcept { eqModule = module; repaint(); }
    std::function<void(int)> onBandSelected;
private:
    HFXAudioProcessor& processor;
    int displayMode = 0;
    int eqModule = -1;
    int draggedBand = -1;
    void updateEqFromPoint(juce::Point<float> point);
};



class HFXAutoMixOverlay final : public juce::Component
{
public:
    explicit HFXAutoMixOverlay(HFXAudioProcessor& p) : processor(p) {}
    void paint(juce::Graphics& g) override;
private:
    HFXAudioProcessor& processor;
};

class HFXAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit HFXAudioProcessorEditor(HFXAudioProcessor&);
    ~HFXAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    HFXAudioProcessor& processor;
    HFXLookAndFeel laf;
    juce::Label logo, moduleTitle, status, leftMeterText, rightMeterText, rmsText;
    juce::ComboBox trackMode, stemRole, presetBox;
    juce::TextButton autoMix { "AUTO-MIX" }, bypass { "BYPASS" };
    juce::TextButton eqSoloButton { "SOLO SELECTED BAND" };
    std::array<juce::TextButton, 9> tabs;
    std::array<juce::Slider, 10> knobs;
    std::array<juce::Label, 10> knobLabels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 10> attachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    HFXSpectrumView spectrumView;
    HFXAutoMixOverlay autoMixOverlay;
    int activeTab = 0;
    int selectedEqBand = 2;
    int lastPresetMode = -1;
    int activeRoleStateKey = -1;
    int autoMixTargetRoleKey = -1;
    int autoMixWaitTicks = 0;
    int autoMixAnimationFrame = 0;
    bool autoMixOverlayActive = false;

    const std::array<std::array<const char*, 4>, 9> ids {{
        {{ "eqBandFreq0", "eqBandGain0", "eqBandQ0", "eqBandDynamic0" }},
        {{ "threshold", "ratio", "attack", "release" }},
        {{ "drive", "tone", "satMix", "satMix" }},
        {{ "width", "leftPan", "rightPan", "rightPan" }},
        {{ "inputGain", "ceiling", "limitRelease", "transient" }},
        {{ "utilityGain", "utilityGain", "utilityGain", "utilityGain" }},
        {{ "drumDrive", "drumDamp", "drumBoom", "drumBoom" }},
        {{ "deEssFreq", "deEssThreshold", "deEssRange", "deEssRange" }},
        {{ "eqBandFreq0", "eqBandGain0", "eqBandQ0", "eqBandDynamic0" }}
    }};
    const std::array<std::array<const char*, 4>, 9> names {{
        {{ "FREQ", "GAIN", "Q", "DYNAMIC" }},
        {{ "THRESHOLD", "RATIO", "ATTACK", "RELEASE" }},
        {{ "DRIVE", "TONE", "MIX", "" }},
        {{ "WIDTH", "PAN L", "PAN R", "" }},
        {{ "INPUT GAIN", "CEILING", "RELEASE", "TRANSIENT" }},
        {{ "GAIN", "", "", "" }},
        {{ "DRIVE", "DAMP", "BOOM", "" }},
        {{ "FREQ", "THRESHOLD", "RANGE", "" }},
        {{ "FREQ", "GAIN", "Q", "DYNAMIC" }}
    }};

    void selectTab(int);
    void rebuildAttachments();
    void timerCallback() override;
    void applyPreset(int);
    int getCurrentRoleStateKey() const noexcept;
    void saveCurrentRoleState();
    void restoreCurrentRoleState();
    void refreshPresetChoices();
    void refreshRoleChoices();
    void updateTabVisibility();
    bool drumBusEligible() const noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HFXAudioProcessorEditor)
};
