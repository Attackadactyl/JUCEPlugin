#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <BinaryData.h>

//==============================================================================
ExampleAudioProcessor::ExampleAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input",  juce::AudioChannelSet::mono(),   true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    // Cache raw parameter pointers for lock-free real-time access
    gainParam        = apvts.getRawParameterValue("gain");
    preampDriveParam = apvts.getRawParameterValue("preampDrive");
    preampBiasParam  = apvts.getRawParameterValue("preampBias");
    preampToneParam  = apvts.getRawParameterValue("preampTone");
    preampTightParam = apvts.getRawParameterValue("preampTight");
    filterParam      = apvts.getRawParameterValue("filterCutoff");
    delayTimeParam  = apvts.getRawParameterValue("delayTime");
    feedbackParam   = apvts.getRawParameterValue("feedback");
    delayMixParam   = apvts.getRawParameterValue("delayMix");
    mixParam        = apvts.getRawParameterValue("mix");

    inputEnabledParam  = apvts.getRawParameterValue("inputEnabled");
    gateThresholdParam = apvts.getRawParameterValue("gateThreshold");
    gateReleaseParam   = apvts.getRawParameterValue("gateRelease");
    hpfCutoffParam     = apvts.getRawParameterValue("hpfCutoff");

    gainEnabledParam   = apvts.getRawParameterValue("gainEnabled");
    preampEnabledParam = apvts.getRawParameterValue("preampEnabled");
    tsEnabledParam     = apvts.getRawParameterValue("toneStackEnabled");
    filterEnabledParam = apvts.getRawParameterValue("filterEnabled");
    delayEnabledParam  = apvts.getRawParameterValue("delayEnabled");

    tsBassParam    = apvts.getRawParameterValue("tsBass");
    tsMidParam     = apvts.getRawParameterValue("tsMid");
    tsTrebleParam  = apvts.getRawParameterValue("tsTreble");

    paDriveParam    = apvts.getRawParameterValue("paDrive");
    paPresenceParam = apvts.getRawParameterValue("paPresence");
    paEnabledParam  = apvts.getRawParameterValue("paEnabled");

    sagDepthParam   = apvts.getRawParameterValue("sagDepth");
    sagSpeedParam   = apvts.getRawParameterValue("sagSpeed");
    sagEnabledParam = apvts.getRawParameterValue("sagEnabled");

    xfmrDriveParam   = apvts.getRawParameterValue("xfmrDrive");
    xfmrCutoffParam  = apvts.getRawParameterValue("xfmrCutoff");
    xfmrEnabledParam = apvts.getRawParameterValue("xfmrEnabled");

    cabEnabledParam   = apvts.getRawParameterValue("cabEnabled");
    boostGainParam    = apvts.getRawParameterValue("boostGain");
    boostEnabledParam = apvts.getRawParameterValue("boostEnabled");

    eqPresenceParam = apvts.getRawParameterValue("eqPresence");
    eqDepthParam    = apvts.getRawParameterValue("eqDepth");
    eqEnabledParam  = apvts.getRawParameterValue("eqEnabled");

    outGateThresholdParam = apvts.getRawParameterValue("outGateThreshold");
    outGateReleaseParam   = apvts.getRawParameterValue("outGateRelease");
    outGateEnabledParam   = apvts.getRawParameterValue("outGateEnabled");

    outputLevelParam   = apvts.getRawParameterValue("outputLevel");
    oversamplingParam  = apvts.getRawParameterValue("oversampling");

    reverbRoomSizeParam = apvts.getRawParameterValue("reverbRoomSize");
    reverbDampingParam  = apvts.getRawParameterValue("reverbDamping");
    reverbWidthParam    = apvts.getRawParameterValue("reverbWidth");
    reverbMixParam      = apvts.getRawParameterValue("reverbMix");
    reverbEnabledParam  = apvts.getRawParameterValue("reverbEnabled");

    // Load default IR now so it is queued before the first prepareToPlay.
    // Convolution::loadImpulseResponse is safe to call before prepare().
    loadDefaultIR();
}

ExampleAudioProcessor::~ExampleAudioProcessor() {}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout
ExampleAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // ── Input Conditioning ──────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gateThreshold", 1),
        "Gate Threshold",
        juce::NormalisableRange<float>(-100.0f, -20.0f, 0.1f),
        -70.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gateRelease", 1),
        "Gate Release",
        juce::NormalisableRange<float>(10.0f, 500.0f, 1.0f, 0.4f),
        100.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("hpfCutoff", 1),
        "HPF Cutoff",
        juce::NormalisableRange<float>(20.0f, 400.0f, 1.0f, 0.4f),
        80.0f,
        juce::AudioParameterFloatAttributes().withLabel("Hz")));

    // ── Gain ────────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gain", 1),
        "Gain",
        juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    // ── Preamp ──────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("preampDrive", 1),
        "Preamp Drive",
        juce::NormalisableRange<float>(0.0f, 2.0f, 0.01f),
        0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("preampBias", 1),
        "Preamp Bias",
        juce::NormalisableRange<float>(-0.3f, 0.3f, 0.01f),
        0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("preampTone", 1),
        "Preamp Tone",
        juce::NormalisableRange<float>(500.0f, 20000.0f, 1.0f, 0.3f),
        8000.0f,
        juce::AudioParameterFloatAttributes().withLabel("Hz")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("preampTight", 1),
        "Preamp Tight",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.0f));

    // ── Filter ──────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterCutoff", 1),
        "Filter Cutoff",
        juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f),
        20000.0f,
        juce::AudioParameterFloatAttributes().withLabel("Hz")));

    // ── Delay ───────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayTime", 1),
        "Delay Time",
        juce::NormalisableRange<float>(1.0f, 1000.0f, 0.1f, 0.4f),
        250.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("feedback", 1),
        "Feedback",
        juce::NormalisableRange<float>(0.0f, 0.95f, 0.01f),
        0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayMix", 1),
        "Delay Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.0f));

    // ── Global Mix ──────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("mix", 1),
        "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        1.0f));

    // ── Tone Stack ──────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tsBass", 1), "Tone Bass",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tsMid", 1), "Tone Mid",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tsTreble", 1), "Tone Treble",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    // ── Power Amp ────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("paDrive", 1), "PA Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("paPresence", 1), "Presence",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("paEnabled", 1), "PA Enabled", true));

    // ── Power Supply Sag ─────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("sagDepth", 1), "Sag Depth",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("sagSpeed", 1), "Sag Recovery",
        juce::NormalisableRange<float>(10.0f, 300.0f, 1.0f, 0.4f), 80.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("sagEnabled", 1), "Sag Enabled", true));

    // ── Output Transformer ───────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("xfmrDrive", 1), "Transformer Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("xfmrCutoff", 1), "Transformer Cutoff",
        juce::NormalisableRange<float>(2000.0f, 16000.0f, 1.0f, 0.4f), 8000.0f,
        juce::AudioParameterFloatAttributes().withLabel("Hz")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("xfmrEnabled", 1), "Transformer Enabled", true));

    // ── Cabinet IR ───────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("cabEnabled", 1), "Cab Enabled", true));

    // ── Post-cab boost ────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("boostGain", 1), "Boost Gain",
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("boostEnabled", 1), "Boost Enabled", false));

    // ── Post EQ ──────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("eqPresence", 1), "Presence",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("eqDepth", 1), "Depth",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("eqEnabled", 1), "EQ Enabled", true));

    // ── Output gate ───────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("outGateThreshold", 1), "Out Gate Threshold",
        juce::NormalisableRange<float>(-100.0f, -20.0f, 0.1f), -80.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("outGateRelease", 1), "Out Gate Release",
        juce::NormalisableRange<float>(10.0f, 500.0f, 1.0f, 0.4f), 100.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("outGateEnabled", 1), "Out Gate Enabled", false));

    // ── Output level ──────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("outputLevel", 1), "Output Level",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel("dB")));

    // ── Oversampling ─────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("oversampling", 1), "Oversampling",
        juce::StringArray{"Off", "2x", "4x"}, 0));

    // ── Reverb ────────────────────────────────────────────────────────────────
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbRoomSize", 1), "Reverb Room",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbDamping", 1), "Reverb Damp",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbWidth", 1), "Reverb Width",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbMix", 1), "Reverb Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("reverbEnabled", 1), "Reverb Enabled", false));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("inputEnabled", 1),      "Input Enabled",      true));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("gainEnabled", 1),       "Gain Enabled",       true));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("preampEnabled", 1),     "Preamp Enabled",     true));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("toneStackEnabled", 1),  "Tone Stack Enabled", true));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("filterEnabled", 1),     "Filter Enabled",     true));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("delayEnabled", 1),      "Delay Enabled",      true));

    return { params.begin(), params.end() };
}

//==============================================================================
const juce::String ExampleAudioProcessor::getName() const { return JucePlugin_Name; }
bool ExampleAudioProcessor::acceptsMidi() const  { return false; }
bool ExampleAudioProcessor::producesMidi() const { return false; }
bool ExampleAudioProcessor::isMidiEffect() const { return false; }
double ExampleAudioProcessor::getTailLengthSeconds() const { return 1.0; }
int ExampleAudioProcessor::getNumPrograms() { return 1; }
int ExampleAudioProcessor::getCurrentProgram() { return 0; }
void ExampleAudioProcessor::setCurrentProgram(int) {}
const juce::String ExampleAudioProcessor::getProgramName(int) { return {}; }
void ExampleAudioProcessor::changeProgramName(int, const juce::String&) {}

//==============================================================================
void ExampleAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate       = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels      = static_cast<juce::uint32>(getTotalNumOutputChannels());

    // Input conditioning
    noiseGate.prepare(spec);
    noiseGate.setAttack(5.0f);
    noiseGate.setRatio(10.0f);
    noiseGate.setThreshold(gateThresholdParam->load());
    noiseGate.setRelease(gateReleaseParam->load());

    hpFilter.prepare(spec);
    *hpFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(
        sampleRate, hpfCutoffParam->load());

    // Gain
    gainProcessor.prepare(spec);

    // Low-pass filter
    lowPassFilter.prepare(spec);
    *lowPassFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
        sampleRate, filterParam->load());

    // Preamp stage coupling HPFs — fixed frequencies simulate coupling capacitors
    const float hpfFreqs[4] = { 40.0f, 65.0f, 90.0f, 120.0f };
    for (int i = 0; i < 4; ++i)
    {
        preampHPF[i].prepare(spec);
        *preampHPF[i].state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(
            sampleRate, hpfFreqs[i]);
    }

    preampToneState.assign(static_cast<size_t>(getTotalNumOutputChannels()), 0.0f);

    // Tone stack biquad state (x[n-1], x[n-2], y[n-1], y[n-2] per channel)
    tsBiquadState.assign(static_cast<size_t>(getTotalNumOutputChannels()),
                         std::array<double,4>{0.0, 0.0, 0.0, 0.0});
    updateToneStackCoeffs();

    // Power amp NFB state: [0]=presence LPF accumulator, [1]=fed-back sample
    paState.assign(static_cast<size_t>(getTotalNumOutputChannels()),
                   std::array<float,2>{0.0f, 0.0f});

    sagVoltage = 0.0f;

    // Output transformer HF rolloff (2nd-order Butterworth)
    xfmrHFLPF.prepare(spec);
    *xfmrHFLPF.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
        sampleRate, xfmrCutoffParam->load(), 0.707f);

    // Crossover one-pole LPF state (one float per channel, ~250 Hz)
    xfmrCrossoverState.assign(static_cast<size_t>(getTotalNumOutputChannels()), 0.0f);

    // Selective oversampling — two independent blocks around the nonlinear stages.
    // Polyphase IIR filters are minimum-phase (zero additional latency).
    // Both factor variants are prepared here so runtime switching only needs reset().
    {
        const size_t nCh = spec.numChannels;
        using OS   = juce::dsp::Oversampling<float>;
        using FType = OS::FilterType;

        preampOS2x = std::make_unique<OS>(nCh, 1, FType::filterHalfBandPolyphaseIIR, true);
        preampOS4x = std::make_unique<OS>(nCh, 2, FType::filterHalfBandPolyphaseIIR, true);
        paXfmrOS2x = std::make_unique<OS>(nCh, 1, FType::filterHalfBandPolyphaseIIR, true);
        paXfmrOS4x = std::make_unique<OS>(nCh, 2, FType::filterHalfBandPolyphaseIIR, true);

        const size_t maxBlock = static_cast<size_t>(samplesPerBlock);
        preampOS2x->initProcessing(maxBlock);
        preampOS4x->initProcessing(maxBlock);
        paXfmrOS2x->initProcessing(maxBlock);
        paXfmrOS4x->initProcessing(maxBlock);

        lastOSFactor = -1;  // force flush on first processBlock
    }

    // Cabinet convolution
    cabinetConv.prepare(spec);
    setLatencySamples(cabinetConv.getLatency());

    // Post-cab boost
    boostProcessor.prepare(spec);
    boostProcessor.setGainDecibels(0.0f);

    // Post EQ — flat coefficients on prepare; updated each block from params
    eqPresenceFilter.prepare(spec);
    *eqPresenceFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sampleRate, 2000.0f, 0.707f, 1.0f);
    eqDepthFilter.prepare(spec);
    *eqDepthFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        sampleRate, 100.0f, 0.707f, 1.0f);

    // Output noise gate
    outNoiseGate.prepare(spec);
    outNoiseGate.setAttack(5.0f);
    outNoiseGate.setRatio(20.0f);
    outNoiseGate.setThreshold(outGateThresholdParam->load());
    outNoiseGate.setRelease(outGateReleaseParam->load());

    // Output level
    outputLevelProcessor.prepare(spec);

    // Reverb
    reverbProcessor.prepare(spec);
    reverbProcessor.reset();

    // Delay buffer (1 second max)
    maxDelayInSamples  = static_cast<int>(sampleRate);
    delayWritePosition = 0;

    delayBuffer.resize(static_cast<size_t>(getTotalNumOutputChannels()));
    for (auto& ch : delayBuffer)
        ch.assign(static_cast<size_t>(maxDelayInSamples), 0.0f);
}

void ExampleAudioProcessor::releaseResources()
{
    noiseGate.reset();
    hpFilter.reset();
    for (auto& hpf : preampHPF)
        hpf.reset();
    lowPassFilter.reset();
    xfmrHFLPF.reset();
    gainProcessor.reset();
    cabinetConv.reset();
    if (preampOS2x) preampOS2x->reset();
    if (preampOS4x) preampOS4x->reset();
    if (paXfmrOS2x) paXfmrOS2x->reset();
    if (paXfmrOS4x) paXfmrOS4x->reset();
    eqPresenceFilter.reset();
    eqDepthFilter.reset();
    outNoiseGate.reset();
    outputLevelProcessor.reset();
    reverbProcessor.reset();
}

bool ExampleAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    // Output must be mono or stereo
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // Input must be mono — guitar is always a single-channel source
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::mono())
        return false;

    return true;
}

//==============================================================================
// ── Preamp waveshaping functions (progressively harder) ─────────────────────

// Stage 1 — clean triode: smooth symmetric tanh
float ExampleAudioProcessor::preampShape1(float x)
{
    return std::tanh(x);
}

// Stage 2 — first gain stage: slight asymmetry adds even harmonics
float ExampleAudioProcessor::preampShape2(float x)
{
    return x >= 0.0f ? std::tanh(x) : std::tanh(1.8f * x) / 1.8f;
}

// Stage 3 — hard algebraic saturator with strong asymmetry (metal-voiced)
// Algebraic x/(1+|x|) clips faster than tanh and has richer harmonic content.
// Negative side clips ~33% harder → pronounced 2nd harmonic (rectifier character).
float ExampleAudioProcessor::preampShape3(float x)
{
    if (x >= 0.0f)
        return x / (1.0f + x);
    else
        return x / (1.0f - 1.5f * x);
}

// Stage 4 — very hard asymmetric clip (high-gain power-amp style)
// tanh(k·x)/tanh(k) normalises to ±1 with slope k/tanh(k) at the origin.
// Negative side uses a steeper k so it clips earlier → strong 2nd harmonic.
float ExampleAudioProcessor::preampShape4(float x)
{
    constexpr float kPos   = 5.0f;
    constexpr float kNeg   = 7.0f;
    constexpr float normP  = 0.9999f;  // tanh(5)
    constexpr float normN  = 1.0f;     // tanh(7) ≈ 1
    const float y = x >= 0.0f
        ?  std::tanh(kPos *  x) / normP
        : -std::tanh(kNeg * -x) / normN;
    return std::clamp(y, -1.0f, 1.0f);
}

//==============================================================================
// ── Multi-stage preamp processing ────────────────────────────────────────────

void ExampleAudioProcessor::applyPreamp(juce::dsp::AudioBlock<float>& block,
                                        float sagScale,
                                        double effectiveSR)
{
    const float drive = preampDriveParam->load();
    const float bias  = preampBiasParam->load();
    const float tone  = preampToneParam->load();

    const int numChannels = static_cast<int>(block.getNumChannels());
    const int numSamples  = static_cast<int>(block.getNumSamples());

    // Recompute coupling HPF coefficients for the effective sample rate so that
    // the same Hz cutoff is maintained whether running 1×, 2×, or 4×.
    // Tight blends coupling-cap HPF cutoffs from vintage-loose to metal-tight.
    // Higher cutoffs reduce inter-stage LF buildup for palm-mute definition.
    const float tight = preampTightParam->load();
    const float hpfFreqs[4] = {
         40.0f + tight * ( 80.0f -  40.0f),   //  40 → 120 Hz
         65.0f + tight * (120.0f -  65.0f),   //  65 → 185 Hz
         90.0f + tight * (160.0f -  90.0f),   //  90 → 250 Hz
        120.0f + tight * (220.0f - 120.0f),   // 120 → 340 Hz
    };
    for (int i = 0; i < 4; ++i)
        *preampHPF[i].state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(
            effectiveSR, hpfFreqs[i]);

    const float stageGain[4] = {
        (1.0f + drive * 4.0f) * sagScale,
        (1.0f + drive * 6.0f) * sagScale,
        (1.0f + drive * 8.0f) * sagScale,
        (1.0f + drive * 4.0f) * sagScale
    };

    using ShapeFn = float (*)(float);
    const ShapeFn shape[4] = { preampShape1, preampShape2, preampShape3, preampShape4 };

    for (int stage = 0; stage < 4; ++stage)
    {
        {
            juce::dsp::ProcessContextReplacing<float> ctx(block);
            preampHPF[stage].process(ctx);
        }

        const float g = stageGain[stage];
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* data = block.getChannelPointer(ch);
            for (int i = 0; i < numSamples; ++i)
                data[i] = shape[stage]((data[i] + bias) * g) / g;
        }
    }

    const float toneCoeff = 1.0f - std::exp(
        -2.0f * juce::MathConstants<float>::pi * tone / static_cast<float>(effectiveSR));

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = block.getChannelPointer(ch);
        float& s   = preampToneState[static_cast<size_t>(ch)];
        for (int i = 0; i < numSamples; ++i)
        {
            s += toneCoeff * (data[i] - s);
            data[i] = s;
        }
    }
}

//==============================================================================
// ── Marshall tone stack (passive network model) ───────────────────────────────
//
// Transfer function derived from the JTM-45 / JCM800 passive RC network using
// KCL analysis (Yeh 2006, Hamm 1973).  Component values are from actual
// Marshall schematics.  The bilinear transform converts the s-domain biquad to
// discrete-time coefficients.
//
// H(s) = (n2·s² + n1·s) / (d2·s² + d1·s + 1)
//
// The three pot positions (b, m, t ∈ [0,1]) appear in both numerator and
// denominator, so all three controls interact rather than acting independently.

void ExampleAudioProcessor::updateToneStackCoeffs()
{
    const double b = static_cast<double>(tsBassParam->load());
    const double m = static_cast<double>(tsMidParam->load());
    const double t = static_cast<double>(tsTrebleParam->load());

    // Marshall JTM-45 / JCM800 component values
    const double Rb = 1.0e6;     // bass pot      1 MΩ
    const double Rm = 25.0e3;    // mid pot       25 kΩ
    const double Rt = 250.0e3;   // treble pot   250 kΩ
    const double C1 = 250.0e-12; // treble cap   250 pF
    const double C2 = 22.0e-9;   // bass cap      22 nF
    const double C3 = 22.0e-9;   // mid cap       22 nF

    // s-domain numerator
    const double n2 = C1 * C2 * Rt * Rb * t * b;
    const double n1 = C1 * Rt * t  +  C2 * Rb * b  +  C3 * Rm * m;
    // n0 = 0 (network blocks DC)

    // s-domain denominator (pot positions modulate the pole locations)
    const double d2 = C1*C2*(Rt*Rb + Rt*Rm*(1.0-m) + Rb*Rm*(1.0-b))
                    + C2*C3*Rb*Rm
                    + C1*C3*Rt*Rm;
    const double d1 = C1*(Rt + Rm*(1.0-m))
                    + C2*(Rb*(1.0-b) + Rm*(1.0-b) + Rb)
                    + C3*Rm;
    const double d0 = 1.0;

    // Bilinear transform:  s → k·(z−1)/(z+1),  k = 2·fs
    const double k  = 2.0 * currentSampleRate;
    const double k2 = k * k;

    const double B0 =  n2*k2 + n1*k;
    const double B1 = -2.0*n2*k2;
    const double B2 =  n2*k2 - n1*k;

    const double A0 =  d2*k2 + d1*k + d0;
    const double A1 = -2.0*d2*k2 + 2.0*d0;
    const double A2 =  d2*k2 - d1*k + d0;

    const double inv = 1.0 / A0;
    tsB[0] = B0 * inv;
    tsB[1] = B1 * inv;
    tsB[2] = B2 * inv;
    tsA[1] = A1 * inv;
    tsA[2] = A2 * inv;
}

void ExampleAudioProcessor::applyToneStack(juce::dsp::AudioBlock<float>& block)
{
    constexpr double kMakeupGain = 5.0;  // ≈ +14 dB — compensates passive network loss

    const int numChannels = static_cast<int>(block.getNumChannels());
    const int numSamples  = static_cast<int>(block.getNumSamples());

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = block.getChannelPointer(ch);
        auto& s    = tsBiquadState[static_cast<size_t>(ch)];

        for (int i = 0; i < numSamples; ++i)
        {
            const double x = static_cast<double>(data[i]);
            const double y = tsB[0]*x + tsB[1]*s[0] + tsB[2]*s[1]
                                      - tsA[1]*s[2] - tsA[2]*s[3];
            s[1] = s[0];  s[0] = x;
            s[3] = s[2];  s[2] = y;
            data[i] = static_cast<float>(y * kMakeupGain);
        }
    }
}

//==============================================================================
// ── Push-pull power amp with global negative feedback ─────────────────────────
//
// Models EL34/6L6 push-pull output stage behaviour:
//   • Positive half — soft triode-like saturation (screen grid limiting)
//   • Negative half — slightly harder cutoff (cathode-bias asymmetry)
//   • Both halves normalised via tanh(k)/k so unity drive gives unity gain
//
// Global negative feedback (NFB):
//   The output is filtered by a one-pole LPF before being subtracted from the
//   stage input on the next sample.  This is the standard Marshall topology:
//   a fraction of the speaker-output transformer secondary is fed back to the
//   phase inverter input.
//
// Presence control:
//   Sets the cutoff of that feedback LPF.  Lower cutoff = less HF in the
//   feedback signal = less HF suppression = more "presence" in the output.
//     presence=0 → f_c ≈ 18 kHz  (full-spectrum feedback, flat/dark)
//     presence=1 → f_c ≈  300 Hz (LF-only feedback, brighter/more present)
//
// Stability:  drive maps kPos ∈ [1, 3] so the maximum small-signal loop gain
// (kNFB × kPos/tanh(kPos)) stays below 0.75, well inside the stable region
// for this first-order feedback topology.

void ExampleAudioProcessor::applyPowerAmp(juce::dsp::AudioBlock<float>& block,
                                           double effectiveSR)
{
    const float drive    = paDriveParam->load();
    const float presence = paPresenceParam->load();

    const int numChannels = static_cast<int>(block.getNumChannels());
    const int numSamples  = static_cast<int>(block.getNumSamples());

    const bool  sagOn     = sagEnabledParam->load() >= 0.5f;
    const float sagDepthV = sagOn ? sagDepthParam->load() : 0.0f;
    const float sagScale  = juce::jmax(0.5f, 1.0f - sagVoltage * sagDepthV * 0.5f);

    const float kPos    = (1.0f + drive * 2.0f) * sagScale;
    const float kNeg    = kPos * 1.25f;
    const float normPos = std::tanh(kPos);
    const float normNeg = std::tanh(kNeg);
    constexpr float kNFB = 0.25f;

    // Presence LPF — uses effectiveSR so the Hz cutoff stays the same at any OS factor
    const float presenceCutoff = 18000.0f * std::pow(300.0f / 18000.0f, presence);
    const float alphaPresence  = 1.0f - std::exp(
        -2.0f * juce::MathConstants<float>::pi
        * presenceCutoff / static_cast<float>(effectiveSR));

    // ── Pass 1: waveshaping + NFB ─────────────────────────────────────────────
    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto*  data  = block.getChannelPointer(ch);
        float& lpfZ  = paState[static_cast<size_t>(ch)][0];
        float& fbSig = paState[static_cast<size_t>(ch)][1];

        for (int i = 0; i < numSamples; ++i)
        {
            const float x = data[i] - kNFB * fbSig;

            float y;
            if (x >= 0.0f)
                y =  std::tanh(kPos *  x) / normPos;
            else
                y = -std::tanh(kNeg * -x) / normNeg;

            lpfZ  += alphaPresence * (y - lpfZ);
            fbSig  = lpfZ;
            data[i] = y;
        }
    }

    // ── Pass 2: update sag from output peak ──────────────────────────────────
    // effectiveSR is used in the alpha computation so the time constant in
    // seconds is the same regardless of the oversampling factor.
    if (sagOn)
    {
        const float fs         = static_cast<float>(effectiveSR);
        const float onsetAlpha = 1.0f - std::exp(-1.0f / (0.005f * fs));
        const float recovAlpha = 1.0f - std::exp(
            -1.0f / (sagSpeedParam->load() * 0.001f * fs));

        for (int i = 0; i < numSamples; ++i)
        {
            float peak = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                peak = std::max(peak, std::abs(block.getChannelPointer(ch)[i]));

            const float alpha = (peak > sagVoltage) ? onsetAlpha : recovAlpha;
            sagVoltage += alpha * (peak - sagVoltage);
        }
        sagVoltage = std::clamp(sagVoltage, 0.0f, 1.0f);
    }
}

//==============================================================================
// ── Output transformer simulation ────────────────────────────────────────────
//
// Two independent effects are combined here:
//
// 1. HF rolloff — a 2nd-order Butterworth LPF models the bandwidth limitation
//    imposed by transformer leakage inductance and inter-winding capacitance.
//    Vintage output transformers roll off above ~6–10 kHz; modern ones reach
//    higher.  The Cutoff control sweeps this corner frequency.
//
// 2. LF saturation — the transformer core saturates when the flux density
//    exceeds the material's B_sat.  Flux is proportional to the integral of
//    voltage over time, so saturation is stronger at low frequencies (same
//    amplitude, but more time → more flux swing per cycle).
//
//    Implementation: a 250 Hz one-pole crossover separates the signal into
//    LF and HF bands.  Only the LF band is driven into a soft clipper
//    (threshold-normalised tanh), then the bands are recombined before the HF
//    rolloff filter runs.
//
//    A tiny DC bias is added to the saturation input and removed from the
//    output; this shifts the clipping asymmetrically, generating 2nd-order
//    (even) harmonics that are characteristic of transformer core non-linearity.

void ExampleAudioProcessor::applyOutputTransformer(juce::dsp::AudioBlock<float>& block,
                                                    double effectiveSR)
{
    const float drive  = xfmrDriveParam->load();
    const float cutoff = xfmrCutoffParam->load();

    const int numChannels = static_cast<int>(block.getNumChannels());
    const int numSamples  = static_cast<int>(block.getNumSamples());

    // HF rolloff — coefficients use effectiveSR so the Hz corner stays constant
    *xfmrHFLPF.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
        effectiveSR, cutoff, 0.707f);

    // ── LF saturation ────────────────────────────────────────────────────────
    const float xoverAlpha = 1.0f - std::exp(
        -2.0f * juce::MathConstants<float>::pi * 250.0f / static_cast<float>(effectiveSR));

    const float satThreshold = 2.0f / (1.0f + drive * 4.0f);
    const float dcBias       = 0.04f * drive;
    const float dcCorrection = satThreshold * std::tanh(dcBias / satThreshold);

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto*  data = block.getChannelPointer(ch);
        float& lf   = xfmrCrossoverState[static_cast<size_t>(ch)];

        for (int i = 0; i < numSamples; ++i)
        {
            const float x = data[i];
            lf += xoverAlpha * (x - lf);
            const float hf  = x - lf;
            const float sat = satThreshold * std::tanh((lf + dcBias) / satThreshold)
                            - dcCorrection;
            data[i] = sat + hf;
        }
    }

    // ── HF rolloff ───────────────────────────────────────────────────────────
    juce::dsp::ProcessContextReplacing<float> ctx(block);
    xfmrHFLPF.process(ctx);
}

//==============================================================================
void ExampleAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer& /*midiMessages*/)
{
    juce::ScopedNoDenormals noDenormals;

    const auto totalNumInputChannels  = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Upmix mono → stereo: copy channel 0 into any output channels with no input
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.copyFrom(i, 0, buffer, 0, 0, buffer.getNumSamples());

    // Read parameters
    const float gainDb    = gainParam->load();
    const float cutoff    = filterParam->load();
    const float delayMs   = delayTimeParam->load();
    const float feedback  = feedbackParam->load();
    const float delayMix  = delayMixParam->load();
    const float mix       = mixParam->load();

    // ════════════════════════════════════════════════════════════════════════
    // 0. Input conditioning — noise gate + high-pass filter
    // ════════════════════════════════════════════════════════════════════════
    if (inputEnabledParam->load() >= 0.5f)
    {
        noiseGate.setThreshold(gateThresholdParam->load());
        noiseGate.setRelease(gateReleaseParam->load());
        *hpFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(
            currentSampleRate, hpfCutoffParam->load());

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        noiseGate.process(ctx);
        hpFilter.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 1. Store dry signal for global mix
    // ════════════════════════════════════════════════════════════════════════
    juce::AudioBuffer<float> dryBuffer;
    if (mix < 1.0f)
        dryBuffer.makeCopyOf(buffer);

    // ════════════════════════════════════════════════════════════════════════
    // 2. Input gain
    // ════════════════════════════════════════════════════════════════════════
    if (gainEnabledParam->load() >= 0.5f)
    {
        gainProcessor.setGainDecibels(gainDb);
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        gainProcessor.process(ctx);
    }

    // Shared non-owning view used by all oversampled and native-rate stages below.
    juce::dsp::AudioBlock<float> nativeBlock(buffer);

    // ── Oversampling factor — resolve once per buffer ─────────────────────────
    // If the user changed the factor, flush filter state to avoid a loud glitch.
    const int osFactor = static_cast<int>(oversamplingParam->load());
    if (osFactor != lastOSFactor)
    {
        for (auto* os : { preampOS2x.get(), preampOS4x.get(),
                          paXfmrOS2x.get(), paXfmrOS4x.get() })
            if (os) os->reset();
        lastOSFactor = osFactor;
    }
    auto* activePreampOS = (osFactor == 1) ? preampOS2x.get()
                         : (osFactor == 2) ? preampOS4x.get() : nullptr;
    auto* activePaXfmrOS = (osFactor == 1) ? paXfmrOS2x.get()
                         : (osFactor == 2) ? paXfmrOS4x.get() : nullptr;

    // ════════════════════════════════════════════════════════════════════════
    // 3. Multi-stage preamp  [NONLINEAR — oversampled when OS is on]
    // ════════════════════════════════════════════════════════════════════════
    if (preampEnabledParam->load() >= 0.5f)
    {
        const bool  sagOn   = sagEnabledParam->load() >= 0.5f;
        const float sagDepV = sagOn ? sagDepthParam->load() : 0.0f;
        const float sagScalePreamp = juce::jmax(0.5f, 1.0f - sagVoltage * sagDepV * 0.5f);

        if (activePreampOS != nullptr)
        {
            const double effSR = currentSampleRate * activePreampOS->getOversamplingFactor();
            auto upBlock = activePreampOS->processSamplesUp(nativeBlock);
            applyPreamp(upBlock, sagScalePreamp, effSR);
            activePreampOS->processSamplesDown(nativeBlock);
        }
        else
        {
            applyPreamp(nativeBlock, sagScalePreamp, currentSampleRate);
        }
    }

    // ════════════════════════════════════════════════════════════════════════
    // 4. Marshall tone stack  [LINEAR — always native rate]
    // ════════════════════════════════════════════════════════════════════════
    if (tsEnabledParam->load() >= 0.5f)
    {
        updateToneStackCoeffs();
        applyToneStack(nativeBlock);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 5+6. Power amp + output transformer  [NONLINEAR — share one OS block]
    //      Linear stages (tone stack, cab IR, EQ) are intentionally outside
    //      this block so they always run at native sample rate.
    // ════════════════════════════════════════════════════════════════════════
    {
        const bool paEnabled   = paEnabledParam->load()   >= 0.5f;
        const bool xfmrEnabled = xfmrEnabledParam->load() >= 0.5f;

        if (paEnabled || xfmrEnabled)
        {
            if (activePaXfmrOS != nullptr)
            {
                const double effSR = currentSampleRate * activePaXfmrOS->getOversamplingFactor();
                auto upBlock = activePaXfmrOS->processSamplesUp(nativeBlock);
                if (paEnabled)   applyPowerAmp(upBlock, effSR);
                if (xfmrEnabled) applyOutputTransformer(upBlock, effSR);
                activePaXfmrOS->processSamplesDown(nativeBlock);
            }
            else
            {
                if (paEnabled)   applyPowerAmp(nativeBlock, currentSampleRate);
                if (xfmrEnabled) applyOutputTransformer(nativeBlock, currentSampleRate);
            }
        }
    }

    // ════════════════════════════════════════════════════════════════════════
    // 7. Cabinet IR convolution  [LINEAR — native rate]
    // ════════════════════════════════════════════════════════════════════════
    if (cabEnabledParam->load() >= 0.5f)
    {
        juce::dsp::ProcessContextReplacing<float> ctx(nativeBlock);
        cabinetConv.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 7.5. Post-cab boost
    // ════════════════════════════════════════════════════════════════════════
    if (boostEnabledParam->load() >= 0.5f)
    {
        boostProcessor.setGainDecibels(boostGainParam->load());
        juce::dsp::ProcessContextReplacing<float> ctx(nativeBlock);
        boostProcessor.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 8. Low-pass filter  [LINEAR — native rate]
    // ════════════════════════════════════════════════════════════════════════
    if (filterEnabledParam->load() >= 0.5f)
    {
        *lowPassFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
            currentSampleRate, cutoff);
        juce::dsp::ProcessContextReplacing<float> ctx(nativeBlock);
        lowPassFilter.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 9. Delay
    // ════════════════════════════════════════════════════════════════════════
    if (delayEnabledParam->load() >= 0.5f && delayMix > 0.0f)
    {
        const int delaySamples = std::clamp(
            static_cast<int>(delayMs * 0.001f * static_cast<float>(currentSampleRate)),
            1, maxDelayInSamples - 1);

        for (int channel = 0; channel < totalNumOutputChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            auto& delBuf = delayBuffer[static_cast<size_t>(channel)];
            int writePos = delayWritePosition;

            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                // Read from delay line
                int readPos = writePos - delaySamples;
                if (readPos < 0)
                    readPos += maxDelayInSamples;

                const float delayed = delBuf[static_cast<size_t>(readPos)];

                // Write current sample + feedback into delay line.
                // Clamp to prevent unbounded accumulation when feedback is high.
                delBuf[static_cast<size_t>(writePos)] =
                    std::clamp(channelData[i] + delayed * feedback, -1.0f, 1.0f);

                // Blend dry and delayed
                channelData[i] = channelData[i] * (1.0f - delayMix)
                               + delayed * delayMix;

                writePos++;
                if (writePos >= maxDelayInSamples)
                    writePos = 0;
            }
        }

        // Advance the shared write position by the number of samples processed
        delayWritePosition = (delayWritePosition + buffer.getNumSamples())
                           % maxDelayInSamples;
    }

    // ════════════════════════════════════════════════════════════════════════
    // 9.5. Reverb
    // ════════════════════════════════════════════════════════════════════════
    if (reverbEnabledParam->load() >= 0.5f)
    {
        juce::dsp::Reverb::Parameters rvParams;
        rvParams.roomSize   = reverbRoomSizeParam->load();
        rvParams.damping    = reverbDampingParam->load();
        rvParams.width      = reverbWidthParam->load();
        rvParams.wetLevel   = reverbMixParam->load();
        rvParams.dryLevel   = 1.0f - reverbMixParam->load();
        rvParams.freezeMode = 0.0f;
        reverbProcessor.setParameters(rvParams);

        // Process mono on ch0 only — stereo processStereo() with identical L/R input
        // routes the reverb network output asymmetrically and silences the left channel.
        auto monoBlock = juce::dsp::AudioBlock<float>(buffer).getSingleChannelBlock(0);
        juce::dsp::ProcessContextReplacing<float> rvCtx(monoBlock);
        reverbProcessor.process(rvCtx);

        // Mirror the processed ch0 to all remaining output channels
        for (int ch = 1; ch < totalNumOutputChannels; ++ch)
            buffer.copyFrom(ch, 0, buffer, 0, 0, buffer.getNumSamples());
    }

    // ════════════════════════════════════════════════════════════════════════
    // 10. Global dry/wet mix
    // ════════════════════════════════════════════════════════════════════════
    if (mix < 1.0f)
    {
        for (int channel = 0; channel < totalNumOutputChannels; ++channel)
        {
            auto* wetData = buffer.getWritePointer(channel);
            auto* dryData = dryBuffer.getReadPointer(channel);

            for (int i = 0; i < buffer.getNumSamples(); ++i)
                wetData[i] = dryData[i] * (1.0f - mix) + wetData[i] * mix;
        }
    }

    // ════════════════════════════════════════════════════════════════════════
    // 11. Post EQ (presence high-shelf + depth low-shelf)
    // ════════════════════════════════════════════════════════════════════════
    if (eqEnabledParam->load() >= 0.5f)
    {
        *eqPresenceFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            currentSampleRate, 2000.0f, 0.707f,
            juce::Decibels::decibelsToGain(eqPresenceParam->load()));
        *eqDepthFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            currentSampleRate, 100.0f, 0.707f,
            juce::Decibels::decibelsToGain(eqDepthParam->load()));

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        eqPresenceFilter.process(ctx);
        eqDepthFilter.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 12. Output noise gate
    // ════════════════════════════════════════════════════════════════════════
    if (outGateEnabledParam->load() >= 0.5f)
    {
        outNoiseGate.setThreshold(outGateThresholdParam->load());
        outNoiseGate.setRelease(outGateReleaseParam->load());

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        outNoiseGate.process(ctx);
    }

    // ════════════════════════════════════════════════════════════════════════
    // 13. Output level
    // ════════════════════════════════════════════════════════════════════════
    outputLevelProcessor.setGainDecibels(outputLevelParam->load());
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        outputLevelProcessor.process(ctx);
    }
}

//==============================================================================
// ── Cabinet IR loading ────────────────────────────────────────────────────────

void ExampleAudioProcessor::loadDefaultIR()
{
    currentIRFile = juce::File{};
    cabinetConv.loadImpulseResponse(
        BinaryData::default_cabinet_wav,
        static_cast<size_t>(BinaryData::default_cabinet_wavSize),
        juce::dsp::Convolution::Stereo::no,
        juce::dsp::Convolution::Trim::yes,
        0,
        juce::dsp::Convolution::Normalise::yes);
}

void ExampleAudioProcessor::loadIR(const juce::File& file)
{
    currentIRFile = file;
    cabinetConv.loadImpulseResponse(
        file,
        juce::dsp::Convolution::Stereo::no,
        juce::dsp::Convolution::Trim::yes,
        0,
        juce::dsp::Convolution::Normalise::yes);
}

//==============================================================================
bool ExampleAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* ExampleAudioProcessor::createEditor()
{
    return new ExampleAudioProcessorEditor(*this);
}

//==============================================================================
void ExampleAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    if (currentIRFile != juce::File{})
        xml->setAttribute("irFilePath", currentIRFile.getFullPathName());
    copyXmlToBinary(*xml, destData);
}

void ExampleAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml == nullptr || !xml->hasTagName(apvts.state.getType()))
        return;

    apvts.replaceState(juce::ValueTree::fromXml(*xml));

    auto path = xml->getStringAttribute("irFilePath");
    if (path.isNotEmpty())
    {
        juce::File f(path);
        if (f.existsAsFile())
            loadIR(f);
        else
            loadDefaultIR();
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ExampleAudioProcessor();
}
