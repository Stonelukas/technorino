# Phase 1: Configurable Rate Limit Delays (D3 only)
<!-- Updated: Validation Session 1 - F3 (full bypass) dropped; D3 only -->

## Context Links
- Plan: [plan.md](plan.md)
- Research: [researcher-ui-widgets-report.md](research/researcher-ui-widgets-report.md)
- Source: PORTABLE_FEATURES.md §F3, §D3

## Overview
- **Priority**: P1 (lowest effort)
- **Status**: complete
- **Description**: D3 replaces hardcoded 100ms/1100ms send delays in TwitchIrcServer with user-configurable IntSettings. F3 (full bypass) was dropped — account ban risk not worth it.

## Key Insights
- `prepareToSend()` in `TwitchIrcServer.cpp:792` is the single control point
- Delays hardcoded at line 804: `100ms` (mod/VIP), `1100ms` (regular)
- Adding 2 settings + 1 line change in `prepareToSend()` is the full scope
- F3 DROPPED per validation: full bypass poses Twitch account suspension risk

## Requirements
- D3: `IntSetting twitchHighRateLimitDelay` (default: 100, ms, range: 50–5000)
- D3: `IntSetting twitchLowRateLimitDelay` (default: 1100, ms, range: 50–5000)
- Settings UI: two `SpinBox` inputs in GeneralPage or TwitchPage

## Architecture
```
Settings.hpp
  + twitchHighRateLimitDelay   IntSetting (ms)
  + twitchLowRateLimitDelay    IntSetting (ms)

TwitchIrcServer.cpp :: prepareToSend()
  line 804: replace 100ms/1100ms with settings values
```

## Related Code Files
- **Modify**: `src/singletons/Settings.hpp` — add 3 settings
- **Modify**: `src/providers/twitch/TwitchIrcServer.cpp` — update `prepareToSend()`
- **Modify**: `src/widgets/settingspages/GeneralPage.cpp` (or TwitchPage.cpp) — add UI

## Implementation Steps

1. **Settings.hpp** — add under existing `useBotLimitsMessage` group:
   ```cpp
   // D3: configurable delays
   IntSetting twitchHighRateLimitDelay = {
       "/limits/highRateLimitDelay", 100};
   IntSetting twitchLowRateLimitDelay = {
       "/limits/lowRateLimitDelay", 1100};
   ```

2. **TwitchIrcServer.cpp** — `prepareToSend()`, replace line 804:
   ```cpp
   auto minMessageOffset = std::chrono::milliseconds(
       channel->hasHighRateLimit()
           ? getSettings()->twitchHighRateLimitDelay.getValue()
           : getSettings()->twitchLowRateLimitDelay.getValue());
   ```

3. **Settings UI** — find rate limiting section in GeneralPage or TwitchPage, add:
   - SpinBox: "High rate limit delay (ms)" — range 50–5000, step 50
   - SpinBox: "Low rate limit delay (ms)" — range 50–5000, step 50

## Todo List
- [x] Add 2 settings to `Settings.hpp`
- [x] Replace hardcoded delays in `prepareToSend()`
- [x] Add SpinBox controls to settings page
- [x] Build + test: verify delay takes effect

## Success Criteria
- Sending messages as a mod uses the configured high-delay (not hardcoded 100ms)
- Sending as regular user uses configured low-delay (not hardcoded 1100ms)
- Settings persist across restarts

## Risk Assessment
- **Risk**: setting delay too low causes Twitch to reject messages
- **Mitigation**: default values (100ms/1100ms) match Twitch limits; UI shows defaults

## Security Considerations
- None — no bypass capability, just tunable delays within normal operation

## Next Steps
- Phase 2: Custom Tab Colors (independent)
