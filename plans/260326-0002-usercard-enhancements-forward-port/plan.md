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

Restore the larger usercard enhancement group that remains missing after the first-pass migration checkpoint. This is the next execution target and is expected to center on `UserInfoPopup` and associated data-fetch paths.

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

A migration-branch build where the usercard regains the full old Technorino enhancement set where feasible, without regressing upstream `UserInfoPopup` behavior. When old Technorino behavior conflicts with current upstream UX, prefer upstream unless the Technorino behavior is clearly higher value.

## Implementation approach

1. Diff old vs migration `UserInfoPopup` implementation.
2. Enumerate the full old Technorino usercard enhancement set and map each item to data/API/UI dependencies.
3. Separate data acquisition changes from UI rendering changes.
4. Port the full enhancement set in one coherent pass where feasible, using smaller internal checkpoints only to keep the build green.
5. When old behavior conflicts with current upstream UX, keep the upstream behavior by default unless the Technorino interaction is clearly better.
6. Finish with a targeted manual smoke test for the changed feature group.
7. Record any genuinely infeasible or obsolete pieces as explicit follow-ups instead of silently dropping them.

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
- the targeted old Technorino enhancement set is restored where feasible
- any deferred subfeatures are explicitly documented

## Verification
- build succeeds on the migration branch
- open usercard for regular user, broadcaster/mod, banned user, and subscriber where possible
- check layout stability with missing/empty optional fields
- verify restored values come from live data paths rather than placeholders
- run a targeted manual smoke test covering the restored usercard-specific interactions and fields
