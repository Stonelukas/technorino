---
title: "Phase 2: Search Engine Selection (L5)"
status: pending
priority: P2
effort: 2h
---

# Phase 2: Search Engine Selection + Context Menu (L5)

**Context:** [Parent plan](plan.md) | [UI/Search research](research/researcher-ui-search-tab.md)

## Overview

Add a configurable search engine to the chat context menu. When text is selected in ChannelView and search is enabled, a "Search with X" action appears. Supports custom URL, name, incognito mode.

## Key Insights

- Source: `/tmp/leafyrino/src/` and `/tmp/chatterino7/src/`
- Context menu addition is conditional on `!this->selection_.isEmpty() && searchEnabled`
- `supportsIncognitoLinks()` is a helper that already exists in technorino — verify before calling
- `openLinkIncognito(url)` — confirm this helper exists in `src/util/LinkOpener.cpp` or similar
- GeneralPage dropdown: presets (Google `https://www.google.com/search?q=`, Bing, DDG, Qwant, etc.) + custom entry

## Requirements

- 4 new settings: `searchEnabled`, `searchEngineUrl`, `searchEngineName`, `searchIncognito`
- ChannelView context menu: conditional "Search [with X] [in private mode]" action
- GeneralPage settings UI: enable checkbox, engine dropdown with presets + custom, name field, incognito checkbox

## Architecture

Files to modify:
- `src/singletons/Settings.hpp` — 4 settings under `/misc/`
- `src/widgets/helper/ChannelView.cpp` — add to context menu builder (~around existing selection actions)
- `src/widgets/settingspages/GeneralPage.cpp` — add settings section

## Related Code Files

- `src/widgets/helper/ChannelView.cpp` (~line 2726 in leafyrino reference)
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/GeneralPage.cpp`
- `src/util/LinkOpener.cpp` (or equivalent — verify `openLinkIncognito` + `supportsIncognitoLinks`)

## Implementation Steps

1. Add to `Settings.hpp`:
   ```cpp
   BoolSetting searchEnabled = {"/misc/searchEnabled", false};
   QStringSetting searchEngineUrl = {"/misc/searchEngineUrl", ""};
   QStringSetting searchEngineName = {"/misc/searchEngineName", ""};
   BoolSetting searchIncognito = {"/misc/searchIncognito", false};
   ```

2. In `ChannelView.cpp`, locate the right-click context menu builder. After any existing selection-based actions, add:
   ```cpp
   if (!this->selection_.isEmpty() && getSettings()->searchEnabled.getValue())
   {
       QString searchURL = getSettings()->searchEngineUrl.getValue();
       QString searchName = getSettings()->searchEngineName.getValue();
       if (!searchURL.isEmpty())
       {
           QString actionText = searchName.isEmpty()
               ? "&Search"
               : "&Search with " + searchName;
           if (getSettings()->searchIncognito && supportsIncognitoLinks())
               actionText += " in private mode";
           menu->addAction(actionText, [this, searchURL] {
               QString encoded = QUrl::toPercentEncoding(
                   this->getSelectedText().trimmed());
               QString url = searchURL + encoded;
               if (getSettings()->searchIncognito && supportsIncognitoLinks())
                   openLinkIncognito(url);
               else
                   QDesktopServices::openUrl(QUrl(url));
           });
       }
   }
   ```

3. In `GeneralPage.cpp`, add a "Search" section:
   - Enable checkbox bound to `searchEnabled`
   - `QComboBox` with preset engines (Google, Bing, DuckDuckGo, Qwant, custom) — on select, write URL to `searchEngineUrl`
   - `QLineEdit` for custom URL (visible when "Custom" selected)
   - `QLineEdit` for engine name (`searchEngineName`)
   - Incognito checkbox bound to `searchIncognito`

4. Compile and test: select text, right-click, verify action appears and opens browser.

## Todo

- [ ] Add 4 settings to Settings.hpp
- [ ] Verify `supportsIncognitoLinks()` and `openLinkIncognito()` exist in technorino
- [ ] Add context menu block to ChannelView.cpp
- [ ] Add settings UI to GeneralPage.cpp
- [ ] Compile check

## Success Criteria

- No action shown when search disabled or no text selected
- Action label reflects custom name and incognito mode
- Clicking action opens correct search URL in browser (or incognito)

## Risk Assessment

- **Low**: Self-contained context menu addition; well-documented in leafyrino
- **Medium**: `supportsIncognitoLinks()` / `openLinkIncognito()` may differ in technorino — verify signatures before use

## Next Steps

After done: proceed to Phase 3 (L11 — send wait timer). Both touch `Settings.hpp` so do sequentially.
