#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "GhostDrummerLookAndFeel.h"
#include "GhostDrummerParameters.h"

class GhostDrummerAudioProcessor;

class GhostDrummerAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                               private juce::Timer
{
public:
    explicit GhostDrummerAudioProcessorEditor(GhostDrummerAudioProcessor &processorRef);
    ~GhostDrummerAudioProcessorEditor() override;

    void paint(juce::Graphics &g) override;
    void resized() override;

private:
    void timerCallback() override;

    void configureMainRotarySlider(juce::Slider &slider,
                                   float startAngleDeg,
                                   float endAngleDeg);
    void configureMidiSelectorSlider(juce::Slider &slider);
    void configureStatusLed(juce::ToggleButton &ledButton, bool initialState);

    static juce::Rectangle<int> scaleNormalizedBounds(const juce::Rectangle<float> &normRect,
                                                      int parentWidth,
                                                      int parentHeight);

    struct UiMetrics
    {
        // Aspect ratio matching extended Backplane.jpg with lower status panel
        static constexpr int kDefaultEditorWidth = 1120;
        static constexpr int kDefaultEditorHeight = 626;
        static constexpr int kUiRefreshRateHz = 30;

        static constexpr float kMainKnobStartDeg = -135.0f;
        static constexpr float kMainKnobEndDeg = 135.0f;
        static constexpr float kGenreStartDeg = -110.0f;
        static constexpr float kGenreEndDeg = 110.0f;
        static constexpr float kIntensityStartDeg = -140.0f;
        static constexpr float kIntensityEndDeg = 140.0f;
        static constexpr float kMidiChStartDeg = 0.0f;
        static constexpr float kMidiChEndDeg = 337.5f;

        // Normalized coordinates [0.0 .. 1.0] mapped directly onto extended Backplane.jpg
        static constexpr juce::Rectangle<float> kAudioMeterNorm{0.044f, 0.193f, 0.036f, 0.422f};
        static constexpr juce::Rectangle<float> kPowerLedNorm{0.341f, 0.129f, 0.031f, 0.056f};
        static constexpr juce::Rectangle<float> kMidiOutLedNorm{0.896f, 0.254f, 0.031f, 0.056f};

        static constexpr juce::Rectangle<float> kMidiChInKnobNorm{0.163f, 0.213f, 0.078f, 0.139f};
        static constexpr juce::Rectangle<float> kMidiChInDisplayNorm{0.268f, 0.257f, 0.042f, 0.051f};

        static constexpr juce::Rectangle<float> kMidiChOutKnobNorm{0.758f, 0.213f, 0.078f, 0.139f};
        static constexpr juce::Rectangle<float> kMidiChOutDisplayNorm{0.692f, 0.257f, 0.042f, 0.051f};

        static constexpr juce::Rectangle<float> kGenreKnobNorm{0.150f, 0.462f, 0.098f, 0.175f};
        static constexpr juce::Rectangle<float> kHumanKnobNorm{0.312f, 0.462f, 0.098f, 0.175f};
        static constexpr juce::Rectangle<float> kHumanDisplayNorm{0.338f, 0.644f, 0.046f, 0.042f};
        static constexpr juce::Rectangle<float> kIntensityKnobNorm{0.453f, 0.538f, 0.088f, 0.157f};
        static constexpr juce::Rectangle<float> kComplexityKnobNorm{0.606f, 0.462f, 0.098f, 0.175f};
        static constexpr juce::Rectangle<float> kIntervalKnobNorm{0.761f, 0.462f, 0.098f, 0.175f};

        // Lower recessed status display window
        static constexpr juce::Rectangle<float> kStatusDisplayNorm{0.072f, 0.795f, 0.856f, 0.135f};
    };

    GhostDrummerAudioProcessor &audioProcessor;
    GhostDrummerUI::GhostDrummerLookAndFeel customLookAndFeel;

    juce::Slider midiChannelInSlider;
    juce::Slider midiChannelOutSlider;
    juce::Slider genreSlider;
    juce::Slider humanSlider;
    juce::Slider intensitySlider;
    juce::Slider fillsComplexitySlider;
    juce::Slider fillsIntervalSlider;

    juce::ToggleButton powerLedButton;
    juce::ToggleButton midiOutLedButton;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> midiChannelInAttachment;
    std::unique_ptr<SliderAttachment> midiChannelOutAttachment;
    std::unique_ptr<SliderAttachment> genreAttachment;
    std::unique_ptr<SliderAttachment> humanAttachment;
    std::unique_ptr<SliderAttachment> intensityAttachment;
    std::unique_ptr<SliderAttachment> fillsComplexityAttachment;
    std::unique_ptr<SliderAttachment> fillsIntervalAttachment;

    float currentMeterLevelLeft = 0.0f;
    float currentMeterLevelRight = 0.0f;
    GhostDrummerUI::StatusDisplayState currentStatusState;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GhostDrummerAudioProcessorEditor)
};
