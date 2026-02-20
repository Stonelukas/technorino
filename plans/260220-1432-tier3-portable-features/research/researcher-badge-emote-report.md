# Badge & Emote Provider Research Report
_Date: 2026-02-20_

## Badge Provider Pattern

### Base Class: `util/BadgeRegistry.hpp`
```cpp
class BadgeRegistry {
    std::optional<EmotePtr> getBadge(const UserId &id) const;
    QString registerBadge(const QJsonObject &badgeJson);
    void assignBadgeToUser(const QString &badgeID, const UserId &userID);
protected:
    virtual QString idForBadge(const QJsonObject &) const = 0;
    virtual EmotePtr createBadge(const QString &id, const QJsonObject &) const = 0;
};
```

### Minimal Concrete Implementation: `BttvBadges`
- `providers/bttv/BttvBadges.hpp` — inherits `BadgeRegistry`, overrides 2 methods
- `providers/bttv/BttvBadges.cpp` — `idForBadge` returns URL string, `createBadge` returns Emote with `ImageSet`

### Full Featured: `FfzBadges`
- Multiple badges per user (returns `std::vector<Badge>`)
- `load()` method: `NetworkRequest(url).onSuccess([this](auto result) { ... })`
- Parses JSON, creates `Emote { .name, .images=ImageSet{1x,2x,4x}, .tooltip, .homePage, .id }`

### Registration in `Application.cpp`
```cpp
, ffzBadges(new FfzBadges)      // line 195
, bttvBadges(new BttvBadges)    // line 196
```
+ getter: `FfzBadges *Application::getFfzBadges()`

### MessageBuilder Integration
- `MessageBuilder.cpp:1803-1804`: `appendFfzBadges()`, `appendBttvBadges()` called per message
- `appendBttvBadges(userID)`: single badge lookup via `getBttvBadges()->getBadge({userID})`
- `appendFfzBadges(channel, userID)`: multi-badge via `getFfzBadges()->getUserBadges({userID})`

## Emote Provider Pattern

### Key files for new provider
- `providers/bttv/BttvEmotes.hpp/.cpp` — channel + global emotes
- Lifecycle: `initialize()` → `loadGlobalEmotes()`, `addChannel()` → `loadChannelEmotes()`
- Storage: `std::shared_ptr<const EmoteMap>` for thread-safe access

### Registration in Application
- Instantiated in `Application::Application()` constructor
- Called in `Application::initialize()` for global emote load
- `TwitchChannel` calls provider's `addChannel()` on join

## APIs to Implement

### L1: Folhinha Badges
- GET `https://api.folhinhabot.com/plus`
- Expected: array of `{id, user_id, badge_url, tier}` (4 badge tiers)
- Single badge per user, higher tier takes priority

### L2: Homies Badges (triple source)
- GET `https://chatterinohomies.com/api/badges/list`
- GET `https://itzalex.github.io/badges`
- GET `https://itzalex.github.io/badges2`
- Up to 3 simultaneous badges (one from each source)
- Strategy: 3 separate `BadgeRegistry` instances or combined multi-badge system

### H1: Homies Emotes
- GET `https://itzalex.github.io/emotes`
- Global emotes + per-channel (if API supports it)
- Same `EmoteMap` pattern as BTTV/FFZ

## Settings Pattern
```cpp
// In Settings.hpp
BoolSetting showBadgesFolhinha = {"/appearance/badges/folhinha", true};
BoolSetting showBadgesHomies   = {"/appearance/badges/homies", true};
```
Settings page: checkbox per provider in "Appearance" → "Badges" section.

## Unresolved Questions
- Folhinha API exact response format (no public docs found — inspect leafyrino source)
- Homies Emotes: does `itzalex.github.io/emotes` support per-channel scope?
- L2: FfzBadges uses custom struct; should we extend BadgeRegistry or use a custom multi-badge approach for 3 sources?
