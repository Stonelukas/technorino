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
- its entries reflect real supported behavior on the migration branch,
- obsolete controls are not blindly reintroduced,
- settings placement is coherent with the upstream UI structure.

## Scope

### In scope
- locate the old Technorino settings page implementation
- compare old controls against current migration behavior
- port the page shell and still-relevant controls
- wire missing settings if they are low-risk and directly required by the page
- document any controls intentionally omitted because upstream superseded them

### Out of scope
- large usercard/API features
- unrelated provider migrations
- speculative settings that do not back real supported behavior

## Implementation approach

1. Read old `TechnorinoPage` implementation and dependencies.
2. Audit which controls are still unique, already upstream, or now obsolete.
3. Port the page incrementally with the smallest useful subset first.
4. Build after each coherent group.
5. Record any settings intentionally not revived.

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
- every revived control maps to real behavior or clearly documented deferred work

## Verification
- open settings dialog and confirm Technorino page presence
- verify each visible control persists and affects supported behavior where applicable
- capture omissions/deferred items in the plan notes
