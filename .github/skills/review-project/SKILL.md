---
name: review-project
description: Review the full project and synchronize documentation after approval.
---

# review-project

Establish the exact revision and working tree. Apply review and sec-review across the full tree. Compare the README, roadmap, design, artwork, licences and tests with executable behaviour. Record which host observations are missing.

Present proposed documentation corrections for explicit approval before editing those files. Verify approved edits and links. Write the full review to one root document YYYY-MM-DD_review-project-results.md using the local date and standard knowledge metadata. Preserve unrelated work. Provide the same report in chat with reviewed and changed paths, unresolved questions and final status. Never commit or push.

Report findings first, ordered by P0 destructive or release blocking, P1 high impact, P2 material reliability issue, P3 minor. Give file and line, evidence, impact and correction. State explicitly if none were found. Include assumptions, trust boundaries, checks run, missing coverage, residual risks and conclusion. Never expose secrets.
