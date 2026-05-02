#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
ExampleAudioProcessorEditor::ExampleAudioProcessorEditor(ExampleAudioProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    // ── Input conditioning knobs ────────────────────────────────────────────
    setupSlider(gateThresholdSlider, gateThresholdLabel, "Threshold");
    setupSlider(gateReleaseSlider,   gateReleaseLabel,   "Release");
    setupSlider(hpfCutoffSlider,     hpfCutoffLabel,     "HP Cut");

    // ── Setup all knobs ─────────────────────────────────────────────────────
    setupSlider(gainSlider,       gainLabel,       "Gain");

    // ── Oversampling ComboBox ───────────────────────────────────────────────
    oversamplingBox.addItem("Off", 1);
    oversamplingBox.addItem("2x",  2);
    oversamplingBox.addItem("4x",  3);
    oversamplingBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF2A2A4A));
    oversamplingBox.setColour(juce::ComboBox::textColourId,       juce::Colour(0xFF00C9A7));
    oversamplingBox.setColour(juce::ComboBox::outlineColourId,    juce::Colour(0xFF00C9A7));
    oversamplingBox.setColour(juce::ComboBox::arrowColourId,      juce::Colour(0xFF00C9A7));
    addAndMakeVisible(oversamplingBox);

    oversamplingLabel.setText("Quality", juce::dontSendNotification);
    oversamplingLabel.setJustificationType(juce::Justification::centred);
    oversamplingLabel.setFont(juce::Font(10.0f, juce::Font::bold));
    oversamplingLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFBBBBBB));
    addAndMakeVisible(oversamplingLabel);

    setupSlider(preampDriveSlider, preampDriveLabel, "Drive");
    setupSlider(preampBiasSlider,  preampBiasLabel,  "Bias");
    setupSlider(preampToneSlider,  preampToneLabel,  "Tone");
    setupSlider(preampTightSlider, preampTightLabel, "Tight");
    setupSlider(tsBassSlider,    tsBassLabel,    "Bass");
    setupSlider(tsMidSlider,     tsMidLabel,     "Mid");
    setupSlider(tsTrebleSlider,  tsTrebleLabel,  "Treble");

    setupSlider(paDriveSlider,    paDriveLabel,    "Drive");
    setupSlider(paPresenceSlider, paPresenceLabel, "Presence");

    setupSlider(sagDepthSlider, sagDepthLabel, "Depth");
    setupSlider(sagSpeedSlider, sagSpeedLabel, "Recovery");

    setupSlider(xfmrDriveSlider,  xfmrDriveLabel,  "Drive");
    setupSlider(xfmrCutoffSlider, xfmrCutoffLabel, "Cutoff");

    setupSlider(boostSlider, boostLabel, "Boost");

    // ── Cabinet IR controls ─────────────────────────────────────────────────
    cabLoadButton.setButtonText("LOAD IR");
    cabLoadButton.setColour(juce::TextButton::buttonColourId,   juce::Colour(0xFF2A2A4A));
    cabLoadButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF00C9A7));
    cabLoadButton.setColour(juce::TextButton::textColourOffId,  juce::Colour(0xFF00C9A7));
    cabLoadButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Load Cabinet Impulse Response",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.wav;*.aif;*.aiff;*.WAV;*.AIF;*.AIFF");
        fileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto f = fc.getResult();
                if (f != juce::File{})
                {
                    processorRef.loadIR(f);
                    cabIRLabel.setText(f.getFileNameWithoutExtension(),
                                       juce::dontSendNotification);
                }
            });
    };
    addAndMakeVisible(cabLoadButton);

    {
        auto& irFile = processorRef.currentIRFile;
        cabIRLabel.setText(irFile != juce::File{} ? irFile.getFileNameWithoutExtension()
                                                   : "Default IR",
                           juce::dontSendNotification);
    }
    cabIRLabel.setJustificationType(juce::Justification::centred);
    cabIRLabel.setFont(juce::Font(10.0f));
    cabIRLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF999999));
    addAndMakeVisible(cabIRLabel);

    setupSlider(filterSlider,    filterLabel,    "Cutoff");
    setupSlider(delayTimeSlider, delayTimeLabel, "Time");
    setupSlider(feedbackSlider,  feedbackLabel,  "Feedback");
    setupSlider(delayMixSlider,  delayMixLabel,  "Dly Mix");
    setupSlider(mixSlider,       mixLabel,       "Mix");

    // ── Post EQ knobs ───────────────────────────────────────────────────────
    setupSlider(eqPresenceSlider, eqPresenceLabel, "Presence");
    setupSlider(eqDepthSlider,    eqDepthLabel,    "Depth");

    // ── Output section knobs ────────────────────────────────────────────────
    setupSlider(outGateThresholdSlider, outGateThresholdLabel, "Threshold");
    setupSlider(outGateReleaseSlider,   outGateReleaseLabel,   "Release");
    setupSlider(outputLevelSlider,      outputLevelLabel,      "Level");

    // ── Reverb knobs ────────────────────────────────────────────────────────
    setupSlider(reverbRoomSizeSlider, reverbRoomSizeLabel, "Room");
    setupSlider(reverbDampingSlider,  reverbDampingLabel,  "Damp");
    setupSlider(reverbWidthSlider,    reverbWidthLabel,    "Width");
    setupSlider(reverbMixSlider,      reverbMixLabel,      "Mix");

    // ── Enable toggle buttons ───────────────────────────────────────────────
    for (auto* btn : { &inputEnabledButton, &gainEnabledButton, &preampEnabledButton,
                       &tsEnabledButton, &paEnabledButton, &sagEnabledButton,
                       &xfmrEnabledButton, &cabEnabledButton, &boostEnabledButton,
                       &eqEnabledButton, &outGateEnabledButton,
                       &filterEnabledButton, &delayEnabledButton,
                       &reverbEnabledButton })
    {
        btn->setClickingTogglesState(true);
        btn->setColour(juce::TextButton::buttonColourId,   juce::Colour(0xFF1A1A3E));
        btn->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF00C9A7));
        btn->setColour(juce::TextButton::textColourOffId,  juce::Colour(0xFF888888));
        btn->setColour(juce::TextButton::textColourOnId,   juce::Colour(0xFF000000));
        addAndMakeVisible(btn);
    }

    // Single-section enable buttons — no label needed (position makes context clear)
    inputEnabledButton.setButtonText("");
    tsEnabledButton.setButtonText("");
    cabEnabledButton.setButtonText("");
    reverbEnabledButton.setButtonText("");

    // Multi-toggle sections — short labels so each button's role is obvious
    gainEnabledButton.setButtonText("Gain");
    preampEnabledButton.setButtonText("Pre");
    paEnabledButton.setButtonText("PA");
    sagEnabledButton.setButtonText("Sag");
    xfmrEnabledButton.setButtonText("TX");
    filterEnabledButton.setButtonText("Flt");
    delayEnabledButton.setButtonText("Dly");
    eqEnabledButton.setButtonText("EQ");
    outGateEnabledButton.setButtonText("Gate");

    // ── Create APVTS attachments ────────────────────────────────────────────
    gateThresholdAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                           processorRef.apvts, "gateThreshold", gateThresholdSlider);
    gateReleaseAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                           processorRef.apvts, "gateRelease",   gateReleaseSlider);
    hpfCutoffAtt     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                           processorRef.apvts, "hpfCutoff",     hpfCutoffSlider);

    gainAtt       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "gain", gainSlider);
    preampDriveAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "preampDrive", preampDriveSlider);
    preampBiasAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "preampBias",  preampBiasSlider);
    preampToneAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "preampTone",  preampToneSlider);
    preampTightAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "preampTight", preampTightSlider);
    tsBassAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                      processorRef.apvts, "tsBass",    tsBassSlider);
    tsMidAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                      processorRef.apvts, "tsMid",     tsMidSlider);
    tsTrebleAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                      processorRef.apvts, "tsTreble",  tsTrebleSlider);

    paDriveAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "paDrive",    paDriveSlider);
    paPresenceAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "paPresence", paPresenceSlider);

    sagDepthAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                      processorRef.apvts, "sagDepth", sagDepthSlider);
    sagSpeedAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                      processorRef.apvts, "sagSpeed", sagSpeedSlider);

    xfmrDriveAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "xfmrDrive",  xfmrDriveSlider);
    xfmrCutoffAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "xfmrCutoff", xfmrCutoffSlider);

    oversamplingAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
                          processorRef.apvts, "oversampling", oversamplingBox);

    filterAtt     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "filterCutoff", filterSlider);
    delayTimeAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "delayTime", delayTimeSlider);
    feedbackAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "feedback", feedbackSlider);
    delayMixAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "delayMix", delayMixSlider);
    mixAtt        = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "mix", mixSlider);

    inputEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "inputEnabled",  inputEnabledButton);
    gainEnabledAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "gainEnabled",   gainEnabledButton);
    preampEnabledAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "preampEnabled",    preampEnabledButton);
    tsEnabledAtt     = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "toneStackEnabled", tsEnabledButton);
    paEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                        processorRef.apvts, "paEnabled",  paEnabledButton);
    sagEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                         processorRef.apvts, "sagEnabled",  sagEnabledButton);
    xfmrEnabledAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                         processorRef.apvts, "xfmrEnabled", xfmrEnabledButton);
    cabEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                         processorRef.apvts, "cabEnabled",  cabEnabledButton);

    boostAtt       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                         processorRef.apvts, "boostGain",    boostSlider);
    boostEnabledAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                         processorRef.apvts, "boostEnabled", boostEnabledButton);

    eqPresenceAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "eqPresence", eqPresenceSlider);
    eqDepthAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                        processorRef.apvts, "eqDepth",    eqDepthSlider);
    eqEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                        processorRef.apvts, "eqEnabled",  eqEnabledButton);

    outGateThresholdAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                              processorRef.apvts, "outGateThreshold", outGateThresholdSlider);
    outGateReleaseAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                              processorRef.apvts, "outGateRelease",   outGateReleaseSlider);
    outGateEnabledAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                              processorRef.apvts, "outGateEnabled",   outGateEnabledButton);

    outputLevelAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                         processorRef.apvts, "outputLevel", outputLevelSlider);

    filterEnabledAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "filterEnabled",    filterEnabledButton);
    delayEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                           processorRef.apvts, "delayEnabled",  delayEnabledButton);

    reverbRoomSizeAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                            processorRef.apvts, "reverbRoomSize", reverbRoomSizeSlider);
    reverbDampingAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                            processorRef.apvts, "reverbDamping",  reverbDampingSlider);
    reverbWidthAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                            processorRef.apvts, "reverbWidth",    reverbWidthSlider);
    reverbMixAtt      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                            processorRef.apvts, "reverbMix",      reverbMixSlider);
    reverbEnabledAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                            processorRef.apvts, "reverbEnabled",  reverbEnabledButton);

    setSize(1080, 540);
}

ExampleAudioProcessorEditor::~ExampleAudioProcessorEditor() {}

//==============================================================================
void ExampleAudioProcessorEditor::setupSlider(juce::Slider& slider,
                                               juce::Label& label,
                                               const juce::String& text)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 42, 13);
    slider.setColour(juce::Slider::rotarySliderFillColourId,
                     juce::Colour(0xFF00C9A7));
    slider.setColour(juce::Slider::rotarySliderOutlineColourId,
                     juce::Colour(0xFF2A2A4A));
    slider.setColour(juce::Slider::thumbColourId,
                     juce::Colour(0xFFE0E0E0));
    slider.setColour(juce::Slider::textBoxTextColourId,
                     juce::Colour(0xFFCCCCCC));
    slider.setColour(juce::Slider::textBoxOutlineColourId,
                     juce::Colours::transparentBlack);
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(10.0f, juce::Font::bold));
    label.setColour(juce::Label::textColourId, juce::Colour(0xFFBBBBBB));
    addAndMakeVisible(label);
}

void ExampleAudioProcessorEditor::setupComboBox(juce::ComboBox& box,
                                                  juce::Label& label,
                                                  const juce::String& text)
{
    box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF2A2A4A));
    box.setColour(juce::ComboBox::textColourId,       juce::Colour(0xFFCCCCCC));
    box.setColour(juce::ComboBox::outlineColourId,    juce::Colour(0xFF00C9A7));
    box.setColour(juce::ComboBox::arrowColourId,      juce::Colour(0xFF00C9A7));
    addAndMakeVisible(box);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(10.0f, juce::Font::bold));
    label.setColour(juce::Label::textColourId, juce::Colour(0xFFBBBBBB));
    addAndMakeVisible(label);
}

//==============================================================================
void ExampleAudioProcessorEditor::drawSectionBackground(
    juce::Graphics& g,
    juce::Rectangle<int> area,
    const juce::String& title)
{
    // Rounded rectangle background
    g.setColour(juce::Colour(0x20FFFFFF));
    g.fillRoundedRectangle(area.toFloat(), 8.0f);

    // Section title
    g.setColour(juce::Colour(0xFF00C9A7));
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawText(title,
               area.removeFromTop(18).reduced(8, 0),
               juce::Justification::centredLeft, true);
}

//==============================================================================
void ExampleAudioProcessorEditor::paint(juce::Graphics& g)
{
    // ── Background gradient ─────────────────────────────────────────────────
    auto bounds = getLocalBounds();

    juce::ColourGradient gradient(
        juce::Colour(0xFF0F0F23), 0.0f, 0.0f,
        juce::Colour(0xFF1A1A3E),
        static_cast<float>(bounds.getWidth()),
        static_cast<float>(bounds.getHeight()),
        true);
    gradient.addColour(0.5, juce::Colour(0xFF121230));
    g.setGradientFill(gradient);
    g.fillRect(bounds);

    // ── Title ───────────────────────────────────────────────────────────────
    g.setColour(juce::Colour(0xFF00C9A7));
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("ALEX'S PLUGIN",
               bounds.removeFromTop(50),
               juce::Justification::centred, true);

    // ── Subtitle (signal chain) ─────────────────────────────────────────────
    g.setColour(juce::Colour(0xFF666688));
    g.setFont(juce::Font(11.0f));
    g.drawText(juce::CharPointer_UTF8(
        "Input \xe2\x86\x92 Preamp \xe2\x86\x92 Tone \xe2\x86\x92 Master \xe2\x86\x92 Cab \xe2\x86\x92 Delay \xe2\x86\x92 Output \xe2\x86\x92 Reverb"),
               getLocalBounds().removeFromTop(65).removeFromBottom(18),
               juce::Justification::centred, true);

    // ── Section backgrounds ─────────────────────────────────────────────────
    auto contentArea = getLocalBounds().reduced(10);
    contentArea.removeFromTop(60);

    const int gap    = 6;
    const int rowGap = 8;
    const int rowH   = (contentArea.getHeight() - rowGap) / 2;

    auto topRowArea    = contentArea.removeFromTop(rowH);
    contentArea.removeFromTop(rowGap);
    auto bottomRowArea = contentArea;

    // Top row: INPUT | PREAMP | TONE | MASTER  (sum = 1042 = 1060 - 3×6)
    const int inputW  = 220;
    const int preampW = 320;
    const int toneW   = 226;
    const int masterW = 276;

    // Bottom row: CAB | EFFECTS | OUTPUT | REVERB  (sum = 1042)
    const int cabW     = 154;
    const int effectsW = 312;
    const int outputW  = 288;
    const int reverbW  = 288;

    {
        auto row = topRowArea;
        auto inputArea  = row.removeFromLeft(inputW);  row.removeFromLeft(gap);
        auto preampArea = row.removeFromLeft(preampW); row.removeFromLeft(gap);
        auto toneArea   = row.removeFromLeft(toneW);   row.removeFromLeft(gap);
        auto masterArea = row.removeFromLeft(masterW);
        drawSectionBackground(g, inputArea,  "INPUT");
        drawSectionBackground(g, preampArea, "PREAMP");
        drawSectionBackground(g, toneArea,   "TONE");
        drawSectionBackground(g, masterArea, "MASTER");
    }

    {
        auto row = bottomRowArea;
        auto cabArea     = row.removeFromLeft(cabW);     row.removeFromLeft(gap);
        auto effectsArea = row.removeFromLeft(effectsW); row.removeFromLeft(gap);
        auto outputArea  = row.removeFromLeft(outputW);  row.removeFromLeft(gap);
        auto reverbArea  = row.removeFromLeft(reverbW);
        drawSectionBackground(g, cabArea,     "CAB");
        drawSectionBackground(g, effectsArea, "DELAY");
        drawSectionBackground(g, outputArea,  "REVERB");
        drawSectionBackground(g, reverbArea,  "OUTPUT");
    }
}

//==============================================================================
void ExampleAudioProcessorEditor::resized()
{
    auto contentArea = getLocalBounds().reduced(10);
    contentArea.removeFromTop(60);

    const int gap    = 6;
    const int rowGap = 8;
    const int labelH = 14;
    const int topPad = 20;

    const int rowH = (contentArea.getHeight() - rowGap) / 2;
    auto topRow    = contentArea.removeFromTop(rowH);
    contentArea.removeFromTop(rowGap);
    auto bottomRow = contentArea;

    // ── Top row section widths ───────────────────────────────────────────────
    const int inputW  = 220;
    const int preampW = 320;
    const int toneW   = 226;
    const int masterW = 276;

    // ── Bottom row section widths ────────────────────────────────────────────
    const int cabW     = 154;
    const int effectsW = 312;
    const int outputW  = 288;
    const int reverbW  = 288;

    // ════════════════════════════════════════════════════════════════════════
    // TOP ROW
    // ════════════════════════════════════════════════════════════════════════
    {
        auto row = topRow;

        // ── INPUT ─────────────────────────────────────────────────────────
        {
            auto area = row.removeFromLeft(inputW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            inputEnabledButton.setBounds(hdr.removeFromRight(20).withSizeKeepingCentre(16, 16));

            const int colW = area.getWidth() / 3;

            auto threshCol = area.removeFromLeft(colW);
            gateThresholdLabel.setBounds(threshCol.removeFromTop(labelH));
            gateThresholdSlider.setBounds(threshCol.reduced(2));

            auto releaseCol = area.removeFromLeft(colW);
            gateReleaseLabel.setBounds(releaseCol.removeFromTop(labelH));
            gateReleaseSlider.setBounds(releaseCol.reduced(2));

            auto hpfCol = area;
            hpfCutoffLabel.setBounds(hpfCol.removeFromTop(labelH));
            hpfCutoffSlider.setBounds(hpfCol.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── PREAMP — Gain | OS | Drive / Bias / Tone ──────────────────────
        {
            auto area = row.removeFromLeft(preampW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            preampEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));
            hdr.removeFromRight(4);
            gainEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));

            const int gainColW    = 55;
            const int osColW      = 65;
            const int preampKnobW = (area.getWidth() - gainColW - osColW) / 4;

            auto gainCol = area.removeFromLeft(gainColW);
            gainLabel.setBounds(gainCol.removeFromTop(labelH));
            gainSlider.setBounds(gainCol.reduced(2));

            auto osCol = area.removeFromLeft(osColW);
            {
                const int contentH = 14 + 4 + 20;
                auto inner = osCol.withSizeKeepingCentre(osCol.getWidth(), contentH);
                oversamplingLabel.setBounds(inner.removeFromTop(14));
                inner.removeFromTop(4);
                oversamplingBox.setBounds(inner.removeFromTop(20));
            }

            auto driveCol = area.removeFromLeft(preampKnobW);
            preampDriveLabel.setBounds(driveCol.removeFromTop(labelH));
            preampDriveSlider.setBounds(driveCol.reduced(2));

            auto biasCol = area.removeFromLeft(preampKnobW);
            preampBiasLabel.setBounds(biasCol.removeFromTop(labelH));
            preampBiasSlider.setBounds(biasCol.reduced(2));

            auto toneCol = area.removeFromLeft(preampKnobW);
            preampToneLabel.setBounds(toneCol.removeFromTop(labelH));
            preampToneSlider.setBounds(toneCol.reduced(2));

            auto tightCol = area;
            preampTightLabel.setBounds(tightCol.removeFromTop(labelH));
            preampTightSlider.setBounds(tightCol.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── TONE ──────────────────────────────────────────────────────────
        {
            auto area = row.removeFromLeft(toneW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            tsEnabledButton.setBounds(hdr.removeFromRight(20).withSizeKeepingCentre(16, 16));

            const int colW = area.getWidth() / 3;

            auto bassCol = area.removeFromLeft(colW);
            tsBassLabel.setBounds(bassCol.removeFromTop(labelH));
            tsBassSlider.setBounds(bassCol.reduced(2));

            auto midCol = area.removeFromLeft(colW);
            tsMidLabel.setBounds(midCol.removeFromTop(labelH));
            tsMidSlider.setBounds(midCol.reduced(2));

            auto trebleCol = area;
            tsTrebleLabel.setBounds(trebleCol.removeFromTop(labelH));
            tsTrebleSlider.setBounds(trebleCol.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── MASTER — PA | Sag | XFMR ──────────────────────────────────────
        {
            auto area = row.removeFromLeft(masterW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            xfmrEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));
            hdr.removeFromRight(4);
            sagEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));
            hdr.removeFromRight(4);
            paEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));

            const int groupW = area.getWidth() / 3;

            {
                auto grp = area.removeFromLeft(groupW);
                const int kW = grp.getWidth() / 2;
                auto driveCol = grp.removeFromLeft(kW);
                paDriveLabel.setBounds(driveCol.removeFromTop(labelH));
                paDriveSlider.setBounds(driveCol.reduced(2));
                auto presCol = grp;
                paPresenceLabel.setBounds(presCol.removeFromTop(labelH));
                paPresenceSlider.setBounds(presCol.reduced(2));
            }

            {
                auto grp = area.removeFromLeft(groupW);
                const int kW = grp.getWidth() / 2;
                auto depthCol = grp.removeFromLeft(kW);
                sagDepthLabel.setBounds(depthCol.removeFromTop(labelH));
                sagDepthSlider.setBounds(depthCol.reduced(2));
                auto speedCol = grp;
                sagSpeedLabel.setBounds(speedCol.removeFromTop(labelH));
                sagSpeedSlider.setBounds(speedCol.reduced(2));
            }

            {
                auto grp = area;
                const int kW = grp.getWidth() / 2;
                auto xDriveCol = grp.removeFromLeft(kW);
                xfmrDriveLabel.setBounds(xDriveCol.removeFromTop(labelH));
                xfmrDriveSlider.setBounds(xDriveCol.reduced(2));
                auto xCutoffCol = grp;
                xfmrCutoffLabel.setBounds(xCutoffCol.removeFromTop(labelH));
                xfmrCutoffSlider.setBounds(xCutoffCol.reduced(2));
            }
        }
    }

    // ════════════════════════════════════════════════════════════════════════
    // BOTTOM ROW
    // ════════════════════════════════════════════════════════════════════════
    {
        auto row = bottomRow;

        // ── CAB ───────────────────────────────────────────────────────────
        {
            auto area = row.removeFromLeft(cabW).reduced(5);
            cabEnabledButton.setBounds(area.removeFromTop(topPad).removeFromRight(20).withSizeKeepingCentre(16, 16));

            const int halfH  = area.getHeight() / 2;
            auto irArea      = area.removeFromTop(halfH);
            auto boostArea   = area;

            // IR loading (top half)
            cabLoadButton.setBounds(irArea.removeFromTop(30).reduced(8, 0));
            irArea.removeFromTop(4);
            cabIRLabel.setBounds(irArea.removeFromTop(16));

            // Boost (bottom half)
            auto boostHdr = boostArea.removeFromTop(16);
            boostEnabledButton.setBounds(boostHdr.removeFromRight(20).withSizeKeepingCentre(16, 16));
            boostLabel.setBounds(boostArea.removeFromTop(labelH));
            boostSlider.setBounds(boostArea.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── EFFECTS — Filter | Delay Time / FB / Mix | Global Mix ─────────
        {
            auto area = row.removeFromLeft(effectsW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            delayEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));
            hdr.removeFromRight(4);
            filterEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));

            const int colW = area.getWidth() / 5;

            auto filterCol = area.removeFromLeft(colW);
            filterLabel.setBounds(filterCol.removeFromTop(labelH));
            filterSlider.setBounds(filterCol.reduced(2));

            auto dtCol = area.removeFromLeft(colW);
            delayTimeLabel.setBounds(dtCol.removeFromTop(labelH));
            delayTimeSlider.setBounds(dtCol.reduced(2));

            auto fbCol = area.removeFromLeft(colW);
            feedbackLabel.setBounds(fbCol.removeFromTop(labelH));
            feedbackSlider.setBounds(fbCol.reduced(2));

            auto dmCol = area.removeFromLeft(colW);
            delayMixLabel.setBounds(dmCol.removeFromTop(labelH));
            delayMixSlider.setBounds(dmCol.reduced(2));

            auto mixCol = area;
            mixLabel.setBounds(mixCol.removeFromTop(labelH));
            mixSlider.setBounds(mixCol.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── REVERB — Room / Damp / Width / Mix ────────────────────────────
        {
            auto area = row.removeFromLeft(outputW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            reverbEnabledButton.setBounds(hdr.removeFromRight(20).withSizeKeepingCentre(16, 16));

            const int colW = area.getWidth() / 4;

            auto roomCol = area.removeFromLeft(colW);
            reverbRoomSizeLabel.setBounds(roomCol.removeFromTop(labelH));
            reverbRoomSizeSlider.setBounds(roomCol.reduced(2));

            auto dampCol = area.removeFromLeft(colW);
            reverbDampingLabel.setBounds(dampCol.removeFromTop(labelH));
            reverbDampingSlider.setBounds(dampCol.reduced(2));

            auto widthCol = area.removeFromLeft(colW);
            reverbWidthLabel.setBounds(widthCol.removeFromTop(labelH));
            reverbWidthSlider.setBounds(widthCol.reduced(2));

            auto mixCol = area;
            reverbMixLabel.setBounds(mixCol.removeFromTop(labelH));
            reverbMixSlider.setBounds(mixCol.reduced(2));
        }
        row.removeFromLeft(gap);

        // ── OUTPUT — EQ Presence/Depth | Gate Thr/Rel | Level ─────────────
        {
            auto area = row.removeFromLeft(reverbW).reduced(5);
            auto hdr  = area.removeFromTop(topPad);
            outGateEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));
            hdr.removeFromRight(4);
            eqEnabledButton.setBounds(hdr.removeFromRight(30).withSizeKeepingCentre(28, 14));

            const int colW = area.getWidth() / 5;

            auto presCol = area.removeFromLeft(colW);
            eqPresenceLabel.setBounds(presCol.removeFromTop(labelH));
            eqPresenceSlider.setBounds(presCol.reduced(2));

            auto depthCol = area.removeFromLeft(colW);
            eqDepthLabel.setBounds(depthCol.removeFromTop(labelH));
            eqDepthSlider.setBounds(depthCol.reduced(2));

            auto thrCol = area.removeFromLeft(colW);
            outGateThresholdLabel.setBounds(thrCol.removeFromTop(labelH));
            outGateThresholdSlider.setBounds(thrCol.reduced(2));

            auto relCol = area.removeFromLeft(colW);
            outGateReleaseLabel.setBounds(relCol.removeFromTop(labelH));
            outGateReleaseSlider.setBounds(relCol.reduced(2));

            auto lvlCol = area;
            outputLevelLabel.setBounds(lvlCol.removeFromTop(labelH));
            outputLevelSlider.setBounds(lvlCol.reduced(2));
        }
    }
}
