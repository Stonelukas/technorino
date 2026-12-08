---
title: "Forward-port Technorino settings tab onto chatterino7 migration branch"
description: "Restore the dedicated Technorino settings surface on the upstream-based migration branch and re-home still-missing Technorino-only controls"
status: pending
priority: P1
effort: 2-6h
branch: migration/chatterino7-forward-port
tags: [migration, settings, technorino, ui]
created: 2026-03-26
---

# Forward-port Technorino settings tab onto chatterino7 migration branch

## Overview

Restore the missing Technorino-specific settings page on the upstream-based migration branch. This plan follows the first-pass migration checkpoint and focuses on reintroducing the dedicated settings UI surface rather than broad runtime behavior changes.

## Why this plan exists

The first-pass migration restored several high-value runtime features, but the migration branch still lacks the dedicated Technorino settings tab. That makes the port feel incomplete and also hides remaining Technorino-only toggles behind scattered settings or removes them entirely.

## Desired End State

A migration-branch build where:
- a Technorino settings tab/page exists again,
- the goal is full old-page parity where controls still map to real supported behavior,
- obsolete or dead controls are not blindly reintroduced,
- settings placement is coherent with the upstream UI structure,
- current upstream UX remains the default when old Technorino presentation conflicts without a clear value win.

## Scope

### In scope
- locate the old Technorino settings page implementation
- compare old controls against current migration behavior
- port the page shell and target full old-page parity where feasible
- wire missing settings required to restore the old page meaningfully
- document any controls intentionally omitted because upstream superseded them or they no longer map to real supported behavior

### Out of scope
- large usercard/API features
- unrelated provider migrations
- speculative settings that do not back real supported behavior

## Implementation approach

1. Read old `TechnorinoPage` implementation and dependencies.
2. Audit which controls are still unique, already upstream, or now obsolete.
3. Aim for full old-page parity where feasible rather than a minimal subset.
4. When old Technorino presentation conflicts with current upstream UX, prefer upstream unless the Technorino behavior is clearly higher value.
5. Build after each coherent group.
6. Finish with a targeted manual smoke test for the changed feature group.
7. Record any settings intentionally not revived.

## Likely files
- `src/widgets/settingspages/TechnorinoPage.cpp`
- `src/widgets/settingspages/TechnorinoPage.hpp`
- `src/widgets/settingspages/SettingsDialog.cpp`
- `src/widgets/settingspages/GeneralPage.cpp`
- `src/singletons/Settings.hpp`
- supporting helper files only if required

## Risks
- settings page may reference features not yet ported
- reintroducing dead toggles would create misleading UI
- upstream settings navigation/layout may have drifted

## Success criteria
- migration branch builds successfully
- Technorino settings page is visible in settings UI
- the page reaches full old-page parity where feasible
- every revived control maps to real behavior or clearly documented deferred work

## Verification
- build succeeds on the migration branch
- open settings dialog and confirm Technorino page presence
- verify each visible control persists and affects supported behavior where applicable
- run a targeted manual smoke test for the restored settings page behavior
- capture omissions/deferred items in the plan notes
