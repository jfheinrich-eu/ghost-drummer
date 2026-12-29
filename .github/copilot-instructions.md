# GhostDrummer engineering instructions

Write English identifiers, comments, commits, issues and documentation. Distinguish observed behaviour, proposed design and untested assumptions. Keep links relative. Use the existing editor and parameter files as references during planning.

## Scope

Target a stereo VST3 audio effect with MIDI output for Cubase and Kushview Element. Preserve dry audio and keep clock selection separate from channel filtering. Document missing timing, discontinuities, bypass and note cleanup. Never claim host support without a reproducible run.

## Engineering

- Use original work. Preserve copyright, SPDX and licence notices. Avoid importing external implementations or personal paths.
- Inspect existing conventions first. Ask before adding dependencies, changing architecture or shared style. Keep core operation offline.
- Define ownership and bounded resource use. Keep allocation, locks, I/O, logging, GUI calls and model inference out of audio callbacks.
- Validate host state, MIDI, files and model data before use. Reject malformed input without corrupting active state.
- Keep untrusted PR code away from write tokens and secrets. Pin actions by full SHA and minimize job permissions.

## Delivery

Follow CONTRIBUTING.md. Check staged and unstaged changes, untracked files, affected links and relevant tests. Report exact evidence and omissions. For commits use the commit skill, including file selection, approval of full messages and sign-off. Never bypass hooks or change Git history, staging, remote state or releases without corresponding authorization.
