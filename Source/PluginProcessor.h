#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>

class HFXAudioProcessor final : public juce::AudioProcessor
{
public:
    HFXAudioProcessor();
    ~HFXAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState& state() noexcept { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout makeParameters();

    // Per-role preset and parameter snapshots, persisted with the plugin state.
    void storeRoleSnapshot(int roleKey, int presetId);
    int getStoredRolePreset(int roleKey) const noexcept;
    bool restoreRoleSnapshot(int roleKey);
    int getRolePresetId(int roleKey) const;
    void setSelectedUiRole(bool beatMode, int roleId);
    int getSelectedUiRole(bool beatMode) const;

    void requestAutoMix() noexcept;
    bool autoMixReady() const noexcept { return resultReady.load(std::memory_order_acquire); }
    float autoMixProgress() const noexcept { return autoMixProgressValue.load(std::memory_order_relaxed); }
    struct MixResult { float eqGain, threshold, drive, width, inputGain, rmsDb, crestDb; float eqLow, eqLowMid, eqMid, eqHighMid, eqHigh; };
    MixResult takeAutoMixResult() noexcept;

    float spectrumAt(int index) const noexcept;
    float spectrumAtFrequency(float hz) const noexcept;
    void setEqBandFromGraph(int band, float frequencyHz, float gainDb);
    void setProEqBandFromGraph(int module, int band, float frequencyHz, float gainDb);
    float proEqBandFrequency(int module, int band) const noexcept;
    float proEqBandGain(int module, int band) const noexcept;
    float proEqBandQ(int module, int band) const noexcept;
    float proEqResponseDbAt(int module, float frequencyHz) const noexcept;
    float eqBandFrequency(int band) const noexcept;
    float eqBandGain(int band) const noexcept;
    float eqBandQ(int band) const noexcept;
    float eqResponseDbAt(float frequencyHz) const noexcept;
    float saturationTransfer(float input) const noexcept;
    float compressorGainReductionDb() const noexcept { return compressorGR.load(std::memory_order_relaxed); }
    float limiterGainReductionDb() const noexcept { return limiterGR.load(std::memory_order_relaxed); }
    float waveformAt(int index) const noexcept;
    float scopeXAt(int index) const noexcept;
    float scopeYAt(int index) const noexcept;
    float polarLevelAt(int index) const noexcept;
    float compressorThresholdDb() const noexcept { return pThreshold->load(); }
    float deEsserFrequencyHz() const noexcept { return pDeEssFreq != nullptr ? pDeEssFreq->load() : 6500.0f; }
    float deEsserThresholdDb() const noexcept { return pDeEssThreshold != nullptr ? pDeEssThreshold->load() : 0.0f; }
    float deEsserRangeDb() const noexcept { return pDeEssRange != nullptr ? pDeEssRange->load() : 0.0f; }
    float compressorRatio() const noexcept { return pRatio->load(); }
    float saturationDriveDb() const noexcept { return pDrive->load(); }
    float limiterCeilingDb() const noexcept { return pCeiling->load(); }
    float leftPeakDb() const noexcept { return leftPeak.load(); }
    float rightPeakDb() const noexcept { return rightPeak.load(); }
    float stereoCorrelation() const noexcept { return stereoCorrelationValue.load(std::memory_order_relaxed); }
    bool isMonoInput() const noexcept { return monoInputDetected.load(std::memory_order_relaxed); }
    float outputRmsDb() const noexcept { return outputRms.load(); }
    void setEqSolo(bool enabled, int band, int module = -1) noexcept
    {
        eqSoloModule.store(enabled ? module : -1, std::memory_order_relaxed);
        eqSoloBand.store(enabled ? juce::jlimit(0, 4, band) : -1, std::memory_order_relaxed);
    }
    bool isEqSoloEnabled() const noexcept { return eqSoloBand.load(std::memory_order_relaxed) >= 0; }
    void setDeEssSolo(bool enabled) noexcept { deEssSolo.store(enabled, std::memory_order_relaxed); }
    bool isDeEssSoloEnabled() const noexcept { return deEssSolo.load(std::memory_order_relaxed); }

private:
    juce::AudioProcessorValueTreeState apvts;

    struct Biquad
    {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;
        void setPeak(double sr, float freq, float q, float gainDb) noexcept;
        void setBandPass(double sr, float freq, float q) noexcept;
        void setFilter(double sr, float freq, float q, float gainDb, int type) noexcept;
        float process(float x) noexcept;
        float magnitudeAt(double sr, float frequencyHz) const noexcept;
        void reset() noexcept { z1 = z2 = 0.0f; }
    };
    std::array<std::array<std::array<Biquad, 4>, 5>, 2> eq;
    // Independent Pro EQ engines: 0 Tone Shape, 1 Static Clean, 2 Spike Clean,
    // 3 Tonal Control, 4 Vocal Dynamic, 5 Resonance.
    std::array<std::array<std::array<std::array<Biquad, 4>, 5>, 2>, 6> proEq;
    // Frequency-selective dynamic EQ detectors: each EQ band has its own
    // band-pass analysis filter and smoothed activity amount (0..1).
    std::array<std::array<Biquad, 5>, 2> eqDynamicDetectorFilters;
    std::array<std::array<std::array<Biquad, 5>, 2>, 6> proEqDynamicDetectorFilters;
    std::array<std::atomic<float>, 5> eqDynamicBandAmount {};
    std::array<std::array<std::atomic<float>, 5>, 6> proEqDynamicBandAmount {};
    std::array<std::array<std::atomic<float>*, 5>, 6> pProEqFreq {};
    std::array<std::array<std::atomic<float>*, 5>, 6> pProEqGain {};
    std::array<std::array<std::atomic<float>*, 5>, 6> pProEqQ {};
    std::array<std::array<std::atomic<float>*, 5>, 6> pProEqDynamic {};
    std::array<std::array<std::atomic<float>*, 5>, 6> pProEqType {};
    // Smooth live Pro EQ edits so rapid knob/automation changes do not jump biquad coefficients.
    std::array<std::array<float, 5>, 6> proEqSmoothFreq {};
    std::array<std::array<float, 5>, 6> proEqSmoothGain {};
    std::array<std::array<float, 5>, 6> proEqSmoothQ {};
    std::array<std::array<float, 5>, 6> proEqSmoothDynamic {};
    std::array<std::array<bool, 5>, 6> proEqSmoothInitialised {};
    std::array<Biquad, 2> eqSoloFilters;
    std::array<Biquad, 2> drumDampFilters;
    std::array<Biquad, 2> drumBoomFilters;
    std::atomic<int> eqSoloBand { -1 };
    std::atomic<int> eqSoloModule { -1 };
    std::atomic<bool> deEssSolo { false };
    std::array<std::atomic<float>*, 5> pEqBandFreq {};
    std::array<std::atomic<float>*, 5> pEqBandGain {};
    // Filter-type parameters remain registered for preset/session compatibility.
    // The editor keeps the existing simplified EQ controls; the DSP honors the
    // stored filter shape, including cascaded 48 dB/oct cut filters.
    std::array<std::atomic<float>*, 5> pEqBandType {};
    std::array<std::atomic<float>*, 5> pEqBandQ {};
    std::array<std::atomic<float>*, 5> pEqBandDynamic {};
    std::array<float, 2> compEnvelope { 0.0f, 0.0f };
    std::array<float, 2> limiterGain { 1.0f, 1.0f };
    float utilityGainSmoothed = 1.0f;
    float drumDriveSmoothed = 1.135f;
    std::array<float, 2> transientEnvelope { 0.0f, 0.0f };
    std::array<float, 2> toneLowState { 0.0f, 0.0f };
    std::array<float, 2> saturatorPreviousInput { 0.0f, 0.0f };
    std::array<bool, 2> saturatorHasPrevious { false, false };
    float stereoSideLowState = 0.0f;
    float stereoWidthSmoothed = 1.0f;
    juce::AudioBuffer<float> delayBuffer;
    int delayWrite = 0;
    std::array<float, 2> lowState { 0.0f, 0.0f };
    double sampleRateHz = 44100.0;

    std::atomic<float>* pEqFreq = nullptr;
    std::atomic<float>* pEqGain = nullptr;
    std::atomic<float>* pEqQ = nullptr;
    std::atomic<float>* pThreshold = nullptr;
    std::atomic<float>* pRatio = nullptr;
    std::atomic<float>* pAttack = nullptr;
    std::atomic<float>* pRelease = nullptr;
    std::atomic<float>* pDrive = nullptr;
    std::atomic<float>* pTone = nullptr;
    std::atomic<float>* pWarmth = nullptr;
    std::atomic<float>* pSatMix = nullptr;
    std::atomic<float>* pWidth = nullptr;
    std::atomic<float>* pPan = nullptr; // legacy global pan
    std::atomic<float>* pLeftPan = nullptr;
    std::atomic<float>* pRightPan = nullptr;
    std::atomic<float>* pMonoFreq = nullptr;
    std::atomic<float>* pHaasMs = nullptr;
    std::atomic<float>* pTransient = nullptr;
    std::atomic<float>* pInputGain = nullptr;
    std::atomic<float>* pUtilityGain = nullptr;
    std::atomic<float>* pCeiling = nullptr;
    std::atomic<float>* pLimitRelease = nullptr;
    std::atomic<float>* pTrackMode = nullptr;
    std::atomic<float>* pStemRole = nullptr;
    std::atomic<float>* pDrumDrive = nullptr;
    std::atomic<float>* pDrumDamp = nullptr;
    std::atomic<float>* pDrumBoom = nullptr;
    std::atomic<float>* pDeEssFreq = nullptr;
    std::atomic<float>* pDeEssThreshold = nullptr;
    std::atomic<float>* pDeEssRange = nullptr;
    std::array<Biquad, 2> deEssFilters;
    std::array<float, 2> deEssEnvelope { 0.0f, 0.0f };
    std::atomic<float>* pBypass = nullptr;

    std::atomic<float> leftPeak { -90.0f }, rightPeak { -90.0f }, outputRms { -90.0f };
    std::atomic<float> stereoCorrelationValue { 1.0f };
    std::atomic<bool> monoInputDetected { false };
    std::atomic<float> compressorGR { 0.0f }, limiterGR { 0.0f };

    static constexpr int fftOrder = 12;
    static constexpr int fftSize = 1 << fftOrder;
    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> window { fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, fftSize * 2> fftData {};
    std::array<float, fftSize * 2> fftLeftData {};
    std::array<float, fftSize * 2> fftRightData {};
    std::array<float, fftSize> fftLeftRing {};
    std::array<float, fftSize> fftRightRing {};
    int fftHopCounter = 0;
    static constexpr int polarSize = 181;
    std::array<std::atomic<float>, polarSize> polarLevels {};
    int fftWrite = 0;
    std::array<std::atomic<float>, fftSize / 2> spectrum {};
    std::atomic<int> spectrumVersion { 0 };
    static constexpr int visualSize = 512;
    std::array<std::atomic<float>, visualSize> waveformHistory {};
    std::array<std::atomic<float>, visualSize> scopeXHistory {};
    std::array<std::atomic<float>, visualSize> scopeYHistory {};
    std::atomic<int> visualWrite { 0 };

    std::atomic<bool> autoMixRequested { false };
    std::atomic<bool> autoMixResetPending { false };
    std::atomic<bool> resultReady { false };
    std::atomic<float> autoMixProgressValue { 0.0f };
    double analysisCount = 0.0;
    double analysisSquares = 0.0;
    double analysisLowSquares = 0.0, analysisMidSquares = 0.0, analysisHighSquares = 0.0;
    std::array<float, 2> analysisLowState { 0.0f, 0.0f }, analysisHighState { 0.0f, 0.0f };
    float analysisPeak = 0.0f;
    std::atomic<float> resultEq { 0.0f }, resultThreshold { -18.0f };
    std::atomic<float> resultDrive { 2.0f }, resultWidth { 1.0f };
    std::atomic<float> resultInput { 0.0f }, resultRms { -24.0f }, resultCrest { 12.0f };
    std::array<std::atomic<float>, 5> resultEqBands { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

    void updateParameters();
    void pushSpectrum(const juce::AudioBuffer<float>& buffer);
    void analyzeAutoMix(const juce::AudioBuffer<float>& buffer);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HFXAudioProcessor)
};
