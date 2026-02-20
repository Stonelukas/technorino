# Phase 4: ChannelView — Logs Context Action + Mod Mode

**Context:** [Plan](plan.md) | [Research L/H](research/researcher-leafyrino-homies-report.md)

## Overview
- **Priority:** P1 — Phase 2 (H4) depends on this
- **Status:** complete
- **Features:** L12 ("Open in Logs" context action), H4 (mod auto-activate infrastructure)

## Key Insights
- H4 requires: new `moderationModeUsercard` field + `setModerationModeUsercard()` on `ChannelView`, and `ModeratorUsercard` flag on `MessageElementFlag`
- Highest existing `MessageElementFlag` bit: `(1LL << 37)` → use `(1LL << 38)` for `ModeratorUsercard`
- L12 opens `https://tv.supa.sh/logs` with channel, date, and message ID/timestamp as jump anchor
- L12 goes into `addMessageContextMenuItems()` in `ChannelView.cpp`
- H4 rendering logic: when `ModeratorUsercard` flag set, show ban/timeout buttons on messages in usercard

## Related Code Files
- `src/widgets/helper/ChannelView.hpp` — new field + method declaration
- `src/widgets/helper/ChannelView.cpp` — implementation + context menu + getFlags()
- `src/messages/MessageElement.hpp` — add `ModeratorUsercard` flag
- `src/messages/MessageElement.cpp` — rendering condition for new flag

## Implementation Steps

### 1. Add `ModeratorUsercard` flag to `MessageElement.hpp`

Find the highest existing flag and add after it:
```cpp
ModeratorUsercard = (1LL << 38),
```

### 2. Add rendering for `ModeratorUsercard` in `MessageElement.cpp`

Find where `ModeratorTools` flag is checked (search for `ModeratorTools`). The `ModeratorUsercard` flag should trigger the same mod tools rendering in usercard context:

```cpp
// In whatever renders ban/timeout buttons:
if (ctx.flags.has(MessageElementFlag::ModeratorUsercard)) {
    // render mod action buttons (same as ModeratorTools)
}
```

> Check how Homies does it in `/tmp/chatterino7/src/messages/MessageElement.cpp:1223`

### 3. Add field + method to `ChannelView.hpp`

In the public section:
```cpp
void setModerationModeUsercard();
```

In the private section (with other bool flags):
```cpp
bool moderationModeUsercard_ = false;
```

### 4. Implement in `ChannelView.cpp`

```cpp
void ChannelView::setModerationModeUsercard()
{
    this->moderationModeUsercard_ = true;
}
```

In `getFlags()`, after existing flag logic:
```cpp
if (this->moderationModeUsercard_)
{
    flags.set(MessageElementFlag::ModeratorUsercard);
}
```

### 5. Add "Open in Logs" context menu action (L12)

In `ChannelView::addMessageContextMenuItems()`, after existing copy actions:

```cpp
// Only for Twitch channels with a known channel name
const auto &messagePtr = layout->getMessagePtr();
if (!messagePtr->channelName.isEmpty())
{
    menu->addAction(
        "Open in &logs",
        [channelName = messagePtr->channelName,
         messageId = messagePtr->id,
         serverTime = messagePtr->serverReceivedTime] {
            auto dt = QDateTime(serverTime, Qt::UTC);
            QString logsDate = dt.toString("yyyy-MM-dd");
            QString jumpHash = messageId.isEmpty()
                ? dt.toString(Qt::ISODate)
                : messageId;
            QDesktopServices::openUrl(QUrl(
                u"https://tv.supa.sh/logs?c=" % channelName %
                u"&d=" % logsDate % u"#" % jumpHash));
        });
}
```

Make sure `QDesktopServices` is included: `#include <QDesktopServices>` (likely already present).

### 6. Verify `messagePtr->channelName` field

Check if `Message` struct has a `channelName` field:
```bash
grep -n "channelName" src/messages/Message.hpp
```

If not, use the channel the view is currently displaying: `this->channel_->getName()`.

## Todo List
- [x] Add `ModeratorUsercard = (1LL << 38)` to `MessageElement.hpp`
- [x] Add rendering condition in `MessageElement.cpp`
- [x] Add `setModerationModeUsercard()` declaration to `ChannelView.hpp`
- [x] Add `moderationModeUsercard_` bool field to `ChannelView.hpp`
- [x] Implement method + `getFlags()` extension in `ChannelView.cpp`
- [x] Add "Open in logs" menu item to `addMessageContextMenuItems()` — already implemented in codebase prior to this phase
- [x] Verify `Message::channelName` field exists
- [x] Compile check

## Success Criteria
- Right-clicking any Twitch message shows "Open in logs" → opens supatv logs at correct date/message
- `setModerationModeUsercard()` compiles and is callable from UserInfoPopup
- When called, usercard message list shows mod action buttons (ban/timeout)

## Risk Assessment
- **Bit collision:** Verify `(1LL << 38)` is free. Currently max is `(1LL << 37)`. Safe.
- **`channelName` on Message:** If field doesn't exist, fall back to `this->channel()->getName()`
- **ModeratorUsercard rendering:** May need to study Homies implementation closely for exact rendering path

## Security Considerations
- URL is opened via `QDesktopServices::openUrl` — no user input in URL construction (uses message metadata), safe from injection

## Next Steps
→ Phase 2: UserInfoPopup calls `setModerationModeUsercard()` (H4)
