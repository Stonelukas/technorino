---
title: "Forward-port Technorino usercard enhancements onto chatterino7 migration branch"
description: "Restore the missing usercard and UserInfoPopup enhancements from Technorino on top of the upstream-based migration branch"
status: pending
priority: P1
effort: 4-12h
branch: migration/chatterino7-forward-port
tags: [migration, usercard, userinfopopup, helix, ui]
created: 2026-03-26
---

# Forward-port Technorino usercard enhancements onto chatterino7 migration branch

## Overview

Restore the larger usercard enhancement group that remains missing after the first-pass migration checkpoint. This work is expected to center on `UserInfoPopup` and associated data-fetch paths.

## Why this plan exists

The migration branch still lacks one of the biggest visible Technorino deltas: the enhanced usercard experience. Treating this as its own plan avoids mixing popup/API/layout work into unrelated feature slices.

## Target feature group

Initial expected scope from the old migration matrix:
- banned reason
- user bio
- user color
- extended sub info
- chatter count
- last live date
- related `UserInfoPopup` polish and Technorino-specific workflow enhancements

## Desired End State

A migration-branch build where the usercard regains the most important Technorino enhancements without regressing upstream `UserInfoPopup` behavior.

## Implementation approach

1. Diff old vs migration `UserInfoPopup` implementation.
2. Separate data acquisition changes from UI rendering changes.
3. Port backend/API additions first.
4. Port usercard layout/rendering second.
5. Build and verify after each slice.
6. Record any expensive or obsolete pieces as explicit follow-ups instead of silently dropping them.

## Likely files
- `src/widgets/dialogs/UserInfoPopup.cpp`
- `src/widgets/dialogs/UserInfoPopup.hpp`
- `src/providers/IvrApi.*` or equivalent
- `src/providers/twitch/api/Helix.*`
- `src/singletons/Settings.hpp`
- small helper/UI files as required

## Risks
- upstream `UserInfoPopup` layout may have diverged substantially
- data fields may now come from different APIs than in old Technorino
- easy to create partial UI with stale or empty values if backend wiring is incomplete

## Success criteria
- migration branch builds successfully
- usercard opens without regressions
- restored fields render correctly for representative user states
- deferred subfeatures are explicitly documented

## Verification
- open usercard for regular user, broadcaster/mod, banned user, and subscriber where possible
- check layout stability with missing/empty optional fields
- verify restored values come from live data paths rather than placeholders
