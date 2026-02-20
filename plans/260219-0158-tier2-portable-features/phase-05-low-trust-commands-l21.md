---
title: "Phase 5: /monitor, /restrict, /unmonitor, /unrestrict Commands (L21)"
status: pending
priority: P2
effort: 3.5h
---

# Phase 5: Low Trust User Commands (L21)

**Context:** [Parent plan](plan.md) | [Messaging research](research/researcher-msg-mod-highlight.md)

## Overview

Add 4 moderator commands for Twitch's Low Trust Users API: `/monitor`, `/restrict`, `/unmonitor`, `/unrestrict`. Requires new Helix API methods (PATCH and DELETE on `/helix/moderation/low_trust_users`) and a new command file following the Ban.cpp/AddModerator.cpp pattern.

## Key Insights

- Source: `/tmp/leafyrino/src/controllers/commands/builtin/twitch/LowTrust.cpp`
- Pattern is identical to `Ban.cpp`: validate channel, get user by name via Helix, call API
- Two Helix methods needed: `addSuspiciousUser` (PATCH, sets `restrict` or `monitored` treatment) and `removeSuspiciousUser` (DELETE)
- The `restrict` bool maps: `true` = `"restricted"`, `false` = `"monitored"` treatment
- Helix endpoint: `PATCH https://api.twitch.tv/helix/moderation/low_trust_users` with body `{"broadcaster_id","moderator_id","user_id","treatment"}`
- `DELETE` same endpoint with query params
- Commands must be registered in `CommandController.cpp`
- `LowTrust.cpp` must be added to `CMakeLists.txt`

## Requirements

- New Helix virtual methods: `addSuspiciousUser(...)`, `removeSuspiciousUser(...)`
- New files: `LowTrust.hpp`, `LowTrust.cpp` in `src/controllers/commands/builtin/twitch/`
- Register 4 commands in `CommandController.cpp`: `/monitor`, `/restrict`, `/unmonitor`, `/unrestrict`
- Add `LowTrust.cpp` to `CMakeLists.txt`

## Architecture

### New files
- `src/controllers/commands/builtin/twitch/LowTrust.hpp`
- `src/controllers/commands/builtin/twitch/LowTrust.cpp`

### Files to modify
- `src/providers/twitch/api/Helix.hpp` — 2 virtual method declarations + mock declarations
- `src/providers/twitch/api/Helix.cpp` — implement HTTP calls
- `src/controllers/commands/CommandController.cpp` — register 4 commands (include LowTrust.hpp)
- `CMakeLists.txt` — add `LowTrust.cpp` to source list

## Related Code Files

- `src/providers/twitch/api/Helix.hpp` / `.cpp`
- `src/controllers/commands/builtin/twitch/Ban.cpp` (reference pattern)
- `src/controllers/commands/builtin/twitch/AddModerator.cpp` (reference pattern)
- `src/controllers/commands/CommandController.cpp`
- `CMakeLists.txt`

## Implementation Steps

1. **Helix.hpp** — add inside the abstract Helix class:
   ```cpp
   virtual void addSuspiciousUser(
       const QString &broadcasterID, const QString &moderatorID,
       const QString &userID, bool restrict,
       ResultCallback<> successCallback,
       FailureCallback<HelixError> failureCallback) = 0;

   virtual void removeSuspiciousUser(
       const QString &broadcasterID, const QString &moderatorID,
       const QString &userID,
       ResultCallback<> successCallback,
       FailureCallback<HelixError> failureCallback) = 0;
   ```
   Also add mock declarations if a `MockHelix` class exists (check `test/` directory).

2. **Helix.cpp** — **FIRST** read `/tmp/leafyrino/src/providers/twitch/api/Helix.cpp` to confirm:
   - Exact endpoint path (expected: `helix/moderation/low_trust_users`)
   - HTTP method for remove (DELETE vs PATCH with different body)
   - Exact field names and treatment enum values
   Then implement both methods matching leafyrino's verified impl.
   <!-- Updated: Validation Session 1 - verify endpoint from leafyrino Helix.cpp before implementing -->

3. **LowTrust.hpp** — declare 4 functions:
   ```cpp
   CommandResult monitorUser(const CommandContext &ctx);
   CommandResult unmonitorUser(const CommandContext &ctx);
   CommandResult restrictUser(const CommandContext &ctx);
   CommandResult unrestrictUser(const CommandContext &ctx);
   ```

4. **LowTrust.cpp** — implement a shared helper `addSuspiciousTreatment(ctx, bool restrict)`:
   - Validate: requires TwitchChannel, at least 2 words, not anonymous
   - Look up target user via `getHelix()->getUserByName(words[1], ...)`
   - On success: call `getHelix()->addSuspiciousUser(roomId, modId, userId, restrict, ...)`
   - Error handling: post system message to channel (same pattern as Ban.cpp)
   - Implement `monitorUser` = `addSuspiciousTreatment(ctx, false)`
   - Implement `restrictUser` = `addSuspiciousTreatment(ctx, true)`
   - Similar shared helper `removeSuspiciousTreatment` for unmonitor/unrestrict

5. **CommandController.cpp** — add `#include` for LowTrust.hpp; register:
   ```cpp
   this->registerCommand("/monitor",    &commands::monitorUser);
   this->registerCommand("/unmonitor",  &commands::unmonitorUser);
   this->registerCommand("/restrict",   &commands::restrictUser);
   this->registerCommand("/unrestrict", &commands::unrestrictUser);
   ```

6. **CMakeLists.txt** — add `src/controllers/commands/builtin/twitch/LowTrust.cpp` alongside Ban.cpp.

7. Compile and test: use `/monitor username` in a mod channel, verify Helix call fires.

## Todo

- [ ] Add `addSuspiciousUser` + `removeSuspiciousUser` to Helix.hpp
- [ ] Implement both methods in Helix.cpp (PATCH + DELETE)
- [ ] Create LowTrust.hpp
- [ ] Create LowTrust.cpp with 4 command functions + shared helpers
- [ ] Register 4 commands in CommandController.cpp
- [ ] Add LowTrust.cpp to CMakeLists.txt
- [ ] Compile check

## Success Criteria

- `/monitor user` posts no error and fires Helix PATCH with treatment=MONITORED
- `/restrict user` fires Helix PATCH with treatment=RESTRICTED
- `/unmonitor` / `/unrestrict` fire Helix DELETE
- Usage error shown if no username provided
- Commands only available in Twitch channels

## Risk Assessment

- **Medium**: Helix `low_trust_users` API is not well-documented publicly — verify exact endpoint path, HTTP method, and body schema from leafyrino source before implementing
- **Medium**: MockHelix class (if present in tests) must also be updated — search for `MockHelix` and add stub implementations
- **Low**: Command registration pattern is identical to existing commands

## Unresolved Questions

- Is the endpoint `PATCH /helix/moderation/low_trust_users` or a different path? Confirm from leafyrino Helix.cpp.
- Does `removeSuspiciousUser` use DELETE with query params or a PATCH with a different treatment value?

## Next Steps

After done: proceed to Phase 6 (H3 — highlight channel filter). H3 is the most complex phase.
