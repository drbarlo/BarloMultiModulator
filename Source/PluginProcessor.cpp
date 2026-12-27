#include "PluginProcessor.h"
#include "PluginEditor.h"

BarloVintageModAudioProcessor::BarloVintageModAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    modeParam         = apvts.getRawParameterValue ("mode");
    knob1Param        = apvts.getRawParameterValue ("rate");
    knob2Param        = apvts.getRawParameterValue ("depth");
    knob3Param        = apvts.getRawParameterValue ("regen");
    knob4Param        = apvts.getRawParameterValue ("dtime");
    mixParam          = apvts.getRawParameterValue ("mix");
    phase90Param      = apvts.getRawParameterValue ("phase90");
    phaseBlockParam   = apvts.getRawParameterValue ("phaseBlock");
    filterMatrixParam = apvts.getRawParameterValue ("filterMatrix");
    vibeModernParam   = apvts.getRawParameterValue ("vibeModern");
    vibeVibratoParam  = apvts.getRawParameterValue ("vibeVibrato");
    stereoWideParam   = apvts.getRawParameterValue ("stereoWide");
    shelfLowParam     = apvts.getRawParameterValue ("shelfLow666");
    shelfHighParam    = apvts.getRawParameterValue ("shelfHigh666");
    shelfWetOnlyParam = apvts.getRawParameterValue ("shelfWetOnly");
    activeParam       = apvts.getRawParameterValue ("active");
}

juce::AudioProcessorValueTreeState::ParameterLayout BarloVintageModAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto knobRange  = juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f);
    auto mixRange   = juce::NormalisableRange<float> (0.0f, 100.0f, 0.5f);
    auto shelfRange = juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f);

    // Keep indices 0..3 identical to v1.0, append 4 (Boss PH-1R) and 5 (Uni-Vibe)
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("mode", 1),
        "Pedal Mode",
        juce::StringArray { "Micro Flange", "Phase 45/90", "Mistress", "FL-9", "Boss PH-1R", "Uni-Vibe" },
        0));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("rate", 1), "Rate / Speed", knobRange, 3.2f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("depth", 1), "Range / Width / Depth / Intensity", knobRange, 6.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("regen", 1), "Regen / Color / Res / Lamp Bias", knobRange, 4.8f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("dtime", 1), "Delay Time", knobRange, 4.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("mix", 1), "Mix", mixRange, 50.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("phase90", 1), "Phase 45 / 90", true));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("phaseBlock", 1), "Phase Script / Block", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("filterMatrix", 1), "Filter Matrix", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("vibeModern", 1), "Uni-Vibe 69 Vint / Modern", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("vibeVibrato", 1), "Uni-Vibe Chorus / Vibrato", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("stereoWide", 1), "Stereo Spread", false));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfLow666", 1), "Low Shelf <666 Hz", shelfRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfHigh666", 1), "High Shelf >666 Hz", shelfRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("shelfWetOnly", 1), "666 Hz Wet Only", true));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1), "Active", true));

    return { params.begin(), params.end() };
}

bool BarloVintageModAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

float BarloVintageModAudioProcessor::mapRateKnobToHz (float knob01, ModMode mode) noexcept
{
    switch (mode)
    {
        case ModMode::MicroFlange: return 0.07f * std::pow (6.5f  / 0.07f, knob01);
        case ModMode::Phase4590:   return 0.06f * std::pow (8.5f  / 0.06f, knob01);
        case ModMode::Mistress:    return 0.05f * std::pow (7.0f  / 0.05f, knob01);
        case ModMode::IbanezFL9:   return 0.06f * std::pow (8.0f  / 0.06f, knob01);
        case ModMode::BossPH1R:    return 0.06f * std::pow (10.0f / 0.06f, knob01);
        case ModMode::UniVibe:     return 0.22f * std::pow (9.0f  / 0.22f, knob01);
    }
    return 0.5f;
}

void BarloVintageModAudioProcessor::resetSmoothersForRate (double osRate)
{
    smoothKnob1.reset (osRate, 0.015);
    smoothKnob1.setCurrentAndTargetValue (knob1Param->load() * 0.1f);

    smoothKnob2.reset (osRate, 0.020);
    smoothKnob2.setCurrentAndTargetValue (knob2Param->load() * 0.1f);

    smoothKnob3.reset (osRate, 0.015);
    smoothKnob3.setCurrentAndTargetValue (knob3Param->load() * 0.1f);

    smoothKnob4.reset (osRate, 0.020);
    smoothKnob4.setCurrentAndTargetValue (knob4Param->load() * 0.1f);

    smoothMix.reset (osRate, 0.015);
    smoothMix.setCurrentAndTargetValue (mixParam->load() * 0.01f);

    smoothShelfLowDb.reset (osRate, 0.015);
    smoothShelfLowDb.setCurrentAndTargetValue (shelfLowParam->load());

    smoothShelfHighDb.reset (osRate, 0.015);
    smoothShelfHighDb.setCurrentAndTargetValue (shelfHighParam->load());
}

void BarloVintageModAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    // Pre-allocate 2x (live) and 4x (silent auto-mixdown) banks
    for (int idx = 0; idx < 2; ++idx)
    {
        const auto stages = static_cast<size_t> (idx + 1); // 1 = 2x, 2 = 4x
        oversamplers[static_cast<size_t> (idx)] = std::make_unique<juce::dsp::Oversampling<float>> (
            numCh,
            stages,
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
            true);
        oversamplers[static_cast<size_t> (idx)]->initProcessing (static_cast<size_t> (maxBlock));

        const double osRate = sampleRate * static_cast<double> (oversamplers[static_cast<size_t> (idx)]->getOversamplingFactor());
        osRates[static_cast<size_t> (idx)] = osRate;

        for (auto& ch : modBanks[static_cast<size_t> (idx)])
            ch.prepare (osRate);
    }

    // Report exact latency for Cubase ADC (keeps parallel FX Channel Sends phase-aligned)
    setLatencySamples (static_cast<int> (std::round (oversamplers[0]->getLatencyInSamples())));

    activeOsIndex = isNonRealtime() ? 1 : 0;
    lastMode = static_cast<ModMode> (juce::jlimit (0, 5, static_cast<int> (std::round (modeParam->load()))));
    lastShelfWetOnly = (shelfWetOnlyParam->load() > 0.5f);
    modeFadeGain = 1.0f;

    resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);
}

void BarloVintageModAudioProcessor::releaseResources()
{
    for (int idx = 0; idx < 2; ++idx)
    {
        for (auto& ch : modBanks[static_cast<size_t> (idx)])
            ch.reset();
        if (oversamplers[static_cast<size_t> (idx)] != nullptr)
            oversamplers[static_cast<size_t> (idx)]->reset();
    }
}

void BarloVintageModAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversamplers[0] == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    // Silent background auto-oversampling: 2x live -> 4x automatically during offline mixdown
    const int desiredOsIndex = isNonRealtime() ? 1 : 0;
    if (desiredOsIndex != activeOsIndex)
    {
        activeOsIndex = desiredOsIndex;
        oversamplers[static_cast<size_t> (activeOsIndex)]->reset();
        for (auto& ch : modBanks[static_cast<size_t> (activeOsIndex)])
            ch.reset();
        resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);
    }

    const auto currentMode = static_cast<ModMode> (
        juce::jlimit (0, 5, static_cast<int> (std::round (modeParam->load()))));
    const bool shelfWetOnly = (shelfWetOnlyParam->load() > 0.5f);

    if (currentMode != lastMode)
    {
        for (auto& ch : modBanks[static_cast<size_t> (activeOsIndex)])
            ch.reset();
        lastMode = currentMode;
        modeFadeGain = 0.0f; // Clickless ~8 ms fade-in after circuit swap
    }
    else if (shelfWetOnly != lastShelfWetOnly)
    {
        for (auto& ch : modBanks[static_cast<size_t> (activeOsIndex)])
            ch.resetShelfOnly();
        lastShelfWetOnly = shelfWetOnly;
    }

    smoothKnob1.setTargetValue (juce::jlimit (0.0f, 1.0f, knob1Param->load() * 0.1f));
    smoothKnob2.setTargetValue (juce::jlimit (0.0f, 1.0f, knob2Param->load() * 0.1f));
    smoothKnob3.setTargetValue (juce::jlimit (0.0f, 1.0f, knob3Param->load() * 0.1f));
    smoothKnob4.setTargetValue (juce::jlimit (0.0f, 1.0f, knob4Param->load() * 0.1f));
    smoothMix.setTargetValue (juce::jlimit (0.0f, 1.0f, mixParam->load() * 0.01f));
    smoothShelfLowDb.setTargetValue (shelfLowParam->load());
    smoothShelfHighDb.setTargetValue (shelfHighParam->load());

    const bool phase90      = (phase90Param->load() > 0.5f);
    const bool phaseBlock   = (phaseBlockParam->load() > 0.5f);
    const bool filterMatrix = (filterMatrixParam->load() > 0.5f);
    const bool vibeModern   = (vibeModernParam->load() > 0.5f);
    const bool vibeVibrato  = (vibeVibratoParam->load() > 0.5f);
    const bool stereoWide   = (stereoWideParam->load() > 0.5f);
    const bool isActive     = (activeParam->load() > 0.5f);

    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    auto& activeOs   = *oversamplers[static_cast<size_t> (activeOsIndex)];
    auto& activeBank = modBanks[static_cast<size_t> (activeOsIndex)];
    const double osRate = osRates[static_cast<size_t> (activeOsIndex)];
    const float fadeStep = static_cast<float> (1.0 / (0.008 * osRate));

    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = activeOs.processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    const bool freezeLfo = (currentMode == ModMode::Mistress && filterMatrix);

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float k1     = smoothKnob1.getNextValue();
        const float k2     = smoothKnob2.getNextValue();
        const float k3     = smoothKnob3.getNextValue();
        const float k4     = smoothKnob4.getNextValue();
        const float mix01  = smoothMix.getNextValue();
        const float shLow  = smoothShelfLowDb.getNextValue();
        const float shHigh = smoothShelfHighDb.getNextValue();

        if (! freezeLfo)
        {
            const float rateHz = mapRateKnobToHz (k1, currentMode);
            lfoPhase += static_cast<double> (rateHz) / osRate;
            if (lfoPhase >= 1.0)
                lfoPhase -= std::floor (lfoPhase);
        }

        const float phaseF = static_cast<float> (lfoPhase);

        if (modeFadeGain < 1.0f)
            modeFadeGain = std::min (1.0f, modeFadeGain + fadeStep);

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float* ptr = osBlock.getChannelPointer (static_cast<size_t> (ch));
            const float drySample = ptr[s];
            const float procSample = activeBank[static_cast<size_t> (ch)].processSample (
                drySample,
                currentMode,
                phaseF,
                ch == 1,
                stereoWide,
                k2, k3, k4,
                phase90,
                phaseBlock,
                filterMatrix,
                vibeModern,
                vibeVibrato,
                mix01,
                shLow,
                shHigh,
                shelfWetOnly);

            ptr[s] = drySample * (1.0f - modeFadeGain) + procSample * modeFadeGain;
        }
    }

    activeOs.processSamplesDown (baseBlock);

    // Clickless true-bypass crossfade
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }

    // Drive Jewel LED from real Uni-Vibe incandescent lamp state in Uni-Vibe mode!
    float dispVal = 0.5f;
    if (freezeLfo)
        dispVal = 1.0f;
    else if (currentMode == ModMode::UniVibe)
        dispVal = activeBank[0].getVibeLampState();
    else
        dispVal = VintageModChannel::evalAnalogLfo01 (static_cast<float> (lfoPhase));

    lfoDisplayAtomic.store (dispVal, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BarloVintageModAudioProcessor::createEditor()
{
    return new BarloVintageModAudioProcessorEditor (*this);
}

void BarloVintageModAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BarloVintageModAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BarloVintageModAudioProcessor();
}
