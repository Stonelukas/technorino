---
title: "Phase 1: Bridge User Impersonation (D2)"
status: pending
priority: P2
effort: 1h
---

# Phase 1: Bridge User Impersonation (D2)

**Context:** [Parent plan](plan.md) | [Messaging research](research/researcher-msg-mod-highlight.md)

## Overview

Allow a configured "bridge" bot account to impersonate messages from other platforms. When enabled, messages from `bridgeUser` with a specific prefix format `[P] <user> message` are rewritten so the UI shows the impersonated user as the sender.

## Key Insights

- Source: `/tmp/dankerino/src/messages/MessageBuilder.cpp:1673-1708`
- Insertion point: after `parseUsername()` call (line ~1669 in technorino), before `senderIsBroadcaster` check (line ~1674)
- `builder->loginName` is set inside `parseUsername()` — the bridge rewrite happens immediately after
- Must gate the nonce-fuckery check behind `!isBridged` to avoid false positives on bridged messages
- Regex: `^(\[.\]) <(.+?)> (.*)$` — captures platform tag, username, and remaining content

## Requirements

- 2 new settings: `allowBridgeImpersonation` (bool, default false), `bridgeUser` (string, default "supabridge")
- Settings UI: checkbox + text field in GeneralPage (or a new "Bridge" section)
- MessageBuilder rewrite: when enabled + sender matches `bridgeUser`, parse and rewrite `loginName` + `content`

## Architecture

Files to modify:
- `src/singletons/Settings.hpp` — add 2 settings under `/misc/`
- `src/messages/MessageBuilder.cpp` — ~20 lines after `parseUsername()` call (~line 1670)
- `src/widgets/settingspages/IgnoresPage.cpp` (or ModerationPage.cpp) — add checkbox + text input

## Related Code Files

- `src/messages/MessageBuilder.cpp` (insertion ~line 1670–1674)
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/GeneralPage.cpp`

## Implementation Steps

1. Add to `Settings.hpp`:
   ```cpp
   BoolSetting allowBridgeImpersonation = {"/misc/allowBridgeImpersonation", false};
   QStringSetting bridgeUser = {"/misc/bridgeUser", "supabridge"};
   ```

2. In `MessageBuilder.cpp`, after the `parseUsername()` call and before the `senderIsBroadcaster` line, insert:
   ```cpp
   bool isBridged = false;
   if (getSettings()->allowBridgeImpersonation &&
       builder->loginName == getSettings()->bridgeUser)
   {
       QRegularExpression bridgeMeta(R"(^(\[.\]) <(.+?)> (.*)$)");
       auto m = bridgeMeta.match(content);
       if (m.hasMatch())
       {
           auto platform = m.captured(1);
           auto user = m.captured(2);
           content = m.captured(3);
           builder->loginName = user + platform;
           isBridged = true;
       }
   }
   ```
   Ensure `content` is the variable holding the raw message text at that point (verify in context).

3. Find the `client-nonce` / `nonceFuckery` block (~line 1700+) and wrap it: `if (!isBridged && tags.contains("client-nonce") ...)`

4. In `IgnoresPage.cpp` (or `ModerationPage.cpp` — check which exists), add a "Bridge" section with:
   - `QCheckBox` bound to `allowBridgeImpersonation`
   - `QLineEdit` bound to `bridgeUser` (label: "Bridge bot username")
   <!-- Updated: Validation Session 1 - D2 settings UI → IgnoresPage/ModerationPage, not GeneralPage -->

5. Compile and test with a mock bridge message.

## Todo

- [ ] Add 2 settings to Settings.hpp
- [ ] Insert bridge rewrite block in MessageBuilder.cpp
- [ ] Gate nonce check behind `!isBridged`
- [ ] Add UI fields to GeneralPage.cpp
- [ ] Compile check

## Success Criteria

- When disabled: no behavior change
- When enabled with matching bot name: message renders with impersonated username + platform tag appended
- Nonce detection does not fire on bridged messages

## Risk Assessment

- **Medium**: Must confirm the local variable name for raw message content at the insertion point — check surrounding code before inserting
- **Low**: Regex is simple and well-defined in dankerino source

## Unresolved Questions

- Does dankerino also rewrite `displayName` or only `loginName`? Check dankerino:1673-1708 before implementing.

## Next Steps

After done: proceed to Phase 2 (L5 — search engine settings).
