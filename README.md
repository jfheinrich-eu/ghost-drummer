![GhostDrummer by jfheinrich-eu](assets/social-preview.png)

# GhostDrummer

GhostDrummer is a proposed VST3 effect for musicians who want a drummer to follow their playing. Feed it a live stereo signal, keep the audio on its original path and route generated MIDI notes to a drum instrument such as Groove Agent.

**Design stage** · No installable plug-in or supported build yet. The files in `src/` are editor and parameter references. The artwork shows design targets. Host compatibility is unverified.

## First session to validate

1. Set a 4/4 project to 92 BPM in Cubase or Kushview Element.
2. Route a guitar to GhostDrummer and the MIDI output to a drum kit. Monitor the guitar once.
3. Play a shuffle, then switch to straight eighths. Listen for a steady downbeat as the accompaniment adapts.
4. Stop the transport. Verify that every note ends and that the guitar remains audible.

The first prototype should establish routing and timing. Adaptive playing comes later. The proposed engine works offline and leaves sound generation to the receiving instrument.

## Design

- [Musical concept, controls and signal flow](docs/concept.md)
- [Milestones and acceptance tests](docs/roadmap.md)
- [Front panel with status display](assets/Backplane-with-demo-text.jpg)

## Participation

Read [Contributing](CONTRIBUTING.md) and [Security](SECURITY.md) before sharing reports. Use the [issue tracker](https://github.com/jfheinrich-eu/ghost-drummer/issues) for public design feedback.

GhostDrummer is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`). See [third-party notices](THIRD_PARTY_NOTICES.md).
