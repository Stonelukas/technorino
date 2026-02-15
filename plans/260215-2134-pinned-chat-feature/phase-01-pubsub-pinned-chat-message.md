---
title: "Phase 1: PubSub Pinned Chat Message Model + Manager"
status: pending
priority: P2
effort: 40m
---

# Phase 1: PubSub Pinned Chat Message Model + Manager

## Context Links

- Parent plan: [plan.md](./plan.md)
- Dependencies: None (first phase)

## Overview

Create the PubSub message model for `pinned-chat-updates-v1` topic messages, add the listen method to `PubSub` class, add dispatch logic to `PubSubClient`, and re-export from `PubSubMessages.hpp`.

## Key Insights

- Existing pattern: `PubSubCommunityPointsChannelV1Message` in `pubsubmessages/ChannelPoints.hpp`
- Message model pattern: Type enum + `magic_enum` mapping + `QJsonObject data` + constructor from root JSON
- Manager pattern: `PubSub::listenToChannelPointRewards` formats topic string, calls `this->private_->subscribe(TopicData{...})`
- Dispatch pattern: `PubSubClient::handleMessageResponse` checks `message.topic.startsWith(...)`, parses with `message.toInner<T>()`, invokes signal on `this->manager_`
- PubSub topic string: `pinned-chat-updates-v1.{channelID}`
- Message types from Twitch: `pin-message`, `update-message`, `unpin-message`

## Requirements

### Functional
- Parse incoming `pinned-chat-updates-v1` PubSub messages into a typed struct
- Expose a signal on `PubSub` for pinned chat updates
- Subscribe to the topic when `listenToPinnedChatUpdates(channelID)` is called

### Non-Functional
- Follow existing naming and code style exactly
- INVALID enum variant for unknown types
- Use `magic_enum` customization for kebab-case type strings

## Architecture

```
PubSub WS message
  --> PubSubClient::handleMessageResponse
      checks topic.startsWith("pinned-chat-updates-v1.")
      --> message.toInner<PubSubPinnedChatUpdatesV1Message>()
      --> switch on type:
          pin-message    --> manager_.pinnedChatUpdate.pinned.invoke(data)
          update-message --> manager_.pinnedChatUpdate.updated.invoke(data)
          unpin-message  --> manager_.pinnedChatUpdate.unpinned.invoke(data)
```

## Related Code Files

### Files to Create
- `src/providers/twitch/pubsubmessages/PinnedChat.hpp` - Message model
- `src/providers/twitch/pubsubmessages/PinnedChat.cpp` - Constructor impl

### Files to Modify
- `src/providers/twitch/PubSubManager.hpp` (line 48-58) - Add `pinnedChatUpdate` signal struct + `listenToPinnedChatUpdates` method
- `src/providers/twitch/PubSubManager.cpp` (line 94-103) - Add `listenToPinnedChatUpdates` impl
- `src/providers/twitch/PubSubClient.cpp` (line 163-198) - Add dispatch branch in `handleMessageResponse`
- `src/providers/twitch/PubSubMessages.hpp` (line 8) - Add `#include` for PinnedChat

## Implementation Steps

### Step 1: Create `PinnedChat.hpp`

Create `src/providers/twitch/pubsubmessages/PinnedChat.hpp`:

```cpp
// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include <magic_enum/magic_enum.hpp>
#include <QJsonObject>
#include <QString>

namespace chatterino {

struct PubSubPinnedChatUpdatesV1Message {
    enum class Type {
        PinMessage,
        UpdateMessage,
        UnpinMessage,

        INVALID,
    };

    QString typeString;
    Type type = Type::INVALID;

    QJsonObject data;

    PubSubPinnedChatUpdatesV1Message(const QJsonObject &root);
};

}  // namespace chatterino

template <>
constexpr magic_enum::customize::customize_t magic_enum::customize::enum_name<
    chatterino::PubSubPinnedChatUpdatesV1Message::Type>(
    chatterino::PubSubPinnedChatUpdatesV1Message::Type value) noexcept
{
    switch (value)
    {
        case chatterino::PubSubPinnedChatUpdatesV1Message::Type::PinMessage:
            return "pin-message";
        case chatterino::PubSubPinnedChatUpdatesV1Message::Type::UpdateMessage:
            return "update-message";
        case chatterino::PubSubPinnedChatUpdatesV1Message::Type::UnpinMessage:
            return "unpin-message";
        default:
            return default_tag;
    }
}
```

### Step 2: Create `PinnedChat.cpp`

Create `src/providers/twitch/pubsubmessages/PinnedChat.cpp`:

```cpp
// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "providers/twitch/pubsubmessages/PinnedChat.hpp"

#include "util/QMagicEnum.hpp"

namespace chatterino {

PubSubPinnedChatUpdatesV1Message::PubSubPinnedChatUpdatesV1Message(
    const QJsonObject &root)
    : typeString(root.value("type").toString())
    , data(root.value("data").toObject())
{
    auto oType = qmagicenum::enumCast<Type>(this->typeString);
    if (oType.has_value())
    {
        this->type = oType.value();
    }
}

}  // namespace chatterino
```

### Step 3: Add signal struct and listen method to `PubSubManager.hpp`

After the existing `pointReward` signal struct (line 50), add:

<!-- Updated: Validation Session 1 - signals include channelID from topic -->
```cpp
struct {
    Signal<const QString &, const QJsonObject &> pinned;
    Signal<const QString &, const QJsonObject &> updated;
    Signal<const QString &, const QJsonObject &> unpinned;
} pinnedChatUpdate;

/**
 * Listen to incoming pinned chat updates in the given channel.
 *
 * PubSub topic: pinned-chat-updates-v1.{channelID}
 */
void listenToPinnedChatUpdates(const QString &channelID);
```

### Step 4: Add listen implementation to `PubSubManager.cpp`

After `listenToChannelPointRewards` (line 103), add:

```cpp
void PubSub::listenToPinnedChatUpdates(const QString &channelID)
{
    static const QString topicFormat("pinned-chat-updates-v1.%1");
    assert(!channelID.isEmpty());

    auto topic = topicFormat.arg(channelID);

    qCDebug(chatterinoPubSub) << "Listen to topic" << topic;
    this->private_->subscribe(TopicData{.topic = std::move(topic)});
}
```

### Step 5: Add dispatch in `PubSubClient::handleMessageResponse`

In `PubSubClient.cpp`, at line 163 (start of `handleMessageResponse`), the current code has a single `if` check for `community-points-channel-v1.`. Change it to an if/else-if chain:

```cpp
void PubSubClient::handleMessageResponse(const PubSubMessageMessage &message)
{
    if (message.topic.startsWith("community-points-channel-v1."))
    {
        // ... existing channel points code unchanged ...
    }
    else if (message.topic.startsWith("pinned-chat-updates-v1."))
    {
        auto oInnerMessage =
            message.toInner<PubSubPinnedChatUpdatesV1Message>();
        if (!oInnerMessage)
        {
            qCDebug(chatterinoPubSub)
                << "Malformed pinned-chat-updates-v1 message";
            return;
        }

        const auto &innerMessage = *oInnerMessage;

        // Updated: Validation Session 1 - extract channelID from topic
        auto topicParts = message.topic.split(".");
        assert(topicParts.length() == 2);
        auto channelID = topicParts[1];

        switch (innerMessage.type)
        {
            case PubSubPinnedChatUpdatesV1Message::Type::PinMessage: {
                this->manager_.pinnedChatUpdate.pinned.invoke(
                    channelID, innerMessage.data);
            }
            break;

            case PubSubPinnedChatUpdatesV1Message::Type::UpdateMessage: {
                this->manager_.pinnedChatUpdate.updated.invoke(
                    channelID, innerMessage.data);
            }
            break;

            case PubSubPinnedChatUpdatesV1Message::Type::UnpinMessage: {
                this->manager_.pinnedChatUpdate.unpinned.invoke(
                    channelID, innerMessage.data);
            }
            break;

            case PubSubPinnedChatUpdatesV1Message::Type::INVALID:
            default: {
                qCDebug(chatterinoPubSub)
                    << "Invalid pinned chat event type:"
                    << innerMessage.typeString;
            }
            break;
        }
    }
}
```

### Step 6: Update `PubSubMessages.hpp`

Add the new include after `ChannelPoints.hpp` (line 8):

```cpp
#include "providers/twitch/pubsubmessages/PinnedChat.hpp"  // IWYU pragma: export
```

## Todo List

- [ ] Create `PinnedChat.hpp` message model with Type enum + magic_enum mapping
- [ ] Create `PinnedChat.cpp` with constructor parsing type and data
- [ ] Add `pinnedChatUpdate` signal struct to `PubSub` class
- [ ] Add `listenToPinnedChatUpdates()` method declaration and implementation
- [ ] Add dispatch branch in `PubSubClient::handleMessageResponse`
- [ ] Add `#include` in `PubSubMessages.hpp`

## Success Criteria

- `PubSubPinnedChatUpdatesV1Message` compiles and parses all 3 message types
- `PubSub::listenToPinnedChatUpdates("12345")` subscribes to correct topic string
- `handleMessageResponse` dispatches pin/update/unpin to the correct signal
- No compilation errors when building the project

## Risk Assessment

| Risk | Impact | Mitigation |
|------|--------|------------|
| Twitch deprecates PubSub pinned-chat topic | Medium | Can migrate to EventSub later; PubSub still works |
| Unknown message type from Twitch | Low | INVALID fallback + debug log, same as existing pattern |
