#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace GhostDrummerParams
{
    namespace Id
    {
        inline constexpr const char *kMidiChannelIn = "midiChannelIn";
        inline constexpr const char *kMidiChannelOut = "midiChannelOut";
        inline constexpr const char *kGenre = "genre";
        inline constexpr const char *kHuman = "human";
        inline constexpr const char *kIntensity = "intensity";
        inline constexpr const char *kFillsComplexity = "fillsComplexity";
        inline constexpr const char *kFillsInterval = "fillsInterval";
    } // namespace Id

    namespace Range
    {
        inline constexpr int kMidiChannelMin = 1;
        inline constexpr int kMidiChannelMax = 16;
        inline constexpr int kMidiChannelDefault = 1;

        inline constexpr int kHumanMin = 0;
        inline constexpr int kHumanMax = 100;
        inline constexpr int kHumanDefault = 50;

        inline constexpr int kDefaultChoiceIndex = 0;
        inline constexpr int kNormalIntensityIndex = 3;
        inline constexpr int kNormalComplexityIndex = 1;
    } // namespace Range

    inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;

        layout.add(std::make_unique<juce::AudioParameterInt>(
            juce::ParameterID{Id::kMidiChannelIn, 1},
            "MIDI Channel IN",
            Range::kMidiChannelMin,
            Range::kMidiChannelMax,
            Range::kMidiChannelDefault));

        layout.add(std::make_unique<juce::AudioParameterInt>(
            juce::ParameterID{Id::kMidiChannelOut, 1},
            "MIDI Channel OUT",
            Range::kMidiChannelMin,
            Range::kMidiChannelMax,
            Range::kMidiChannelDefault));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{Id::kGenre, 1},
            "Genre",
            juce::StringArray{"Blues", "Blues Rock", "Songwriting", "Jazz"},
            Range::kDefaultChoiceIndex));

        layout.add(std::make_unique<juce::AudioParameterInt>(
            juce::ParameterID{Id::kHuman, 1},
            "Human",
            Range::kHumanMin,
            Range::kHumanMax,
            Range::kHumanDefault));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{Id::kIntensity, 1},
            "Intensity",
            juce::StringArray{"Auto", "Relaxed", "Calm", "Normal", "Driven", "Intense"},
            Range::kNormalIntensityIndex));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{Id::kFillsComplexity, 1},
            "Fills/Breaks Complexity",
            juce::StringArray{"Easy", "Normal", "Tricky", "BlowUp"},
            Range::kNormalComplexityIndex));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{Id::kFillsInterval, 1},
            "Fills/Break Interval",
            juce::StringArray{"Rare", "More Frequent", "Often", "Very Lively"},
            Range::kDefaultChoiceIndex));

        return layout;
    }
} // namespace GhostDrummerParams
