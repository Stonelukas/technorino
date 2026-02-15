---
title: "Phase 2: TwitchChannel Integration"
status: pending
priority: P2
effort: 30m
---

# Phase 2: TwitchChannel Integration

## Context Links

- Parent plan: [plan.md](./plan.md)
- Depends on: [Phase 1](./phase-01-pubsub-pinned-chat-message.md) (message model + PubSub signals)

## Overview

Add a `PinnedChat` data struct to `TwitchChannel`, expose getter/setter/signal, subscribe to the PubSub topic in `refreshPubSub`, and wire the PubSub signals through `TwitchIrcServer::initialize` to route pinned chat events to the correct channel.

## Key Insights

- `TwitchChannel::refreshPubSub()` at line 1554 of `TwitchChannel.cpp` calls `getApp()->getTwitchPubSub()->listenToChannelPointRewards(roomId)` -- add `listenToPinnedChatUpdates` right after (line 1569)
- Signal wiring pattern: `TwitchIrcServer::initialize()` at line 231 connects `getApp()->getTwitchPubSub()->pointReward.redeemed` to a lambda that finds the channel by ID and calls a method on it. Follow the same pattern for all 3 pinned chat signals.
- The PubSub JSON `data` for pin-message contains `data.pinned_by.id`, `data.pinned_by.display_name`, `data.message.content.fragments[].text`, `data.message.starts_at`, `data.message.ends_at`, `data.message.sent_at`, `data.message.updated_at`
- The unpin-message `data` only contains the channel/message identifiers -- we clear the pinned chat
- The update-message `data` updates `ends_at` and `updated_at` on the existing pin
- Use `std::optional<PinnedChat>` for the stored state; `std::nullopt` means no pin active

## Requirements

### Functional
- Store pinned chat state in TwitchChannel
- Emit `pinnedChatChanged` signal when state changes (pin, update, unpin)
- Parse PubSub JSON into `PinnedChat` struct
- Subscribe to `pinned-chat-updates-v1.{roomId}` topic

### Non-Functional
- Thread-safe access to pinned chat state (use `UniqueAccess` or `Atomic`)
- `postToThread` for signal handlers (same as existing channel point reward pattern)

## Architecture

```
TwitchIrcServer::initialize()
  connects PubSub::pinnedChatUpdate.pinned --> find channel by ID --> channel->setPinnedChat(parsed)
  connects PubSub::pinnedChatUpdate.updated --> find channel by ID --> channel->updatePinnedChat(parsed)
  connects PubSub::pinnedChatUpdate.unpinned --> find channel by ID --> channel->clearPinnedChat()

TwitchChannel:
  PinnedChat struct { pinnedBy{id, displayName}, message, startsAt, endsAt(optional), sentAt }
  UniqueAccess<std::optional<PinnedChat>> pinnedChat_
  getPinnedChat() -> std::optional<PinnedChat>
  setPinnedChat(PinnedChat) / clearPinnedChat()
  pajlada::Signals::NoArgSignal pinnedChatChanged
```

## Related Code Files

### Files to Modify
- `src/providers/twitch/TwitchChannel.hpp` (line 89-552)
  - Add `PinnedChat` struct (public, near `StreamStatus` at line 95)
  - Add `getPinnedChat()`, `setPinnedChat()`, `clearPinnedChat()` public methods
  - Add `pinnedChatChanged` signal (public, near `streamStatusChanged` at line 314)
  - Add `UniqueAccess<std::optional<PinnedChat>> pinnedChat_` private member
- `src/providers/twitch/TwitchChannel.cpp` (line 1554-1569)
  - Add `listenToPinnedChatUpdates(roomId)` call in `refreshPubSub()`
  - Implement `setPinnedChat()`, `clearPinnedChat()`, `getPinnedChat()`
- `src/providers/twitch/TwitchIrcServer.cpp` (line 223-257)
  - Wire all 3 PubSub pinned chat signals in `initialize()`

## Implementation Steps

### Step 1: Add PinnedChat struct to TwitchChannel.hpp

Add after the `RoomModes` struct (around line 164), before the constructor:

<!-- Updated: Validation Session 1 - timestamps changed from QDateTime to int (epoch seconds) -->
```cpp
struct PinnedChat {
    struct PinnedBy {
        QString id;
        QString displayName;
    };

    PinnedBy pinnedBy;
    QString message;

    int startsAt = 0;
    int updatedAt = 0;
    std::optional<int> endsAt;
    int sentAt = 0;
};
```

### Step 2: Add public methods and signal to TwitchChannel.hpp

Add near the existing signal declarations (around line 314, after `roomModesChanged`):

<!-- Updated: Validation Session 1 - updatePinnedChat uses int not QDateTime -->
```cpp
/// Emitted when a pinned chat message is set, updated, or cleared
pajlada::Signals::NoArgSignal pinnedChatChanged;

std::optional<PinnedChat> getPinnedChat() const;
void setPinnedChat(const PinnedChat &pin);
void updatePinnedChat(std::optional<int> endsAt, int updatedAt);
void clearPinnedChat();
```

### Step 3: Add private member to TwitchChannel.hpp

Add in the private data section (around line 490, near `channelPointRewards_`):

```cpp
UniqueAccess<std::optional<PinnedChat>> pinnedChat_;
```

### Step 4: Implement methods in TwitchChannel.cpp

Add before or after `refreshPubSub()`:

```cpp
std::optional<TwitchChannel::PinnedChat> TwitchChannel::getPinnedChat() const
{
    return *this->pinnedChat_.accessConst();
}

void TwitchChannel::setPinnedChat(const PinnedChat &pin)
{
    {
        auto access = this->pinnedChat_.access();
        *access = pin;
    }
    this->pinnedChatChanged.invoke();
}

<!-- Updated: Validation Session 1 - int timestamps -->
void TwitchChannel::updatePinnedChat(std::optional<int> endsAt, int updatedAt)
{
    {
        auto access = this->pinnedChat_.access();
        if (access->has_value())
        {
            (*access)->endsAt = endsAt;
            (*access)->updatedAt = updatedAt;
        }
    }
    this->pinnedChatChanged.invoke();
}

void TwitchChannel::clearPinnedChat()
{
    {
        auto access = this->pinnedChat_.access();
        *access = std::nullopt;
    }
    this->pinnedChatChanged.invoke();
}
```

### Step 5: Add subscribe call in refreshPubSub()

In `TwitchChannel::refreshPubSub()`, right after line 1569 (`listenToChannelPointRewards`):

```cpp
getApp()->getTwitchPubSub()->listenToPinnedChatUpdates(roomId);
```

### Step 6: Wire signals in TwitchIrcServer::initialize()

<!-- Updated: Validation Session 1 - channel_id from topic string; int timestamps -->

**IMPORTANT: Channel ID extraction.** The PubSubClient dispatch must pass the channel ID (parsed from topic) alongside the data. Modify the Phase 1 signal signatures from `Signal<const QJsonObject &>` to `Signal<const QString &, const QJsonObject &>` where the first arg is channelID extracted from the topic.

**Phase 1 signal change needed:**
```cpp
struct {
    Signal<const QString &, const QJsonObject &> pinned;
    Signal<const QString &, const QJsonObject &> updated;
    Signal<const QString &, const QJsonObject &> unpinned;
} pinnedChatUpdate;
```

**Phase 1 dispatch change needed** (in PubSubClient::handleMessageResponse):
```cpp
auto topicParts = message.topic.split(".");
assert(topicParts.length() == 2);
auto channelID = topicParts[1];
// Then invoke: this->manager_.pinnedChatUpdate.pinned.invoke(channelID, innerMessage.data);
```

In `TwitchIrcServer::initialize()`, after the existing `pointReward.redeemed` connection (after line 256), add three signal connections:

```cpp
// Pinned chat: pin
this->signalHolder.managedConnect(
    getApp()->getTwitchPubSub()->pinnedChatUpdate.pinned,
    [this](const auto &channelID, const auto &data) {
        auto pinnedBy = data.value("pinned_by").toObject();
        auto msg = data.value("message").toObject();

        // Concatenate fragment texts
        QString messageText;
        auto fragments = msg.value("content").toObject()
                             .value("fragments").toArray();
        for (const auto &frag : fragments)
        {
            messageText += frag.toObject().value("text").toString();
        }

        TwitchChannel::PinnedChat pin;
        pin.pinnedBy.id = pinnedBy.value("id").toString();
        pin.pinnedBy.displayName =
            pinnedBy.value("display_name").toString();
        pin.message = messageText;
        pin.startsAt = msg.value("starts_at").toInt();
        pin.updatedAt = msg.value("updated_at").toInt();
        pin.sentAt = msg.value("sent_at").toInt();
        auto endsAtVal = msg.value("ends_at");
        if (!endsAtVal.isUndefined() && !endsAtVal.isNull())
        {
            pin.endsAt = endsAtVal.toInt();
        }

        auto chan = this->getChannelOrEmptyByID(channelID);
        postToThread([chan, pin] {
            if (isAppAboutToQuit())
            {
                return;
            }
            if (auto *channel = dynamic_cast<TwitchChannel *>(chan.get()))
            {
                channel->setPinnedChat(pin);
            }
        });
    });

// Pinned chat: update
this->signalHolder.managedConnect(
    getApp()->getTwitchPubSub()->pinnedChatUpdate.updated,
    [this](const auto &channelID, const auto &data) {
        auto msg = data.value("message").toObject();
        auto updatedAt = msg.value("updated_at").toInt();
        std::optional<int> endsAt;
        auto endsAtVal = msg.value("ends_at");
        if (!endsAtVal.isUndefined() && !endsAtVal.isNull())
        {
            endsAt = endsAtVal.toInt();
        }

        auto chan = this->getChannelOrEmptyByID(channelID);
        postToThread([chan, endsAt, updatedAt] {
            if (isAppAboutToQuit())
            {
                return;
            }
            if (auto *channel = dynamic_cast<TwitchChannel *>(chan.get()))
            {
                channel->updatePinnedChat(endsAt, updatedAt);
            }
        });
    });

// Pinned chat: unpin
this->signalHolder.managedConnect(
    getApp()->getTwitchPubSub()->pinnedChatUpdate.unpinned,
    [this](const auto &channelID, const auto & /*data*/) {
        auto chan = this->getChannelOrEmptyByID(channelID);
        postToThread([chan] {
            if (isAppAboutToQuit())
            {
                return;
            }
            if (auto *channel = dynamic_cast<TwitchChannel *>(chan.get()))
            {
                channel->clearPinnedChat();
            }
        });
    });
```

## Todo List

- [ ] Add `PinnedChat` struct to `TwitchChannel.hpp`
- [ ] Add `getPinnedChat()`, `setPinnedChat()`, `updatePinnedChat()`, `clearPinnedChat()` declarations
- [ ] Add `pinnedChatChanged` signal
- [ ] Add `UniqueAccess<std::optional<PinnedChat>> pinnedChat_` member
- [ ] Implement getter/setter/clear methods in `TwitchChannel.cpp`
- [ ] Add `listenToPinnedChatUpdates(roomId)` call in `refreshPubSub()`
- [ ] Wire all 3 PubSub signals in `TwitchIrcServer::initialize()`
- [ ] Add necessary includes (`QDateTime`, `QJsonArray`)

## Success Criteria

- `TwitchChannel::setPinnedChat()` stores the pin and emits `pinnedChatChanged`
- `TwitchChannel::clearPinnedChat()` clears state and emits signal
- `refreshPubSub()` subscribes to pinned chat topic
- Signal wiring routes PubSub events to the correct TwitchChannel instance
- Compiles without errors

## Risk Assessment

| Risk | Impact | Mitigation |
|------|--------|------------|
| channel_id not in expected JSON path | High | Multiple fallback paths; verify with real PubSub payload or parse from topic string |
| Thread safety on pinnedChat_ access | Medium | Using `UniqueAccess` (same pattern as `streamStatus_`, `roomModes`) |
| Signal emitted before UI is connected | Low | Qt/pajlada signals are safe to invoke with no listeners |

## Security Considerations

- No user-controlled input is executed; all data is display-only
- PubSub messages are already authenticated by the WebSocket connection
