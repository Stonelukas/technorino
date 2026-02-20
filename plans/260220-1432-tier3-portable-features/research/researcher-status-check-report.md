# Tier 3 Feature Status Check Report
_Date: 2026-02-20 | Branch: feat/ipc-name-tab-sync_

## Already Implemented (Skip)

| Feature | Evidence |
|---------|----------|
| **L22** `/prediction`, `/poll` | Registered in `CommandController.cpp:559-566`; `Prediction.cpp`, `Poll.cpp` builtins exist |
| **L17** Markdown in User Notes | `EditUserNotesDialog.cpp` uses `MarkdownLabel.hpp`; has bold/heading/italic toolbar |
| **L20** Emoji Viewer Categories | `EmotePopup.cpp:175-218` groups emojis by category with section title headers — different approach than tab-based, but functionally present |
| **L21** `/monitor`, `/restrict` | Already done in Tier 2 commit |

## Truly Missing

| Feature | Status | Effort |
|---------|--------|--------|
| **L10** Custom Tab Colors | No color field in `NotebookTab.hpp` | Medium |
| **F1+F2** Rainbow + Default Color | No rainbow settings found in codebase | High |
| **L1** Folhinha Badges | No `src/providers/folhinha/` directory | Medium |
| **L2** Homies Badges (triple-source) | No `src/providers/homies/` directory | Medium |
| **H1** Homies Emotes | No homies emote provider | Medium |
| **F3** Full rate limit bypass | `useBotLimitsMessage` exists but not full `ignoreMaxMessageRateLimit` | Trivial |
| **D3** Configurable rate limit delays | Hardcoded `100ms`/`1100ms` in `TwitchIrcServer.cpp:804` | Low |

## Key Architectural Findings

### Badge Provider Pattern
- Base class: `util/BadgeRegistry.hpp` — `getBadge()`, `assignBadgeToUser()`, `registerBadge()`
- Concrete: override `idForBadge()` + `createBadge()`
- Registration: `Application.cpp` constructor + getter
- Usage: `MessageBuilder::appendXxxBadges()` called at line ~1803

### Tab Color Persistence
- `WindowManager.cpp:655` serializes `customTitle` → can add `tabColor` alongside it
- `SplitContainer.cpp:827-829` restores customTitle → same pattern for color

### Rate Limiting (TwitchIrcServer.cpp:792-840)
- `prepareToSend()` uses `100ms`/`1100ms` hardcoded for high/low delay
- Uses `useBotLimitsMessage` bool for max-count bypass (set maxMessageCount=7499)
- D3: replace hardcoded values with `IntSetting`s
- F3: add `ignoreMaxMessageRateLimit` bool that also bypasses the count check

### Helix API (already has)
- `updateUserChatColor()` — for F1/F2 rainbow feature
- `createPoll/endPoll` + `createPrediction/endPrediction` — already wired

### EmotePopup Structure
- Uses chatterino `Notebook` (tabbed) with "Subs", "Channel", "Global", "Emojis" tabs
- Emoji tab = single `ChannelView` with category title messages + emoji rows
- L20 "tabs per category" would require restructuring this tab into a sub-notebook

## Unresolved Questions
- None
