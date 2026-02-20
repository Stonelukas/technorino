# UI Widgets Research Report (Tab Colors, Rate Limits, Rainbow)
_Date: 2026-02-20_

## L10: Custom Tab Colors

### NotebookTab.hpp — Current State
- Has: `customTitle_`, `tabLocation_`, `highlightState_`, `isLive_`, `isRerun_`
- Has: `QMenu menu_` with right-click handling
- Has: `paintEvent()` override + `themeChangedEvent()` override
- **Missing**: any color field

### Paint System (NotebookTab.cpp)
- `paintEvent()` at ~line 905 handles full tab drawing
- Uses theme colors from `getTheme()->tabs.*` for background/text
- Need to intercept background fill and replace with custom color when set

### Serialization (WindowManager.cpp)
```cpp
// Line 655 — save
obj.insert("title", tab->getTab()->getCustomTitle());
// Add alongside:
if (tab->getTab()->hasCustomTabColor())
    obj.insert("tabColor", tab->getTab()->getCustomTabColor().name());

// Line 938 — load
page->getTab()->setCustomTitle(tab.customTitle_);
// Add alongside:
if (!tab.customTabColor_.isNull())
    page->getTab()->setCustomTabColor(tab.customTabColor_);
```

### What to Add to NotebookTab
```cpp
// .hpp
void setCustomTabColor(const QColor &color);
void resetCustomTabColor();
bool hasCustomTabColor() const;
QColor getCustomTabColor() const;
// private:
QColor customTabColor_;  // null = not set
QAction *tabColorAction_;
```

### Right-Click Menu
In `NotebookTab.cpp` constructor, `menu_` already has rename/close actions. Add:
```cpp
// "Tab Color..." → QColorDialog::getColor() → setCustomTabColor()
// "Reset Tab Color" → resetCustomTabColor()
```

---

## F3/D3: Rate Limit Controls

### TwitchIrcServer::prepareToSend() — key lines
```cpp
// Line 800 — bool bypass for count check
if (getSettings()->useBotLimitsMessage) maxMessageCount = 7499;

// Line 804 — hardcoded delays
auto minMessageOffset = (channel->hasHighRateLimit() ? 100ms : 1100ms);

// Line 827 — count check (can bypass entirely with new setting)
if (lastMessage.size() >= maxMessageCount) { ... return false; }
```

### Settings to Add
```cpp
// F3: full bypass (ignoreMaxMessageRateLimit)
BoolSetting ignoreMaxMessageRateLimit = {"/limits/ignoreMaxMessageRateLimit", false};

// D3: configurable delays
IntSetting twitchHighRateLimitDelay = {"/limits/highRateLimitDelay", 100};   // ms
IntSetting twitchLowRateLimitDelay  = {"/limits/lowRateLimitDelay", 1100};   // ms
```

### TwitchIrcServer.cpp changes
```cpp
// Replace hardcoded delays:
auto minMessageOffset = std::chrono::milliseconds(
    channel->hasHighRateLimit()
        ? getSettings()->twitchHighRateLimitDelay.getValue()
        : getSettings()->twitchLowRateLimitDelay.getValue());

// Add before count check:
if (getSettings()->ignoreMaxMessageRateLimit) return true;
```

### Settings UI
- `src/widgets/settingspages/` — add to TwitchPage or GeneralPage
- `IntInput` for delays, `ToggleButton` for bypass

---

## F1/F2: Rainbow Username Colors

### Existing Infrastructure
- `Helix::updateUserChatColor()` — already in `Helix.hpp:1126` → call it
- `/color` command already wired → proof the API call works
- Settings: `BoolSetting`, `IntSetting`, `FloatSetting` patterns established

### TwitchIrcServer Send Flow
- `onMessageSendRequested()` at line 842 → calls `prepareToSend()` → then `sendMessage()`/`sendHelixMessage()`
- Rainbow: intercept BEFORE actual send, call `updateUserChatColor()` with next hue

### Settings Needed (~10)
```
rainbowMessages       BoolSetting  false
rainbowMethod         EnumSetting  HSL|RGB
rainbowMessagesPrime  BoolSetting  false   (use Turbo palette)
rainbowSpeed          IntSetting   1       (hue steps per message)
rainbowStartingHue    IntSetting   0
rainbowSaturation     IntSetting   100
rainbowLight          IntSetting   50
allowRainbowChannels  BoolSetting  false   (whitelist mode)
rainbowChannels       QStringSetting ""    (comma-separated)
enableDefaultColor    BoolSetting  false   (F2)
defaultColor          QStringSetting ""    (F2: color to restore)
```

### Rainbow State
- Track `currentHue_` in TwitchIrcServer as member (persists between messages)
- On each send: compute next color → call `updateUserChatColor` async → then send message
- Race condition: color update is async; send message after color update success, or fire-and-forget

### Complexity Notes
- ~300 lines in TwitchIrcServer (per Forserino source)
- HSL→Twitch named color conversion needed (Twitch only accepts named colors for non-Turbo/Prime users)
- For Prime/Turbo: any hex color accepted via `updateUserChatColor`
- Per-channel whitelist: check `channel->getName()` against `rainbowChannels` setting

---

## Unresolved Questions
- Rainbow: does technorino detect Turbo/Prime status? If not, need to either skip or always use named colors
- Tab color: should "Tab Color" action in menu open a full QColorDialog or a simplified color picker?
- Rate limit delays: should D3 be in seconds or ms in the UI? (Dankerino uses ms)
