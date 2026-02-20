# Phase 1: IVR + Helix API Extensions

**Context:** [Plan](plan.md) | [Research F/D](research/researcher-forserino-dankerino-report.md) | [Research L/H](research/researcher-leafyrino-homies-report.md)

## Overview
- **Priority:** P1 — must complete before Phase 2
- **Status:** complete
- **Features:** F4 (ban reason), F6 (bio), F7 (user color), F8 (extended sub), L3 (chatter count), L4 (last live)

## Key Insights
- `IvrResolve` gets 4 new fields: `banReason`, `userBio`, `chatterCount`, `lastBroadcastStartedAt` — all from existing `/v2/twitch/user` endpoint, no new API call
- `IvrSubage` gets 4 new fields: `daysRemaining`, `endsAt`, `isGifted`, `giftedBy` — from existing `/v2/twitch/subage` endpoint
- F7 requires adding `HelixColor` struct and `getUserColor()` to Helix API (not present in technorino)

## Related Code Files
- `src/providers/IvrApi.hpp` — structs to modify
- `src/providers/IvrApi.cpp` — no changes needed (struct parses from existing response)
- `src/providers/twitch/api/Helix.hpp` — add `HelixColor`, `getUserColor()`
- `src/providers/twitch/api/Helix.cpp` — implement `getUserColor()`

## Implementation Steps

### 1. Extend `IvrSubage` in `IvrApi.hpp`

Add to struct after `followingSince`:
```cpp
const int daysRemaining;
const QString endsAt;
const bool isGifted;
const QString giftedBy;
```

Add to constructor initializer list:
```cpp
, daysRemaining(root.value("cumulative").toObject().value("daysRemaining").toInt())
, endsAt(root.value("meta").toObject().value("endsAt").toString())
, isGifted(!root.value("meta").toObject().value("giftMeta").isNull())
, giftedBy(root.value("meta").toObject().value("giftMeta").toObject()
      .value("gifter").isNull()
      ? "anonymous"
      : root.value("meta").toObject().value("giftMeta").toObject()
            .value("gifter").toObject().value("login").toString())
```

### 2. Extend `IvrResolve` in `IvrApi.hpp`

Add to struct after existing bool fields:
```cpp
const QString banReason;
const QString userBio;
const int chatterCount;
const QString lastBroadcastStartedAt;
```

Add to constructor (all from `arr.at(0).toObject()`):
```cpp
, banReason(arr.at(0).toObject().value("banReason").toString().isEmpty()
      ? QString() : arr.at(0).toObject().value("banReason").toString())
, userBio(arr.at(0).toObject().value("bio").toString())
, chatterCount(arr.at(0).toObject().value("chatterCount").isNull()
      ? -1 : arr.at(0).toObject().value("chatterCount").toInt())
, lastBroadcastStartedAt(arr.at(0).toObject()
      .value("lastBroadcast").toObject()
      .value("startedAt").toString())
```

> Note: IVR `/v2/twitch/user` already returns these fields. Verify with live API docs at https://api.ivr.fi/v2/docs

### 3. Add `HelixColor` struct to `Helix.hpp`

Add near other Helix structs:
```cpp
struct HelixColor {
    const QString userColor;
    explicit HelixColor(const QString &color) : userColor(color) {}
    explicit HelixColor(QJsonObject jsonObject)
        : userColor(jsonObject.value("color").toString()) {}
};
```

### 4. Add `getUserColor()` declaration to `Helix.hpp`

In the `HelixChatApi` or `Helix` class (follow existing pattern):
```cpp
// https://dev.twitch.tv/docs/api/reference/#get-user-chat-color
virtual void getUserColor(
    QString userId,
    ResultCallback<HelixColor> successCallback,
    HelixFailureCallback failureCallback);
```

### 5. Implement `getUserColor()` in `Helix.cpp`

```cpp
void Helix::getUserColor(
    QString userId,
    ResultCallback<HelixColor> successCallback,
    HelixFailureCallback failureCallback)
{
    QUrlQuery urlQuery;
    urlQuery.addQueryItem("user_id", userId);
    this->makeGet("chat/color", urlQuery)
        .onSuccess([successCallback](auto result) {
            auto data = result.parseJson().value("data").toArray();
            if (data.isEmpty()) return;
            successCallback(HelixColor(data.at(0).toObject()));
        })
        .onError([failureCallback](auto result) {
            failureCallback(result.status());
        })
        .execute();
}
```

## Todo List
- [x]Add 4 fields to `IvrSubage`
- [x]Add 4 fields to `IvrResolve`
- [x]Add `HelixColor` struct to `Helix.hpp`
- [x]Add `getUserColor()` declaration to `Helix.hpp`
- [x]Implement `getUserColor()` in `Helix.cpp`
- [x]Compile check: `cmake --build build --parallel $(nproc)`

## Success Criteria
- Compiles without errors
- `IvrSubage` has `daysRemaining`, `endsAt`, `isGifted`, `giftedBy`
- `IvrResolve` has `banReason`, `userBio`, `chatterCount`, `lastBroadcastStartedAt`
- `Helix` exposes `getUserColor()` returning `HelixColor`

## Risk Assessment
- **JSON keys:** IVR API may not expose `banReason`/`bio` for all users — handle empty strings gracefully (already done via fallback)
- **Helix mock:** If tests mock `Helix`, need to add `getUserColor` to mock class too

## Next Steps
→ Phase 2: UserInfoPopup Enhancements (consumes all new fields)
