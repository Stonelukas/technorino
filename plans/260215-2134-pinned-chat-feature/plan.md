---
title: "Twitch Pinned Chat Feature"
description: "Display pinned chat messages as overlay toast in chat splits with duration countdown"
status: complete
priority: P2
effort: 3h
branch: feat/pins
tags: [twitch, pubsub, ui, pinned-chat]
created: 2026-02-15
---

# Twitch Pinned Chat Feature

## Overview

Add support for Twitch's PubSub `pinned-chat-updates-v1` topic. When a moderator pins a message, display it as a floating toast banner at the top of the split. The toast shows the pinned message text, who pinned it, and a countdown timer. Unpinning hides the toast.

## Architecture

```
PubSub WS --> PubSubClient::handleMessageResponse
          --> PubSub::pinnedChatUpdate signal (new)
          --> TwitchIrcServer wires signal to TwitchChannel
          --> TwitchChannel stores PinnedChat, emits pinnedChatChanged
          --> Split listens to pinnedChatChanged, shows/hides SplitToast
```

## Phases

| # | Phase | Status | Effort |
|---|-------|--------|--------|
| 1 | [PubSub Message Model + Manager](./phase-01-pubsub-pinned-chat-message.md) | complete | 40m |
| 2 | [TwitchChannel Integration](./phase-02-twitch-channel-integration.md) | complete | 30m |
| 3 | [SplitToast UI Widget](./phase-03-split-toast-widget.md) | complete | 60m |
| 4 | [Build Integration + Polish](./phase-04-build-integration-polish.md) | complete | 30m |

## Key Dependencies

- Phase 2 depends on Phase 1 (message model must exist)
- Phase 3 depends on Phase 2 (channel signal must exist)
- Phase 4 integrates all phases into CMakeLists and adds settings toggle

## Constraints

- Add to existing PubSub API; do not rewrite PubSubManager
- Follow existing `listenToChannelPointRewards` pattern exactly
- Use SplitOverlay-style floating child pattern (not in layout)
- Match existing theme/color usage from `splits.header` and `overlayMessages`

## Validation Log

### Session 1 — 2026-02-15
**Trigger:** Initial plan creation validation
**Questions asked:** 4

#### Questions & Answers

1. **[Architecture]** Phase 2 uses QDateTime for timestamps (startsAt, endsAt, sentAt) parsed as ISO strings. But the upstream WIP uses plain `int` (epoch seconds). The PubSub JSON likely sends epoch integers, not ISO strings. Which approach?
   - Options: int (epoch seconds) | QDateTime | qint64 (epoch seconds)
   - **Answer:** int (epoch seconds)
   - **Rationale:** Matches upstream WIP. Simpler, avoids ISO parse issues. Compare with `QDateTime::currentSecsSinceEpoch()`.

2. **[Architecture]** Phase 2 has fragile channel_id extraction — tries data.message.sender.channel_id then data.channel_id. The upstream code has channel_id in the topic string itself. Should we extract it from the topic?
   - Options: Parse from topic string | Keep JSON fallback chain | Both: topic primary, JSON fallback
   - **Answer:** Parse from topic string
   - **Rationale:** Topic is always `pinned-chat-updates-v1.{channelID}` — split on '.' and take index 1. Most reliable, same as upstream.

3. **[Architecture]** Phase 3 positions toast at top of Split below header. Should ChannelView get pushed down or toast overlaps chat messages?
   - Options: Overlay (float on top of chat) | Push down (insert in layout)
   - **Answer:** Overlay (float on top of chat)
   - **Rationale:** Same z-order pattern as SplitOverlay. No layout shift. Messages may be partially hidden behind it.

4. **[Scope]** The plan creates a settings toggle for pinned chat display. Is this needed for the initial version?
   - Options: Skip for now | Add settings toggle
   - **Answer:** Skip for now
   - **Rationale:** Feature is opt-in by nature (only shows when pins exist). Add settings later if users want to disable it.

#### Confirmed Decisions
- **Timestamps**: Use `int` (epoch seconds) matching upstream — NOT QDateTime
- **Channel ID**: Parse from PubSub topic string, not from JSON payload
- **Toast position**: Floating overlay on top of ChannelView, not in vbox layout
- **Settings toggle**: Skip for initial version, reduce scope

#### Action Items
- [ ] Phase 2: Change PinnedChat struct from QDateTime to int for all timestamp fields
- [ ] Phase 2: Change signal wiring to parse channelID from topic string instead of JSON
- [ ] Phase 2: Pass channelID from PubSubClient dispatch alongside data
- [ ] Phase 3: Confirm overlay positioning (already correct)
- [ ] Phase 4: Remove settings toggle steps (Step 3, Step 4, half of Step 5)

#### Impact on Phases
- Phase 2: PinnedChat struct timestamps change from QDateTime to int; channel_id extraction moves to PubSubClient dispatch (pass topic alongside data, or parse in signal handler); signal wiring simplified
- Phase 3: SplitToast countdown uses epoch int comparison instead of QDateTime::secsTo; updateCountdown uses `QDateTime::currentSecsSinceEpoch() - endsAt_`
- Phase 4: Remove Steps 3-4 (settings toggle), simplify Step 5 (no settings guard needed)
