# TODO - notepad-plus-plus-linux

> **Linux-only fork notice:** This repository and its releases target Linux only. For the original Windows Notepad++ application, visit [notepad-plus-plus.org](https://notepad-plus-plus.org/).

This file now tracks GA closeout and post-GA execution.

Previous plan snapshots:
- `docs/todo-archive-pre-ga-2026-02-14.md`
- `docs/todo-archive-beta-1-2.md`
- `docs/todo-archive-phases-0-8.md`

## GA closeout (`v1.0.0`)

- [x] Close all open `P0` entries in `docs/ga-blockers.md`.
- [x] Record `v1.0.0` continuity-gate veto with compensating controls (`docs/ga-gate-exception-2026-02-14.md`).
- [x] Verify required Linux lanes are green on the selected GA candidate commit.
- [ ] Keep continuity log updates running as operational monitoring (`docs/ga-ci-continuity-log-2026-02.md`).
- [ ] Triage new community issues daily and route confirmed GA-impacting defects into `docs/ga-blockers.md`.
- [x] Finalize `docs/releases/v1.0.0.md` migration guidance and known limitations.
- [x] Complete `docs/releases/v1.0.0-checklist.md` and cut `v1.0.0`.

## Post-GA operating cadence

- [ ] Keep `master` as the stable release line after `v1.0.0`.
- [ ] Continue feature delivery on `ga-dev-weekN` branches and merge in controlled batches.
- [ ] At the end of each completed section below, cut a tagged prerelease and publish notes/checklist updates.
- [ ] On every release, update release notes/checklist plus `README.md`, `TODO.md`, and `docs/roadmap.md` in the same release train.

## Post-GA roadmap streams

### Stream A - Editor UX and workflows (`v1.1.x` target)

- [x] Add dockable panels layout presets (coding, writing, debugging).
- [x] Add keyboard shortcut profile presets (Notepad++, VS Code-like, custom export/import).
- [x] Add advanced search/replace workflows (saved searches, result groups, scope history).
- [x] Add session templates for common project shapes.
- [x] Add configurable status bar widgets (encoding, EOL, language, diagnostics count).
- [x] Add project/file browser sidebar (open/rename/create/move/delete, drag-drop, filter).
- [x] Add Git integration baseline (status, diff, stage/unstage, blame, discard hunk).
- [x] Prepare and publish `v1.1.0` release notes/checklist (`docs/releases/v1.1.0.md`, `docs/releases/v1.1.0-checklist.md`).

### Stream B - Language intelligence and formatting (`v1.2.x` target)

- [x] Add formatter timeout/retry policy with visible per-language status.
- [x] Add per-project language overrides and formatter settings file support.
- [x] Add richer code actions UI with preview before apply.
- [x] Add inline diagnostics quick-fix affordances.
- [x] Expand built-in language defaults for Python, C/C++, JavaScript/TypeScript, JSON, YAML, and Markdown.
- [ ] Add snippet engine baseline with tab stops and variable expansion.
- [ ] Add LSP snippet completion insertion compatibility.
- [ ] Add code folding baseline (manual fold, indent fold, syntax-region fold where available).
- [ ] Add debugging baseline via DAP (breakpoints, run/stop, step, variable/watch panes).

### Stream C - Linux integration and distribution (`v1.3.x` target)

- [ ] Add signed package publication workflow for `.deb`, `.rpm`, and `.pkg.tar.zst`.
- [ ] Add distro-specific install docs for Arch derivatives, Ubuntu LTS, Fedora stable, and openSUSE Tumbleweed.
- [ ] Add auto-update channel controls (stable/candidate/nightly) in Preferences.
- [ ] Add better portal-first behavior for Flatpak/Snap environments.
- [ ] Add file-association repair tool in-app for broken desktop integration.

### Stream D - Reliability, observability, and scale (`v1.4.x` target)

- [ ] Add startup/crash telemetry export bundle (local-only, user-triggered).
- [ ] Add large-file editing guardrails and progressive feature degradation for huge inputs.
- [ ] Add long-run soak tests in CI for memory/leak/regression detection.
- [ ] Add configuration schema versioning and forward/backward migration tests.
- [ ] Add deterministic extension-host recovery tests (crash/restart/replay scenarios).
- [ ] Add richer extension IPC/runtime model for long-running plugins and lower-latency commands.
