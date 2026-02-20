# Phase 3: Settings + Settings Pages

**Context:** [Plan](plan.md) | [Research F/D](research/researcher-forserino-dankerino-report.md) | [Research L/H](research/researcher-leafyrino-homies-report.md)

## Overview
- **Priority:** P2 — can be done in parallel with Phase 1
- **Status:** complete
- **Features:** F4 (`showBannedReason`), F6 (`showUserBio`), D1 (`lowercaseUsernames`), H2 (3 emote completion toggles)

## Key Insights
- All settings follow the existing `BoolSetting` pattern in `Settings.hpp`
- Technorino likely already has a custom settings page (Forserino/Dankerino patterns visible). Check if `ForserinoPage.cpp` or `TechnorinoPage.cpp` exists; if not, add to `GeneralPage.cpp`
- H2 toggles default to `true` (don't break existing behavior)
- D1 defaults to `false` (opt-in, some users prefer display names)

## Related Code Files
- `src/singletons/Settings.hpp` — add 5 BoolSettings
- `src/widgets/settingspages/GeneralPage.cpp` — add UI controls (or technorino-specific page)
- Check: `src/widgets/settingspages/` for existing Technorino/Forserino/Dankerino page

## Implementation Steps

### 1. Add to existing TechnorinoPage
<!-- Updated: Validation Session 1 - TechnorinoPage confirmed to exist -->

A `TechnorinoPage` already exists. Skip the discovery step and add directly to it.

### 2. Add settings to `Settings.hpp`

In the `// Auto-completion` section (around line 348):
```cpp
// Dankerino: D1
BoolSetting lowercaseUsernames = {
    "/behaviour/autocompletion/lowercaseUsernames", false};

// Homies: H2 - per-provider emote completion
BoolSetting enable7TVCompletion = {
    "/behaviour/autocompletion/enable7TVCompletion", true};
BoolSetting enableBTTVCompletion = {
    "/behaviour/autocompletion/enableBTTVCompletion", true};
BoolSetting enableFFZCompletion = {
    "/behaviour/autocompletion/enableFFZCompletion", true};
```

In the `// misc` section (near `showBannedReason` in Forserino, around line 820):
```cpp
// Forserino: F4
BoolSetting showBannedReason = {"/misc/showBannedReason", false};
// Forserino: F6
BoolSetting showUserBio = {"/misc/showUserBio", false};
```

### 3. Add UI controls to settings page

**Usercard section** (F4, F6):
<!-- Updated: Validation Session 1 - restart-required accepted, add tooltip note -->
```cpp
auto *usercardGroup = layout.emplace<QGroupBox>("Usercard");
SettingWidget::checkbox("Show ban reason in usercard (requires restart)",
                        s.showBannedReason, usercardGroup);
SettingWidget::checkbox("Show user bio in usercard (requires restart)",
                        s.showUserBio, usercardGroup);
```

**Completion section** (D1, H2):
```cpp
auto *completionGroup = layout.emplace<QGroupBox>("Tab Completion");
SettingWidget::checkbox("Lowercase tab-completed usernames",
                        s.lowercaseUsernames, completionGroup);
SettingWidget::checkbox("7TV emotes in completion",
                        s.enable7TVCompletion, completionGroup);
SettingWidget::checkbox("BTTV emotes in completion",
                        s.enableBTTVCompletion, completionGroup);
SettingWidget::checkbox("FFZ emotes in completion",
                        s.enableFFZCompletion, completionGroup);
```

> Use whatever `SettingWidget` pattern exists in the codebase. Check `GeneralPage.cpp` for exact API.

### 4. Verify settings page is registered
<!-- Updated: Validation Session 1 - page exists, registration should already be in place -->

TechnorinoPage is already registered. Verify the page is accessible in settings; no new registration needed unless it's missing.

## Todo List
- [x]Check for existing Technorino/custom settings page
- [x]Add `lowercaseUsernames` to `Settings.hpp`
- [x]Add `enable7TVCompletion`, `enableBTTVCompletion`, `enableFFZCompletion` to `Settings.hpp`
- [x]Add `showBannedReason`, `showUserBio` to `Settings.hpp`
- [x]Add checkbox UI for all 5 settings to settings page
- [x]Register new page in SettingsDialog if needed
- [x]Compile check

## Success Criteria
- All 5 settings persist across restart (pajlada settings system)
- Checkboxes visible and labeled correctly in settings UI
- Changing settings immediately affects behavior where applicable (completion toggles)

## Risk Assessment
- **Label creation in constructor (F4/F6):** Settings-gated labels won't hot-reload. Document this in tooltip/hover text: "Requires restart to show."
- **SettingWidget API:** Pattern may differ from `SettingWidget::checkbox(...)`. Read existing page code before writing.

## Next Steps
→ Phase 5: Tab Completion (consumes `lowercaseUsernames`, emote toggles)
