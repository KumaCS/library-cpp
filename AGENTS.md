# Project Notes

- `coverage.md` is for local checking only. Do not stage, commit, or push it.
- When a Library Checker problem sufficiently verifies a feature, do not add a separate UNIT verification for the same feature.
- Do not use AOJ problems for verification by default. Prefer Library Checker; otherwise use another suitable judge or assertion-based UNIT verification.
- Stage only code and its directly associated files under `docs/` and `verify/`. Do not stage `AGENTS.md`, `coverage.md`, files under `notes/`, or note-like Markdown files.
