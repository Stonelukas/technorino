---
title: "Rebase / Forward-Port Technorino onto current Chatterino7"
description: "Plan a controlled migration from current technorino onto latest SevenTV/chatterino7 while preserving technorino-only features"
status: in_progress
priority: P1
effort: 2-5d
branch: migration/chatterino7-forward-port
tags: [migration, upstream-sync, chatterino7, technorino]
created: 2026-03-25
---

# Rebase / Forward-Port Technorino onto current Chatterino7

## Overview

Move technorino from its current older Chatterino7-derived base onto current `SevenTV/chatterino7` while preserving technorino additions. This first-pass port has now landed the core migration baseline (IPC/sidebar flow, pinned chat, bridge impersonation, per-channel highlights, and Homies), while larger remaining feature groups such as the Technorino settings tab and usercard enhancements are being split into dedicated follow-up plans.

## Current State Analysis

This repository identifies itself as a Chatterino7-based feature fork and explicitly lists technorino-only additions in `README.md`. The current working branch is `feat/ipc-name-tab-sync` and sits on top of `2547techno/technorino`, not directly on latest SevenTV.

### Key Discoveries
- Base relationship is indirect: README states technorino is based on Chatterino7 and currently on branch `feat/ipc-name-tab-sync` (`README.md:13`).
- Current local branch is only 13 commits ahead of `upstream/technorino`, so most technorino work is already captured in that fork branch.
- Divergence from current `seventv/chatterino7` is substantial: `git rev-list --left-right --count seventv/chatterino7...feat/ipc-name-tab-sync` returned `129 273`.
- Raw code delta vs current SevenTV is large: `git diff --shortstat seventv/chatterino7..feat/ipc-name-tab-sync` returned `389 files changed, 21362 insertions, 6393 deletions`.
- High-conflict areas include core UI/container and provider files already touched by technorino: `src/widgets/splits/*`, `src/widgets/helper/NotebookTab*`, `src/widgets/Window*`, `src/providers/twitch/*`, `src/providers/kick/*`, `src/singletons/Settings*`.
- Working tree is currently noisy (tracked edits + many untracked files), so migration work should occur in a clean worktree or fresh branch.

## Desired End State

A branch based on current `SevenTV/chatterino7` that:
- builds successfully,
- reaches a minimal viable migration first,
- preserves the highest-value technorino runtime features in the first pass,
- leaves lower-priority restorations as explicit follow-ups,
- has a documented mapping from old technorino feature groups to new upstream-based commits.

## What We're NOT Doing

- Not forcing a literal one-shot `git rebase` if it creates excessive conflict churn.
- Not preserving documentation/plans/history files exactly as-is when they do not affect runtime behavior.
- Not blindly porting patches that upstream already implemented differently.
- Not solving every future Tier 3/Tier 4 idea in this migration.

## Implementation Approach

Use a controlled forward-port as the primary strategy:
1. Create a clean worktree from latest `seventv/chatterino7`.
2. Inventory technorino-only feature groups and map them to source commits/files.
3. Re-apply only the minimal viable migration set first, using cherry-pick where clean and manual porting where upstream changed too much.
4. Build and smoke-test after each group.
5. Port documentation alongside runtime migration where it materially helps execution, but do not let docs block runtime progress.
6. Review leftover diffs to catch missing behavior, obsolete patches, and explicit follow-ups.

A direct rebase is not the default path.

## Phases

| Phase | Description | Status | Effort |
|-------|-------------|--------|--------|
| 01 | [Prepare clean migration workspace](./phase-01-prepare-workspace.md) | completed | 30m |
| 02 | [Inventory technorino-only changes](./phase-02-inventory-feature-groups.md) | completed | 2-4h |
| 03 | [Port onto latest SevenTV base](./phase-03-port-feature-groups.md) | in_progress | 1-3d |
| 04 | [Verify behavior and close gaps](./phase-04-verify-and-triage.md) | in_progress | 4-8h |

## Success Criteria

### Automated Verification
- [ ] Fresh migration branch created from current `seventv/chatterino7`
- [ ] Project config/build generation succeeds on the migration branch
- [ ] App builds successfully after each major feature group port
- [ ] Final branch diff vs original technorino is reviewed for omissions

### Manual Verification
- [ ] IPC tab selection behavior still works
- [ ] Pinned chat toast flow still works
- [ ] Minimal viable migrated feature set works on the new base
- [ ] Sidebar status is explicitly classified as either migrated or deferred follow-up
- [ ] No obvious regressions in notebook/split/channel flows

## Testing Strategy

### Incremental Verification
- Build after each feature group or dependency cluster
- Smoke-test the feature area immediately after porting it
- Prefer isolating failures to the smallest recently-ported group

### Final Verification
- Compare old technorino feature checklist against migrated branch
- Review unresolved conflicts or dropped patches explicitly
- Capture follow-up tasks for anything intentionally deferred

## References

- Repository overview: `README.md`
- Existing technorino feature aggregation commits: `e2853a060`, `856f0b1f8`, `361e1eec4`, `e0aa9c980`, `849697807`, `02ae481a2`, `03c586847`, `08dde2366`
- Existing feature inventory: `PORTABLE_FEATURES.md`

## Workspace Status

- Safety branch created: `technorino-safety-20260325` → `6ff8a96d8`
- Clean migration worktree created: `/home/stonelukas/Dev/technorino-ch7-migration`
- Migration branch created from latest fetched SevenTV branch: `migration/chatterino7-forward-port` → `f6e3395be`

## Validation Log

### Session 1 — 2026-03-25
**Trigger:** Initial migration-plan validation before implementation
**Questions asked:** 6

#### Questions & Answers

1. **[Strategy] Which migration strategy should be the default?**
   - **Answer:** Controlled forward-port from latest SevenTV/chatterino7
   - **Impact:** Forward-port is the primary path. Rebase is not the default delivery strategy.

2. **[Scope] For the first migrated branch, what scope should be mandatory?**
   - **Answer:** Minimal viable migration first, then restore remaining features in follow-ups
   - **Impact:** The first branch should optimize for a stable upstream-based baseline, not full feature parity.

3. **[Scope] Should integrated sidebar behavior be required in the first migrated branch?**
   - **Answer:** No, sidebar can be follow-up after base migration stabilizes
   - **Impact:** Sidebar is explicitly allowed to slip to a later phase if core migration lands cleanly first.

4. **[History] What matters more for this migration?**
   - **Answer:** Prefer clean new migration commits over preserving history
   - **Impact:** Commit structure can be reorganized into smaller forward-port units.

5. **[Docs] When should docs/plans be ported?**
   - **Answer:** Alongside runtime migration
   - **Impact:** Docs stay in scope during migration, but runtime stability remains the gating concern.

6. **[Notes] Non-negotiable or droppable features?**
   - **Answer:** No additional notes provided
   - **Impact:** No extra must-keep or must-drop constraints beyond the structured answers above.

#### Confirmed Decisions
- Use controlled forward-port from latest `seventv/chatterino7`
- Target a minimal viable migration first
- Allow sidebar to defer into follow-up work if needed
- Prefer clean new migration commits over preserving old history
- Keep docs/plans in scope alongside runtime migration
