#include "GhostDrummerLookAndFeel.h"
#include "BinaryData.h"

namespace GhostDrummerUI
{
    GhostDrummerLookAndFeel::GhostDrummerLookAndFeel()
    {
        backplaneImage = juce::ImageCache::getFromMemory(BinaryData::Backplane_jpg,
                                                         BinaryData::Backplane_jpgSize);

        mainKnobImage = loadAndMaskWhiteBackground(BinaryData::mainknob_jpg,
                                                   BinaryData::mainknob_jpgSize);

        midiSelectKnobImage = loadAndMaskWhiteBackground(BinaryData::midiselectknob_jpg,
                                                         BinaryData::midiselectknob_jpgSize);

        ledActivityImage = loadAndMaskWhiteBackground(BinaryData::ledactivity_jpg,
                                                      BinaryData::ledactivity_jpgSize);
    }

    juce::Identifier GhostDrummerLookAndFeel::getKnobTypePropertyId()
    {
        static const juce::Identifier kPropertyId("GhostDrummerKnobType");
        return kPropertyId;
    }

    void GhostDrummerLookAndFeel::drawRotarySlider(juce::Graphics &g,
                                                   int x, int y, int width, int height,
                                                   float sliderPosProportional,
                                                   float rotaryStartAngle,
                                                   float rotaryEndAngle,
                                                   juce::Slider &slider)
    {
        const auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat();
        const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle) + LayoutConstants::kTwelveOClockOffsetRad;

        const auto typeProperty = slider.getProperties().getWithDefault(
            getKnobTypePropertyId(),
            static_cast<int>(KnobType::MainParameter));

        const auto knobType = static_cast<KnobType>(static_cast<int>(typeProperty));
        const auto &knobImage = (knobType == KnobType::MidiChannelSelector)
                                    ? midiSelectKnobImage
                                    : mainKnobImage;

        drawRotatedCenteredImage(g, knobImage, bounds, angle);
    }

    void GhostDrummerLookAndFeel::drawToggleButton(juce::Graphics &g,
                                                   juce::ToggleButton &button,
                                                   bool /*shouldDrawButtonAsHighlighted*/,
                                                   bool /*shouldDrawButtonAsDown*/)
    {
        if (!button.getToggleState() || !ledActivityImage.isValid())
            return;

        const auto bounds = button.getLocalBounds().toFloat();
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImageWithin(ledActivityImage,
                          juce::roundToInt(bounds.getX()),
                          juce::roundToInt(bounds.getY()),
                          juce::roundToInt(bounds.getWidth()),
                          juce::roundToInt(bounds.getHeight()),
                          juce::RectanglePlacement::centred);
    }

    void GhostDrummerLookAndFeel::drawBackplane(juce::Graphics &g,
                                                const juce::Rectangle<int> &bounds) const
    {
        if (!backplaneImage.isValid())
            return;

        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImage(backplaneImage, bounds.toFloat(), juce::RectanglePlacement::stretchToFit);
    }

    void GhostDrummerLookAndFeel::drawStereoLevelMeter(juce::Graphics &g,
                                                       const juce::Rectangle<float> &bounds,
                                                       float levelLeftLinear,
                                                       float levelRightLinear) const
    {
        const float levels[LayoutConstants::kMeterChannelCount] = {levelLeftLinear, levelRightLinear};
        const float totalWidth = bounds.getWidth();
        const float channelGap = totalWidth * LayoutConstants::kMeterChannelGapRatio;
        const float channelWidth = (totalWidth - channelGap) / static_cast<float>(LayoutConstants::kMeterChannelCount);

        const float totalHeight = bounds.getHeight();
        const float segmentSlotHeight = totalHeight / static_cast<float>(LayoutConstants::kMeterSegmentsPerChannel);
        const float segmentHeight = segmentSlotHeight * (1.0f - LayoutConstants::kMeterSegmentGapRatio);

        for (int channel = 0; channel < LayoutConstants::kMeterChannelCount; ++channel)
        {
            const float dbValue = juce::Decibels::gainToDecibels(levels[channel], LayoutConstants::kMeterMinDb);
            const float normalizedLevel = juce::jmap(dbValue,
                                                     LayoutConstants::kMeterMinDb,
                                                     LayoutConstants::kMeterMaxDb,
                                                     0.0f,
                                                     1.0f);

            const float channelX = bounds.getX() + static_cast<float>(channel) * (channelWidth + channelGap);

            for (int segment = 0; segment < LayoutConstants::kMeterSegmentsPerChannel; ++segment)
            {
                const float segmentRatio = static_cast<float>(segment + 1) / static_cast<float>(LayoutConstants::kMeterSegmentsPerChannel);

                juce::Colour segmentColor(LayoutConstants::kMeterGreenHex);
                if (segmentRatio >= LayoutConstants::kMeterRedThresholdRatio)
                    segmentColor = juce::Colour(LayoutConstants::kMeterRedHex);
                else if (segmentRatio >= LayoutConstants::kMeterAmberThresholdRatio)
                    segmentColor = juce::Colour(LayoutConstants::kMeterAmberHex);

                const bool isLit = (normalizedLevel >= segmentRatio);
                g.setColour(isLit ? segmentColor : segmentColor.withAlpha(LayoutConstants::kMeterUnlitAlpha));

                const float segmentY = bounds.getBottom() - static_cast<float>(segment + 1) * segmentSlotHeight;
                g.fillRoundedRectangle(channelX,
                                       segmentY,
                                       channelWidth,
                                       segmentHeight,
                                       LayoutConstants::kMeterSegmentCornerRadius);
            }
        }
    }

    void GhostDrummerLookAndFeel::drawDigitalReadout(juce::Graphics &g,
                                                     const juce::Rectangle<float> &bounds,
                                                     const juce::String &text) const
    {
        g.setColour(juce::Colour(LayoutConstants::kDisplayTextColorHex));
        g.setFont(juce::FontOptions(bounds.getHeight() * LayoutConstants::kDisplayFontHeightRatio,
                                    juce::Font::bold));
        g.drawFittedText(text, bounds.toNearestInt(), juce::Justification::centred, 1);
    }

    void GhostDrummerLookAndFeel::drawStatusPanel(juce::Graphics &g,
                                                  const juce::Rectangle<float> &bounds,
                                                  const StatusDisplayState &state) const
    {
        const auto innerArea = bounds.reduced(bounds.getWidth() * LayoutConstants::kStatusPaddingXRatio,
                                              bounds.getHeight() * LayoutConstants::kStatusPaddingYRatio);

        const float rowHeight = innerArea.getHeight() * LayoutConstants::kStatusRowHeightRatio;
        const auto topRow = innerArea.withHeight(rowHeight);
        const auto bottomRow = innerArea.withTop(innerArea.getBottom() - rowHeight);

        const float innerW = innerArea.getWidth();
        const float innerX = innerArea.getX();

        const auto makeColumn = [innerX, innerW](const juce::Rectangle<float> &row,
                                                 float xRatio,
                                                 float wRatio) -> juce::Rectangle<int>
        {
            return juce::Rectangle<float>(innerX + innerW * xRatio,
                                          row.getY(),
                                          innerW * wRatio,
                                          row.getHeight())
                .toNearestInt();
        };

        const juce::Colour amberColor(LayoutConstants::kDisplayTextColorHex);
        g.setColour(amberColor);
        g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(),
                                    rowHeight * LayoutConstants::kStatusFontHeightRatio,
                                    juce::Font::bold));

        // Top row: HOST | SYNC | 92 BPM | 4/4 | SHUFFLE
        g.drawFittedText(state.hostLabel,
                         makeColumn(topRow, LayoutConstants::kColLabelXRatio, LayoutConstants::kColLabelWidthRatio),
                         juce::Justification::centredLeft, 1);

        g.drawFittedText(state.syncState,
                         makeColumn(topRow, LayoutConstants::kColSyncBarXRatio, LayoutConstants::kColSyncBarWidthRatio),
                         juce::Justification::centredLeft, 1);

        const auto bpmText = juce::String(juce::roundToInt(state.bpm)) + " BPM";
        g.drawFittedText(bpmText,
                         makeColumn(topRow, LayoutConstants::kColBpmBeatsXRatio, LayoutConstants::kColBpmBeatsWidthRatio),
                         juce::Justification::centredLeft, 1);

        const auto timeSigText = juce::String(state.timeSigNumerator) + "/" + juce::String(state.timeSigDenominator);
        g.drawFittedText(timeSigText, makeColumn(topRow, LayoutConstants::kColTimeSigXRatio, LayoutConstants::kColTimeSigWidthRatio),
                         juce::Justification::centred, 1);
        g.drawFittedText(state.grooveLabel,
                         makeColumn(topRow, LayoutConstants::kColRightStateXRatio, LayoutConstants::kColRightStateWidthRatio),
                         juce::Justification::centredRight, 1);
        // Bottom row: BAR | 07/08 | ● ○ ○ ○ | LISTENING
        g.drawFittedText(state.barLabel,
                         makeColumn(bottomRow, LayoutConstants::kColLabelXRatio, LayoutConstants::kColLabelWidthRatio),
                         juce::Justification::centredLeft, 1);
        const auto barText = juce::String(state.currentBar).paddedLeft('0', LayoutConstants::kBarNumberMinDigits) + "/" + juce::String(state.totalBars).paddedLeft('0', LayoutConstants::kBarNumberMinDigits);
        g.drawFittedText(barText,
                         makeColumn(bottomRow, LayoutConstants::kColSyncBarXRatio, LayoutConstants::kColSyncBarWidthRatio),
                         juce::Justification::centredLeft, 1);
        const auto beatArea = juce::Rectangle(innerX + innerW * LayoutConstants::kColBpmBeatsXRatio,
                                              bottomRow.getY(),
                                              innerW * LayoutConstants::kColBpmBeatsWidthRatio,
                                              bottomRow.getHeight());
        drawBeatIndicators(g, beatArea, state.activeBeatIndex, state.beatsPerBar);
        g.drawFittedText(state.engineState,
                         makeColumn(bottomRow, LayoutConstants::kColRightStateXRatio, LayoutConstants::kColRightStateWidthRatio),
                         juce::Justification::centredRight, 1);
    }
    void GhostDrummerLookAndFeel::drawBeatIndicators(juce::Graphics &g,
                                                     const juce::Rectangle &area,
                                                     int activeBeatIndex,
                                                     int totalBeats) const
    {
        if (totalBeats <= 0)
            return;
        const float radius = area.getHeight() * LayoutConstants::kBeatDotRadiusRatio;
        const float diameter = radius * 2.0f;
        const float spacing = diameter + (area.getHeight() * LayoutConstants::kBeatDotSpacingRatio * 10.0f);
        const float centerY = area.getCentreY();
        const juce::Colour amberColor(LayoutConstants::kDisplayTextColorHex);
        const juce::Colour glowColor(LayoutConstants::kDisplayGlowColorHex);
        for (int beat = 0; beat < totalBeats; ++beat)
        {
            const float centerX = area.getX() + radius + static_cast(beat) * spacing;
            const bool isActive = (beat == activeBeatIndex);
            if (isActive)
            {
                g.setColour(glowColor);
                g.fillEllipse(centerX - radius * 1.45f, centerY - radius * 1.45f, diameter * 1.45f, diameter * 1.45f);
                g.setColour(amberColor);
                g.fillEllipse(centerX - radius, centerY - radius, diameter, diameter);
            }
            else
            {
                g.setColour(amberColor.withAlpha(LayoutConstants::kBeatDotDimAlpha));
                g.drawEllipse(centerX - radius,
                              centerY - radius,
                              diameter,
                              diameter,
                              LayoutConstants::kBeatDotOutlineThickness);
            }
        }
    }
    juce::Image GhostDrummerLookAndFeel::loadAndMaskWhiteBackground(const void *data, int dataSize)
    {
        auto source = juce::ImageFileFormat::loadFrom(data, static_cast<size_t>(dataSize));
        if (!source.isValid())
            return {};
        juce::Image argbImage(juce::Image::ARGB, source.getWidth(), source.getHeight(), true);
        juce::Image::BitmapData srcData(source, juce::Image::BitmapData::readOnly);
        juce::Image::BitmapData dstData(argbImage, juce::Image::BitmapData::writeOnly);
        for (int y = 0; y < source.getHeight(); ++y)
        {
            for (int x = 0; x < source.getWidth(); ++x)
            {
                const auto pixel = srcData.getPixelColour(x, y);
                const bool isBackground = (pixel.getFloatRed() >= LayoutConstants::kWhiteKeyThreshold && pixel.getFloatGreen() >= LayoutConstants::kWhiteKeyThreshold && pixel.getFloatBlue() >= LayoutConstants::kWhiteKeyThreshold);
                dstData.setPixelColour(x, y, isBackground ? juce::Colours::transparentBlack : pixel);
            }
        }
        return argbImage;
    }
    void GhostDrummerLookAndFeel::drawRotatedCenteredImage(juce::Graphics &g,
                                                           const juce::Image &image,
                                                           const juce::Rectangle &targetBounds,
                                                           float angleRad) const
    {
        if (!image.isValid())
            return;
        const float diameter = juce::jmin(targetBounds.getWidth(), targetBounds.getHeight());
        const float scale = diameter / static_cast(image.getWidth());
        const auto imageCenter = juce::Point(static_cast(image.getWidth()) * 0.5f,
                                             static_cast(image.getHeight()) * 0.5f);
        const auto targetCenter = targetBounds.getCentre();
        const auto transform = juce::AffineTransform::translation(-imageCenter.x, -imageCenter.y)
                                   .scaled(scale)
                                   .rotated(angleRad)
                                   .translated(targetCenter.x, targetCenter.y);
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImageTransformed(image, transform, false);
    }
} // namespace GhostDrummerUI
