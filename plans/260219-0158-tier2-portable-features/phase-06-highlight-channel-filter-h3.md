---
title: "Phase 6: Highlight Channel Select/Exclude (H3)"
status: pending
priority: P2
effort: 5h
---

# Phase 6: Highlight Channel Filter (H3)

**Context:** [Parent plan](plan.md) | [Messaging research](research/researcher-msg-mod-highlight.md)

## Overview

Add per-highlight-rule channel include/exclude lists. Each `HighlightPhrase` gains `isGlobal`, `channels`, and `excludedChannels` fields. The controller filters highlights by channel. The model adds two new columns with buttons. The UI adds per-row channel selector dialogs.

## Key Insights

- Source: `/tmp/chatterino7/src/controllers/highlights/`
- New serialization keys: `"global"` (bool), `"channels"` (array), `"excluded_channels"` (array)
- Backward compat: existing rules have no `"global"` key → default to `true` (fire everywhere) on deserialization
- `HighlightModel` currently uses `rapidjson` for serialize/deserialize — new fields follow same pattern
- `HighlightController` filter is in `checkHighlights()` — adds channel name matching after existing pattern/badge checks
- Channel selection UI: a simple dialog with a `QListWidget` showing current channels (from `getApp()->getTwitchAbstractServer()`) with checkboxes — can likely reuse or adapt existing channel list widgets

## Requirements

- `HighlightPhrase`: 3 new fields (`isGlobal_`, `channels_`, `excludedChannels_`), 3 accessors, updated constructor(s), updated serialize/deserialize
- `HighlightController`: channel filter logic in `checkHighlights()` (and any other highlight-check paths)
- `HighlightModel`: 2 new columns ("Channels", "Excluded"), serialize/deserialize updated
- `HighlightingPage`: 2 new per-row buttons opening channel list dialogs
- New dialog (or reuse): `ChannelFilterDialog` for selecting include/exclude channel lists

## Architecture

### Files to modify
- `src/controllers/highlights/HighlightPhrase.hpp` — 3 new fields, accessors, constructor params
- `src/controllers/highlights/HighlightPhrase.cpp` — constructor + serialize/deserialize (rapidjson)
- `src/controllers/highlights/HighlightController.cpp` — channel filter in `checkHighlights()`
- `src/controllers/highlights/HighlightModel.hpp` — 2 new column enum values
- `src/controllers/highlights/HighlightModel.cpp` — serialize/deserialize new cols + display text

### New files (if needed)
- `src/widgets/dialogs/ChannelFilterDialog.hpp` / `.cpp` — channel list selector (check if reusable widget exists first)

### Files to modify (UI)
- `src/widgets/settingspages/HighlightingPage.cpp` — add 2 column buttons per row

## Related Code Files

- `src/controllers/highlights/HighlightPhrase.hpp` / `.cpp`
- `src/controllers/highlights/HighlightController.hpp` / `.cpp`
- `src/controllers/highlights/HighlightModel.hpp` / `.cpp`
- `src/widgets/settingspages/HighlightingPage.cpp`
- `src/widgets/settingspages/HighlightingPage.hpp`

## Implementation Steps

1. **HighlightPhrase.hpp** — add fields and accessors:
   ```cpp
   bool isGlobalHighlight() const;
   const std::vector<std::string> &getChannels() const;
   const std::vector<std::string> &getExcludedChannels() const;
   private:
   bool isGlobal_{true};
   std::vector<std::string> channels_;
   std::vector<std::string> excludedChannels_;
   ```
   Update existing constructor signatures to accept the 3 new params (with defaults).

2. **HighlightPhrase.cpp** — implement accessors; update serialize to write `"global"`, `"channels"`, `"excluded_channels"`; update deserialize to read them (default `isGlobal = true` when key absent for backward compat).

3. **HighlightController.cpp** — in `checkHighlights()`, after existing pattern match succeeds, add:
   ```cpp
   const auto &channels = highlight.getChannels();
   const auto &excluded = highlight.getExcludedChannels();
   bool inChannel = highlight.isGlobalHighlight() ||
       std::any_of(channels.begin(), channels.end(),
           [&channelName](const auto &ch){ return ch == channelName.toStdString(); });
   bool isExcluded = std::any_of(excluded.begin(), excluded.end(),
       [&channelName](const auto &ch){ return ch == channelName.toStdString(); });
   if (!inChannel || isExcluded) continue;
   ```
   Apply same logic in all highlight-check paths (search for all loops over highlight phrases).

4. **HighlightModel** — add 2 new column enum values (e.g., `SelectChannels`, `ExcludeChannels`). In `getRowFromItem()` and `getItemFromRow()`, serialize/deserialize new fields. Display text: "All" when global/empty, or comma-joined channel list.

5. **HighlightingPage.cpp** — for the highlight phrase table, add 2 button columns:
   - "Select Channels" button: opens `ChannelFilterDialog` with include mode
   - "Exclude Channels" button: opens `ChannelFilterDialog` with exclude mode
   - On dialog accept: update the phrase's channel lists and save

6. **ChannelFilterDialog** (new or adapted):
   - List of known joined channels with checkboxes
   - Accept/cancel buttons
   - Returns `std::vector<std::string>` of selected channel names
   - Check `src/widgets/dialogs/` for any existing channel-list widget to adapt

7. Compile and run highlight tests. Verify existing rules still fire in all channels (backward compat).

## Todo

- [ ] Add 3 fields + accessors to HighlightPhrase.hpp
- [ ] Update HighlightPhrase.cpp serialize/deserialize (backward compat default)
- [ ] Add channel filter logic to HighlightController.cpp (all check paths)
- [ ] Add 2 columns to HighlightModel
- [ ] Check for reusable channel list widget before creating new dialog
- [ ] Create/adapt ChannelFilterDialog
- [ ] Add 2 button columns to HighlightingPage.cpp
- [ ] Run existing highlight tests
- [ ] Compile check

## Success Criteria

- Existing highlight rules with no channel fields continue to fire in all channels
- A rule with `channels: ["mychannel"]` fires only in that channel
- A rule with `excludedChannels: ["noisychannel"]` fires everywhere except that channel
- Channel columns display "All" when no filter set
- Settings persist across restarts (serialized in user settings file)

## Risk Assessment

- **High**: Serialization change — must test with an existing settings file to confirm no data loss or crash on load
- **Medium**: Multiple highlight-check code paths in HighlightController — must find all of them (grep for highlight phrase iteration loops)
- **Medium**: HighlightModel column count change may affect existing table layout — verify no hardcoded column indices elsewhere

## Unresolved Questions

- Can `SelectChannelDialog` (or similar) in `src/widgets/dialogs/` be reused, or is a new dialog required?
- Are there multiple highlight check paths in HighlightController (e.g., one for user highlights, one for badge highlights) that each need the channel filter?

## Next Steps

After done: all Tier 2 features complete. Update `plan.md` statuses, update `docs/development-roadmap.md` and `docs/project-changelog.md`.
