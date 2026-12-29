---
name: commit
description: Prepare and create individually approved atomic Conventional Commits.
---

# commit

1. Inspect status, branch, staged and unstaged diffs, renames, deletions and hooks. Record which hunks are already staged. Stop on conflicts.
2. Enumerate every file from git ls-files --others --exclude-standard individually. Ask for a selection of individual files, all or none. Exclude unselected files.
3. Assign each selected path to exactly one coherent purpose. Ask for a manual split or a single explicit assignment when concerns overlap. Never include unstaged hunks from a partially staged path by accident.
4. Present each group separately with exact paths and the entire message. Use Conventional Commits 1.0.0, imperative English, no final period, optional scope, and both ! and a BREAKING CHANGE footer for incompatible changes. Obtain the actual Signed-off-by identity from Git configuration. Never invent it.
5. Obtain explicit approval of each group and message. Offer revision or skipping on rejection. If staging conflicts with the plan, pause for instructions. Recheck the diff and sign-off before each commit. Use git commit -s with exactly one sign-off. Never bypass hooks.
6. Verify each resulting hash, paths and full message. Recheck remaining staged and unstaged work. Never discard, amend, rebase, stash, reset, clean or push without separate authorization.
