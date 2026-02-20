---
title: "Tier 1 Portable Features Port"
description: "Port 7 high-value, low-effort features from Forserino, Dankerino, Leafyrino, Homies forks"
status: complete
priority: P1
effort: 8h
branch: feat/ipc-name-tab-sync
tags: [usercard, completion, moderation, porting, c++]
created: 2026-02-19
---

# Tier 1 Portable Features Port

Porting 7 feature groups from fork code into technorino. All use existing APIs and patterns.

## Research
- [Forserino/Dankerino research](research/researcher-forserino-dankerino-report.md)
- [Leafyrino/Homies research](research/researcher-leafyrino-homies-report.md)

## Source Repos (cloned to /tmp)
- `/tmp/Forserino` — F4, F6, F7, F8
- `/tmp/dankerino` — D1
- `/tmp/leafyrino` — L3, L4, L8, L12
- `/tmp/chatterino7` — H2, H4

## Phases

| # | Phase | Features | Files | Status |
|---|-------|----------|-------|--------|
| 1 | [IVR + Helix API Extensions](phase-01-ivr-helix-api-extensions.md) | F4, F6, F7 (partial), F8, L3, L4 | IvrApi.hpp, Helix.hpp/cpp | `[x]` complete |
| 2 | [UserInfoPopup Enhancements](phase-02-usercard-enhancements.md) | F4, F6, F7, F8, L3, L4, L8, H4 | UserInfoPopup.hpp/cpp | `[x]` complete |
| 3 | [Settings + Settings Pages](phase-03-settings-and-pages.md) | F4, F6, D1, H2 | Settings.hpp, ForserinoPage/TechnorinoPage | `[x]` complete |
| 4 | [ChannelView: Logs + Mod Mode](phase-04-channelview-logs-modmode.md) | L12, H4 | ChannelView.hpp/cpp, MessageElement.hpp/cpp | `[x]` complete |
| 5 | [Tab Completion](phase-05-tab-completion.md) | D1, H2 | Helpers.hpp/cpp, EmoteSource.cpp, SplitInput.cpp | `[x]` complete |

## Dependencies
- Phase 1 → Phase 2 (UserInfoPopup uses new IVR fields)
- Phase 3 → Phase 5 (EmoteSource guards need settings)
- Phase 4 is independent (no deps)
- Phase 2 depends on Phase 4 for H4 (`setModerationModeUsercard`)

## Key Risk
- **F7**: `HelixColor` struct and `getUserColor()` method must be added to Helix API (not in technorino yet)
- **H4**: `ModeratorUsercard` flag needs a free bit — use `(1LL << 38)`, max currently is 37
- **L6** (blocked user placeholder): Not found in leafyrino, deprioritized from Tier 1

## Build Command
```bash
cmake --build build --parallel $(nproc)
```

## Validation Log

### Session 1 — 2026-02-19
**Trigger:** Initial plan validation before implementation begins
**Questions asked:** 4

#### Questions & Answers

1. **[Architecture]** Phase 3 says 'check if Technorino/Forserino settings page exists' before deciding where to add the 5 new settings. If no custom page exists, where should they go?
   - Options: Create new TechnorinoPage | Add to GeneralPage | Follow whatever exists
   - **Answer:** User confirmed — a TechnorinoPage already exists
   - **Custom input:** "there is already a technorino settings page."
   - **Rationale:** Phase 3 implementation should add all 5 settings to the existing TechnorinoPage, not GeneralPage and not create a new file.

2. **[Assumptions]** Phase 2 notes that F4/F6 label visibility (showBannedReason, showUserBio) is decided at constructor time, so toggling the setting requires a restart. How should this work?
   - Options: Accept restart-required | Connect to valueChanged signal | Always create + use setVisible()
   - **Answer:** Accept restart-required
   - **Rationale:** Constructor-time creation is simpler and consistent with Qt patterns. Add "Requires restart" note in settings UI tooltip.

3. **[Scope]** Phase 5 (H2) mentions 'also guard global BTTV/FFZ/7TV emote blocks'. Should the per-provider toggles affect global emotes too?
   - Options: Yes — guard both channel AND global emotes | Channel emotes only for now
   - **Answer:** Yes — guard both channel AND global emotes
   - **Rationale:** Phase 5 implementation must guard global emote loading blocks in EmoteSource.cpp in addition to channel emotes.

4. **[Architecture]** Phase 4 (L12) hardcodes https://tv.supa.sh/logs as the log viewer URL. Should this be configurable?
   - Options: Hardcode supa.sh for now | Add a setting for custom URL
   - **Answer:** Hardcode supa.sh for now
   - **Rationale:** No added scope to Phase 3/4. Can revisit if users request alternative log viewer support.

#### Confirmed Decisions
- Settings page: Use existing TechnorinoPage — confirmed it exists
- F4/F6 hot-reload: Restart-required accepted — add tooltip note
- H2 emote scope: Guard global AND channel emotes in EmoteSource.cpp
- L12 URL: Hardcoded `https://tv.supa.sh/logs` — no setting needed

#### Action Items
- [x] Phase 3: Skip "check if page exists" step — confirmed, add directly to TechnorinoPage
- [x] Phase 3: Add tooltip "Requires restart" to showBannedReason/showUserBio checkboxes
- [x] Phase 5: Guard global BTTV/FFZ/7TV emote blocks in addition to channel emotes

#### Impact on Phases
- Phase 3: Add to existing TechnorinoPage. Add "Requires restart" tooltip for F4/F6 checkboxes.
- Phase 5: Must guard global emote loading in EmoteSource.cpp — be explicit when reading the file.
