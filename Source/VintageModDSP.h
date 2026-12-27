#pragma once

#include <array>
#include <vector>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Vintage Mod v1.0 - 4-in-1 Analog Modulation Engine + 666 Hz Split Shelf (WET / ALL)
 *
 * Four Classic Circuits (volume-matched, zero artificial clock hiss):
 *   Mode 0: MXR Micro Flanger (M152, 1980-81)
 *           512-stage Reticon SAD512D BBD character, factory-locked sweet-spot sweep
 *           (~0.95 ms .. ~7.2 ms), warm 5.8 kHz anti-aliasing/reconstruction filtering.
 *           Controls: RATE, REGEN.
 *   Mode 1: MXR Phase 45 / Phase 90 (Script & Block, Phase 95 topology)
 *           2-stage (45) or 4-stage (90) JFET TPT 1st-order All-Pass cascade,
 *           AC-coupled mid-band feedback (R28 style) in BLOCK mode, subtle JFET warmth.
 *           Controls: SPEED, 45/90 toggle, SCRIPT/BLOCK toggle.
 *   Mode 2: Electro-Harmonix Electric Mistress (V2 / Deluxe - Gilmour / ElecLady)
 *           1024-stage SAD1024 BBD character, silvery short-delay comb (~0.45 ms .. ~11.8 ms),
 *           authentic volume-drop compensation, plus FILTER MATRIX mode (freezes LFO so RANGE
 *           manually parks the comb filter).
 *           Controls: RATE, RANGE, COLOR, FILTER MATRIX toggle.
 *   Mode 3: Ibanez FL-9 (Early 1980s Classic)
 *           1024-stage Panasonic MN3207 9V BBD character (~0.60 ms .. ~12.5 ms),
 *           lush 80s jet-to-chorus sweep with warm 6.3 kHz reconstruction filtering.
 *           Controls: SPEED, WIDTH, REGEN, D-TIME.
 *
 * Shared Studio Features:
 *   - Equal-power MIX (0% = pure dry, 50% = authentic 1:1 comb/notch pedal balance with
 *     zero volume drop, 100% = pure wet for Cubase FX Channel / Send parallel routing).
 *   - MONO / WIDE (90-degree quadrature LFO spread on R channel; mono-compatible).
 *   - 64-bit Complementary 666 Hz Butterworth Split Shelf (<666 / 666>, +/-12 dB) with
 *     WET (sculpts only modulated branch) vs ALL (master post-mix) routing.
 */

enum class ModMode : int
{
    MicroFlange = 0,
    Phase4590   = 1,
    Mistress    = 2,
    IbanezFL9   = 3
};

class ModOnePole
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (fc, fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class ModAllPass1st
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float process (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (fc, fs * 0.44f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return 2.0f * lp - x;
    }

private:
    float z = 0.0f;
};

class ModHighShelf1st
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float process (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc / sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

private:
    float z = 0.0f;
};

class BbdDelayLine
{
public:
    void prepare (double sampleRate, double maxDelayMs = 25.0)
    {
        const auto minLen = static_cast<size_t> (std::ceil (maxDelayMs * 0.001 * std::max (sampleRate, 8000.0))) + 16;
        size_t sz = 64;
        while (sz < minLen)
            sz <<= 1;

        buffer.assign (sz, 0.0f);
        mask = sz - 1;
        writePos = 0;
    }

    void reset() noexcept
    {
        std::fill (buffer.begin(), buffer.end(), 0.0f);
        writePos = 0;
    }

    inline void push (float x) noexcept
    {
        buffer[writePos] = x;
        writePos = (writePos + 1) & mask;
    }

    inline float readHermite (float delaySamples) const noexcept
    {
        const float maxD = static_cast<float> (buffer.size() - 4);
        const float d = std::clamp (delaySamples, 1.0f, maxD);

        // writePos points to next write slot; most recent sample is at writePos - 1
        const float readPos = static_cast<float> (writePos) - 1.0f - d;
        const int i0 = static_cast<int> (std::floor (readPos));
        const float frac = readPos - static_cast<float> (i0);

        const auto idxM1 = static_cast<size_t> (i0 - 1) & mask;
        const auto idx0  = static_cast<size_t> (i0)     & mask;
        const auto idx1  = static_cast<size_t> (i0 + 1) & mask;
        const auto idx2  = static_cast<size_t> (i0 + 2) & mask;

        const float ym1 = buffer[idxM1];
        const float y0  = buffer[idx0];
        const float y1  = buffer[idx1];
        const float y2  = buffer[idx2];

        const float c0 = y0;
        const float c1 = 0.5f * (y1 - ym1);
        const float c2 = ym1 - 2.5f * y0 + 2.0f * y1 - 0.5f * y2;
        const float c3 = 0.5f * (y2 - ym1) + 1.5f * (y0 - y1);

        return ((c3 * frac + c2) * frac + c1) * frac + c0;
    }

private:
    std::vector<float> buffer;
    size_t mask = 0;
    size_t writePos = 0;
};

class SplitShelf666Mod
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488; // Butterworth Q = 1/sqrt(2)

        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }

        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

class VintageModChannel
{
public:
    void prepare (double sampleRate)
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        delayLine.prepare (sampleRate, 25.0);
        shelf666.prepare (sampleRate);
        delaySmoothCoeff = 1.0f - std::exp (-1.0f / (0.004f * fs)); // 4ms silky manual/matrix sweep smoothing
        reset();
    }

    void reset() noexcept
    {
        delayLine.reset();
        bbdPreLp.reset();
        bbdPostLp.reset();
        bbdFbHp.reset();
        mistressAirShelf.reset();
        bbdFbSample = 0.0f;
        smoothedDelayMs = 2.5f;

        for (auto& ap : allPassStages)
            ap.reset();
        phaserFbHp.reset();
        phaserPostLp.reset();
        phaserFbSample = 0.0f;

        shelf666.reset();
    }

    void resetShelfOnly() noexcept
    {
        shelf666.reset();
    }

    // Evaluate smooth analog-style triangle/sine hybrid LFO shape in [0..1]
    static inline float evalAnalogLfo01 (float phase01) noexcept
    {
        constexpr float kTwoPi = 6.28318530717958647692f;
        const float p = phase01 - std::floor (phase01);
        const float tri = (p < 0.5f) ? (2.0f * p) : (2.0f * (1.0f - p));
        const float sin01 = 0.5f - 0.5f * std::cos (kTwoPi * p);
        // Classic analog op-amp triangle with gentle rounded turnarounds (70% tri + 30% sine)
        return 0.70f * tri + 0.30f * sin01;
    }

    inline float processSample (float input,
                                ModMode mode,
                                float lfoPhase01,
                                bool isRightChannel,
                                bool stereoWide,
                                float knob2Norm,
                                float knob3Norm,
                                float knob4Norm,
                                bool phase90,
                                bool phaseBlock,
                                bool filterMatrix,
                                float mix01,
                                float lowShelfDb,
                                float highShelfDb,
                                bool shelfWetOnly) noexcept
    {
        // Quadrature 90-degree phase offset for mono-compatible stereo spread when WIDE is enabled
        const float chPhase = lfoPhase01 + ((stereoWide && isRightChannel) ? 0.25f : 0.0f);
        const float lfo01 = evalAnalogLfo01 (chPhase);

        float wet = 0.0f;

        switch (mode)
        {
            case ModMode::MicroFlange:
            {
                // MXR Micro Flanger (M152, SAD512D 512-stage BBD):
                // Factory-locked warm sweep (0.95 ms .. 7.20 ms), positive regen up to 0.84
                const float targetMs = 0.95f * std::pow (7.20f / 0.95f, lfo01);
                const float fb = std::pow (knob3Norm, 0.85f) * 0.84f;
                wet = processBbdCore (input, targetMs, fb, 5800.0f, 1.55f, false);
                break;
            }

            case ModMode::Phase4590:
            {
                // MXR Phase 45 (2-stage) / Phase 90 (4-stage), Script vs Block
                wet = processPhaserCore (input, lfo01, phase90, phaseBlock);
                break;
            }

            case ModMode::Mistress:
            {
                // EHX Electric Mistress (V2 / Deluxe, SAD1024 BBD):
                // Silvery short-delay range down to 0.45 ms, plus iconic Filter Matrix mode!
                const float rangeNorm = knob2Norm;
                const float colorFb   = std::pow (knob3Norm, 0.82f) * 0.88f;

                float targetMs = 0.45f;
                if (filterMatrix)
                {
                    // Frozen LFO: RANGE manually sweeps the comb filter across 0.45 ms .. 9.8 ms
                    const float manualPos = std::clamp (rangeNorm + ((stereoWide && isRightChannel) ? 0.045f : 0.0f), 0.0f, 1.0f);
                    targetMs = 0.45f * std::pow (9.80f / 0.45f, manualPos);
                }
                else
                {
                    // LFO sweep: RANGE controls sweep ceiling from tight 1.1 ms up to lush 11.8 ms
                    const float minMs = 0.45f;
                    const float maxMs = 1.10f * std::pow (11.80f / 1.10f, rangeNorm);
                    targetMs = minMs * std::pow (maxMs / minMs, lfo01);
                }

                wet = processBbdCore (input, targetMs, colorFb, 7400.0f, 1.45f, true);
                break;
            }

            case ModMode::IbanezFL9:
            {
                // Early 1980s Ibanez FL-9 (MN3207 1024-stage 9V BBD):
                // 4 full independent controls: SPEED (LFO), WIDTH (knob2), REGEN (knob3), D-TIME (knob4)
                const float widthNorm = knob2Norm;
                const float regenFb   = std::pow (knob3Norm, 0.85f) * 0.86f;
                const float dTimeNorm = knob4Norm;

                // D-TIME sets center/base delay from tight 0.65 ms metallic flange up to 8.5 ms lush chorus
                const float baseMs  = 0.65f * std::pow (8.50f / 0.65f, dTimeNorm);
                // WIDTH sweeps exponentially around/above base delay (up to ~14.5 ms max)
                const float ratio   = 1.0f + widthNorm * 7.5f;
                const float minMs   = std::max (0.55f, baseMs / std::sqrt (ratio));
                const float maxMs   = std::min (15.5f, baseMs * std::sqrt (ratio));
                const float targetMs = minMs * std::pow (maxMs / minMs, lfo01);

                wet = processBbdCore (input, targetMs, regenFb, 6400.0f, 1.40f, false);
                break;
            }
        }

        // Apply 666 Hz Split Butterworth Shelf in WET mode (before dry/wet blend)
        if (shelfWetOnly)
            wet = shelf666.processSample (wet, lowShelfDb, highShelfDb);

        // Equal-power Dry/Wet Mix:
        //   0%   -> pure dry (1.000 / 0.000)
        //   50%  -> exact 1:1 comb/notch cancellation (0.7071 / 0.7071) with zero volume drop!
        //   100% -> pure wet (0.000 / 1.000) for Cubase FX Channel / Send
        constexpr float kHalfPi = 1.57079632679489661923f;
        const float dryGain = std::cos (mix01 * kHalfPi);
        const float wetGain = std::sin (mix01 * kHalfPi);

        float out = input * dryGain + wet * wetGain;

        // Apply 666 Hz Split Butterworth Shelf in ALL mode (master post-mix)
        if (! shelfWetOnly)
            out = shelf666.processSample (out, lowShelfDb, highShelfDb);

        return out;
    }

private:
    inline float processBbdCore (float input,
                                 float targetDelayMs,
                                 float fbGain,
                                 float bbdLpfFc,
                                 float bbdCeiling,
                                 bool mistressSparkle) noexcept
    {
        // Smooth delay changes (especially silky when manually sweeping Filter Matrix / D-Time)
        smoothedDelayMs += delaySmoothCoeff * (targetDelayMs - smoothedDelayMs);

        // Input + feedback into soft BBD compander / bucket-brigade headroom ceiling
        float u = input + fbGain * bbdFbSample;
        u = bbdCeiling * std::tanh (u / bbdCeiling);

        // Pre-BBD anti-aliasing LPF
        u = bbdPreLp.processLP (u, bbdLpfFc, fs);

        delayLine.push (u);
        float y = delayLine.readHermite (smoothedDelayMs * 0.001f * fs);

        // Post-BBD reconstruction LPF
        y = bbdPostLp.processLP (y, bbdLpfFc, fs);

        // Authentic silvery SAD1024 Electric Mistress air presence (+1.8 dB above 2.6 kHz)
        if (mistressSparkle)
            y = mistressAirShelf.process (y, 2600.0f, 1.8f, fs);

        // AC-coupled feedback path (45 Hz HPF keeps regeneration tight & DC-free)
        bbdFbSample = bbdFbHp.processHP (y, 45.0f, fs);
        return y;
    }

    inline float processPhaserCore (float input, float lfo01, bool isPhase90, bool isBlock) noexcept
    {
        // Authentic MXR JFET All-Pass frequency sweep:
        //   Phase 90: ~135 Hz .. ~2.65 kHz (4 stages -> 2 sweeping deep notches)
        //   Phase 45: ~165 Hz .. ~2.15 kHz (2 stages -> 1 smooth Uni-Vibe-like notch)
        const float fMin = isPhase90 ? 135.0f : 165.0f;
        const float fMax = isPhase90 ? 2650.0f : 2150.0f;
        const float fc = fMin * std::pow (fMax / fMin, lfo01);

        // Feedback amount:
        //   Phase 90 Script: ~0.06 (silky vintage, no R28 throb)
        //   Phase 90 Block:  ~0.52 (iconic R28 throbbing mid-push)
        //   Phase 45 Script:  0.00 (pure vintage 2-stage liquid shimmer)
        //   Phase 45 Block:  ~0.38 (Phase 95 style resonant 2-stage flavor)
        const float fbGain = isPhase90
            ? (isBlock ? 0.52f : 0.06f)
            : (isBlock ? 0.38f : 0.00f);

        // Subtle JFET warm saturation inside the phase loop
        float x = input + fbGain * phaserFbSample;
        x = 2.4f * std::tanh (x / 2.4f);

        float y = x;
        const int numStages = isPhase90 ? 4 : 2;
        for (int i = 0; i < numStages; ++i)
            y = allPassStages[static_cast<size_t> (i)].process (y, fc, fs);

        // Authentic MXR R28 + C AC-coupled feedback (~140 Hz HPF keeps bass clean & focuses mid throb)
        phaserFbSample = phaserFbHp.processHP (y, 140.0f, fs);

        // Gentle analog op-amp top-end smoothness
        y = phaserPostLp.processLP (y, 13500.0f, fs);

        // Keep Block mode volume nicely balanced with Script mode
        const float makeup = isBlock ? 0.86f : 1.0f;
        return y * makeup;
    }

    float fs = 88200.0f;
    float delaySmoothCoeff = 0.003f;

    // BBD Flanger engine states
    BbdDelayLine delayLine;
    ModOnePole bbdPreLp;
    ModOnePole bbdPostLp;
    ModOnePole bbdFbHp;
    ModHighShelf1st mistressAirShelf;
    float bbdFbSample = 0.0f;
    float smoothedDelayMs = 2.5f;

    // JFET All-Pass Phaser engine states
    std::array<ModAllPass1st, 4> allPassStages;
    ModOnePole phaserFbHp;
    ModOnePole phaserPostLp;
    float phaserFbSample = 0.0f;

    // 666 Hz Split Butterworth Shelf
    SplitShelf666Mod shelf666;
};
