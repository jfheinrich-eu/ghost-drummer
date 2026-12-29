---
name: sec-review
description: Assess GhostDrummer trust boundaries and security risks without edits.
---

# sec-review

Review local changes or the requested range read-only. Review the project when clean. Inventory host input, state, files, automation, dependency sources and enabled network access.

Check size and range validation, non-finite values, unbounded work, memory safety and state rollback. Trace PR-controlled data to privileged jobs, artifacts, logs and tokens. Separate dependency advisories from project defects. Give a safe failure scenario and applicable CWE. Follow SECURITY.md for sensitive details.

Report findings first, ordered by P0 destructive or release blocking, P1 high impact, P2 material reliability issue, P3 minor. Give file and line, evidence, impact and correction. State explicitly if none were found. Include assumptions, trust boundaries, checks run, missing coverage, residual risks and conclusion. Never expose secrets.
