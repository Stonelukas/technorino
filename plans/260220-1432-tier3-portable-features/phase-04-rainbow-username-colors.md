# Phase 4: Rainbow Username Colors + Default Color (F1 + F2)

## Context Links
- Plan: [plan.md](plan.md)
- Research: [researcher-ui-widgets-report.md](research/researcher-ui-widgets-report.md)
- Source: PORTABLE_FEATURES.md §F1, §F2

## Overview
- **Priority**: P3 (fun, complex, niche)
- **Status**: complete
- **Description**: F1 cycles the user's Twitch chat color before each sent message via HSL steps. F2 adds a "default color" to restore after disabling rainbow. ~300 lines total.

## Key Insights
- `Helix::updateUserChatColor()` already exists at `Helix.hpp:1126` — the API call is ready
- `onMessageSendRequested()` in `TwitchIrcServer.cpp:842` is the intercept point
- Twitch color update is **async** — must call `updateUserColor` then send message in callback, or fire-and-forget (simpler, slight mismatch risk)
- Non-Turbo/Prime users: Twitch only accepts named colors (15 options) → rainbow must cycle through named colors
- Turbo/Prime users: any hex color accepted → true HSL rainbow
- `rainbowMessagesPrime` flag: if true, attempt hex colors (fails gracefully if user lacks Turbo/Prime)
- Per-channel whitelist: if `allowRainbowChannels` is false, rainbow applies to all channels; if true, only channels in `rainbowChannels` list

## Requirements

### F1: Rainbow Colors
- `BoolSetting rainbowMessages` (master toggle, default false)
- `BoolSetting rainbowMessagesPrime` — use hex colors (requires Turbo/Prime)
- `IntSetting rainbowSpeed` — hue increment per message (default 10, range 1–180)
- `IntSetting rainbowStartingHue` — initial hue (0–359)
- `IntSetting rainbowSaturation` — HSL saturation (0–100, default 100)
- `IntSetting rainbowLight` — HSL lightness (0–100, default 50)
- `BoolSetting allowRainbowChannels` — enable per-channel whitelist
- `QStringSetting rainbowChannels` — comma-separated channel names

### F2: Default Color
- `BoolSetting enableDefaultColor` — restore color when rainbow off
- `QStringSetting defaultColor` — hex or named color to restore to

## Architecture

```
Settings.hpp
  + ~10 new settings (see above)

TwitchIrcServer.hpp
  + int currentRainbowHue_  (mutable state, 0–359)

TwitchIrcServer.cpp :: onMessageSendRequested()
  + Before send: if rainbowMessages enabled + channel allowed:
      → compute next HSL color
      → call getHelix().updateUserChatColor(color, [send message])
      → advance currentRainbowHue_

Named Color Fallback (non-Prime)
  + static array of 15 Twitch named colors
  + map currentRainbowHue_ → nearest named color index

Settings UI (TwitchPage or dedicated section)
  + Toggle + color controls section
```

### Named Color Cycle (non-Prime fallback)
Twitch's 15 named colors (evenly spaced around hue wheel):
```
Blue, BlueViolet, CadetBlue, Chocolate, Coral,
DodgerBlue, Firebrick, GoldenRod, Green, HotPink,
OrangeRed, Red, SeaGreen, SpringGreen, YellowGreen
```
Map `currentRainbowHue_` → nearest color via `index = (hue * 15) / 360`.

### Send Flow with Rainbow
```
onMessageSendRequested()
  1. prepareToSend() — rate limit check
  2. if rainbowMessages && channelAllowed():
       color = computeNextColor()
       advanceHue()
       if rainbowMessagesPrime:
           getHelix().updateUserChatColor(hexColor, [this, channel, message, replyId] {
               sendActualMessage(channel, message, replyId)
           }, failureCallback)
           return  // message sent in callback
       else:
           getHelix().updateUserChatColor(namedColor, ...)  // fire-and-forget
           // fall through to send immediately (slight race, acceptable)
  3. sendActualMessage(channel, message, replyId)
```

**Recommendation**: use fire-and-forget approach (simpler, Forserino-compatible). Color updates are fast; occasional mismatch (message sent before color applied) is acceptable.

### F2: Default Color Restore
When `enableDefaultColor` is true and `rainbowMessages` is toggled off, call:
```cpp
getHelix().updateUserChatColor(getSettings()->defaultColor.getValue(), ...);
```
Connect to `rainbowMessages` setting change signal.

## Related Code Files
- **Modify**: `src/singletons/Settings.hpp` — add ~10 settings
- **Modify**: `src/providers/twitch/TwitchIrcServer.hpp` — add `currentRainbowHue_`
- **Modify**: `src/providers/twitch/TwitchIrcServer.cpp` — rainbow logic in `onMessageSendRequested()`
- **Modify**: `src/widgets/settingspages/TechnorinoPage.cpp` (or GeneralPage) — rainbow UI section

## Implementation Steps

1. **Settings.hpp** — add rainbow settings block:
   ```cpp
   // F1: Rainbow colors
   BoolSetting rainbowMessages       = {"/rainbow/enabled", false};
   BoolSetting rainbowMessagesPrime  = {"/rainbow/prime", false};
   IntSetting  rainbowSpeed          = {"/rainbow/speed", 10};
   IntSetting  rainbowStartingHue    = {"/rainbow/startingHue", 0};
   IntSetting  rainbowSaturation     = {"/rainbow/saturation", 100};
   IntSetting  rainbowLight          = {"/rainbow/lightness", 50};
   BoolSetting allowRainbowChannels  = {"/rainbow/useWhitelist", false};
   QStringSetting rainbowChannels    = {"/rainbow/channels", ""};
   // F2: Default color
   BoolSetting    enableDefaultColor = {"/rainbow/defaultColorEnabled", false};
   QStringSetting defaultColor       = {"/rainbow/defaultColor", ""};
   ```

2. **TwitchIrcServer.hpp** — add private member:
   ```cpp
   int currentRainbowHue_{0};
   ```

3. **TwitchIrcServer.cpp** — add helper methods:
   ```cpp
   bool TwitchIrcServer::isRainbowChannel(const QString &channelName) const {
       if (!getSettings()->allowRainbowChannels) return true;
       const auto channels = getSettings()->rainbowChannels.getValue()
                               .split(',', Qt::SkipEmptyParts);
       return channels.contains(channelName, Qt::CaseInsensitive);
   }

   QString TwitchIrcServer::nextRainbowColor() {
       const int hue = this->currentRainbowHue_;
       this->currentRainbowHue_ =
           (hue + getSettings()->rainbowSpeed.getValue()) % 360;

       if (getSettings()->rainbowMessagesPrime) {
           // Return hex color
           QColor c = QColor::fromHsl(hue,
               getSettings()->rainbowSaturation.getValue() * 255 / 100,
               getSettings()->rainbowLight.getValue() * 255 / 100);
           return c.name();  // "#rrggbb"
       }
       // Named color fallback
       static const char *NAMED_COLORS[] = {
           "Blue", "BlueViolet", "CadetBlue", "Chocolate", "Coral",
           "DodgerBlue", "Firebrick", "GoldenRod", "Green", "HotPink",
           "OrangeRed", "Red", "SeaGreen", "SpringGreen", "YellowGreen"};
       return NAMED_COLORS[(hue * 15) / 360];
   }
   ```

4. **onMessageSendRequested()** — after `prepareToSend()` check, before actual send:
   ```cpp
   if (getSettings()->rainbowMessages &&
       this->isRainbowChannel(channel->getName()))
   {
       const auto color = this->nextRainbowColor();
       getHelix().updateUserChatColor(
           getApp()->getAccounts()->twitch.getCurrent()->getUserId(),
           color,
           [] {},        // success: fire-and-forget
           [channel](auto, const auto &msg) {
               channel->addSystemMessage("Rainbow: " + msg);
           });
   }
   ```

5. **F2: default color restore** — in `TwitchIrcServer` constructor or settings page,
   connect to `rainbowMessages` change signal:
   ```cpp
   getSettings()->rainbowMessages.connect([](bool enabled) {
       if (!enabled && getSettings()->enableDefaultColor) {
           getHelix().updateUserChatColor(
               getApp()->getAccounts()->twitch.getCurrent()->getUserId(),
               getSettings()->defaultColor.getValue(),
               [] {}, [](auto, auto) {});
       }
   }, this->managedConnections_);
   ```

6. **Settings UI** — add "Rainbow Colors" section to TechnorinoPage:
   - Toggle: "Rainbow username color"
   - Slider/SpinBox: Speed (1–180)
   - Slider/SpinBox: Starting hue, Saturation, Lightness
   - Toggle: "Use Turbo/Prime colors (hex)"
   - Toggle: "Per-channel whitelist" + text input for channels
   - Separator: "Default Color (F2)"
   - Toggle: "Restore default color when disabled"
   - Color input/picker: "Default color"

7. **Initialize hue from setting** — on startup, set `currentRainbowHue_` from `rainbowStartingHue`.

## Todo List
- [x] Add ~10 settings to `Settings.hpp`
- [x] Add `currentRainbowHue_` to `TwitchIrcServer.hpp`
- [x] Implement `isRainbowChannel()` + `nextRainbowColor()` in `TwitchIrcServer.cpp`
- [x] Intercept in `onMessageSendRequested()` for rainbow color update
- [x] Connect F2 default-color restore to settings toggle
- [x] Initialize `currentRainbowHue_` from `rainbowStartingHue` on startup
- [x] Add Settings UI section
- [x] Build + test: verify color cycles, named fallback, per-channel whitelist

## Success Criteria
- Enabling rainbow cycles color visibly in chat with each message
- Non-Prime users cycle through named colors without error
- `rainbowMessagesPrime` uses hex colors (Turbo/Prime accounts only)
- Per-channel whitelist: rainbow only fires in whitelisted channels
- Disabling rainbow + F2 enabled restores the configured default color
- Speed/hue/sat/lightness controls produce visible HSL variation

## Risk Assessment
- **Risk**: async color update races with message send → color shown on next message
  - Mitigation: fire-and-forget is acceptable per Forserino's own approach
- **Risk**: Helix color update rate-limited by Twitch → rapid messages break
  - Mitigation: Twitch allows color changes per-message; no documented limit
- **Risk**: non-Prime user uses `rainbowMessagesPrime` → API error
  - Mitigation: show error in channel; fall back to named color silently
- **Risk**: `currentRainbowHue_` not thread-safe if messages sent from multiple channels
  - Mitigation: access only under `lastMessageMutex_` or use atomic<int>

## Security Considerations
- No user data at risk; color changes are cosmetic API calls

## Next Steps
- All Tier 3 phases complete — update `PORTABLE_FEATURES.md` status entries
- Update `docs/development-roadmap.md` and `docs/project-changelog.md`
