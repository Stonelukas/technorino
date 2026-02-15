---
title: "Phase 4: Build Integration + Polish"
status: pending
priority: P2
effort: 30m
---

# Phase 4: Build Integration + Polish

## Context Links

- Parent plan: [plan.md](./plan.md)
- Depends on: [Phase 1](./phase-01-pubsub-pinned-chat-message.md), [Phase 2](./phase-02-twitch-channel-integration.md), [Phase 3](./phase-03-split-toast-widget.md)

## Overview

<!-- Updated: Validation Session 1 - settings toggle removed from scope -->
Register all new files in `src/CMakeLists.txt`, verify the full build compiles, and handle edge cases (channel switch clears toast, multiple rapid pin/unpin, no endsAt). Settings toggle deferred to future iteration.

## Key Insights

- `src/CMakeLists.txt` lists source files alphabetically as `.cpp`/`.hpp` pairs
- PubSub message files at lines 529-537, splits widget files at lines 885-900
- Settings are declared in `src/singletons/Settings.hpp` using typed setting macros
- Existing pattern: `BoolSetting showLastMessageIndicator{"/appearance/messages/showLastMessageIndicator", true};`

## Requirements

### Functional
- All new files registered in CMake build
- Project compiles cleanly with no warnings in new code
- Settings toggle for pinned chat toast visibility
- Toast clears when switching channels in a split

### Non-Functional
- Alphabetical file ordering in CMakeLists.txt
- Settings key follows existing naming convention

## Related Code Files

### Files to Modify
- `src/CMakeLists.txt` - Add 4 new source files
- `src/widgets/splits/Split.cpp` - Clear toast on channel switch
- `src/widgets/splits/SplitToast.cpp` - Verify close icon resource exists

## Implementation Steps

### Step 1: Add PubSub message files to CMakeLists.txt

In `src/CMakeLists.txt`, in the pubsubmessages section (after line 532, `ChannelPoints.hpp`), add alphabetically:

```cmake
        providers/twitch/pubsubmessages/PinnedChat.cpp
        providers/twitch/pubsubmessages/PinnedChat.hpp
```

Result should be:
```cmake
        providers/twitch/pubsubmessages/Base.cpp
        providers/twitch/pubsubmessages/Base.hpp
        providers/twitch/pubsubmessages/ChannelPoints.cpp
        providers/twitch/pubsubmessages/ChannelPoints.hpp
        providers/twitch/pubsubmessages/Listen.cpp
        providers/twitch/pubsubmessages/Listen.hpp
        providers/twitch/pubsubmessages/Message.hpp
        providers/twitch/pubsubmessages/PinnedChat.cpp
        providers/twitch/pubsubmessages/PinnedChat.hpp
        providers/twitch/pubsubmessages/Unlisten.cpp
        providers/twitch/pubsubmessages/Unlisten.hpp
```

### Step 2: Add SplitToast files to CMakeLists.txt

In `src/CMakeLists.txt`, in the widgets/splits section (after line 900, `SplitOverlay.hpp`), add:

```cmake
        widgets/splits/SplitToast.cpp
        widgets/splits/SplitToast.hpp
```

Result should be:
```cmake
        widgets/splits/SplitOverlay.cpp
        widgets/splits/SplitOverlay.hpp
        widgets/splits/SplitToast.cpp
        widgets/splits/SplitToast.hpp
        )
```

### ~~Step 3-4: Settings toggle~~ (REMOVED — Validation Session 1)
> Deferred to future iteration. Feature is opt-in by nature.

### Step 3: Clear toast on channel switch

In `Split.cpp`, where the channel is changed (the section that clears `channelSignalHolder_`), the toast will naturally be disconnected since its signal connection is on `channelSignalHolder_`. But we should explicitly clear the toast. Add after `this->channelSignalHolder_.clear();` (or equivalent):

```cpp
this->toast_->clearPinnedChat();
```

### Step 6: Verify close button icon

Check `resources/` for available button icons. If `:/buttons/cancel.svg` does not exist, use one of:
- `:/buttons/cancel.svg` (if it exists)
- `getResources().buttons.cancel` (if available on Resources singleton)
- A simple text "x" button as fallback

To check, run:
```bash
find resources/ -name "cancel*" -o -name "close*" -o -name "dismiss*"
```

Adjust `SplitToast.cpp` accordingly.

### Step 7: Handle edge cases

1. **No endsAt**: If `endsAt` is invalid/empty (Twitch doesn't always send it), don't show countdown -- just show the toast indefinitely until unpin.

2. **Rapid pin/unpin**: Each event fully replaces state. `setPinnedChat` overwrites previous. `clearPinnedChat` hides. No queuing needed.

3. **Pin while toast dismissed**: If user clicked close button and a new pin arrives, show the toast again (the `showPinnedChat` call re-shows).

4. **App quit during countdown**: `QTimer` is parented to `SplitToast` which is parented to `Split` -- destroyed in order. No leak.

### Step 8: Build and verify

```bash
cmake --build build/ 2>&1 | head -50
```

Fix any compilation errors. Common issues to watch for:
- Missing includes (`QDateTime`, `QJsonArray`, `QHBoxLayout`)
- Forward declaration vs full include ordering
- `UniqueAccess` needs `#include "common/UniqueAccess.hpp"` (already in TwitchChannel.hpp)

## Todo List

- [ ] Add `PinnedChat.cpp`/`.hpp` to CMakeLists.txt pubsubmessages section
- [ ] Add `SplitToast.cpp`/`.hpp` to CMakeLists.txt splits section
- [ ] Clear toast on channel switch
- [ ] Verify close button icon resource
- [ ] Handle no-endsAt case (no countdown, show indefinitely)
- [ ] Full build verification
- [ ] Test with cmake build (no warnings in new files)

## Success Criteria

- `cmake --build build/` succeeds with zero errors
- No new compiler warnings from added files
- (Settings toggle deferred — not in v1 scope)
- Switching channels clears toast from previous channel
- Toast without endsAt stays visible until unpin

## Risk Assessment

| Risk | Impact | Mitigation |
|------|--------|------------|
| CMakeLists ordering wrong | Low | Alphabetical; easy to fix |
| Missing include causes build failure | Low | Common issue; fix iteratively |
| Close button icon not found | Medium | Fall back to text button; check resources dir first |
| Settings key collision | Very Low | `/appearance/messages/showPinnedChatToast` is unique |
