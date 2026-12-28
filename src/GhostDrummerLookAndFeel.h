#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace GhostDrummerUI
{
    enum class KnobType
    {
        MainParameter,
        MidiChannelSelector
    };

    struct StatusDisplayState
    {
        juce::String hostLabel = "HOST";
        juce::String syncState = "SYNC";
        double bpm = 92.0;
        int timeSigNumerator = 4;
        int timeSigDenominator = 4;
        juce::String grooveLabel = "SHUFFLE";

        juce::String barLabel = "BAR";
        int currentBar = 7;
        int totalBars = 8;
        int activeBeatIndex = 0; // 0-based index (0..beatsPerBar-1), < 0 for none
        int beatsPerBar = 4;
        juce::String engineState = "LISTENING";
    };

    class GhostDrummerLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        GhostDrummerLookAndFeel();
        ~GhostDrummerLookAndFeel() override = default;

        void drawRotarySlider(juce::Graphics &g,
                              int x, int y, int width, int height,
                              float sliderPosProportional,
                              float rotaryStartAngle,
                              float rotaryEndAngle,
                              juce::Slider &slider) override;

        void drawToggleButton(juce::Graphics &g,
                              juce::ToggleButton &button,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;

        void drawBackplane(juce::Graphics &g, const juce::Rectangle<int> &bounds) const;
        void drawStereoLevelMeter(juce::Graphics &g,
                                  const juce::Rectangle<float> &bounds,
                                  float levelLeftLinear,
                                  float levelRightLinear) const;
        void drawDigitalReadout(juce::Graphics &g,
                                const juce::Rectangle<float> &bounds,
                                const juce::String &text) const;
        void drawStatusPanel(juce::Graphics &g,
                             const juce::Rectangle<float> &bounds,
                             const StatusDisplayState &state) const;

        static juce::Identifier getKnobTypePropertyId();

    private:
        struct LayoutConstants
        {
            static constexpr float kTwelveOClockOffsetRad = 0.0f;
            static constexpr float kWhiteKeyThreshold = 0.92f;

            static constexpr int kMeterChannelCount = 2;
            static constexpr int kMeterSegmentsPerChannel = 24;
            static constexpr float kMeterChannelGapRatio = 0.22f;
            static constexpr float kMeterSegmentGapRatio = 0.28f;
            static constexpr float kMeterMinDb = -48.0f;
            static constexpr float kMeterMaxDb = 0.0f;
            static constexpr float kMeterAmberThresholdRatio = 0.72f;
            static constexpr float kMeterRedThresholdRatio = 0.90f;
            static constexpr float kMeterUnlitAlpha = 0.14f;
            static constexpr float kMeterSegmentCornerRadius = 1.5f;

            static constexpr float kDisplayFontHeightRatio = 0.72f;
            static constexpr float kStatusPaddingXRatio = 0.035f;
            static constexpr float kStatusPaddingYRatio = 0.14f;
            static constexpr float kStatusRowHeightRatio = 0.48f;
            static constexpr float kStatusFontHeightRatio = 0.68f;
            static constexpr float kBeatDotRadiusRatio = 0.24f;
            static constexpr float kBeatDotSpacingRatio = 0.032f;
            static constexpr float kBeatDotOutlineThickness = 1.5f;
            static constexpr float kBeatDotDimAlpha = 0.35f;

            // Normalized column X positions within the status display window [0.0 .. 1.0]
            static constexpr float kColLabelXRatio = 0.00f;
            static constexpr float kColLabelWidthRatio = 0.12f;
            static constexpr float kColSyncBarXRatio = 0.14f;
            static constexpr float kColSyncBarWidthRatio = 0.16f;
            static constexpr float kColBpmBeatsXRatio = 0.35f;
            static constexpr float kColBpmBeatsWidthRatio = 0.22f;
            static constexpr float kColTimeSigXRatio = 0.59f;
            static constexpr float kColTimeSigWidthRatio = 0.10f;
            static constexpr float kColRightStateXRatio = 0.71f;
            static constexpr float kColRightStateWidthRatio = 0.29f;

            static constexpr int kBarNumberMinDigits = 2;

            static constexpr juce::uint32 kDisplayTextColorHex = 0xFFFF9E3B;
            static constexpr juce::uint32 kDisplayGlowColorHex = 0x44FF8811;
            static constexpr juce::uint32 kMeterGreenHex = 0xFF39D353;
            static constexpr juce::uint32 kMeterAmberHex = 0xFFFFB020;
            static constexpr juce::uint32 kMeterRedHex = 0xFFFF3B30;
        };

        static juce::Image loadAndMaskWhiteBackground(const void *data, int dataSize);
        void drawRotatedCenteredImage(juce::Graphics &g,
                                      const juce::Image &image,
                                      const juce::Rectangle<float> &targetBounds,
                                      float angleRad) const;
        void drawBeatIndicators(juce::Graphics &g,
                                const juce::Rectangle<float> &area,
                                int activeBeatIndex,
                                int totalBeats) const;

        juce::Image backplaneImage;
        juce::Image mainKnobImage;
        juce::Image midiSelectKnobImage;
        juce::Image ledActivityImage;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GhostDrummerLookAndFeel)
    };
} // namespace GhostDrummerUI
