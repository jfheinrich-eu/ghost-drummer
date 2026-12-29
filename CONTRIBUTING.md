# Contributing to GhostDrummer

Start with the [roadmap](docs/roadmap.md). Describe the playing situation, observable outcome and failure case. Discuss architecture, dependencies and shared style changes before editing. The design phase excludes plug-in implementation.

## Changes

- Write repository content in English. Use original work and preserve notices. Document provenance and redistribution terms for assets.
- Keep each change focused. Avoid private paths, credentials, recordings, host projects and generated binaries.
- Inspect both staged and unstaged diffs. Run `git diff --check` and `git diff --cached --check`. Check relative links, image rendering and affected workflow paths.
- Use Conventional Commits 1.0.0 with a lowercase type and an imperative English subject without a trailing period. Example: `docs(concept): Define transport fallback`.
- For incompatible changes use both `!` and a `BREAKING CHANGE: ...` footer. Sign off each commit with `git commit -s` only if you can certify the [Developer Certificate of Origin](https://developercertificate.org/). Check the public identity first.

## Review

Target main through a pull request. Include evidence and omitted checks. Mark incomplete work as draft. Keep feedback specific and respectful. Report sensitive defects [privately](SECURITY.md).

For host results include the exact revision, OS, host and instrument versions, sample rate, buffer, transport and routing. A screenshot demonstrates layout only. A passing build alone cannot establish musical timing.
