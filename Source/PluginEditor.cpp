#include "PluginEditor.h"

void VintageModLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                              int x, int y, int width, int height,
                                              float sliderPosProportional,
                                              float rotaryStartAngle,
                                              float rotaryEndAngle,
                                              juce::Slider& slider)
{
    const bool enabled = slider.isEnabled();
    const float alpha = enabled ? 1.0f : 0.28f;

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.36f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    const auto ptrHex = slider.getProperties().getWithDefault ("pointerColour", juce::String ("fff6f2e4")).toString();
    const juce::Colour ptrCol = juce::Colour::fromString (ptrHex);

    // Outer scale tick marks
    const float tickOuter = radius + 9.5f;
    const float tickInner = radius + 4.5f;
    for (int i = 0; i <= 10; ++i)
    {
        const float frac = static_cast<float> (i) / 10.0f;
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == 5 || i == 10);
        g.setColour ((major ? juce::Colour (0xfff4efe0) : juce::Colour (0xff8a929e)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 2.0f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 2.0f : tickOuter),
                    major ? 1.9f : 1.1f);
    }

    // Drop shadow
    g.setColour (juce::Colours::black.withAlpha (0.50f * alpha));
    g.fillEllipse (cx - radius + 2.0f, cy - radius + 3.5f, radius * 2.0f, radius * 2.0f);

    // Outer fluted skirt
    juce::ColourGradient skirtGrad (juce::Colour (0xff2e3238).withAlpha (alpha), cx, cy - radius,
                                    juce::Colour (0xff0e1013).withAlpha (alpha), cx, cy + radius, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff565d68).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.3f);

    // Brushed top cap
    const float capR = radius * 0.72f;
    juce::ColourGradient capGrad (juce::Colour (0xff40454e).withAlpha (alpha), cx - capR * 0.4f, cy - capR * 0.6f,
                                  juce::Colour (0xff191c20).withAlpha (alpha), cx + capR * 0.4f, cy + capR * 0.7f, false);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

    g.setColour (juce::Colour (0xff6f7785).withAlpha (0.65f * alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 1.0f);

    // Crisp pointer line
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float pStart = radius * 0.18f;
    const float pEnd   = radius * 0.90f;
    g.setColour (ptrCol.withAlpha (alpha));
    g.drawLine (cx + std::cos (ptrAngle) * pStart,
                cy + std::sin (ptrAngle) * pStart,
                cx + std::cos (ptrAngle) * pEnd,
                cy + std::sin (ptrAngle) * pEnd,
                2.8f);
}

void VintageModLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                              int x, int y, int width, int height,
                                              float sliderPos,
                                              float minSliderPos,
                                              float maxSliderPos,
                                              const juce::Slider::SliderStyle style,
                                              juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style, slider);

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    // Recessed vertical fader slot
    g.setColour (juce::Colour (0xff0a0c0e));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff31363f));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    // Center detent tick (0 dB)
    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    // Molded black slider cap centered pixel-for-pixel on sliderPos
    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3e424a), capX, capY,
                                  juce::Colour (0xff17191d), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5c626d));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    // Warm amber indicator line for the 666 Hz Split Shelf
    g.setColour (juce::Colour (0xffffb84d));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

BarloVintageModAudioProcessorEditor::ModePalette
BarloVintageModAudioProcessorEditor::getPaletteForMode (ModMode m) const noexcept
{
    switch (m)
    {
        case ModMode::MicroFlange:
            // Classic MXR Micro Flanger M152: Jet Black chassis, crisp white graphics, red LED
            return {
                juce::Colour (0xff23252a), juce::Colour (0xff0d0e11),
                juce::Colour (0xff5c616c), juce::Colour (0xff050607),
                juce::Colour (0xfff4f5f7), juce::Colour (0xffff3030),
                juce::Colour (0xfff6f6f6), juce::Colour (0xffb8bec7)
            };

        case ModMode::Phase4590:
            // Classic MXR Phase 90 / 45: Burnt MXR Orange chassis, cream graphics, orange-red LED
            return {
                juce::Colour (0xffdc5b16), juce::Colour (0xff8a2f07),
                juce::Colour (0xffff9a58), juce::Colour (0xff4a1804),
                juce::Colour (0xffffa44d), juce::Colour (0xffff4820),
                juce::Colour (0xfffff4e4), juce::Colour (0xffffd3ad)
            };

        case ModMode::Mistress:
            // Classic EHX Electric Mistress: Brushed Steel / Silver chassis, emerald green accent & LED
            return {
                juce::Colour (0xffc4cad2), juce::Colour (0xff7c848e),
                juce::Colour (0xffe8edf2), juce::Colour (0xff3c424a),
                juce::Colour (0xff4dff94), juce::Colour (0xff32ff7e),
                juce::Colour (0xff121619), juce::Colour (0xff1b4a30)
            };

        case ModMode::IbanezFL9:
            // Early 80s Ibanez FL-9: Classic Metallic Yellow chassis, black/gold graphics, amber-yellow LED
            return {
                juce::Colour (0xffdbb01a), juce::Colour (0xff8e6808),
                juce::Colour (0xffffdf6e), juce::Colour (0xff4a3604),
                juce::Colour (0xffffdf4d), juce::Colour (0xffffe038),
                juce::Colour (0xff16140c), juce::Colour (0xff3a2c06)
            };

        case ModMode::BossPH1R:
            // 1980-85 Japan Boss PH-1R: Iconic Vivid Boss Phaser Green chassis, crisp white graphics, red LED
            return {
                juce::Colour (0xff2cb850), juce::Colour (0xff11682a),
                juce::Colour (0xff75f092), juce::Colour (0xff073615),
                juce::Colour (0xff64ff8c), juce::Colour (0xffff2e2e),
                juce::Colour (0xfff5fff7), juce::Colour (0xffb8f2c8)
            };

        case ModMode::UniVibe:
            // 1969 Shin-Ei Uni-Vibe: Deep Slate-Indigo hammer-tone chassis, silver markings, warm incandescent bulb LED
            return {
                juce::Colour (0xff2b3348), juce::Colour (0xff131724),
                juce::Colour (0xff6b7aa0), juce::Colour (0xff080a10),
                juce::Colour (0xffffc259), juce::Colour (0xffffa228),
                juce::Colour (0xfff4f0e4), juce::Colour (0xffb8c2da)
            };
    }

    return {
        juce::Colour (0xff23252a), juce::Colour (0xff0d0e11),
        juce::Colour (0xff5c616c), juce::Colour (0xff050607),
        juce::Colour (0xfff4f5f7), juce::Colour (0xffff3030),
        juce::Colour (0xfff6f6f6), juce::Colour (0xffb8bec7)
    };
}

BarloVintageModAudioProcessorEditor::BarloVintageModAudioProcessorEditor (BarloVintageModAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (580, 636);

    auto& apvts = audioProcessor.getAPVTS();

    // 6 Mode Selector Buttons (2x3 Family Grid)
    stylePillButton (microBtn,    juce::Colour (0xffc42828), juce::Colours::white);
    stylePillButton (mistressBtn, juce::Colour (0xff1c8a4c), juce::Colours::white);
    stylePillButton (fl9Btn,      juce::Colour (0xffc89910), juce::Colour (0xff111111));
    stylePillButton (phaseBtn,    juce::Colour (0xffd65715), juce::Colours::white);
    stylePillButton (ph1rBtn,     juce::Colour (0xff1e963d), juce::Colours::white);
    stylePillButton (univibeBtn,  juce::Colour (0xff3d5082), juce::Colour (0xffffd67a));

    auto selectMode = [this] (int modeIdx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("mode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (modeIdx)));
        syncUiFromParams();
    };
    microBtn.onClick    = [selectMode]() { selectMode (0); };
    phaseBtn.onClick    = [selectMode]() { selectMode (1); };
    mistressBtn.onClick = [selectMode]() { selectMode (2); };
    fl9Btn.onClick      = [selectMode]() { selectMode (3); };
    ph1rBtn.onClick     = [selectMode]() { selectMode (4); };
    univibeBtn.onClick  = [selectMode]() { selectMode (5); };

    addAndMakeVisible (microBtn);
    addAndMakeVisible (mistressBtn);
    addAndMakeVisible (fl9Btn);
    addAndMakeVisible (phaseBtn);
    addAndMakeVisible (ph1rBtn);
    addAndMakeVisible (univibeBtn);

    // Knobs
    configureKnob (knob1, 3.2, "");
    configureKnob (knob2, 6.0, "");
    configureKnob (knob3, 4.8, "");
    configureKnob (knob4, 4.0, "");
    configureKnob (mixKnob, 50.0, "%");
    mixKnob.getProperties().set ("pointerColour", juce::String ("ff56ccff"));

    addAndMakeVisible (knob1);
    addAndMakeVisible (knob2);
    addAndMakeVisible (knob3);
    addAndMakeVisible (knob4);
    addAndMakeVisible (mixKnob);

    knob1Attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "rate",  knob1);
    knob2Attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "depth", knob2);
    knob3Attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "regen", knob3);
    knob4Attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "dtime", knob4);
    mixAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "mix",   mixKnob);

    // 666 Hz Split Shelf Faders & WET/ALL + FLAT Buttons
    configureShelfFader (shelfLowSlider);
    configureShelfFader (shelfHighSlider);
    addAndMakeVisible (shelfLowSlider);
    addAndMakeVisible (shelfHighSlider);

    shelfLowAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666",  shelfLowSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    stylePillButton (shelfWetBtn,  juce::Colour (0xffb86e14), juce::Colours::white);
    stylePillButton (shelfAllBtn,  juce::Colour (0xff1b5e91), juce::Colours::white);
    stylePillButton (flatShelfBtn, juce::Colour (0xff494e57), juce::Colour (0xffffd370));
    flatShelfBtn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffffd370));

    shelfWetBtn.onClick = [this]()
    {
        if (auto* p = audioProcessor.getAPVTS().getParameter ("shelfWetOnly"))
            p->setValueNotifyingHost (1.0f);
        syncUiFromParams();
    };
    shelfAllBtn.onClick = [this]()
    {
        if (auto* p = audioProcessor.getAPVTS().getParameter ("shelfWetOnly"))
            p->setValueNotifyingHost (0.0f);
        syncUiFromParams();
    };
    flatShelfBtn.onClick = [this]() { resetShelvesFlat(); };

    addAndMakeVisible (shelfWetBtn);
    addAndMakeVisible (shelfAllBtn);
    addAndMakeVisible (flatShelfBtn);

    syncUiFromParams();
    startTimerHz (30);
}

BarloVintageModAudioProcessorEditor::~BarloVintageModAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloVintageModAudioProcessorEditor::configureKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloVintageModAudioProcessorEditor::configureShelfFader (juce::Slider& fader)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
}

void BarloVintageModAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1a1d22));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffaeb5bf));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloVintageModAudioProcessorEditor::resetShelvesFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void BarloVintageModAudioProcessorEditor::syncUiFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    currentMode    = static_cast<ModMode> (juce::jlimit (0, 5, static_cast<int> (std::round (apvts.getRawParameterValue ("mode")->load()))));
    isPhase90      = (apvts.getRawParameterValue ("phase90")->load() > 0.5f);
    isPhaseBlock   = (apvts.getRawParameterValue ("phaseBlock")->load() > 0.5f);
    isFilterMatrix = (apvts.getRawParameterValue ("filterMatrix")->load() > 0.5f);
    isVibeModern   = (apvts.getRawParameterValue ("vibeModern")->load() > 0.5f);
    isVibeVibrato  = (apvts.getRawParameterValue ("vibeVibrato")->load() > 0.5f);
    isStereoWide   = (apvts.getRawParameterValue ("stereoWide")->load() > 0.5f);
    isShelfWetOnly = (apvts.getRawParameterValue ("shelfWetOnly")->load() > 0.5f);
    isActive       = (apvts.getRawParameterValue ("active")->load() > 0.5f);

    microBtn.setToggleState    (currentMode == ModMode::MicroFlange, juce::dontSendNotification);
    phaseBtn.setToggleState    (currentMode == ModMode::Phase4590,   juce::dontSendNotification);
    mistressBtn.setToggleState (currentMode == ModMode::Mistress,    juce::dontSendNotification);
    fl9Btn.setToggleState      (currentMode == ModMode::IbanezFL9,   juce::dontSendNotification);
    ph1rBtn.setToggleState     (currentMode == ModMode::BossPH1R,    juce::dontSendNotification);
    univibeBtn.setToggleState  (currentMode == ModMode::UniVibe,     juce::dontSendNotification);

    shelfWetBtn.setToggleState (isShelfWetOnly,   juce::dontSendNotification);
    shelfAllBtn.setToggleState (! isShelfWetOnly, juce::dontSendNotification);

    // Enable only the authentic knobs for the active circuit mode:
    //   Micro Flange: RATE (1), REGEN (3)
    //   Phase 45/90:  SPEED (1)
    //   Mistress:     RATE (1, dimmed in Matrix), RANGE (2), COLOR (3)
    //   FL-9:         SPEED (1), WIDTH (2), REGEN (3), D-TIME (4)
    //   Boss PH-1R:   RATE (1), DEPTH (2), RES (3)
    //   Uni-Vibe:     SPEED (1), INTENSITY (2), LAMP BIAS (3)
    const bool k1On = ! (currentMode == ModMode::Mistress && isFilterMatrix);
    const bool k2On = (currentMode == ModMode::Mistress || currentMode == ModMode::IbanezFL9 ||
                       currentMode == ModMode::BossPH1R || currentMode == ModMode::UniVibe);
    const bool k3On = (currentMode != ModMode::Phase4590);
    const bool k4On = (currentMode == ModMode::IbanezFL9);
    const bool mixOn = ! (currentMode == ModMode::UniVibe && isVibeVibrato);

    knob1.setEnabled (k1On);
    knob2.setEnabled (k2On);
    knob3.setEnabled (k3On);
    knob4.setEnabled (k4On);
    mixKnob.setEnabled (mixOn);

    repaint();
}

void BarloVintageModAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const auto pMode   = static_cast<ModMode> (juce::jlimit (0, 5, static_cast<int> (std::round (apvts.getRawParameterValue ("mode")->load()))));
    const bool p90     = (apvts.getRawParameterValue ("phase90")->load() > 0.5f);
    const bool pBlk    = (apvts.getRawParameterValue ("phaseBlock")->load() > 0.5f);
    const bool pMat    = (apvts.getRawParameterValue ("filterMatrix")->load() > 0.5f);
    const bool pVMod   = (apvts.getRawParameterValue ("vibeModern")->load() > 0.5f);
    const bool pVVib   = (apvts.getRawParameterValue ("vibeVibrato")->load() > 0.5f);
    const bool pWide   = (apvts.getRawParameterValue ("stereoWide")->load() > 0.5f);
    const bool pWet    = (apvts.getRawParameterValue ("shelfWetOnly")->load() > 0.5f);
    const bool pAct    = (apvts.getRawParameterValue ("active")->load() > 0.5f);

    bool needsRepaint = false;

    if (pMode != currentMode || p90 != isPhase90 || pBlk != isPhaseBlock ||
        pMat != isFilterMatrix || pVMod != isVibeModern || pVVib != isVibeVibrato ||
        pWide != isStereoWide || pWet != isShelfWetOnly || pAct != isActive)
    {
        syncUiFromParams();
        needsRepaint = true;
    }

    const float nextPulse = audioProcessor.getLfoDisplay01();
    if (std::abs (nextPulse - ledPulse) > 0.015f)
    {
        ledPulse = nextPulse;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloVintageModAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBool = [&] (const char* paramId)
    {
        if (auto* param = apvts.getParameter (paramId))
        {
            const bool nextVal = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            param->setValueNotifyingHost (nextVal ? 1.0f : 0.0f);
            syncUiFromParams();
        }
    };

    if (stereoSwitchBounds.contains (pos))
    {
        flipBool ("stereoWide");
    }
    else if (stompBounds.contains (pos))
    {
        flipBool ("active");
    }
    else if (currentMode == ModMode::Phase4590)
    {
        if (leftBottomToggleBounds.contains (pos))       flipBool ("phase90");
        else if (rightBottomToggleBounds.contains (pos)) flipBool ("phaseBlock");
    }
    else if (currentMode == ModMode::Mistress)
    {
        if (centerBottomToggleBounds.contains (pos))     flipBool ("filterMatrix");
    }
    else if (currentMode == ModMode::UniVibe)
    {
        if (leftBottomToggleBounds.contains (pos))       flipBool ("vibeModern");
        else if (rightBottomToggleBounds.contains (pos)) flipBool ("vibeVibrato");
    }
}

void BarloVintageModAudioProcessorEditor::drawToggleSwitch (juce::Graphics& g,
                                                            juce::Rectangle<int> area,
                                                            const juce::String& topLabel,
                                                            const juce::String& bottomLabel,
                                                            bool isBottomSelected,
                                                            juce::Colour activeAccent)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (! isBottomSelected ? activeAccent : juce::Colour (0xff7c8490));
    g.drawText (topLabel, area.getX(), area.getY() + 2, area.getWidth(), 16, juce::Justification::centred);

    g.setColour (isBottomSelected ? activeAccent : juce::Colour (0xff7c8490));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 18, area.getWidth(), 16, juce::Justification::centred);

    // Chrome hex nut
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (cx - 12.0f, cy - 10.5f, 24.0f, 24.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xffdce0e5), cx - 9.5f, cy - 9.5f,
                                  juce::Colour (0xff6f767e), cx + 9.5f, cy + 9.5f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 11.5f, cy - 11.5f, 23.0f, 23.0f);

    g.setColour (juce::Colour (0xff15181c));
    g.fillEllipse (cx - 6.5f, cy - 6.5f, 13.0f, 13.0f);

    // Metallic bat lever pointing UP or DOWN
    const float tipY = isBottomSelected ? (cy + 12.0f) : (cy - 12.0f);
    juce::ColourGradient batGrad (juce::Colour (0xfff6f8fa), cx - 3.5f, cy,
                                  juce::Colour (0xff7e8690), cx + 3.5f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 5.2f);
    g.fillEllipse (cx - 4.0f, tipY - 4.0f, 8.0f, 8.0f);
}

void BarloVintageModAudioProcessorEditor::drawHorizontalToggle (juce::Graphics& g,
                                                                juce::Rectangle<int> area,
                                                                const juce::String& leftLabel,
                                                                const juce::String& rightLabel,
                                                                bool isRightSelected,
                                                                juce::Colour activeAccent)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setColour (juce::Colour (0xff0a0c0f));
    g.fillRoundedRectangle (f, 7.0f);
    g.setColour (juce::Colour (0xff2e343e));
    g.drawRoundedRectangle (f, 7.0f, 1.0f);

    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.setColour (! isRightSelected ? activeAccent : juce::Colour (0xff707884));
    g.drawText (leftLabel, area.getX() + 4, area.getY(), area.getWidth() / 2 - 18, area.getHeight(), juce::Justification::centredRight);

    g.setColour (isRightSelected ? activeAccent : juce::Colour (0xff707884));
    g.drawText (rightLabel, static_cast<int> (cx) + 15, area.getY(), area.getWidth() / 2 - 19, area.getHeight(), juce::Justification::centredLeft);

    // Chrome toggle collar
    juce::ColourGradient nutGrad (juce::Colour (0xffdce0e5), cx - 9.0f, cy - 9.0f,
                                  juce::Colour (0xff6f767e), cx + 9.0f, cy + 9.0f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.5f, cy - 10.5f, 21.0f, 21.0f);

    g.setColour (juce::Colour (0xff15181c));
    g.fillEllipse (cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);

    // Metallic bat lever pointing LEFT or RIGHT
    const float tipX = isRightSelected ? (cx + 11.5f) : (cx - 11.5f);
    juce::ColourGradient batGrad (juce::Colour (0xfff6f8fa), cx, cy - 3.5f,
                                  juce::Colour (0xff7e8690), tipX, cy + 3.5f, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, tipX, cy, 5.0f);
    g.fillEllipse (tipX - 3.8f, cy - 3.8f, 7.6f, 7.6f);
}

void BarloVintageModAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    const auto pal = getPaletteForMode (currentMode);

    // 1. Adaptive Authentic Pedal Chassis (6 Iconic Colors)
    juce::ColourGradient chassisGrad (pal.chassisTop, 0.0f, 0.0f, pal.chassisBottom, 0.0f, h, false);
    g.setGradientFill (chassisGrad);
    g.fillAll();

    // Subtle brushed steel horizontal sheen for Electric Mistress mode
    if (currentMode == ModMode::Mistress)
    {
        g.setColour (juce::Colours::white.withAlpha (0.07f));
        for (int yLine = 10; yLine < static_cast<int> (h); yLine += 4)
            g.drawHorizontalLine (yLine, 8.0f, w - 8.0f);
    }

    // Outer chamfer border
    g.setColour (pal.borderLight.withAlpha (0.65f));
    g.drawRoundedRectangle (7.0f, 7.0f, w - 14.0f, h - 14.0f, 16.0f, 2.0f);
    g.setColour (pal.borderDark.withAlpha (0.85f));
    g.drawRoundedRectangle (9.0f, 9.0f, w - 18.0f, h - 18.0f, 14.0f, 1.5f);

    // Top left Dr. Barlo badge
    g.setColour (pal.bannerText);
    g.setFont (juce::Font (juce::FontOptions (13.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO", 24, 18, 140, 24, juce::Justification::centredLeft);

    // Top Jewel LED (breathes live with LFO or Uni-Vibe incandescent lamp heartbeat!)
    const float ledX = w * 0.5f;
    const float ledY = 30.0f;
    const float glowStrength = 0.35f + 0.52f * ledPulse;

    if (isActive)
    {
        juce::ColourGradient glow (pal.ledColour.withAlpha (glowStrength), ledX, ledY,
                                   pal.ledColour.withAlpha (0.0f), ledX + 23.0f, ledY, true);
        g.setGradientFill (glow);
        g.fillEllipse (ledX - 23.0f, ledY - 23.0f, 46.0f, 46.0f);
    }

    g.setColour (juce::Colour (0xffaeb6be));
    g.fillEllipse (ledX - 9.0f, ledY - 9.0f, 18.0f, 18.0f);
    g.setColour (juce::Colour (0xff121518));
    g.fillEllipse (ledX - 7.0f, ledY - 7.0f, 14.0f, 14.0f);
    const juce::Colour litCore = pal.ledColour.withMultipliedBrightness (0.65f + 0.45f * ledPulse);
    g.setColour (isActive ? litCore : pal.ledColour.darker (2.8f).withAlpha (0.45f));
    g.fillEllipse (ledX - 5.5f, ledY - 5.5f, 11.0f, 11.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.85f));
        g.fillEllipse (ledX - 2.4f, ledY - 3.0f, 3.4f, 3.4f);
    }

    // 2. Main Dark Recessed Control Plate (y = 128..450)
    const auto controlPlate = juce::Rectangle<float> (20.0f, 128.0f, w - 40.0f, 322.0f);
    g.setColour (juce::Colour (0xff121418).withAlpha (0.94f));
    g.fillRoundedRectangle (controlPlate, 12.0f);
    g.setColour (pal.accent.withAlpha (0.45f));
    g.drawRoundedRectangle (controlPlate, 12.0f, 1.4f);

    // Bay divider separating Left Modulation Bay (20..398) and Right 666 Hz Shelf Bay (398..560)
    const int bayDividerX = 398;
    g.setColour (juce::Colour (0xff3a404a));
    g.drawVerticalLine (bayDividerX, controlPlate.getY() + 14.0f, controlPlate.getBottom() - 14.0f);

    // Dynamic Left Bay Circuit Header
    juce::String circuitHeader;
    switch (currentMode)
    {
        case ModMode::MicroFlange: circuitHeader = "MXR MICRO FLANGER   |   SAD512D BBD"; break;
        case ModMode::Phase4590:
            circuitHeader = juce::String (isPhase90 ? "MXR PHASE 90" : "MXR PHASE 45")
                          + (isPhaseBlock ? " BLOCK   |   RESONANT JFET" : " SCRIPT   |   VINTAGE JFET");
            break;
        case ModMode::Mistress:
            circuitHeader = isFilterMatrix
                ? "ELECTRIC MISTRESS   |   FILTER MATRIX (FROZEN)"
                : "ELECTRIC MISTRESS   |   SAD1024 BBD";
            break;
        case ModMode::IbanezFL9:   circuitHeader = "IBANEZ FL-9 (80s)   |   MN3207 BBD"; break;
        case ModMode::BossPH1R:    circuitHeader = "BOSS PH-1R (JAPAN)   |   4-STAGE WIDE JFET"; break;
        case ModMode::UniVibe:
            circuitHeader = juce::String (isVibeModern ? "UNI-VIBE MODERN   |   " : "1969 SHIN-EI UNI-VIBE   |   ")
                          + (isVibeVibrato ? "PITCH VIBRATO" : "OPTICAL CHORUS");
            break;
    }

    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.setColour (pal.accent);
    g.drawText (circuitHeader, 24, 136, bayDividerX - 28, 16, juce::Justification::centred);

    g.setColour (juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", bayDividerX + 4, 136, static_cast<int> (controlPlate.getRight()) - bayDividerX - 8, 16, juce::Justification::centred);

    // Dynamic Knob Labels
    juce::String k1Lbl = "RATE";
    juce::String k2Lbl = "---";
    juce::String k3Lbl = "REGEN";
    juce::String k4Lbl = "---";

    switch (currentMode)
    {
        case ModMode::MicroFlange: k1Lbl = "RATE";  k2Lbl = "---";       k3Lbl = "REGEN";     k4Lbl = "---";    break;
        case ModMode::Phase4590:   k1Lbl = "SPEED"; k2Lbl = "---";       k3Lbl = "---";       k4Lbl = "---";    break;
        case ModMode::Mistress:    k1Lbl = "RATE";  k2Lbl = "RANGE";     k3Lbl = "COLOR";     k4Lbl = "---";    break;
        case ModMode::IbanezFL9:   k1Lbl = "SPEED"; k2Lbl = "WIDTH";     k3Lbl = "REGEN";     k4Lbl = "D-TIME"; break;
        case ModMode::BossPH1R:    k1Lbl = "RATE";  k2Lbl = "DEPTH";     k3Lbl = "RES";       k4Lbl = "---";    break;
        case ModMode::UniVibe:     k1Lbl = "SPEED"; k2Lbl = "INTENSITY"; k3Lbl = "LAMP BIAS"; k4Lbl = "---";    break;
    }

    auto drawKnobLabel = [&] (const juce::Slider& s, const juce::String& text, juce::Colour col)
    {
        g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
        g.setColour (s.isEnabled() ? col : juce::Colour (0xff4d535e));
        g.drawText (text, s.getX() - 10, s.getY() - 18, s.getWidth() + 20, 16, juce::Justification::centred);
    };

    drawKnobLabel (knob1, k1Lbl, juce::Colour (0xfff6f2e4));
    drawKnobLabel (knob2, k2Lbl, juce::Colour (0xfff6f2e4));
    drawKnobLabel (mixKnob, (currentMode == ModMode::UniVibe && isVibeVibrato) ? "MIX (100%)" : "MIX", juce::Colour (0xff56ccff));
    drawKnobLabel (knob3, k3Lbl, juce::Colour (0xfff6f2e4));
    drawKnobLabel (knob4, k4Lbl, juce::Colour (0xfff6f2e4));

    // Stereo Spread Toggle (right below MIX)
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff8c94a0));
    g.drawText ("STEREO", stereoSwitchBounds.getX(), stereoSwitchBounds.getY() - 16, stereoSwitchBounds.getWidth(), 14, juce::Justification::centred);

    drawToggleSwitch (g, stereoSwitchBounds, "MONO", "WIDE", isStereoWide,
                      isStereoWide ? juce::Colour (0xff56ccff) : juce::Colour (0xfff6f2e4));

    // Mode-Specific Bottom Toggle Strip (y = 392..432)
    if (currentMode == ModMode::Phase4590)
    {
        drawHorizontalToggle (g, leftBottomToggleBounds,  "PHASE 45", "PHASE 90", isPhase90,    pal.accent);
        drawHorizontalToggle (g, rightBottomToggleBounds, "SCRIPT",   "BLOCK",    isPhaseBlock, pal.accent);
    }
    else if (currentMode == ModMode::Mistress)
    {
        drawHorizontalToggle (g, centerBottomToggleBounds, "LFO SWEEP", "FILTER MATRIX", isFilterMatrix, pal.accent);
    }
    else if (currentMode == ModMode::UniVibe)
    {
        drawHorizontalToggle (g, leftBottomToggleBounds,  "69 VINT", "MODERN",  isVibeModern,  pal.accent);
        drawHorizontalToggle (g, rightBottomToggleBounds, "CHORUS",  "VIBRATO", isVibeVibrato, pal.accent);
    }
    else
    {
        const auto infoBox = juce::Rectangle<float> (36.0f, 392.0f, 346.0f, 40.0f);
        g.setColour (juce::Colour (0xff0a0c0f));
        g.fillRoundedRectangle (infoBox, 7.0f);
        g.setColour (juce::Colour (0xff2a303a));
        g.drawRoundedRectangle (infoBox, 7.0f, 1.0f);

        g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        g.setColour (juce::Colour (0xff9da5b2));
        juce::String infoTxt;
        if (currentMode == ModMode::MicroFlange)
            infoTxt = "512-STAGE ANALOG BBD   |   LOCKED SWEET-SPOT SWEEP";
        else if (currentMode == ModMode::IbanezFL9)
            infoTxt = "1024-STAGE MN3207 BBD   |   FULL 4-KNOB 80s FLANGER";
        else
            infoTxt = "1980s JAPAN PH-1R   |   RES 0% = LIQUID PH-1 TO VOCAL";
        g.drawText (infoTxt, infoBox.toNearestInt(), juce::Justification::centred);
    }

    // 3. Right Bay: 666 Hz Split Shelf dB Grid (pixel-aligned with kThumbRadius = 12)
    const float gridTop     = static_cast<float> (shelfLowSlider.getY() + VintageModLookAndFeel::kThumbRadius);
    const float gridBottom  = static_cast<float> (shelfLowSlider.getBottom() - VintageModLookAndFeel::kThumbRadius);
    const float scaleXLeft  = static_cast<float> (shelfLowSlider.getX()) - 4.0f;
    const float scaleXRight = static_cast<float> (shelfHighSlider.getRight()) + 4.0f;

    const std::array<int, 5> dbMarks = { 12, 6, 0, -6, -12 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff808896) : juce::Colour (0xff2b3038));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleXLeft, scaleXRight);

        g.setColour (isZero ? juce::Colour (0xfff6f2e4) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, bayDividerX + 4, static_cast<int> (std::round (yPos)) - 7, 32, 14, juce::Justification::centredRight);
    }

    const int shelfLabelY = shelfLowSlider.getBottom() + 8;
    g.setFont (juce::Font (juce::FontOptions (12.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffffb84d));
    g.drawText ("<666", shelfLowSlider.getX() - 4, shelfLabelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, shelfLabelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 4. Pedal Title & Silkscreen Banner
    g.setColour (pal.bannerText);
    g.setFont (juce::Font (juce::FontOptions (24.0f, juce::Font::bold)));
    g.drawText ("VINTAGE MOD", 20, 458, static_cast<int> (w) - 40, 28, juce::Justification::centred);

    g.setColour (pal.subText);
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("MICRO FLANGE  |  MISTRESS  |  FL-9  |  PHASE 45/90  |  PH-1R  |  UNI-VIBE",
                16, 487, static_cast<int> (w) - 32, 16, juce::Justification::centred);

    // Subtle divider line
    g.setColour (pal.bannerText.withAlpha (0.25f));
    g.drawHorizontalLine (508, 48.0f, w - 48.0f);

    // 5. Classic Chrome Stomp Footswitch
    const float sx = static_cast<float> (stompBounds.getCentreX());
    const float sy = static_cast<float> (stompBounds.getCentreY());

    g.setColour (juce::Colours::black.withAlpha (0.48f));
    g.fillEllipse (sx - 31.0f, sy - 27.0f, 62.0f, 62.0f);

    juce::ColourGradient washerGrad (juce::Colour (0xffeceff2), sx - 22.0f, sy - 22.0f,
                                     juce::Colour (0xff788088), sx + 22.0f, sy + 22.0f, false);
    g.setGradientFill (washerGrad);
    g.fillEllipse (sx - 29.0f, sy - 29.0f, 58.0f, 58.0f);

    g.setColour (juce::Colour (0xff4e545c));
    g.drawEllipse (sx - 22.0f, sy - 22.0f, 44.0f, 44.0f, 2.0f);

    juce::ColourGradient btnGrad (juce::Colour (0xfff8fafc), sx - 11.0f, sy - 13.0f,
                                  juce::Colour (0xff8c949e), sx + 13.0f, sy + 13.0f, false);
    g.setGradientFill (btnGrad);
    g.fillEllipse (sx - 16.0f, sy - 16.0f, 32.0f, 32.0f);
    g.setColour (juce::Colour (0xff3a4046));
    g.drawEllipse (sx - 16.0f, sy - 16.0f, 32.0f, 32.0f, 1.4f);

    // Dynamic Status Bar below stomp switch (pure ASCII)
    g.setColour (isActive ? pal.bannerText : pal.subText.withAlpha (0.75f));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));

    juce::String statusTxt = "TRUE BYPASS  (CLICK FOOTSWITCH)";
    if (isActive)
    {
        juce::String modeTxt;
        switch (currentMode)
        {
            case ModMode::MicroFlange: modeTxt = "MICRO FLANGE"; break;
            case ModMode::Phase4590:
                modeTxt = juce::String (isPhase90 ? "PHASE 90 " : "PHASE 45 ") + (isPhaseBlock ? "BLOCK" : "SCRIPT");
                break;
            case ModMode::Mistress:    modeTxt = isFilterMatrix ? "MISTRESS MATRIX" : "MISTRESS"; break;
            case ModMode::IbanezFL9:   modeTxt = "IBANEZ FL-9"; break;
            case ModMode::BossPH1R:    modeTxt = "BOSS PH-1R"; break;
            case ModMode::UniVibe:
                modeTxt = juce::String (isVibeModern ? "UNI-VIBE MOD " : "UNI-VIBE 69 ")
                        + (isVibeVibrato ? "VIBRATO" : "CHORUS");
                break;
        }
        statusTxt = "ENGAGED  |  " + modeTxt
                  + (isStereoWide ? "  |  WIDE STEREO" : "  |  MONO")
                  + (isShelfWetOnly ? "  |  666 WET" : "  |  666 ALL");
    }
    g.drawText (statusTxt, 20, 602, static_cast<int> (w) - 40, 20, juce::Justification::centred);
}

void BarloVintageModAudioProcessorEditor::resized()
{
    flatShelfBtn.setBounds (getWidth() - 102, 18, 80, 24);

    // 2x3 Mode Selector Grid (x = 20..560, total width = 540 -> 3 buttons x 174 + 2 gaps x 9 = 540)
    const int btnW  = 174;
    const int btnH  = 27;
    const int gapX  = 9;
    const int row1Y = 54;
    const int row2Y = 87;

    // Top Row: Analog BBD Flangers
    microBtn.setBounds    (20,                  row1Y, btnW, btnH);
    mistressBtn.setBounds (20 + (btnW + gapX),  row1Y, btnW, btnH);
    fl9Btn.setBounds      (20 + (btnW + gapX)*2, row1Y, btnW, btnH);

    // Bottom Row: All-Pass & Optical Phasers
    phaseBtn.setBounds    (20,                  row2Y, btnW, btnH);
    ph1rBtn.setBounds     (20 + (btnW + gapX),  row2Y, btnW, btnH);
    univibeBtn.setBounds  (20 + (btnW + gapX)*2, row2Y, btnW, btnH);

    // Left Bay Knobs (x = 20..398): 3 columns (cx = 82, 209, 336)
    const int knobSize = 84;
    knob1.setBounds   (40,  174, knobSize, knobSize);
    knob2.setBounds   (167, 174, knobSize, knobSize);
    mixKnob.setBounds (294, 174, knobSize, knobSize);

    knob3.setBounds   (40,  290, knobSize, knobSize);
    knob4.setBounds   (167, 290, knobSize, knobSize);

    // MONO / WIDE Stereo Spread toggle neatly under MIX
    stereoSwitchBounds = juce::Rectangle<int> (294, 290, 84, 84);

    // Mode-specific horizontal toggle switches (y = 392..432)
    leftBottomToggleBounds   = juce::Rectangle<int> (36,  392, 168, 40);
    rightBottomToggleBounds  = juce::Rectangle<int> (214, 392, 168, 40);
    centerBottomToggleBounds = juce::Rectangle<int> (74,  392, 270, 40);

    // Right Bay: WET / ALL route buttons + 2 vertical 666 Hz Shelf faders
    // Fader height = 204 px, kThumbRadius = 12 px -> exact 180 px active travel (45 px per 6 dB)
    shelfWetBtn.setBounds (414, 160, 62, 22);
    shelfAllBtn.setBounds (482, 160, 62, 22);

    const int shelfY = 198;
    const int shelfH = 204;
    const int shelfW = 50;
    shelfLowSlider.setBounds  (440, shelfY, shelfW, shelfH);
    shelfHighSlider.setBounds (496, shelfY, shelfW, shelfH);

    // Bottom chrome stomp footswitch centered on pedal
    stompBounds = juce::Rectangle<int> ((getWidth() - 88) / 2, 514, 88, 84);
}
