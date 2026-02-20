---
title: "Phase 3: Send Wait Timer / Slow Mode Countdown (L11)"
status: pending
priority: P2
effort: 2.5h
---

# Phase 3: Send Wait Timer / Slow Mode Countdown (L11)

**Context:** [Parent plan](plan.md) | [UI/Search research](research/researcher-ui-search-tab.md)

## Overview

Show a countdown label in the split input box when the user is rate-limited or in slow mode. The label displays remaining wait time (e.g., "15s") and clears when the timer expires. Applies to both Twitch and Kick channels.

## Key Insights

- Source: `/tmp/leafyrino/src/`
- `SplitInput` gains a `QLabel* sendWaitStatus_` added to the existing HBox layout
- Timer fires every 1 second; emits `sendWaitUpdate(QString)` signal from channel
- **Validated decision:** `sendWaitUpdate` lives on `Channel` base class — SplitInput connects without any cast, Kick supported automatically.
  <!-- Updated: Validation Session 1 - sendWaitUpdate on Channel base class -->
- `sendWaitEnd_` is a `std::optional<QDateTime>` — timer computes remaining seconds on each tick

## Requirements

- 1 new setting: `showSendWaitTimer` (bool, default false)
- `TwitchChannel`: new `QTimer sendWaitTimer_` (1s interval), `std::optional<QDateTime> sendWaitEnd_`, `sendWaitUpdate(QString)` signal
- `KickChannel`: same pattern (if Kick provider exists in this build)
- `SplitInput`: new `QLabel* sendWaitStatus_` shown/hidden based on setting; connected to channel signal

## Architecture

Files to modify:
- `src/singletons/Settings.hpp` — 1 setting under `/appearance/messages/`
- `src/providers/Channel.hpp` — add `sendWaitUpdate(QString)` signal to base class
- `src/providers/twitch/TwitchChannel.hpp` — add `sendWaitTimer_`, `sendWaitEnd_` members
- `src/providers/twitch/TwitchChannel.cpp` — implement timer logic, emit base class signal
- `src/providers/kick/KickChannel.hpp` — add `sendWaitTimer_`, `sendWaitEnd_` members
- `src/providers/kick/KickChannel.cpp` — same timer logic
- `src/widgets/splits/SplitInput.hpp` — add `sendWaitStatus_` label
- `src/widgets/splits/SplitInput.cpp` — add to layout, connect to `Channel::sendWaitUpdate` (no cast)
- `src/widgets/settingspages/GeneralPage.cpp` — add checkbox

## Related Code Files

- `src/providers/twitch/TwitchChannel.hpp` / `.cpp`
- `src/providers/kick/KickChannel.hpp` / `.cpp` (verify path exists)
- `src/widgets/splits/SplitInput.hpp` / `.cpp`
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/GeneralPage.cpp`

## Implementation Steps

1. Add to `Settings.hpp`:
   ```cpp
   BoolSetting showSendWaitTimer = {"/appearance/messages/showSendWaitTimer", false};
   ```

2. In `TwitchChannel.hpp`, add:
   ```cpp
   signals:
       void sendWaitUpdate(const QString &remaining);
   private:
       QTimer sendWaitTimer_;
       std::optional<QDateTime> sendWaitEnd_;
   ```

3. In `TwitchChannel.cpp`:
   - Connect `sendWaitTimer_` to a slot that computes `remaining = sendWaitEnd_ - now`
   - If remaining > 0: emit `sendWaitUpdate(QString::number(remaining) + "s")`
   - If remaining <= 0: emit `sendWaitUpdate("")`, stop timer, clear `sendWaitEnd_`
   - Set `sendWaitEnd_` and start timer when a rate-limit error is received from IRC

4. Repeat steps 2-3 for `KickChannel` if the provider exists (check `src/providers/kick/`).

5. In `SplitInput.hpp`, add:
   ```cpp
   QLabel *sendWaitStatus_{};
   ```

6. In `SplitInput.cpp`:
   - Create `sendWaitStatus_` label, add to the right side of the input HBox
   - Show/hide based on `getSettings()->showSendWaitTimer`
   - After channel is set, connect: `connect(channel.get(), &TwitchChannel::sendWaitUpdate, this, [this](const QString &t){ sendWaitStatus_->setText(t); })`
   - Handle channel type cast safely (dynamic_cast or check channel type)

7. In `GeneralPage.cpp`, add checkbox for `showSendWaitTimer`.

8. Compile and test by simulating a slow-mode wait.

## Todo

- [ ] Add setting to Settings.hpp
- [ ] Add signal + timer to TwitchChannel.hpp/.cpp
- [ ] Verify KickChannel exists and add same
- [ ] Add label to SplitInput
- [ ] Connect label to channel signal
- [ ] Add GeneralPage checkbox
- [ ] Compile check

## Success Criteria

- Label hidden when setting off or channel has no active wait
- Label shows correct countdown ("15s", "14s", ..., then clears)
- Disconnects cleanly on channel change

## Risk Assessment

- **Medium**: Signal connection requires knowing channel type at SplitInput level — dynamic_cast needed or signal lifted to base `Channel` class
- **Low**: Timer logic is straightforward

## Unresolved Questions

- Should `sendWaitUpdate` be on `Channel` base class or only concrete providers? If base, avoids cast in SplitInput.

## Next Steps

After done: proceed to Phase 4 (L7 — mnemonic support).
