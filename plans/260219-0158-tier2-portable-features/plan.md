---
title: "Tier 2 Portable Features"
description: "Port 8 features from leafyrino/dankerino/chatterino7: search engine, mnemonic shortcuts, bridge impersonation, send wait timer, close multiple tabs, low trust commands, highlight channel filter"
status: complete
priority: P2
effort: 14h
branch: feat/ipc-name-tab-sync
tags: [portable, tier2, leafyrino, dankerino, chatterino7]
created: 2026-02-19
---

# Tier 2 Portable Features

## Already Done (from Tier 1 + pre-existing)

| ID  | Feature                        | Evidence                                         |
|-----|-------------------------------|--------------------------------------------------|
| L13 | Stream title in live messages  | `showTitleInLiveMessage` in Settings.hpp         |
| L16 | Sort tabs alphabetically       | `sortTabsAlphabeticallyAction_` in Notebook.cpp  |
| L23 | Enhanced /clip                 | Misc.cpp:208-244 supports title + `-d` duration  |
| L9  | Avatar menu: channel logs      | UserInfoPopup.cpp:562 — already present          |
| L18 | Close Multiple Visible Tabs    | NotebookTab.cpp:131-307 — fully implemented      |

## Phases

| Phase | ID(s) | Feature                            | Effort | Status  | File                                      |
|-------|-------|------------------------------------|--------|---------|-------------------------------------------|
| 1     | D2    | Bridge user impersonation          | 1h     | complete | [phase-01](phase-01-trivial-additions-d2.md) |
| 2     | L5    | Search engine selection            | 2h     | complete | [phase-02](phase-02-search-engine-l5.md) |
| 3     | L11   | Send wait timer / slow mode        | 2.5h   | complete | [phase-03](phase-03-send-wait-timer-l11.md) |
| 4     | L7    | Mnemonic button support            | 2h     | complete | [phase-04](phase-04-mnemonic-support-l7.md) |
| 5     | L21   | /monitor, /restrict commands       | 3.5h   | complete | [phase-05](phase-05-low-trust-commands-l21.md) |
| 6     | H3    | Highlight channel filter           | 5h     | complete | [phase-06](phase-06-highlight-channel-filter-h3.md) |

## Key Dependencies

- Phase 1 (D2) is standalone — good warmup.
- Phase 2 (L5) and Phase 3 (L11) both touch `Settings.hpp` and `GeneralPage.cpp` — do sequentially to avoid conflicts.
- Phase 5 (L21) requires Helix API additions before command files compile.
- Phase 6 (H3) must not break existing highlight serialization — run tests after each sub-step.

## Reference Forks

- `/tmp/leafyrino` — L5, L7, L11, L18, L21
- `/tmp/dankerino` — D2
- `/tmp/chatterino7` — H3

## Validation Log

### Session 1 — 2026-02-19
**Trigger:** Initial plan validation before implementation
**Questions asked:** 4

#### Questions & Answers

1. **[Architecture]** Phase 3 (L11 send wait timer): The `sendWaitUpdate` signal needs to be connected from SplitInput to the channel. Where should this signal live?
   - Options: Channel base class | TwitchChannel + KickChannel only | Skip Kick, Twitch-only
   - **Answer:** Channel base class (Recommended)
   - **Rationale:** SplitInput connects without any cast. Avoids fragile `dynamic_cast<TwitchChannel*>` in SplitInput and supports Kick automatically.

2. **[Architecture]** Phase 6 (H3 highlight channel filter): For the channel selection dialog, which approach do you prefer?
   - Options: Checkbox list of joined channels | Simple text input | Reduce scope (include only)
   - **Answer:** Checkbox list of joined channels (Recommended)
   - **Rationale:** Matches chatterino7's approach. Requires new `ChannelFilterDialog` widget with checkboxes. Full include + exclude both implemented.

3. **[Architecture]** Phase 1 (D2 bridge impersonation): Where should the settings UI for bridge impersonation live?
   - Options: Moderation / Ignore tab | General tab | Dedicated technorino tab
   - **Answer:** Moderation / Ignore tab (Recommended)
   - **Rationale:** Phase 01 plan must target IgnoresPage/ModerationPage instead of GeneralPage.cpp.

4. **[Risk]** Phase 5 (L21 /monitor /restrict): How to handle Helix endpoint details?
   - Options: Verify from /tmp/leafyrino during impl | Skip L21 | Use Twitch docs
   - **Answer:** Verify from /tmp/leafyrino during implementation (Recommended)
   - **Rationale:** Source is available locally. L21 stays in scope. Implementer reads leafyrino Helix.cpp before writing Helix.cpp in technorino.

#### Confirmed Decisions
- L11 signal: on `Channel` base class — no casts in SplitInput
- H3 dialog: new `ChannelFilterDialog` checkbox widget — full include + exclude scope
- D2 UI: Moderation/Ignore tab — not GeneralPage
- L21 endpoint: verify from `/tmp/leafyrino/src/providers/twitch/api/Helix.cpp` before implementing

#### Action Items
- [ ] Update phase-01 to target `IgnoresPage.cpp` / `ModerationPage.cpp` instead of `GeneralPage.cpp`
- [ ] Update phase-03 to add `sendWaitUpdate` signal to `Channel` base class (Channel.hpp / Channel.cpp)
- [ ] Update phase-05 to explicitly note: read leafyrino Helix.cpp first for endpoint path/method

#### Impact on Phases
- Phase 1: Settings UI moves from `GeneralPage.cpp` → `IgnoresPage.cpp` or `ModerationPage.cpp`
- Phase 3: `sendWaitUpdate` added to `Channel` base class (not just TwitchChannel); SplitInput connects without cast
- Phase 5: Add explicit step to read `/tmp/leafyrino/src/providers/twitch/api/Helix.cpp` before implementing HTTP calls
