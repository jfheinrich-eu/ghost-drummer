---
title: "GhostDrummer — Roadmap"
aliases: ["GhostDrummer Roadmap"]
project: GhostDrummer
created-by: jfheinrich-eu
created-at: "2026-12-28T22:28:00+01:00"
updated: "2026-12-29T05:26:30+01:00"
version: "0.1.1"
status: draft
tags: [ghost-drummer, vst3, midi, roadmap]
sources:
  - "concept.md"
  - "../assets/Backplane-with-demo-text.jpg"
  - "../src/GhostDrummerParameters.h"
github-managed: true
github-repository: jfheinrich-eu/ghost-drummer
---

# GhostDrummer — Roadmap

## Scope and dependencies

This is a proposed sequence of decisions and experiments. Document version 0.1.1 tracks the plan. No software release or delivery date is implied. The [musical concept](concept.md) defines the intended behaviour. All product tests below remain pending.

| Stage | Outcome | Depends on |
| --- | --- | --- |
| M0 | Reviewable project baseline | Existing design and templates |
| M1 | Audible, synchronized reference beat in two hosts | M0 and approval to implement |
| M2 | Reliable transport and note lifecycle | M1 |
| M3 | Playable rule-based drummer | M2 |
| M4 | Adaptive response to a guitar | M3 |
| M5 | Editor, controls and reproducible sessions | M2–M4 |
| M6 | Candidate assessed on both rigs | M5 |
| R1 / R2 | Free tempo and local learning experiments | Stable M4 baseline |

Research is optional. A failure in a research branch should leave the synchronized instrument usable.

## M0 — Establish the project

- [ ] Review the existing parameter IDs, choice order, default channel and panel artwork with the musician.
- [ ] Review licence, contribution rules, code owners, protected main rules and workflow trust boundaries.
- [ ] Exercise the labeler and commit policy on a real pull request after the configuration reaches GitHub. Verify a documentation label, a signed commit, a rejection and a corrected rerun.
- [ ] Record the two target setups and access to a compatible kit. Agree on the initial 4/4 scope.
- [ ] Approve the toolchain, dependencies, plug-in identifiers and implementation scope separately.

**Exit evidence** — A reviewed design, known test environments, recorded decisions and an explicit implementation task. Leave the existing editor templates intact during this stage.

## M1 — Prove the signal path first

Use a minimal effect with stereo pass-through, optional control input and generated events. Emit a fixed kick on beats one and three and a snare on two and four. Leave humanization and analysis disabled. Begin with 120 BPM and 4/4.

| Test | Procedure | Required observation |
| --- | --- | --- |
| C1 | Insert in Cubase, arm monitoring and select the event source on an instrument track | Source visible, one note per intended beat, dry signal audible once |
| E1 | Connect the corresponding ports in Element and start its transport | Same pattern, no feedback, valid position and tempo recorded |
| K1 | Compare a MIDI monitor with the receiving kit | Correct sounds and channel, no pattern triggers |
| A1 | Compare dry input and output at unity gain inside a controlled harness | Identical samples and no added dry-path buffering |
| S1 | Stop and restart twice, then disable the effect | No hanging notes, no burst on restart, uninterrupted guitar |

Capture the actual host fields and routing for each test. If a port is missing, isolate the plug-in bus declaration, host routing and receiver separately. A MIDI monitor can establish event production while the kit test stays open. Do not invest in adaptive logic until the route is understood.

**Exit evidence** — A MIDI trace and a routing record for each host. Document any failed combination explicitly before revising scope.

## M2 — Make timing reproducible

1. Build a deterministic timeline fixture with explicit sample rate, block sizes, transport flags and expected absolute note positions.
2. Compare equal musical passages across fixed and varying block sizes. Include a zero-length block, an event at the exact end and a long run at 92 BPM.
3. Exercise stop, seek, negative preroll, non-bar-aligned loop, tempo step, ramp and meter change. Inject missing and invalid fields individually.
4. Force a channel switch during a held note, retriggers and event-capacity pressure. Confirm release on the old channel and bounded recovery.
5. Exercise power, host bypass, editor closure and state restoration independently.
6. Suspend callbacks with two notes held. Change the output channel, restore state and seek while suspended. Resume with a zero-length block, then unavailable output, then capacity for one release per block. Verify both releases exactly once on their original channels at offset zero, even while stopped. Check uninterrupted dry audio, no unrelated resets and no new hits until cleanup and valid sync. Resume on the new grid without stale events.
7. Repeat with no resumed callbacks or a disconnected destination. Record the receiver and host cleanup behaviour separately. Do not count unobservable releases as delivered.

**Exit evidence** — At 48 kHz and 120 BPM the unmodified quarter-note distance is 24,000 samples. In the constant-tempo harness require exact integer targets and at most one sample of rounding error for fractional targets. Compare absolute positions across block partitions. Require zero duplicates, invalid offsets and unreleased owned notes after cleanup. Report host capture precision separately.

## M3 — Build the musical baseline

Start with straight and shuffle Blues Rock. Add Blues, Songwriting and Jazz only after the common event vocabulary is stable. Author original patterns. Map each role against a named kit and save a repeatable reference rendition.

- [ ] Compare Relaxed through Intense at fixed gain. Check that density and orchestration change audibly without overwhelming the player.
- [ ] At Human 0% preserve the authored groove. At 50% and 100% compare repeated renders with a fixed seed. Inspect ordering, velocity and playable limb combinations.
- [ ] Exercise all 16 complexity and interval pairs on the same long phrase sequence. Record opportunity counts, actual fills, deliberate breaks and rejected opportunities.
- [ ] Test simultaneous automatic and manual requests. Check the return downbeat after every fill and cancellation on a transport jump.
- [ ] Validate control input and kit output independently on channels 1, 10 and 16. Verify that other channels cannot trigger controls.

**Exit evidence** — A reproducible event trace per style, audited kit mapping and a listening log. Complexity must not silently change the frequency control. Document audible limitations even when the event tests pass.

## M4 — Listen and adapt

Prepare rights-cleared examples with annotated attacks, dynamics, rests and feel changes. Include clean DI, distorted chords, muted strumming, long sustains, ambient noise, delay tails, one silent channel and opposite channel polarity. Keep personal sessions outside version control.

| Experiment | Comparison | Evidence to collect |
| --- | --- | --- |
| Onsets | Annotated strokes versus detections | Missed and double attacks, timing error distribution |
| Feel | Straight, shuffle, sparse and ambiguous phrases | Stable bars, false switches and bars to settle |
| Auto | Same piece at different gains and dynamic shapes | Response to relative changes, pumping and recovery |
| Silence | Short rest, sustained chord, extended pause and restart | Unwanted fills, time to reduce density, re-entry beat |
| Phrase | Regular eight bars, early ending and extra bar | Correct cadences and distracting interventions |

Agree on tolerances before scoring the held-out performances. Compare adaptive and fixed versions at matched output level in randomized order. Ask musicians where the accompaniment felt late, intrusive or helpful. Keep separate scores for timing accuracy and musical preference.

**Exit evidence** — Recorded baseline comparisons with ambiguous cases, failure examples and agreed thresholds. Low confidence must preserve stable host time. Manual intensity must remain effective.

## M5 — Complete the performance interface

Use the [extended design](../assets/Backplane-with-demo-text.jpg) and [original panel](../assets/GUI-Design.jpg). Compare template behaviour with each visible control before reusing code.

- Verify stepped selectors, numeric readouts, channel limits, Human percentage, stereo meters and actual outgoing-event activity.
- Exercise stopped, unknown timing, listening, active, muted and disconnected states. Confirm the phrase counter resets on seek. Check that example values disappear without valid data.
- Validate lamp grouping for each supported meter. Check keyboard operation, focus order, contrast, display scaling and resizing in both hosts.
- Save, reload and automate every control. Reject invalid or oversized state without partial updates. Close and reopen the editor during playback.
- Review MIDI learn, footswitch assignments and preset management as separate scope decisions.

**Exit evidence** — Screenshots for each state, a parameter round trip and matching event traces with editor open and closed. No UI operation should block audio processing.

## M6 — Assess a candidate

Proposed baseline matrix, subject to available hardware. Record unsupported configurations instead of silently omitting them.

| Dimension | Cases |
| --- | --- |
| Platform | Windows x64, exact OS, CPU, interface and driver |
| Host | Cubase and Element, exact edition, version and operating mode |
| Receiver | Event monitor plus installed Groove Agent edition and kit |
| Audio | 44.1, 48 and 96 kHz with 64, 128, 256 and 512 samples where supported |
| Musical time | 60, 92, 120 and 180 BPM, 4/4 first, compound meters only after separate validation |
| Stress | Repeated loops, automation, multiple instances, long playback, editor churn and offline render if available |

At 48 kHz a 64-sample block spans about 1.33 ms. The entire graph shares that time. Measure callback tail latency, peak load, dropouts, memory growth, event jitter and end-to-end response separately. Agree on the plug-in share of the budget on each rig. Record instrument and driver latency separately from the dry pass-through.

Before distribution verify original sources, dependency notices, corresponding source, packaging, version identifiers, clean build, validator results and recovery instructions. Review security findings and confirm the exact revision and artifact hashes. Release and installation require separate approval.

**Exit evidence** — Per-host pass/fail matrix, accepted limitations, reproducible artifact identity and a documented go/no-go decision. A passing harness cannot replace a live session.

## Optional research

### R1 — Internal clock and Audio Follow

Validate explicit start, tap tempo, count-in and stop with the internal clock first. Then test deliberate accelerations, half-time ambiguity, absent downbeats and silence. Measure phase error, acquisition time and recovery. Reject automatic switching away from valid host sync. Keep manual correction available.

### R2 — Local model evaluation

Choose one task such as ranking phrase endings. Freeze the M4 baseline and test split before training. Verify rights, performer separation, privacy and model redistribution. Compare against identical inputs and seeds. Simulate slow, stale, invalid and missing results. Retain the model only if blind listening improves, real-time limits hold and the deterministic fallback remains independently usable.

## Test record

For each run record date, revision, scenario ID, host, receiver, driver, rate, block size, tempo, meter, seed, routing, expected result, observed result and evidence. Use pass, fail, blocked or untested. Include reproduction steps and a next decision for every unresolved result. Remove personal identifiers from shared records.
