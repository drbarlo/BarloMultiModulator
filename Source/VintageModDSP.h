#pragma once

#include <array>
#include <vector>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Vintage Mod v1.1 - 6-in-1 Analog Modulation Engine + 666 Hz Split Shelf (WET / ALL)
 *
 * Six Classic Circuits (3 Analog BBD Flangers + 3 All-Pass / Optical Phasers, volume-matched):
 *   Mode 0: MXR Micro Flanger (M152, 1980-81)
 *           512-stage Reticon SAD512D BBD, locked sweet-spot sweep (~0.95..7.2 ms).
 *           Controls: RATE, REGEN.
 *   Mode 1: MXR Phase 45 / Phase 90 (Script & Block, Phase 95 topology)
 *           2-stage (45) or 4-stage (90) JFET All-Pass cascade, R28 feedback in BLOCK mode.
 *           Controls: SPEED, 45/90 toggle, SCRIPT/BLOCK toggle.
 *   Mode 2: Electro-Harmonix Electric Mistress (V2 / Deluxe - Gilmour / ElecLady)
 *           1024-stage SAD1024 BBD, silvery comb (~0.45..11.8 ms), volume-drop compensation,
 *           plus FILTER MATRIX mode (freezes LFO so RANGE manually parks the comb filter).
 *           Controls: RATE, RANGE, COLOR, FILTER MATRIX toggle.
 *   Mode 3: Ibanez FL-9 (Early 1980s Classic)
 *           1024-stage Panasonic MN3207 9V BBD (~0.55..15.5 ms), lush 80s jet-to-chorus.
 *           Controls: SPEED, WIDTH, REGEN, D-TIME.
 *   Mode 4: Boss PH-1R (1980-85 Japan)
 *           4-stage wide-band transparent JFET All-Pass (~95..3600 Hz), continuous RES from
 *           liquid PH-1 (0%) to rich vocal resonance (100%), independent DEPTH & RATE.
 *           Controls: RATE, DEPTH, RES.
 *   Mode 5: 1969 Shin-Ei Uni-Vibe
 *           Authentic staggered 4-stage capacitor network (220nF, 15nF, 4.7nF, 0.47nF) with
 *           hand-matched CdS photocell tolerances, asymmetric incandescent lamp thermal lag
 *           ("heartbeat" throb), 18V discrete BJT preamp warmth (69 VINT vs MODERN toggle),
 *           and instant CHORUS / VIBRATO toggle.
 *           Controls: SPEED, INTENSITY, LAMP BIAS, 69 VINT/MODERN toggle, CHORUS/VIBRATO toggle.
 *
 * Shared Studio Features:
 *   - Equal-power MIX (0% = dry, 50% = authentic 1:1 comb/notch balance with zero volume drop,
 *     100% = pure wet for Cubase FX Channel / Send parallel routing).
 *   - MONO / WIDE (90-degree quadrature LFO spread on R channel; mono-compatible).
 *   - 64-bit Complementary 666 Hz Butterworth Split Shelf (<666 / 666>, +/-12 dB) with
 *     WET (sculpts only modulated branch) vs ALL (master post-mix) routing.
 */

enum class ModMode : int
{
    MicroFlange = 0,
    Phase4590   = 1,
    Mistress    = 2,
    IbanezFL9   = 3,
    BossPH1R    = 4,
    UniVibe     = 5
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
        const float clampedFc = std::min (fc, fs * 0.43f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return 2.0f * lp - x;
    }

private:
    float z = 0.0f;
};

class ModFirstOrderShelf
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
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

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc * sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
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
        delaySmoothCoeff = 1.0f - std::exp (-1.0f / (0.004f * fs));

        // Incandescent filament & CdS photoresistor asymmetric rise/decay constants
        // 69 VINT: fast brighten (~14ms), slower dark thermal recovery (~52ms) -> authentic heartbeat throb!
        vintLampRise = 1.0f - std::exp (-1.0f / (0.014f * fs));
        vintLampFall = 1.0f - std::exp (-1.0f / (0.052f * fs));
        // MODERN: cleaner, tighter photocell tracking (~9ms rise, ~24ms fall)
        modLampRise  = 1.0f - std::exp (-1.0f / (0.009f * fs));
        modLampFall  = 1.0f - std::exp (-1.0f / (0.024f * fs));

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

        vibePreShelf.reset();
        vibeDcHp.reset();
        vibeLampState = 0.45f;

        shelf666.reset();
    }

    void resetShelfOnly() noexcept
    {
        shelf666.reset();
    }

    // Smooth analog-style triangle/sine hybrid LFO shape in [0..1]
    static inline float evalAnalogLfo01 (float phase01) noexcept
    {
        constexpr float kTwoPi = 6.28318530717958647692f;
        const float p = phase01 - std::floor (phase01);
        const float tri = (p < 0.5f) ? (2.0f * p) : (2.0f * (1.0f - p));
        const float sin01 = 0.5f - 0.5f * std::cos (kTwoPi * p);
        return 0.70f * tri + 0.30f * sin01;
    }

    // Asymmetric incandescent bulb drive waveform in [0..1] (pulses brighter cleanly, lingers in dim valley)
    static inline float evalVibeBulbDrive01 (float phase01) noexcept
    {
        constexpr float kTwoPi = 6.28318530717958647692f;
        const float p = phase01 - std::floor (phase01);
        // Slightly skewed phase-shift oscillator wave (Shin-Ei 3-stage RC oscillator)
        const float base = 0.5f - 0.5f * std::cos (kTwoPi * p);
        // Incandescent brightness scales non-linearly with lamp current
        return std::pow (std::clamp (base, 0.0f, 1.0f), 1.45f);
    }

    inline float getVibeLampState() const noexcept { return vibeLampState; }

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
                                bool vibeModern,
                                bool vibeVibrato,
                                float mix01,
                                float lowShelfDb,
                                float highShelfDb,
                                bool shelfWetOnly) noexcept
    {
        // Quadrature 90-degree phase offset for mono-compatible stereo spread when WIDE is enabled
        const float chPhase = lfoPhase01 + ((stereoWide && isRightChannel) ? 0.25f : 0.0f);
        const float lfo01 = evalAnalogLfo01 (chPhase);

        float drySource = input;
        float wet = 0.0f;
        float effectiveMix = mix01;

        switch (mode)
        {
            case ModMode::MicroFlange:
            {
                const float targetMs = 0.95f * std::pow (7.20f / 0.95f, lfo01);
                const float fb = std::pow (knob3Norm, 0.85f) * 0.84f;
                wet = processBbdCore (input, targetMs, fb, 5800.0f, 1.55f, false);
                break;
            }

            case ModMode::Phase4590:
            {
                wet = processPhaserCore (input, lfo01, phase90, phaseBlock);
                break;
            }

            case ModMode::Mistress:
            {
                const float rangeNorm = knob2Norm;
                const float colorFb   = std::pow (knob3Norm, 0.82f) * 0.88f;

                float targetMs = 0.45f;
                if (filterMatrix)
                {
                    const float manualPos = std::clamp (rangeNorm + ((stereoWide && isRightChannel) ? 0.045f : 0.0f), 0.0f, 1.0f);
                    targetMs = 0.45f * std::pow (9.80f / 0.45f, manualPos);
                }
                else
                {
                    const float minMs = 0.45f;
                    const float maxMs = 1.10f * std::pow (11.80f / 1.10f, rangeNorm);
                    targetMs = minMs * std::pow (maxMs / minMs, lfo01);
                }

                wet = processBbdCore (input, targetMs, colorFb, 7400.0f, 1.45f, true);
                break;
            }

            case ModMode::IbanezFL9:
            {
                const float widthNorm = knob2Norm;
                const float regenFb   = std::pow (knob3Norm, 0.85f) * 0.86f;
                const float dTimeNorm = knob4Norm;

                const float baseMs   = 0.65f * std::pow (8.50f / 0.65f, dTimeNorm);
                const float ratio    = 1.0f + widthNorm * 7.5f;
                const float minMs    = std::max (0.55f, baseMs / std::sqrt (ratio));
                const float maxMs    = std::min (15.5f, baseMs * std::sqrt (ratio));
                const float targetMs = minMs * std::pow (maxMs / minMs, lfo01);

                wet = processBbdCore (input, targetMs, regenFb, 6400.0f, 1.40f, false);
                break;
            }

            case ModMode::BossPH1R:
            {
                wet = processBossPH1RCore (input, lfo01, knob2Norm, knob3Norm);
                break;
            }

            case ModMode::UniVibe:
            {
                // In 69 VINT mode, the iconic 18V discrete BJT preamp warms BOTH dry & wet paths slightly!
                if (! vibeModern)
                {
                    drySource = vibePreShelf.processLowShelf (input, 240.0f, 1.6f, fs);
                    // Subtle asymmetric BJT warmth
                    drySource = (drySource >= 0.0f)
                        ? (2.2f * std::tanh (drySource / 2.2f))
                        : (2.6f * std::tanh (drySource / 2.6f));
                    drySource = vibeDcHp.processHP (drySource, 22.0f, fs);
                }

                wet = processUniVibeCore (drySource, chPhase, knob2Norm, knob3Norm, vibeModern, vibeVibrato);

                // Authentic Shin-Ei CHORUS / VIBRATO switch:
                //   CHORUS  -> obeys shared MIX knob (50% = classic Chorus, 100% = FX Send)
                //   VIBRATO -> 1-click authentic 100% wet pitch vibrato (disconnects dry path)
                if (vibeVibrato)
                    effectiveMix = 1.0f;
                break;
            }
        }

        // Apply 666 Hz Split Butterworth Shelf in WET mode (before dry/wet blend)
        if (shelfWetOnly)
            wet = shelf666.processSample (wet, lowShelfDb, highShelfDb);

        // Equal-power Dry/Wet Mix:
        //   0%   -> pure dry (1.000 / 0.000)
        //   50%  -> exact 1:1 comb/notch cancellation (0.7071 / 0.7071) with zero volume drop
        //   100% -> pure wet (0.000 / 1.000) for Cubase FX Channel / Send or Uni-Vibe Vibrato
        constexpr float kHalfPi = 1.57079632679489661923f;
        const float dryGain = std::cos (effectiveMix * kHalfPi);
        const float wetGain = std::sin (effectiveMix * kHalfPi);

        float out = drySource * dryGain + wet * wetGain;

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
        smoothedDelayMs += delaySmoothCoeff * (targetDelayMs - smoothedDelayMs);

        float u = input + fbGain * bbdFbSample;
        u = bbdCeiling * std::tanh (u / bbdCeiling);
        u = bbdPreLp.processLP (u, bbdLpfFc, fs);

        delayLine.push (u);
        float y = delayLine.readHermite (smoothedDelayMs * 0.001f * fs);
        y = bbdPostLp.processLP (y, bbdLpfFc, fs);

        if (mistressSparkle)
            y = mistressAirShelf.processHighShelf (y, 2600.0f, 1.8f, fs);

        bbdFbSample = bbdFbHp.processHP (y, 45.0f, fs);
        return y;
    }

    inline float processPhaserCore (float input, float lfo01, bool isPhase90, bool isBlock) noexcept
    {
        const float fMin = isPhase90 ? 135.0f : 165.0f;
        const float fMax = isPhase90 ? 2650.0f : 2150.0f;
        const float fc = fMin * std::pow (fMax / fMin, lfo01);

        const float fbGain = isPhase90
            ? (isBlock ? 0.52f : 0.06f)
            : (isBlock ? 0.38f : 0.00f);

        float x = input + fbGain * phaserFbSample;
        x = 2.4f * std::tanh (x / 2.4f);

        float y = x;
        const int numStages = isPhase90 ? 4 : 2;
        for (int i = 0; i < numStages; ++i)
            y = allPassStages[static_cast<size_t> (i)].process (y, fc, fs);

        phaserFbSample = phaserFbHp.processHP (y, 140.0f, fs);
        y = phaserPostLp.processLP (y, 13500.0f, fs);

        const float makeup = isBlock ? 0.86f : 1.0f;
        return y * makeup;
    }

    inline float processBossPH1RCore (float input, float lfo01, float depthNorm, float resNorm) noexcept
    {
        // Authentic 1980-85 Japan Boss PH-1R:
        // Wide, transparent 4-stage JFET All-Pass sweep around ~585 Hz geometric center.
        // DEPTH expands symmetrically from gentle shimmer to full 95 Hz .. 3600 Hz liquid sweep.
        const float halfSpan = 0.08f + depthNorm * 0.92f;
        const float fMin = 585.0f * std::pow (95.0f / 585.0f, halfSpan);
        const float fMax = 585.0f * std::pow (3600.0f / 585.0f, halfSpan);
        const float fc = fMin * std::pow (fMax / fMin, lfo01);

        // Continuous RES: 0.0 = silky PH-1 (zero feedback), 1.0 = lush vocal resonance (0.72)
        const float fbGain = std::pow (resNorm, 0.85f) * 0.72f;

        // Higher headroom transparent JFET/op-amp stage (less mid-squash than MXR Phase 90)
        float x = input + fbGain * phaserFbSample;
        x = 2.9f * std::tanh (x / 2.9f);

        float y = x;
        for (int i = 0; i < 4; ++i)
            y = allPassStages[static_cast<size_t> (i)].process (y, fc, fs);

        // Wider feedback bandwidth (85 Hz HPF) preserves full bass sweep & vocal transparency
        phaserFbSample = phaserFbHp.processHP (y, 85.0f, fs);
        y = phaserPostLp.processLP (y, 15500.0f, fs);

        // Smooth volume compensation as RES rises
        const float makeup = 1.0f / (1.0f + 0.35f * fbGain);
        return y * makeup;
    }

    inline float processUniVibeCore (float input,
                                     float chPhase01,
                                     float intensityNorm,
                                     float lampBiasNorm,
                                     bool vibeModern,
                                     bool vibeVibrato) noexcept
    {
        // 1. Incandescent bulb drive + CdS photocell asymmetric thermal/optical lag ("heartbeat" throb)
        const float bulbDrive = evalVibeBulbDrive01 (chPhase01);
        const float riseCoeff = vibeModern ? modLampRise : vintLampRise;
        const float fallCoeff = vibeModern ? modLampFall : vintLampFall;
        const float envCoeff  = (bulbDrive > vibeLampState) ? riseCoeff : fallCoeff;
        vibeLampState += envCoeff * (bulbDrive - vibeLampState);

        // 2. Map LAMP BIAS (internal trimpot) + INTENSITY -> CdS LDR Resistance (4.2 kOhm lit .. 125 kOhm dark)
        //    lampBiasNorm = 0.0 -> darker chewy Hendrix throb; 1.0 -> brighter watery Gilmour Breathe swirl
        const float centerPos = 0.22f + lampBiasNorm * 0.52f; // 0.22 .. 0.74
        const float swing = intensityNorm * 0.46f;
        const float ldrLight01 = std::clamp (centerPos + (vibeLampState - 0.5f) * 2.0f * swing, 0.0f, 1.0f);

        // Exponential photoresistor resistance vs illumination
        const float rLdrOhms = 125000.0f * std::pow (4200.0f / 125000.0f, ldrLight01);

        // 3. Authentic 1969 Shin-Ei Staggered 4-Stage Capacitor Network:
        //    C1 = 220 nF, C2 = 15 nF, C3 = 4.7 nF, C4 = 0.47 nF + vintage CdS cell tolerances
        constexpr std::array<float, 4> kShinEiCaps = { 220.0e-9f, 15.0e-9f, 4.7e-9f, 0.47e-9f };
        const std::array<float, 4> kCellTol = vibeModern
            ? std::array<float, 4> { 1.00f, 1.01f, 0.99f, 1.00f }
            : std::array<float, 4> { 1.00f, 1.04f, 0.96f, 1.03f };
        constexpr float kTwoPi = 6.28318530717958647692f;

        // Subtle emitter-follower feedback (richer in 69 VINT Chorus, gentler in Vibrato for pure pitch warble)
        const float fbGain = vibeVibrato ? 0.05f : (vibeModern ? 0.12f : 0.20f);
        float x = input + fbGain * phaserFbSample;
        x = (vibeModern ? 3.0f : 2.3f) * std::tanh (x / (vibeModern ? 3.0f : 2.3f));

        float y = x;
        for (int i = 0; i < 4; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float fc = 1.0f / (kTwoPi * (rLdrOhms * kCellTol[idx]) * kShinEiCaps[idx]);
            y = allPassStages[idx].process (y, fc, fs);
        }

        phaserFbSample = phaserFbHp.processHP (y, 65.0f, fs);
        y = phaserPostLp.processLP (y, vibeModern ? 15000.0f : 11200.0f, fs);

        const float makeup = vibeVibrato ? 0.96f : 0.92f;
        return y * makeup;
    }

    float fs = 88200.0f;
    float delaySmoothCoeff = 0.003f;
    float vintLampRise = 0.001f;
    float vintLampFall = 0.0002f;
    float modLampRise  = 0.001f;
    float modLampFall  = 0.0004f;

    // BBD Flanger engine states
    BbdDelayLine delayLine;
    ModOnePole bbdPreLp;
    ModOnePole bbdPostLp;
    ModOnePole bbdFbHp;
    ModFirstOrderShelf mistressAirShelf;
    float bbdFbSample = 0.0f;
    float smoothedDelayMs = 2.5f;

    // All-Pass Phaser / Uni-Vibe engine states
    std::array<ModAllPass1st, 4> allPassStages;
    ModOnePole phaserFbHp;
    ModOnePole phaserPostLp;
    float phaserFbSample = 0.0f;

    // Uni-Vibe 18V BJT Preamp & Thermal Lamp state
    ModFirstOrderShelf vibePreShelf;
    ModOnePole vibeDcHp;
    float vibeLampState = 0.45f;

    // 666 Hz Split Butterworth Shelf
    SplitShelf666Mod shelf666;
};
