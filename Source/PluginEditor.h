#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
 * ExampleAudioProcessorEditor
 *
 * GUI with 11 controls organized into sections:
 *   [Gain] [Drive | Type | Bias | Tone | OS] [Filter] [Delay | FB | D.Mix] [Mix]
 */
class ExampleAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ExampleAudioProcessorEditor(ExampleAudioProcessor&);
    ~ExampleAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ExampleAudioProcessor& processorRef;

    // ── Input conditioning controls ─────────────────────────────────────────
    juce::Slider gateThresholdSlider;
    juce::Slider gateReleaseSlider;
    juce::Slider hpfCutoffSlider;
    juce::Label  gateThresholdLabel;
    juce::Label  gateReleaseLabel;
    juce::Label  hpfCutoffLabel;

    // ── Sliders (rotary knobs) ──────────────────────────────────────────────
    juce::Slider gainSlider;
    juce::Slider preampDriveSlider;
    juce::Slider preampBiasSlider;
    juce::Slider preampToneSlider;
    juce::Slider preampTightSlider;
    juce::Slider filterSlider;
    juce::Slider delayTimeSlider;
    juce::Slider feedbackSlider;
    juce::Slider delayMixSlider;
    juce::Slider mixSlider;


    // ── Labels ──────────────────────────────────────────────────────────────
    juce::Label gainLabel;
    juce::Label preampDriveLabel;
    juce::Label preampBiasLabel;
    juce::Label preampToneLabel;
    juce::Label preampTightLabel;
    juce::Label filterLabel;
    juce::Label delayTimeLabel;
    juce::Label feedbackLabel;
    juce::Label delayMixLabel;
    juce::Label mixLabel;

    // ── Tone stack knobs ────────────────────────────────────────────────────
    juce::Slider tsBassSlider;
    juce::Slider tsMidSlider;
    juce::Slider tsTrebleSlider;
    juce::Label  tsBassLabel;
    juce::Label  tsMidLabel;
    juce::Label  tsTrebleLabel;

    // ── Power amp knobs ─────────────────────────────────────────────────────
    juce::Slider paDriveSlider;
    juce::Slider paPresenceSlider;
    juce::Label  paDriveLabel;
    juce::Label  paPresenceLabel;

    // ── Sag knobs ────────────────────────────────────────────────────────────
    juce::Slider sagDepthSlider;
    juce::Slider sagSpeedSlider;
    juce::Label  sagDepthLabel;
    juce::Label  sagSpeedLabel;

    // ── Transformer knobs ────────────────────────────────────────────────────
    juce::Slider xfmrDriveSlider;
    juce::Slider xfmrCutoffSlider;
    juce::Label  xfmrDriveLabel;
    juce::Label  xfmrCutoffLabel;

    // ── Oversampling ─────────────────────────────────────────────────────────
    juce::ComboBox oversamplingBox;
    juce::Label    oversamplingLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> oversamplingAtt;

    // ── Post EQ ─────────────────────────────────────────────────────────────
    juce::Slider eqPresenceSlider;
    juce::Slider eqDepthSlider;
    juce::Label  eqPresenceLabel;
    juce::Label  eqDepthLabel;

    // ── Output section ───────────────────────────────────────────────────────
    juce::Slider outGateThresholdSlider;
    juce::Slider outGateReleaseSlider;
    juce::Slider outputLevelSlider;
    juce::Label  outGateThresholdLabel;
    juce::Label  outGateReleaseLabel;
    juce::Label  outputLevelLabel;

    // ── Cabinet IR ──────────────────────────────────────────────────────────
    juce::TextButton cabLoadButton;
    juce::Label      cabIRLabel;

    // ── Post-cab boost ───────────────────────────────────────────────────────
    juce::Slider     boostSlider;
    juce::Label      boostLabel;
    juce::TextButton boostEnabledButton;

    // ── Reverb knobs ─────────────────────────────────────────────────────────
    juce::Slider reverbRoomSizeSlider;
    juce::Slider reverbDampingSlider;
    juce::Slider reverbWidthSlider;
    juce::Slider reverbMixSlider;
    juce::Label  reverbRoomSizeLabel;
    juce::Label  reverbDampingLabel;
    juce::Label  reverbWidthLabel;
    juce::Label  reverbMixLabel;

    // ── Enable toggle buttons ───────────────────────────────────────────────
    juce::TextButton inputEnabledButton;
    juce::TextButton gainEnabledButton;
    juce::TextButton preampEnabledButton;
    juce::TextButton tsEnabledButton;
    juce::TextButton paEnabledButton;
    juce::TextButton sagEnabledButton;
    juce::TextButton xfmrEnabledButton;
    juce::TextButton eqEnabledButton;
    juce::TextButton outGateEnabledButton;
    juce::TextButton cabEnabledButton;
    juce::TextButton filterEnabledButton;
    juce::TextButton delayEnabledButton;
    juce::TextButton reverbEnabledButton;

    // ── APVTS attachments (declared AFTER widgets) ──────────────────────────
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   gainAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   preampDriveAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   preampBiasAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   preampToneAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   preampTightAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   tsBassAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   tsMidAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   tsTrebleAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   paDriveAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   paPresenceAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   sagDepthAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   sagSpeedAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   xfmrDriveAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   xfmrCutoffAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   filterAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   delayTimeAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   feedbackAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   delayMixAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   mixAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  gateThresholdAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  gateReleaseAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  hpfCutoffAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  inputEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  gainEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  preampEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  tsEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  paEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  sagEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  xfmrEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   eqPresenceAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   eqDepthAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>   eqEnabledAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   outGateThresholdAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   outGateReleaseAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>   outGateEnabledAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   outputLevelAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  cabEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  boostAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  boostEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  filterEnabledAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  delayEnabledAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  reverbRoomSizeAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  reverbDampingAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  reverbWidthAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>  reverbMixAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>  reverbEnabledAtt;

    std::unique_ptr<juce::FileChooser> fileChooser;

    // ── Helpers ─────────────────────────────────────────────────────────────
    void setupSlider(juce::Slider& slider, juce::Label& label,
                     const juce::String& text);
    void setupComboBox(juce::ComboBox& box, juce::Label& label,
                       const juce::String& text);
    void drawSectionBackground(juce::Graphics& g, juce::Rectangle<int> area,
                               const juce::String& title);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ExampleAudioProcessorEditor)
};
