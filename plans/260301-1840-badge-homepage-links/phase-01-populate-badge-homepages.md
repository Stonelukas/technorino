# Phase 01: Populate Badge Homepage URLs

## Overview
- **Priority**: P3
- **Effort**: 30m
- **Status**: complete
- **Depends on**: None

## Context

The `addEmoteContextMenuItems` function in `ChannelView.cpp` (line 124) already checks `emote.homePage.string.isEmpty()` and shows "Copy badge link" / "Open badge link" when populated. All third-party badge providers currently pass `Url{}`.

**Links:**
- Parent plan: [plan.md](./plan.md)
- Context menu code: `src/widgets/helper/ChannelView.cpp:124`

## Homepage URL Strategy

None of the third-party badge APIs return a per-badge URL, so we use provider homepages:

| Provider | Homepage URL | Rationale |
|----------|-------------|-----------|
| **7TV** | `https://7tv.app/` | Main 7TV site |
| **FFZ** | `https://www.frankerfacez.com/` | Main FFZ site |
| **BTTV** | `https://betterttv.com/` | Main BTTV site |
| **Chatterino** | `https://chatterino.com/` | Main Chatterino site |
| **Homies** | `https://chatterinohomies.com/` | Main Homies site |

## Files to Modify

| File | Change |
|------|--------|
| `src/providers/seventv/SeventvBadges.cpp` | Set `.homePage = Url{u"https://7tv.app/"_s}` |
| `src/providers/ffz/FfzBadges.cpp` | Set `.homePage = Url{u"https://www.frankerfacez.com/"_s}` |
| `src/providers/bttv/BttvBadges.cpp` | Set `.homePage = Url{u"https://betterttv.com/"_s}` |
| `src/providers/chatterino/ChatterinoBadges.cpp` | Set `.homePage = Url{u"https://chatterino.com/"_s}` |
| `src/providers/homies/HomiesBadges.cpp` | Set `.homePage = Url{u"https://chatterinohomies.com/"_s}` |

## Implementation Steps

### Step 1: SeventvBadges.cpp

**File**: `src/providers/seventv/SeventvBadges.cpp:29`

Change:
```cpp
.homePage = Url{},
```
To:
```cpp
.homePage = Url{u"https://7tv.app/"_s},
```

### Step 2: FfzBadges.cpp

**File**: `src/providers/ffz/FfzBadges.cpp:90`

Change:
```cpp
.homePage = Url{},
```
To:
```cpp
.homePage = Url{u"https://www.frankerfacez.com/"_s},
```

### Step 3: BttvBadges.cpp

**File**: `src/providers/bttv/BttvBadges.cpp:26`

Change:
```cpp
.homePage = Url{},
```
To:
```cpp
.homePage = Url{u"https://betterttv.com/"_s},
```

### Step 4: ChatterinoBadges.cpp

**File**: `src/providers/chatterino/ChatterinoBadges.cpp:71`

Change:
```cpp
.homePage = Url{},
```
To:
```cpp
.homePage = Url{u"https://chatterino.com/"_s},
```

### Step 5: HomiesBadges.cpp

**File**: `src/providers/homies/HomiesBadges.cpp:72`

Change:
```cpp
.homePage = Url{},
```
To:
```cpp
.homePage = Url{u"https://chatterinohomies.com/"_s},
```

## Todo List

- [ ] Step 1: Set 7TV badge homePage
- [ ] Step 2: Set FFZ badge homePage
- [ ] Step 3: Set BTTV badge homePage
- [ ] Step 4: Set Chatterino badge homePage
- [ ] Step 5: Set Homies badge homePage
- [ ] Verify build compiles cleanly

## Success Criteria

### Automated Verification
- [ ] `cmake --build build --parallel $(nproc)` compiles without errors

### Manual Verification
- [ ] Right-click any third-party badge → "Copy badge link" and "Open badge link" visible
- [ ] Links open correct provider homepage
- [ ] Twitch badge links still work (unchanged)

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Qt string literal compatibility | Very Low | Low | All files already use `Qt::StringLiterals` or `u""` patterns |
| Provider URL changes | Very Low | Low | Static homepages rarely change |
