---
title: "Tier 3 Portable Features"
description: "Port medium-high effort features: rate limit controls, custom tab colors, Homies badges/emotes, rainbow colors"
status: complete
priority: P2
effort: 9.75h
branch: feat/ipc-name-tab-sync
tags: [tier3, badges, emotes, ui, rate-limit, rainbow]
created: 2026-02-20
completed: 2026-02-20
---

# Tier 3 Portable Features

## Scope

**Implementing (5 features, 4 phases):**

| Phase | Feature | Effort |
|-------|---------|--------|
| [Phase 1](phase-01-rate-limit-controls.md) | D3: Configurable Rate Limit Delays | ~45m |
| [Phase 2](phase-02-custom-tab-colors.md) | L10: Custom Tab Colors | ~2h |
| [Phase 3](phase-03-homies-badges-emotes.md) | L2+H1: Homies Badges + Emotes | ~3h |
| [Phase 4](phase-04-rainbow-username-colors.md) | F1+F2: Rainbow Username Colors + Default Color | ~4h |

**Excluded (already implemented):**
- L22 `/prediction`, `/poll` — already registered in `CommandController.cpp`
- L17 Markdown in User Notes — already in `EditUserNotesDialog.cpp`
- L20 Emoji categories — section-header approach already present
- L1 Folhinha Badges — not needed

## Status

| Phase | Status | Progress |
|-------|--------|----------|
| Phase 1: Rate Limit Controls | `complete` | 100% |
| Phase 2: Custom Tab Colors | `complete` | 100% |
| Phase 3: Homies Badges + Emotes | `complete` | 100% |
| Phase 4: Rainbow Colors | `complete` | 100% |

## Key References
- Research: [`research/researcher-status-check-report.md`](research/researcher-status-check-report.md)
- Badge pattern: [`research/researcher-badge-emote-report.md`](research/researcher-badge-emote-report.md)
- UI/settings: [`research/researcher-ui-widgets-report.md`](research/researcher-ui-widgets-report.md)
- Source reference: `PORTABLE_FEATURES.md` §Tier 3

## Dependencies
- Phases 1–3 independent, can be done in any order
- Phase 4 depends on nothing, but most complex — do last

## Validation Log

### Session 1 — 2026-02-20
**Trigger:** Initial plan creation
**Questions asked:** 4

#### Questions & Answers

1. **[Architecture]** Phase 4 (Rainbow): fire-and-forget vs callback-gated send for color update?
   - Options: Fire-and-forget | Callback-gated send | Pre-update on previous message
   - **Answer:** Fire-and-forget (Recommended)
   - **Rationale:** Simpler code, matches Forserino behavior; occasional color race is cosmetic and acceptable.

2. **[Architecture]** Phase 3 (Homies Badges L2): single class with 3 maps vs 3 separate registries vs extend BadgeRegistry base?
   - Options: Single HomiesBadges class | 3 separate BadgeRegistry subclasses | Extend BadgeRegistry
   - **Answer:** Extend BadgeRegistry to support multiple badges per user
   - **Rationale:** Cleanest long-term design. `getUserBadges()` as virtual method on base class enables any future multi-badge provider. Requires touching `util/BadgeRegistry.hpp` but scoped change.

3. **[Scope]** Phase 1 (Rate Limits F3): full bypass in normal UI, hidden setting, or skip F3?
   - Options: Normal UI with warning | Hidden setting | Skip F3, D3 only
   - **Answer:** Skip F3 entirely — only implement D3 (configurable delays)
   - **Rationale:** D3 is safer and more useful for power users. F3 poses account ban risk; not worth the liability.

4. **[Architecture]** Phase 2 (Tab Colors): auto-invert text vs always theme color vs tint?
   - Options: Auto-invert text | Always theme text | Tint existing text
   - **Answer:** Auto-invert text (Recommended)
   - **Rationale:** Guarantees readability for any custom color. Use luminance threshold (128) to pick dark/light text.

#### Confirmed Decisions
- Rainbow send: fire-and-forget
- Homies badge base: extend `BadgeRegistry` with `getUserBadges()` virtual
- Phase 1 scope: D3 only (F3 dropped)
- Tab text: luminance-based auto-invert

#### Action Items
- [ ] Update Phase 1: remove F3, rename to "D3: Configurable Rate Limit Delays"
- [ ] Update Phase 3: redesign around extended BadgeRegistry base class
- [ ] Update Phase 2: add luminance-based text inversion to paintEvent steps
- [ ] Update plan.md scope table

#### Impact on Phases
- Phase 1: Remove F3 scope entirely — settings, code change, and UI for bypass. Only D3 remains.
- Phase 3: Architecture change — add `virtual std::vector<EmotePtr> getUserBadges(const UserId &id)` to `BadgeRegistry`; `HomiesBadges` overrides it; `appendBadges()` in MessageBuilder uses the virtual method.
- Phase 2: paintEvent must compute `luminance = 0.299*r + 0.587*g + 0.114*b`; use dark text if luminance > 128.
