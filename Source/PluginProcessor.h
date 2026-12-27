#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "VintageModDSP.h"
#include <array>
#include <memory>

class BarloVintageModAudioProcessor : public juce::AudioProcessor
{
public:
    BarloVintageModAudioProcessor();
    ~BarloVintageModAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.05; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Live LFO / Uni-Vibe incandescent lamp position (0..1) for rate-synced Jewel LED pulse
    float getLfoDisplay01() const noexcept { return lfoDisplayAtomic.load (std::memory_order_relaxed); }

private:
    void resetSmoothersForRate (double osRate);
    static float mapRateKnobToHz (float knob01, ModMode mode) noexcept;

    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* modeParam         = nullptr;
    std::atomic<float>* knob1Param        = nullptr; // RATE / SPEED
    std::atomic<float>* knob2Param        = nullptr; // RANGE / WIDTH / DEPTH / INTENSITY
    std::atomic<float>* knob3Param        = nullptr; // REGEN / COLOR / RES / LAMP BIAS
    std::atomic<float>* knob4Param        = nullptr; // D-TIME
    std::atomic<float>* mixParam          = nullptr; // 0..100% (default 50%)
    std::atomic<float>* phase90Param      = nullptr; // 0 = 45, 1 = 90
    std::atomic<float>* phaseBlockParam   = nullptr; // 0 = SCRIPT, 1 = BLOCK
    std::atomic<float>* filterMatrixParam = nullptr; // 0 = LFO, 1 = FILTER MATRIX
    std::atomic<float>* vibeModernParam   = nullptr; // 0 = 69 VINT, 1 = MODERN
    std::atomic<float>* vibeVibratoParam  = nullptr; // 0 = CHORUS, 1 = VIBRATO
    std::atomic<float>* stereoWideParam   = nullptr; // 0 = MONO, 1 = WIDE
    std::atomic<float>* shelfLowParam     = nullptr;
    std::atomic<float>* shelfHighParam    = nullptr;
    std::atomic<float>* shelfWetOnlyParam = nullptr; // 1 = WET, 0 = ALL
    std::atomic<float>* activeParam       = nullptr; // 1 = Active, 0 = Bypass

    juce::SmoothedValue<float> smoothKnob1;
    juce::SmoothedValue<float> smoothKnob2;
    juce::SmoothedValue<float> smoothKnob3;
    juce::SmoothedValue<float> smoothKnob4;
    juce::SmoothedValue<float> smoothMix;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothBypassMix;

    // Silent background auto-oversampling:
    //   [0] = 2x (live low-latency realtime)
    //   [1] = 4x (automatic HQ offline DAW mixdown / export)
    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 2> oversamplers;
    std::array<std::array<VintageModChannel, 2>, 2> modBanks;
    std::array<double, 2> osRates { 88200.0, 176400.0 };
    int activeOsIndex = 0;

    ModMode lastMode = ModMode::MicroFlange;
    bool lastShelfWetOnly = true;
    float modeFadeGain = 1.0f;

    double lfoPhase = 0.0;
    std::atomic<float> lfoDisplayAtomic { 0.5f };

    juce::AudioBuffer<float> dryBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloVintageModAudioProcessor)
};
