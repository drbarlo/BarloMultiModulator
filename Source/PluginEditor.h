#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class VintageModLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloVintageModAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit BarloVintageModAudioProcessorEditor (BarloVintageModAudioProcessor&);
    ~BarloVintageModAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    struct ModePalette
    {
        juce::Colour chassisTop;
        juce::Colour chassisBottom;
        juce::Colour borderLight;
        juce::Colour borderDark;
        juce::Colour accent;
        juce::Colour ledColour;
        juce::Colour bannerText;
        juce::Colour subText;
    };

    ModePalette getPaletteForMode (ModMode m) const noexcept;
    void timerCallback() override;
    void configureKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix);
    void configureShelfFader (juce::Slider& fader);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText);
    void syncUiFromParams();
    void resetShelvesFlat();
    void drawToggleSwitch (juce::Graphics& g,
                           juce::Rectangle<int> area,
                           const juce::String& topLabel,
                           const juce::String& bottomLabel,
                           bool isBottomSelected,
                           juce::Colour activeAccent);
    void drawHorizontalToggle (juce::Graphics& g,
                               juce::Rectangle<int> area,
                               const juce::String& leftLabel,
                               const juce::String& rightLabel,
                               bool isRightSelected,
                               juce::Colour activeAccent);

    BarloVintageModAudioProcessor& audioProcessor;
    VintageModLookAndFeel lnf;

    // 6 Mode Selector Buttons (2x3 Family Grid: Top = BBD Flangers, Bottom = All-Pass & Optical)
    juce::TextButton microBtn    { "MICRO FLANGE" };
    juce::TextButton mistressBtn { "MISTRESS" };
    juce::TextButton fl9Btn      { "FL-9" };
    juce::TextButton phaseBtn    { "PHASE 45/90" };
    juce::TextButton ph1rBtn     { "BOSS PH-1R" };
    juce::TextButton univibeBtn  { "UNI-VIBE" };

    // Shared 4 Pedal Knobs + Mix Knob
    juce::Slider knob1; // RATE / SPEED
    juce::Slider knob2; // RANGE / WIDTH / DEPTH / INTENSITY
    juce::Slider knob3; // REGEN / COLOR / RES / LAMP BIAS
    juce::Slider knob4; // D-TIME
    juce::Slider mixKnob;

    // 666 Hz Split Shelf Bay Controls
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;
    juce::TextButton shelfWetBtn  { "WET" };
    juce::TextButton shelfAllBtn  { "ALL" };
    juce::TextButton flatShelfBtn { "FLAT 666" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> knob1Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> knob2Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> knob3Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> knob4Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // Tactile chrome hardware switch hitboxes
    juce::Rectangle<int> stereoSwitchBounds;
    juce::Rectangle<int> leftBottomToggleBounds;
    juce::Rectangle<int> rightBottomToggleBounds;
    juce::Rectangle<int> centerBottomToggleBounds;
    juce::Rectangle<int> stompBounds;

    // Cached UI state
    ModMode currentMode = ModMode::MicroFlange;
    bool isPhase90      = true;
    bool isPhaseBlock   = false;
    bool isFilterMatrix = false;
    bool isVibeModern   = false;
    bool isVibeVibrato  = false;
    bool isStereoWide   = false;
    bool isShelfWetOnly = true;
    bool isActive       = true;
    float ledPulse      = 0.5f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloVintageModAudioProcessorEditor)
};
