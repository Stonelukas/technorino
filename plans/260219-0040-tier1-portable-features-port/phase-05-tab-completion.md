# Phase 5: Tab Completion

**Context:** [Plan](plan.md) | [Research F/D](research/researcher-forserino-dankerino-report.md) | [Research L/H](research/researcher-leafyrino-homies-report.md)
**Depends on:** Phase 3 (settings must exist)

## Overview
- **Priority:** P2
- **Status:** complete
- **Features:** D1 (lowercase tab-completed usernames), H2 (per-provider emote completion toggles)

## Key Insights
- **D1:** Dankerino adds a 4th `bool lowercaseUsernames` param to `formatUserMention()`. Must update all 2 call sites.
- **H2:** `EmoteSource::initializeFromChannel()` already loads all providers unconditionally. Add `if (getSettings()->enableXXXCompletion)` guards around each provider block.
- Both features are purely additive — no existing behavior changes when settings are default values.

## Related Code Files
- `src/util/Helpers.hpp` — `formatUserMention()` signature
- `src/util/Helpers.cpp` — `formatUserMention()` implementation
- `src/widgets/splits/SplitInput.cpp` — call site for D1
- `src/widgets/helper/ChannelView.cpp` — call site for D1 (context menu mention)
- `src/controllers/completion/sources/EmoteSource.cpp` — H2 provider guards

## Implementation Steps

### 1. Update `formatUserMention()` signature (D1)

**`src/util/Helpers.hpp`** — add 4th param with default:
```cpp
QString formatUserMention(const QString &userName, bool isFirstWord,
                          bool mentionUsersWithComma,
                          bool lowercaseUsernames = false);
```

**`src/util/Helpers.cpp`** — apply at end of function:
```cpp
QString formatUserMention(const QString &userName, bool isFirstWord,
                          bool mentionUsersWithComma, bool lowercaseUsernames)
{
    // ... existing logic ...
    if (lowercaseUsernames)
    {
        result = result.toLower();
    }
    return result;
}
```

> The default `= false` ensures all existing call sites continue to compile unchanged.

### 2. Update call sites to pass `lowercaseUsernames` setting (D1)

**`src/widgets/splits/SplitInput.cpp`** (around line 949):

Find the existing call:
```cpp
formatUserMention(input_, edit.isFirstWord(), mentionComma)
```
Change to:
```cpp
formatUserMention(input_, edit.isFirstWord(), mentionComma,
                  getSettings()->lowercaseUsernames)
```

**`src/widgets/helper/ChannelView.cpp`** (around line 2527 — context menu "Mention" action):

Find and update similarly. Search for: `formatUserMention(` in that file.

### 3. Add emote provider guards in `EmoteSource::initializeFromChannel()` (H2)

Open `src/controllers/completion/sources/EmoteSource.cpp`.

Find the `if (tc)` block where emotes are loaded. Current pattern (abbreviated):
```cpp
// BTTV channel emotes
if (const auto &bttv = tc->bttvEmotes()) { addEmotes(emotes, *bttv, "BTTV"); }
// FFZ channel emotes
if (const auto &ffz = tc->ffzEmotes()) { addEmotes(emotes, *ffz, "FFZ"); }
// 7TV emotes
if (const auto &stv = tc->seventvEmotes()) { addEmotes(emotes, *stv, "7TV"); }
```

Wrap each in the corresponding setting guard:
```cpp
// BTTV channel emotes
if (getSettings()->enableBTTVCompletion) {
    if (const auto &bttv = tc->bttvEmotes()) { addEmotes(emotes, *bttv, "BTTV"); }
}
// FFZ channel emotes
if (getSettings()->enableFFZCompletion) {
    if (const auto &ffz = tc->ffzEmotes()) { addEmotes(emotes, *ffz, "FFZ"); }
}
// 7TV emotes
if (getSettings()->enable7TVCompletion) {
    if (const auto &stv = tc->seventvEmotes()) { addEmotes(emotes, *stv, "7TV"); }
}
```

> **Required (validated):** Also guard global BTTV/FFZ emote blocks (search for `"BTTV"` and `"FFZ"` provider strings in EmoteSource.cpp) — wrap each behind the same setting. Global and channel emotes must both be gated.
<!-- Updated: Validation Session 1 - guard both global AND channel emotes confirmed -->

**Important:** Read the actual `EmoteSource.cpp` structure before writing to ensure exact provider variable names match.

### 4. Verify `formatUserMention` call sites

```bash
grep -rn "formatUserMention" src/
```

Ensure all call sites either:
- Pass the new 4th arg: `getSettings()->lowercaseUsernames`, or
- Rely on the default `= false` (for internal/non-user-facing calls)

## Todo List
- [x]Add 4th param (with default) to `formatUserMention()` in `Helpers.hpp`
- [x]Implement lowercasing at end of `formatUserMention()` in `Helpers.cpp`
- [x]Update `SplitInput.cpp` call site to pass setting
- [x]Update `ChannelView.cpp` call site to pass setting
- [x]Verify no other call sites need updating (`grep -rn "formatUserMention" src/`)
- [x]Wrap BTTV channel emotes in `EmoteSource.cpp` with `enableBTTVCompletion` guard
- [x]Wrap BTTV global emotes in `EmoteSource.cpp` with `enableBTTVCompletion` guard
- [x]Wrap FFZ channel emotes with `enableFFZCompletion` guard
- [x]Wrap FFZ global emotes with `enableFFZCompletion` guard
- [x]Wrap 7TV channel emotes with `enable7TVCompletion` guard
- [x]Wrap 7TV global emotes with `enable7TVCompletion` guard
- [x]Compile check

## Success Criteria
- With `lowercaseUsernames=true`: tab-completing `@Fo` inserts `@forsen` not `@Forsen`
- With `enable7TVCompletion=false`: 7TV emotes don't appear in tab completion list
- Default behavior (all settings at defaults) is identical to before this change

## Risk Assessment
- **Default param:** Using `= false` default is safe and avoids touching unrelated call sites. Clean approach.
- **Emote source exact names:** BTTV/FFZ/7TV variable names in `EmoteSource.cpp` must be verified — don't assume; read the file first.
- **Global vs channel emotes:** Homies guards both global and channel emotes behind the same toggle. Verify if technorino loads global BTTV/FFZ in EmoteSource and guard those too.

## Next Steps
No further phases — all 5 phases complete the Tier 1 port.
