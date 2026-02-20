# Phase 3: Homies Badges + Emotes (L2 + H1)

## Context Links
- Plan: [plan.md](plan.md)
- Research: [researcher-badge-emote-report.md](research/researcher-badge-emote-report.md)
- Research: [researcher-status-check-report.md](research/researcher-status-check-report.md)
- Source: PORTABLE_FEATURES.md §L2, §H1

## Overview
- **Priority**: P2
- **Status**: complete
- **Description**: L2 adds badges from 3 Homies API sources (up to 3 simultaneous badges per user). H1 adds global Homies emotes from `itzalex.github.io/emotes`.

## Key Insights
- Badge pattern: inherit `BadgeRegistry`, override `idForBadge` + `createBadge`, add `load()` + registration in `Application.cpp`
- L2 has **3 sources** → simplest approach: one `HomiesBadges` class with 3 internal `BadgeRegistry` maps (or 3 separate instances), returning up to 3 badges
- H1 emotes follow BTTV global emote pattern: `load()` → populate `EmoteMap`, no per-channel needed (global only)
- `appendXxxBadges()` in `MessageBuilder.cpp` handles rendering; multi-badge returns vector
- `showBadgesHomies` / no setting for emotes (always show, or reuse H2's per-provider toggle)

## Requirements

### L2: Homies Badges
- Fetch from 3 endpoints simultaneously on startup
- Up to 3 badges per user (one from each source)
- `showBadgesHomies` BoolSetting to toggle
- APIs:
  1. `https://chatterinohomies.com/api/badges/list`
  2. `https://itzalex.github.io/badges`
  3. `https://itzalex.github.io/badges2`

### H1: Homies Emotes
- Fetch global emote set from `https://itzalex.github.io/emotes`
- Display inline with BTTV/FFZ/7TV emotes
- Autocomplete integration (respect H2's `enableHomiesCompletion` setting — already present)

## Architecture

```
src/providers/homies/
  HomiesBadges.hpp/.cpp   — multi-source badge provider
  HomiesEmotes.hpp/.cpp   — global emote provider

Application.hpp/cpp
  + HomiesBadges *homiesBadges_
  + HomiesEmotes *homiesEmotes_
  + HomiesBadges *getHomiesBadges()
  + HomiesEmotes *getHomiesEmotes()

MessageBuilder.cpp
  + appendHomiesBadges(userID)   — called alongside appendBttvBadges()
  + hook HomiesEmotes into emote lookup

Settings.hpp
  + showBadgesHomies BoolSetting
```

### HomiesBadges Design
<!-- Updated: Validation Session 1 - extend BadgeRegistry base with getUserBadges() virtual -->

**Extend `util/BadgeRegistry.hpp`** to add a virtual multi-badge method:
```cpp
// BadgeRegistry.hpp — new virtual (default impl wraps existing getBadge())
virtual std::vector<EmotePtr> getUserBadges(const UserId &id) const {
    if (auto badge = this->getBadge(id)) return {*badge};
    return {};
}
```

`HomiesBadges` overrides `getUserBadges()` to return up to 3 badges (one per source).
Internal 3-map design preserved, but now accessed via the base class virtual.

```cpp
class HomiesBadges : public BadgeRegistry {
    void load();
    std::vector<EmotePtr> getUserBadges(const UserId &id) const override;
private:
    std::unordered_map<QString, EmotePtr> homiesMap_;
    std::unordered_map<QString, EmotePtr> itzAlexMap_;
    std::unordered_map<QString, EmotePtr> itzAlex2Map_;
    mutable std::shared_mutex mutex_;
    void loadSource(const QString &url,
                    std::unordered_map<QString, EmotePtr> &map,
                    const QString &tooltipName);
};
```

**MessageBuilder** `appendHomiesBadges()` calls `getUserBadges()` — same pattern as FfzBadges.
Other providers (BTTV, Homies) can now also benefit from the virtual for future multi-badge.

### HomiesEmotes Design
Follows `BttvEmotes` global pattern:
```cpp
class HomiesEmotes {
    void loadGlobalEmotes();
    std::shared_ptr<const EmoteMap> emotes() const;
private:
    Atomic<std::shared_ptr<const EmoteMap>> globalEmotes_;
};
```

## Related Code Files
- **Modify**: `src/util/BadgeRegistry.hpp` — add `virtual getUserBadges()` with default impl
- **Create**: `src/providers/homies/HomiesBadges.hpp`
- **Create**: `src/providers/homies/HomiesBadges.cpp`
- **Create**: `src/providers/homies/HomiesEmotes.hpp`
- **Create**: `src/providers/homies/HomiesEmotes.cpp`
- **Modify**: `src/Application.hpp` — add members + getters
- **Modify**: `src/Application.cpp` — instantiate + register; call `load()` in `initialize()`
- **Modify**: `src/messages/MessageBuilder.cpp` — add `appendHomiesBadges()`, hook emotes
- **Modify**: `src/messages/MessageBuilder.hpp` — declare `appendHomiesBadges()`
- **Modify**: `src/singletons/Settings.hpp` — add `showBadgesHomies`
- **Modify**: `src/CMakeLists.txt` — add new source files

## Implementation Steps

1. **HomiesBadges.hpp** — declare class with 3 maps + mutex + `load()` + `getUserBadges()`

2. **HomiesBadges.cpp** — implement `loadSource()`:
   ```cpp
   void HomiesBadges::loadSource(
       const QString &url,
       std::unordered_map<QString, EmotePtr> &targetMap,
       const QString &tooltipName)
   {
       NetworkRequest(url).onSuccess([this, &targetMap, tooltipName](auto result) {
           auto json = result.parseJsonArray();
           std::unique_lock lock(this->mutex_);
           for (const auto &entry : json) {
               auto obj = entry.toObject();
               auto userId = obj["id"].toString();  // adjust per actual API
               auto imgUrl = obj["image_url"].toString();
               auto emote = Emote{
                   .name = EmoteName{u"homies:" % tooltipName},
                   .images = ImageSet(Image::fromUrl(Url{imgUrl}, 18.0/72.0)),
                   .tooltip = Tooltip{tooltipName},
                   .id = EmoteId{userId},
               };
               targetMap[userId] = std::make_shared<const Emote>(std::move(emote));
           }
       }).execute();
   }
   void HomiesBadges::load() {
       this->loadSource("https://chatterinohomies.com/api/badges/list",
                        this->homiesMap_, "Chatterino Homie");
       this->loadSource("https://itzalex.github.io/badges",
                        this->itzAlexMap_, "itzAlex Badge");
       this->loadSource("https://itzalex.github.io/badges2",
                        this->itzAlex2Map_, "itzAlex Badge 2");
   }
   ```

3. **HomiesBadges.cpp** — implement `getUserBadges()`:
   ```cpp
   std::vector<EmotePtr> HomiesBadges::getUserBadges(const UserId &id) const {
       std::shared_lock lock(this->mutex_);
       std::vector<EmotePtr> result;
       for (auto *map : {&homiesMap_, &itzAlexMap_, &itzAlex2Map_}) {
           auto it = map->find(id.string);
           if (it != map->end()) result.push_back(it->second);
       }
       return result;
   }
   ```

4. **HomiesEmotes.cpp** — implement `loadGlobalEmotes()` using `NetworkRequest` to `itzalex.github.io/emotes`, parse into `EmoteMap`, store in `globalEmotes_`.

5. **Application.cpp** — in constructor:
   ```cpp
   , homiesBadges_(new HomiesBadges)
   , homiesEmotes_(new HomiesEmotes)
   ```
   In `initialize()`:
   ```cpp
   this->homiesBadges_->load();
   this->homiesEmotes_->loadGlobalEmotes();
   ```

6. **MessageBuilder.cpp** — add `appendHomiesBadges()`:
   ```cpp
   void MessageBuilder::appendHomiesBadges(const QString &userID) {
       if (!getSettings()->showBadgesHomies) return;
       for (const auto &badge :
            getApp()->getHomiesBadges()->getUserBadges({userID})) {
           this->appendBadge(badge);
       }
   }
   ```
   Call it near line 1803 alongside `appendBttvBadges()`.
   For emotes: hook `getHomiesEmotes()->emotes()` into the emote lookup chain (same pattern as BTTV global emotes).

7. **Settings.hpp** — add:
   ```cpp
   BoolSetting showBadgesHomies = {"/appearance/badges/homies", true};
   ```

8. **CMakeLists.txt** — add 4 new `.cpp` files under `src/providers/homies/`.

9. **Build** — resolve API format mismatches by inspecting actual JSON responses.

## Todo List
- [x] Add `virtual getUserBadges()` to `util/BadgeRegistry.hpp`
- [x] Create `HomiesBadges.hpp` + `.cpp`
- [x] Create `HomiesEmotes.hpp` + `.cpp`
- [x] Register in `Application.hpp/.cpp`
- [x] Add `appendHomiesBadges()` to `MessageBuilder`
- [x] Hook `HomiesEmotes` into emote lookup
- [x] Add `showBadgesHomies` setting
- [x] Update `CMakeLists.txt`
- [x] Inspect actual API JSON format and adjust parsers
- [x] Build + test: verify badges/emotes appear in chat

## Success Criteria
- Homies badge(s) appear for users with entries in any of the 3 APIs
- Multiple badges shown simultaneously for users in multiple sources
- Homies emotes usable in chat with tab-completion (respects `enableHomiesCompletion`)
- `showBadgesHomies` toggle works
- No crashes when APIs are unreachable (graceful failure)

## Risk Assessment
- **Risk**: API response format unknown — inspect leafyrino source or fetch manually before implementation
- **Risk**: `itzalex.github.io` may not actually have a `/emotes` endpoint — verify before Phase 3
- **Mitigation**: wrap all network callbacks with null-checks; use `.timeout(5000)` on requests

## Security Considerations
- All URLs are HTTPS — safe
- Parse defensively: `obj["key"].toString()` with fallback defaults

## Next Steps
- Phase 4: Rainbow Username Colors
