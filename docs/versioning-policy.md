# Versioning and Compatibility Policy

> **Linux-only fork notice:** This repository and its releases target Linux only. For the original Windows Notepad++ application, visit [notepad-plus-plus.org](https://notepad-plus-plus.org/).

Last updated: 2026-02-15

## Current release phase

This repository is in post-GA stable release status.

- Repository lifecycle state: **promoted from incubator** (effective `v0.10.0-rc.4`), with GA completed at `v1.0.0`.
- Recommended version range: `1.x.y`
- Stable tag format: `v<major>.<minor>.<patch>`
- Pre-release tag format: `v<major>.<minor>.<patch>-<channel>.<n>`
  - Example: `v1.3.0-beta.1`
- Maintenance respin suffixes are allowed for late RC fixes when needed:
  - Example: `v0.9.9-rc.3a` (historical pre-GA example)

## Current release direction

- Historical pre-GA trains remain documented in release notes under `docs/releases/`.
- GA release: `v1.0.0`.
- Latest stable release: `v1.2.0`.
- Active stream progression:
  - Stream A closed in `v1.1.0`.
  - Stream B closed in `v1.2.0`.
  - Stream C is next (`v1.3.x` target).

## Version increment rules

- Patch (`x.y.Z`): bug fixes and non-breaking maintenance.
- Minor (`x.Y.z`): additive features and meaningful behaviour improvements.
- Major (`X.y.z`): reserved for explicit compatibility resets after 1.0.
- Pre-release channels:
  - `alpha`: early internal milestones (currently closed out).
  - `beta`: broader validation milestone before release candidates.
  - `rc`: release candidate stabilization before final.
- TODO-section cadence rule:
  - when a planned TODO section is completed, publish a tagged prerelease and corresponding checklist/release notes update before starting the next section.

## Compatibility stance

- Behavioural compatibility with Linux MVP target is preferred.
- Breaking user-facing behaviour should not be introduced casually.
- Where breaking changes are necessary, document rationale and migration notes.

## Deprecation policy

- Prefer additive change over removal.
- Mark deprecated behaviour clearly in docs.
- Keep deprecated behaviour for a reasonable transition period unless there is
  a security or correctness reason for immediate removal.

## Related docs

- Compatibility target: `docs/compatibility-target.md`
- Plugin strategy: `docs/plugin-strategy.md`
- Decisions index: `docs/decisions.md`
