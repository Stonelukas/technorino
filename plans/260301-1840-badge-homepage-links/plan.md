---
title: "Badge Homepage Links in Context Menu (L19)"
description: "Populate homePage URLs for third-party badge providers so context menu shows Copy/Open badge link"
status: complete
priority: P3
effort: 30m
branch: feat/badge-homepage-links
tags: [badges, context-menu, ui, l19]
created: 2026-03-01
---

# Badge Homepage Links in Context Menu (L19)

## Overview

The context menu already supports "Copy badge link" / "Open badge link" via `addEmoteContextMenuItems` in `ChannelView.cpp`. However, all 5 third-party badge providers set `homePage = Url{}` (empty), so these actions never appear for non-Twitch badges.

## Current State

| Provider | File | homePage | Status |
|----------|------|----------|--------|
| Twitch | `TwitchBadges.cpp` | `version.clickURL` ✅ | Working |
| Homies | `HomiesBadges.cpp:72` | `Url{}` ❌ | Empty |
| FFZ | `FfzBadges.cpp:90` | `Url{}` ❌ | Empty |
| Chatterino | `ChatterinoBadges.cpp:71` | `Url{}` ❌ | Empty |
| BTTV | `BttvBadges.cpp:26` | `Url{}` ❌ | Empty |
| 7TV | `SeventvBadges.cpp:29` | `Url{}` ❌ | Empty |

## Desired End State

All badge providers populate `homePage` with a meaningful URL. Right-clicking any badge in chat shows "Copy badge link" and "Open badge link" actions.

## What We're NOT Doing

- Not adding new context menu code (already exists)
- Not changing badge rendering or layout
- Not adding per-badge unique URLs (only provider homepages where API doesn't provide specific URLs)

## Phases

| # | Phase | Status | Effort |
|---|-------|--------|--------|
| 1 | [Populate Badge Homepage URLs](./phase-01-populate-badge-homepages.md) | complete | 30m |

## Success Criteria

### Manual Verification
- [ ] Right-click a 7TV badge → "Copy badge link" / "Open badge link" visible
- [ ] Right-click a FFZ badge → actions visible
- [ ] Right-click a BTTV badge → actions visible
- [ ] Right-click a Chatterino badge → actions visible
- [ ] Right-click a Homies badge → actions visible
- [ ] Twitch badges still work as before
- [ ] Build compiles cleanly
