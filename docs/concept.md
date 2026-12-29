---
title: "GhostDrummer — Musical concept"
aliases: ["GhostDrummer Musical concept"]
project: GhostDrummer
created-by: jfheinrich-eu
created-at: "2026-12-28T22:28:00+01:00"
updated: "2026-12-29T05:26:30+01:00"
version: "0.1.1"
status: draft
tags: [ghost-drummer, vst3, midi, design]
sources:
  - "../assets/Backplane-with-demo-text.jpg"
  - "../src/GhostDrummerParameters.h"
  - "https://steinbergmedia.github.io/vst3_doc/vstinterfaces/structSteinberg_1_1Vst_1_1ProcessContext.html"
  - "https://midi.org/about-midi-part-3midi-messages"
  - "https://kushview.net/element/"
  - "https://magenta.tensorflow.org/groovae"
github-managed: true
github-repository: jfheinrich-eu/ghost-drummer
---

# GhostDrummer — Musical concept

## The playing experience

A guitarist starts a quiet shuffle at 92 BPM. The drummer keeps a dependable pulse, plays lightly under sparse chords and adds weight as the strumming builds. A held chord leaves space. A short pickup into the next phrase can invite a fill. The player can suppress that fill without reaching for the mouse.

The product goal is an offline VST3 effect with stereo input, transparent stereo output, optional MIDI control and a separate stream of generated MIDI notes. An external instrument supplies the sound. No bundled sample library, chord transcription, network service or audio recording is needed for the first version.

**Design status.** The GUI artwork and [parameter template](../src/GhostDrummerParameters.h) are evidence of design intent. The behaviour, example numbers and internal boundaries below are proposals. Host behaviour and timing budgets require the [roadmap experiments](roadmap.md).

## Signal paths and host assumptions

```mermaid
flowchart LR
    A[Stereo input] --> B[Dry stereo output]
    A --> C[Onsets and energy]
    H[Host transport] --> T[Musical clock]
    M[MIDI controls] --> P[Phrase planner]
    C --> P
    T --> P
    P --> S[Block scheduler]
    T --> S
    S --> D[MIDI drum notes]
    D --> G[External drum instrument]
```

| Target | Proposed session | First uncertainty to resolve |
| --- | --- | --- |
| Cubase | Insert on a monitored stereo audio track. Select the effect's event output on an instrument track with Groove Agent. Monitor both paths once. | Does this Cubase edition expose the event output and process the live insert during recording and playback? |
| Kushview Element | Split the input into analysis and guitar processing. Connect the event output to the instrument. Mix instrument audio and the guitar once. | Which transport fields reach the plug-in, and can the installed kit load in this host? |

Place analysis before delay or reverb where possible. Echoes can look like additional strokes. A distorted input may obscure changes in pick strength. Keep the drum return out of the analysis path. If the instrument is unavailable, monitor outgoing events separately and report kit integration as untested.

The [VST3 process context](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/structSteinberg_1_1Vst_1_1ProcessContext.html) exposes optional timing fields. [Element](https://kushview.net/element/) describes flexible routing and clock sync. Neither establishes that the complete setup works in a specific installation.

## Who owns the beat?

Choose one clock source at a time. Audio accents do not move a host-owned downbeat.

| Source | Timing authority | Behaviour when uncertain |
| --- | --- | --- |
| Host Sync, first target | Valid transport, tempo, quarter-note position, meter and bar anchor | Show missing sync and suspend generation until a valid origin is known |
| Internal, later | User tempo, meter and explicit start or tap | Remain stopped until armed. Do not start on host failure |
| External via host | Host interprets incoming clock and transport | Verify actual conversion and configure meter separately |
| Audio Follow, research | Beat hypotheses from recent onsets | Expose confidence, permit tap correction and fall silent on sustained loss |

[MIDI timing clock](https://midi.org/about-midi-part-3midi-messages) is a system real-time message independent of channel. Clock pulses alone cannot identify the meter or the first beat of a phrase. The input channel filters performance controls. Direct clock delivery to a VST3 instance remains unverified.

### Transport contract

- Inspect field validity, finite positive tempo, valid meter and sample rate on every block. A missing position differs from position zero. Accept a valid negative project position during preroll.
- For a meter of N/D, a regular bar spans N × 4/D quarter notes. Locate events relative to the reported bar origin. Use the actual meter for grouping. A 6/8 bar may feel like two dotted beats.
- For a constant tempo segment, a distance of q quarter notes corresponds to q × 60 × sample rate / BPM samples. At 48 kHz and 120 BPM one quarter spans 24,000 samples. Use the musical origin to avoid cumulative rounding drift.
- Emit each event once in the half-open interval from block start to block end. A note exactly at the end belongs to the next block. Split on known changes. Measure errors where a host supplies only block-level tempo.
- On stop, seek, loop wrap, meter change or loss of sync, invalidate the old plan and release owned notes. Re-anchor before scheduling. Never replay a backlog. A continuous tempo change updates future offsets without restarting the phrase.
- Power off disables new hits. Release notes while processing is available and preserve dry audio. Test host bypass separately because a host may suspend callbacks. Never send a global reset to an unrelated instrument.

### Recovery after interrupted processing

A host can stop calling the processor before any release reaches the instrument. On a reported suspension or detected transport discontinuity, cancel pending hits and invalidate analysis results from the previous timeline. Retain the bounded list of outstanding releases in the live instance, including original channel and pitch. Do not serialize it into project state.

On the first writable block with a positive sample count, send the pending note-offs at offset zero before generating any new hit. Do this even if playback is stopped or sync is unavailable. Keep unsent releases pending when the output is full or missing. Preserve dry audio and suppress new hits until cleanup completes. Rebuild the clock from valid current transport data and resume at the next eligible beat without replaying missed events.

A suspended or destroyed instance cannot guarantee delivery. Test host cleanup separately when callbacks never resume or the route has disappeared. Keep the drum destination isolated when another producer could share a channel and pitch. Never broadcast a channel reset.

## Listening to the player

Analyse the two channels independently, then combine evidence. Simply adding left and right can cancel an out-of-phase guitar. Use short energy windows and spectral changes to find attacks. Estimate an adaptive noise floor and group nearby detections from the same stroke. Retain onset time, strength and confidence in bounded history.

Map attacks to subdivisions of the current beat. Compare straight and triplet placements over several beats, weighting clear onsets more strongly. An offbeat near two thirds of the beat supports shuffle. A sustained chord alone says little. Keep the last credible classification through ambiguity and require consistent evidence before switching at a bar boundary.

Separate **energy**, **attack density** and **placement**. A loud held note should not trigger a fast roll. A quiet run can change subdivision without forcing full velocity. Smooth Auto intensity with separate rise and fall behaviour. Compare relative dynamics against recent playing to reduce sensitivity to input gain.

### Decisions at three time scales

| Horizon | Input | Musical response |
| --- | --- | --- |
| Next schedulable hit | Recent attack strength and manual controls | Adjust a future velocity within safe limits |
| Next beat | Density, syncopation and rests | Add or remove supporting kick or hat notes |
| Next phrase | Repeated accents, cadence and accumulated intensity | Choose a related pattern, fill or break |

An unforeseen attack cannot cause a simultaneous hit in audio already delivered. Preserve dry timing. Predict repeated accents from earlier beats. Drop late embellishments rather than bunching them on the next beat.

## Playing vocabulary

Start with original, hand-authored patterns. Describe each hit by musical position, kit role, accent, duration and optional variation. Keep the pattern independent of a particular kit's note numbers. Prioritize timekeeping over decoration and avoid impossible simultaneous hand combinations.

| Genre | Timekeeping | Variation |
| --- | --- | --- |
| Blues | Shuffle or slow compound pulse | Sparse kick answers, soft snare pickups |
| Blues Rock | Strong backbeat, straight or shuffled hats | Extra kick accents and controlled openings |
| Songwriting | Restrained, predictable support | Leave space under vocals, simplify during rests |
| Jazz | Ride-led swing and foot hi-hat | Sparse comping and dynamic snare responses |

Genre constrains vocabulary. Meter constrains legal placements. A shuffle in 4/4 does not silently change the host to 12/8. An unsupported meter must be visible and must not silently play 4/4.

### Front panel contract

![Front panel and example status strip](../assets/Backplane-with-demo-text.jpg)

The [original design](../assets/GUI-Design.jpg) and extended backplane describe one instrument. Preserve the existing seven identifiers and choice order while evaluating the template. Defaults below reflect the reference source, pending listening tests.

| Control and identifier | Values in order | Initial value | Proposed effect |
| --- | --- | --- | --- |
| MIDI CH IN · `midiChannelIn` | 1–16 | 1 | Filter control notes and CCs |
| MIDI CH OUT · `midiChannelOut` | 1–16 | 1 | Route generated kit notes independently |
| Genre · `genre` | Blues, Blues Rock, Songwriting, Jazz | Blues | Select vocabulary at the next safe boundary |
| Intensity · `intensity` | Auto, Relaxed, Calm, Normal, Driven, Intense | Normal | Set playing density and dynamics |
| Human · `human` | 0–100% | 50% | Scale timing and velocity variation together |
| Fills / Breaks Complexity · `fillsComplexity` | Easy, Normal, Tricky, BlowUp | Normal | Limit rhythmic and orchestral detail |
| Fills / Breaks Interval · `fillsInterval` | Rare, More Frequent, Often, Very Lively | Rare | Control opportunity frequency |

Relaxed keeps the pulse with minimal support. Calm adds restrained backbeats. Normal balances the kit. Driven increases propulsion. Intense adds density and stronger accents within playable limits. Auto moves through that range. Manual intensity overrides automatic level changes while placement analysis continues.

At Human 0% preserve authored accents and swing exactly. At 100% apply bounded, instrument-specific deviations. Share part of the movement across a beat to keep the kit coherent. Protect the downbeat, keep event ordering valid and prevent negative offsets into past blocks. Use a repeatable seed for tests and offline comparison.

### Fills, breaks and space

| Interval | Suggested opportunity window | Complexity | Example ceiling |
| --- | --- | --- | --- |
| Rare | 16–32 bars | Easy | One pickup or short rest |
| More Frequent | 8–16 bars | Normal | Half-bar snare and tom response |
| Often | 4–8 bars | Tricky | Syncopated or triplet movement |
| Very Lively | 2–4 bars | BlowUp | Full-bar phrase with a clear landing |

The two columns of settings are independent. Treat windows as starting hypotheses. Count from the last completed intervention and prefer credible phrase endings. Skip an opportunity when uncertain. A fill replaces conflicting pattern hits. A break deliberately removes hits and reserves a re-entry point. Avoid consecutive automatic breaks.

A short rest should leave the pulse intact. For prolonged silence, compare reduced accompaniment with a quantized pause in listening tests. Keep host time advancing while quiet. An explicit stop always wins. A footswitch request should take priority over an automatic fill and trigger only once per press. Agree on note or CC assignments before implementation.

### Worked session

At 92 BPM, 4/4, one bar lasts about 2.61 seconds. With Blues Rock, Auto and More Frequent, start on a conservative groove. During bars 1–4 collect offbeats. If they consistently fall near the triplet grid, introduce shuffled hats on the next bar. In bars 5–7 raise velocity gradually as the guitar builds. At the end of bar 8 choose a short fill only if the phrase boundary is credible. On the next downbeat return to the base pattern. An intervening seek cancels the fill.

## Status strip

The existing artwork shows HOST SYNC, 92 BPM, 4/4, SHUFFLE, BAR 07/08, four lamps and LISTENING. These are example values. The proposed meaning of 07/08 is bar seven of a local eight-bar phrase. It does not assert knowledge of a DAW arrangement.

Display unknown values as dashes. Distinguish STOPPED, WAITING FOR SYNC, LISTENING and ACTIVE. Use LISTENING for valid observation without a confident adaptation and ACTIVE for established accompaniment. Flash MIDI OUT only for emitted events. Show stereo input independently. Decide how grouped beats and meters above four fit the lamps before expanding meter support.

## MIDI, state and real-time boundaries

- Map kick, snare, closed/open/pedal hat, toms, ride and crash to the selected kit. Verify numerical note IDs and articulations with the receiver. Avoid pattern-trigger keys. Never echo incoming controls into the kit.
- Track note ownership by channel and pitch. Pair releases with the original route across channel changes. Resolve repeat hits deterministically. Reserve release capacity under overload and drop optional events first.
- Preallocate bounded audio analysis, event and history storage. Keep allocation, locks, disk access, logging, GUI calls and model inference off the processing thread. Send compact snapshots to the editor. Closing it must leave playback unchanged.
- Validate versioned state and finite parameter bounds before replacing a live configuration. Persist controls, mapping and reproducibility settings. On reload cancel planned hits and clear captured audio and stale transport history. Preserve outstanding releases from the live instance until cleanup.
- Candidate tools are C++20, JUCE, CMake and Visual Studio on Windows x64. Assess licences, compiler compatibility and host needs before approval. No dependency or architecture is selected by this document.

## Where machine learning may help

Start with deterministic DSP and rules. Compare a local model only on a defined weakness, such as ranking fills at phrase endings. [GrooVAE](https://magenta.tensorflow.org/groovae) provides research context. It does not establish a product latency budget or grant permission to redistribute arbitrary training data.

Use consented, licensed material with provenance. Separate performers and songs across training and evaluation. Compare blind preferences, false fills during rests, response time and missed deadlines against the same rule-based baseline. Keep raw playing local and transient by default.

A worker may suggest a ranked variation for a specific future phrase. Check revision, deadline, confidence and legal kit constraints. Ignore late, stale or invalid results. The scheduler retains timing authority. Consider an inference runtime only after measuring benefit, CPU and licence cost. Ship the baseline independently if the model adds no reliable value.

## Decisions still open

1. Confirm editions, versions, device drivers and the exact Groove Agent kit for both test rigs.
2. Agree on the initial meter set, phrase length controls and extended lamp behaviour.
3. Choose silence handling, manual fill and break mappings, and whether Internal timing belongs in the first public version.
4. Establish measurable latency, load and musical acceptance thresholds on representative equipment before claiming live readiness.
