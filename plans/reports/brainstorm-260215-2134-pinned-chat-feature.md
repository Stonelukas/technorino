# Brainstorm: Pinned Chat Feature for Technorino

## Problem Statement
Upstream `feat/pins` has WIP pinned chat support — needs to be ported to local fork as working feature matching codebase quality.

## Context
- **Upstream branch**: `upstream/feat/pins` (WIP, `d750c2a58`)
- **Target**: New branch `feat/pins` from current HEAD (`feat/ipc-name-tab-sync`)
- **PubSub topic**: `pinned-chat-updates-v1.<channelID>` (no EventSub equivalent exists)
- **Upstream rewrote PubSubManager entirely** — we skip that, add pins to existing API

## Evaluated Approaches

### A) Port full PubSub rewrite + pins (REJECTED)
- **Pro**: Aligns with upstream direction
- **Con**: 600+ line rewrite of core networking, high risk, must retest all PubSub consumers
- **Verdict**: Too much scope for a pin feature. Separate effort later.

### B) Add pins to existing PubSub API (SELECTED)
- **Pro**: Additive only, ~150 lines, follows existing `listenToChannelPointRewards` pattern
- **Con**: Slight divergence from upstream
- **Verdict**: Low risk, fast, mechanical.

### C) Use EventSub (NOT FEASIBLE)
- Twitch has no pinned chat EventSub subscription type yet
- EventSub client exists in codebase but can't be used for this

## Recommended Solution

Add pinned chat using existing `BasicPubSubManager` pattern:

1. **PinnedChat message model** — `PinnedChat.hpp/cpp` (from upstream, clean)
2. **PubSubManager additions** — `listenToPinnedChat()`, message handling for pin/update/unpin
3. **TwitchChannel additions** — `PinnedChat` struct, getter/setter, `pinnedChatChanged` signal
4. **SplitToast widget** — cleaned up overlay widget with proper theming + duration countdown
5. **Settings toggle** — enable/disable pinned chat display

## Implementation Considerations
- Subscribe to PubSub topic on channel join (`refreshPubSub`)
- Handle 3 message types: `pin-message`, `update-message`, `unpin-message`
- Toast overlay must not interfere with split controls/scrolling/input
- Handle edge cases: channel switch, pin expiry, multiple pins

## Risks
- `pinned-chat-updates-v1` is undocumented Twitch topic — could break
- PubSub itself deprecated long-term (but no alternative for pins yet)
- UI positioning needs testing across split layouts

## Success Metrics
- Pinned messages display correctly in chat splits
- Duration countdown works for timed pins
- Unpin events hide the toast
- No regression in existing PubSub features (channel points)

## Next Steps
Create detailed implementation plan with phased approach.
