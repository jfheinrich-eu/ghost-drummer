#include "PluginEditor.h"
#include "PluginProcessor.h"

GhostDrummerAudioProcessorEditor::GhostDrummerAudioProcessorEditor(GhostDrummerAudioProcessor &processorRef)
    : AudioProcessorEditor(&processorRef),
      audioProcessor(processorRef)
{
    setLookAndFeel(&customLookAndFeel);

    configureMidiSelectorSlider(midiChannelInSlider);
    configureMidiSelectorSlider(midiChannelOutSlider);

    configureMainRotarySlider(genreSlider, UiMetrics::kGenreStartDeg, UiMetrics::kGenreEndDeg);
    configureMainRotarySlider(humanSlider, UiMetrics::kMainKnobStartDeg, UiMetrics::kMainKnobEndDeg);
    configureMainRotarySlider(intensitySlider, UiMetrics::kIntensityStartDeg, UiMetrics::kIntensityEndDeg);
    configureMainRotarySlider(fillsComplexitySlider, UiMetrics::kMainKnobStartDeg, UiMetrics::kMainKnobEndDeg);
    configureMainRotarySlider(fillsIntervalSlider, UiMetrics::kMainKnobStartDeg, UiMetrics::kMainKnobEndDeg);

    configureStatusLed(powerLedButton, true);
    configureStatusLed(midiOutLedButton, false);

    auto &apvts = audioProcessor.getValueTreeState();

    midiChannelInAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kMidiChannelIn, midiChannelInSlider);
    midiChannelOutAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kMidiChannelOut, midiChannelOutSlider);
    genreAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kGenre, genreSlider);
    humanAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kHuman, humanSlider);
    intensityAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kIntensity, intensitySlider);
    fillsComplexityAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kFillsComplexity, fillsComplexitySlider);
    fillsIntervalAttachment = std::make_unique<SliderAttachment>(
        apvts, GhostDrummerParams::Id::kFillsInterval, fillsIntervalSlider);

    const auto repaintOnValueChange = [this]
    { repaint(); };
    midiChannelInSlider.onValueChange = repaintOnValueChange;
    midiChannelOutSlider.onValueChange = repaintOnValueChange;
    humanSlider.onValueChange = repaintOnValueChange;

    setResizable(true, true);
    getConstrainer()->setFixedAspectRatio(
        static_cast<double>(UiMetrics::kDefaultEditorWidth) / static_cast<double>(UiMetrics::kDefaultEditorHeight));

    setSize(UiMetrics::kDefaultEditorWidth, UiMetrics::kDefaultEditorHeight);
    startTimerHz(UiMetrics::kUiRefreshRateHz);
}

GhostDrummerAudioProcessorEditor::~GhostDrummerAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void GhostDrummerAudioProcessorEditor::paint(juce::Graphics &g)
{
    const auto bounds = getLocalBounds();
    const int width = bounds.getWidth();
    const int height = bounds.getHeight();

    customLookAndFeel.drawBackplane(g, bounds);

    const auto meterBounds = scaleNormalizedBounds(UiMetrics::kAudioMeterNorm, width, height).toFloat();
    customLookAndFeel.drawStereoLevelMeter(g, meterBounds, currentMeterLevelLeft, currentMeterLevelRight);

    const auto midiInRect = scaleNormalizedBounds(UiMetrics::kMidiChInDisplayNorm, width, height).toFloat();
    customLookAndFeel.drawDigitalReadout(g, midiInRect, juce::String(juce::roundToInt(midiChannelInSlider.getValue())));

    const auto midiOutRect = scaleNormalizedBounds(UiMetrics::kMidiChOutDisplayNorm, width, height).toFloat();
    customLookAndFeel.drawDigitalReadout(g, midiOutRect, juce::String(juce::roundToInt(midiChannelOutSlider.getValue())));

    const auto humanRect = scaleNormalizedBounds(UiMetrics::kHumanDisplayNorm, width, height).toFloat();
    customLookAndFeel.drawDigitalReadout(g, humanRect, juce::String(juce::roundToInt(humanSlider.getValue())));

    const auto statusPanelRect = scaleNormalizedBounds(UiMetrics::kStatusDisplayNorm, width, height).toFloat();
    customLookAndFeel.drawStatusPanel(g, statusPanelRect, currentStatusState);
}

void GhostDrummerAudioProcessorEditor::resized()
{
    const int width = getWidth();
    const int height = getHeight();

    powerLedButton.setBounds(scaleNormalizedBounds(UiMetrics::kPowerLedNorm, width, height));
    midiOutLedButton.setBounds(scaleNormalizedBounds(UiMetrics::kMidiOutLedNorm, width, height));

    midiChannelInSlider.setBounds(scaleNormalizedBounds(UiMetrics::kMidiChInKnobNorm, width, height));
    midiChannelOutSlider.setBounds(scaleNormalizedBounds(UiMetrics::kMidiChOutKnobNorm, width, height));

    genreSlider.setBounds(scaleNormalizedBounds(UiMetrics::kGenreKnobNorm, width, height));
    humanSlider.setBounds(scaleNormalizedBounds(UiMetrics::kHumanKnobNorm, width, height));
    intensitySlider.setBounds(scaleNormalizedBounds(UiMetrics::kIntensityKnobNorm, width, height));
    fillsComplexitySlider.setBounds(scaleNormalizedBounds(UiMetrics::kComplexityKnobNorm, width, height));
    fillsIntervalSlider.setBounds(scaleNormalizedBounds(UiMetrics::kIntervalKnobNorm, width, height));
}

void GhostDrummerAudioProcessorEditor::timerCallback()
{
    currentMeterLevelLeft = audioProcessor.getInputPeakLeft();
    currentMeterLevelRight = audioProcessor.getInputPeakRight();
    currentStatusState = audioProcessor.getStatusDisplayState();

    const bool hasMidiActivity = audioProcessor.consumeMidiOutActivityFlag();
    if (midiOutLedButton.getToggleState() != hasMidiActivity)
        midiOutLedButton.setToggleState(hasMidiActivity, juce::dontSendNotification);

    repaint(scaleNormalizedBounds(UiMetrics::kAudioMeterNorm, getWidth(), getHeight()));
    repaint(scaleNormalizedBounds(UiMetrics::kStatusDisplayNorm, getWidth(), getHeight()));
}

void GhostDrummerAudioProcessorEditor::configureMainRotarySlider(juce::Slider &slider,
                                                                 float startAngleDeg,
                                                                 float endAngleDeg)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters(juce::degreesToRadians(startAngleDeg),
                               juce::degreesToRadians(endAngleDeg),
                               true);

    slider.getProperties().set(
        GhostDrummerUI::GhostDrummerLookAndFeel::getKnobTypePropertyId(),
        static_cast<int>(GhostDrummerUI::KnobType::MainParameter));

    addAndMakeVisible(slider);
}

void GhostDrummerAudioProcessorEditor::configureMidiSelectorSlider(juce::Slider &slider)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters(juce::degreesToRadians(UiMetrics::kMidiChStartDeg),
                               juce::degreesToRadians(UiMetrics::kMidiChEndDeg),
                               false);

    slider.getProperties().set(
        GhostDrummerUI::GhostDrummerLookAndFeel::getKnobTypePropertyId(),
        static_cast<int>(GhostDrummerUI::KnobType::MidiChannelSelector));

    addAndMakeVisible(slider);
}

void GhostDrummerAudioProcessorEditor::configureStatusLed(juce::ToggleButton &ledButton, bool initialState)
{
    ledButton.setInterceptsMouseClicks(false, false);
    ledButton.setToggleState(initialState, juce::dontSendNotification);
    addAndMakeVisible(ledButton);
}

juce::Rectangle<int> GhostDrummerAudioProcessorEditor::scaleNormalizedBounds(
    const juce::Rectangle<float> &normRect,
    int parentWidth,
    int parentHeight)
{
    const auto w = static_cast<float>(parentWidth);
    const auto h = static_cast<float>(parentHeight);

    return juce::Rectangle<int>(juce::roundToInt(normRect.getX() * w),
                                juce::roundToInt(normRect.getY() * h),
                                juce::roundToInt(normRect.getWidth() * w),
                                juce::roundToInt(normRect.getHeight() * h));
}