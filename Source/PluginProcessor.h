#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
 * ExampleAudioProcessor
 *
 * A JUCE audio plugin with a full processing chain:
 *
 *   Input → Gain → Distortion (5 types + tone + oversampling)
 *           → Low-Pass Filter → Delay → Dry/Wet Mix → Output
 *
 * Parameters:
 *   - Gain        (-60 dB to +12 dB)
 *   - Drive       (0 to 1)
 *   - Dist Type   (Soft Clip, Hard Clip, Asymmetric, Wavefold, Bitcrush)
 *   - Dist Bias   (-1 to +1, asymmetric harmonic control)
 *   - Dist Tone   (200 Hz to 20 kHz, post-distortion brightness)
 *   - Oversample  (Off, 2x, 4x)
 *   - Filter Cut  (20 Hz to 20 kHz, low-pass)
 *   - Delay Time  (1 ms to 1000 ms)
 *   - Feedback    (0 to 0.95)
 *   - Delay Mix   (0 to 1)
 *   - Mix         (0 to 1, global dry/wet)
 */
class ExampleAudioProcessor : public juce::AudioProcessor
{
public:
    //==============================================================================
    ExampleAudioProcessor();
    ~ExampleAudioProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==============================================================================
    juce::AudioProcessorValueTreeState apvts;

    // Called from the editor (message thread) to load a user-selected IR file
    // or revert to the bundled default.
    void loadIR(const juce::File& file);
    void loadDefaultIR();
    juce::File currentIRFile;   // empty = using the bundled default

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    //=== DSP: Input Conditioning =================================================
    juce::dsp::NoiseGate<float> noiseGate;
    juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>> hpFilter;

    //=== DSP: Gain ================================================================
    juce::dsp::Gain<float> gainProcessor;

    //=== DSP: Preamp (4 gain stages) =============================================
    using StereoHPF = juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>>;

    std::array<StereoHPF, 4> preampHPF;
    std::vector<float>       preampToneState; // one-pole post-tone filter per channel

    // Per-stage waveshaping functions (progressively harder clipping)
    static float preampShape1(float x);  // smooth symmetric tanh
    static float preampShape2(float x);  // slight asymmetry (even harmonics)
    static float preampShape3(float x);  // stronger asymmetric saturation
    static float preampShape4(float x);  // hard asymmetric clip (power amp)

    //=== DSP: Low-Pass Filter =====================================================
    juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>> lowPassFilter;

    //=== DSP: Delay ===============================================================
    std::vector<std::vector<float>> delayBuffer;
    int delayWritePosition = 0;
    int maxDelayInSamples  = 0;

    //=== Cached parameter pointers ================================================
    std::atomic<float>* gainParam        = nullptr;
    std::atomic<float>* preampDriveParam = nullptr;
    std::atomic<float>* preampToneParam  = nullptr;
    std::atomic<float>* preampBiasParam  = nullptr;
    std::atomic<float>* preampTightParam = nullptr;
    std::atomic<float>* filterParam      = nullptr;
    std::atomic<float>* delayTimeParam  = nullptr;
    std::atomic<float>* feedbackParam   = nullptr;
    std::atomic<float>* delayMixParam   = nullptr;
    std::atomic<float>* mixParam        = nullptr;

    std::atomic<float>* gainEnabledParam   = nullptr;
    std::atomic<float>* preampEnabledParam = nullptr;
    std::atomic<float>* tsEnabledParam     = nullptr;
    std::atomic<float>* filterEnabledParam = nullptr;
    std::atomic<float>* delayEnabledParam  = nullptr;
    std::atomic<float>* inputEnabledParam  = nullptr;

    std::atomic<float>* gateThresholdParam = nullptr;
    std::atomic<float>* gateReleaseParam   = nullptr;
    std::atomic<float>* hpfCutoffParam     = nullptr;

    //=== DSP: Tone Stack (Marshall passive network) ==============================
    std::atomic<float>* tsBassParam    = nullptr;
    std::atomic<float>* tsMidParam     = nullptr;
    std::atomic<float>* tsTrebleParam  = nullptr;

    double tsB[3] = {};  // biquad feed-forward coefficients (b0, b1, b2)
    double tsA[3] = {};  // biquad feedback coefficients    (a0=1, a1, a2)
    std::vector<std::array<double, 4>> tsBiquadState;  // per channel: x1, x2, y1, y2

    //=== DSP: Power Amp (push-pull EL34 with global negative feedback) ===========
    std::atomic<float>* paDriveParam    = nullptr;
    std::atomic<float>* paPresenceParam = nullptr;
    std::atomic<float>* paEnabledParam  = nullptr;

    // Per-channel state for the NFB loop: [0]=presence LPF state, [1]=fed-back sample
    std::vector<std::array<float, 2>> paState;

    //=== DSP: Cabinet IR (convolution) ==========================================
    juce::dsp::Convolution cabinetConv;
    std::atomic<float>*    cabEnabledParam = nullptr;

    //=== DSP: Post-cab boost =====================================================
    juce::dsp::Gain<float> boostProcessor;
    std::atomic<float>*    boostGainParam    = nullptr;
    std::atomic<float>*    boostEnabledParam = nullptr;

    //=== DSP: Output Transformer =================================================
    // HF rolloff — models leakage inductance + inter-winding capacitance
    juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>> xfmrHFLPF;

    // Per-channel one-pole LPF state for the ~250 Hz crossover (LF extraction)
    std::vector<float> xfmrCrossoverState;

    std::atomic<float>* xfmrDriveParam   = nullptr;
    std::atomic<float>* xfmrCutoffParam  = nullptr;
    std::atomic<float>* xfmrEnabledParam = nullptr;

    //=== DSP: Power Supply Sag ===================================================
    // The supply voltage sags when the output stage draws heavy current.
    // A single shared value models the one physical supply rail.
    std::atomic<float>* sagDepthParam   = nullptr;
    std::atomic<float>* sagSpeedParam   = nullptr;
    std::atomic<float>* sagEnabledParam = nullptr;

    float sagVoltage = 0.0f;  // current sag level: 0 = no sag, 1 = fully sagged

    //=== DSP: Selective oversampling =============================================
    // Two independent oversampling blocks, one per nonlinear region:
    //   Block A — preamp waveshaping
    //   Block B — power amp waveshaping + output transformer saturation
    // Linear stages (tone stack, cabinet IR, EQ) always run at native rate.
    // Each block has a 2× and a 4× object; both are prepared in prepareToPlay
    // so switching at runtime only needs a reset(), not a reallocation.
    std::unique_ptr<juce::dsp::Oversampling<float>> preampOS2x;
    std::unique_ptr<juce::dsp::Oversampling<float>> preampOS4x;
    std::unique_ptr<juce::dsp::Oversampling<float>> paXfmrOS2x;
    std::unique_ptr<juce::dsp::Oversampling<float>> paXfmrOS4x;
    int lastOSFactor = -1;  // detect runtime changes so we can flush filter state
    std::atomic<float>* oversamplingParam = nullptr;  // 0=Off, 1=2×, 2=4×

    //=== DSP: Post EQ (presence high-shelf + depth low-shelf) ===================
    StereoHPF eqPresenceFilter;  // high shelf ~2 kHz
    StereoHPF eqDepthFilter;     // low  shelf ~100 Hz
    std::atomic<float>* eqPresenceParam = nullptr;
    std::atomic<float>* eqDepthParam    = nullptr;
    std::atomic<float>* eqEnabledParam  = nullptr;

    //=== DSP: Output noise gate ==================================================
    juce::dsp::NoiseGate<float> outNoiseGate;
    std::atomic<float>* outGateThresholdParam = nullptr;
    std::atomic<float>* outGateReleaseParam   = nullptr;
    std::atomic<float>* outGateEnabledParam   = nullptr;

    //=== DSP: Output level =======================================================
    juce::dsp::Gain<float> outputLevelProcessor;
    std::atomic<float>* outputLevelParam = nullptr;

    //=== DSP: Reverb =============================================================
    juce::dsp::Reverb reverbProcessor;
    std::atomic<float>* reverbRoomSizeParam = nullptr;
    std::atomic<float>* reverbDampingParam  = nullptr;
    std::atomic<float>* reverbWidthParam    = nullptr;
    std::atomic<float>* reverbMixParam      = nullptr;
    std::atomic<float>* reverbEnabledParam  = nullptr;

    double currentSampleRate = 44100.0;

    // Internal helpers
    // effectiveSR = currentSampleRate × oversampling factor (1× when not oversampling)
    // sagScale: multiplier applied to all stage gains (1.0 = no sag, 0.5 = max sag)
    void applyPreamp(juce::dsp::AudioBlock<float>& block, float sagScale, double effectiveSR);
    void updateToneStackCoeffs();
    void applyToneStack(juce::dsp::AudioBlock<float>& block);
    void applyPowerAmp(juce::dsp::AudioBlock<float>& block, double effectiveSR);
    void applyOutputTransformer(juce::dsp::AudioBlock<float>& block, double effectiveSR);

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ExampleAudioProcessor)
};
