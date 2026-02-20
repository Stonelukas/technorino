# Development Roadmap

Strategic roadmap for technorino features, tracking progress from upstream and portable forks.

## Current Status

**Last Updated:** 2026-02-20
**Current Branch:** feat/ipc-name-tab-sync
**Active Work:** Tier 3 Portable Features (100% complete)

## Milestones

### Tier 1 Portable Features — COMPLETE (2026-02-19)

Foundational features from leafyrino, dankerino, and chatterino7.

| ID | Feature | Source | Status |
|----|---------|--------|--------|
| F4 | 7TV paints & cosmetics | chatterino7 | ✓ Done |
| F6 | FFZ 4x images | chatterino7 | ✓ Done |
| F7 | Personal emote preview | chatterino7 | ✓ Done |
| F8 | Animated avatars | chatterino7 | ✓ Done |
| D1 | Dankerino cosmetics | dankerino | ✓ Done |
| H2 | Quick tab scroll | leafyrino | ✓ Done |
| H4 | Split dragging | leafyrino | ✓ Done |
| L3 | Custom emote scale | leafyrino | ✓ Done |
| L4 | Message hover actions | leafyrino | ✓ Done |
| L8 | Automatic chat collapse | leafyrino | ✓ Done |

**Progress:** 10/10 (100%)
**Notes:** IPC infrastructure and tab sync wired in alongside tier 1.

---

### Tier 2 Portable Features — COMPLETE (2026-02-20)

Advanced features extending chat moderation, settings, and UX.

| Phase | ID | Feature | Effort | Status | Notes |
|-------|----|---------|---------|----|-------|
| 1 | D2 | Bridge impersonation | 1h | ✓ Done | Moderation/Ignore tab UI |
| 2 | L5 | Search engine selection | 2h | ✓ Done | Settings + context menu |
| 3 | L11 | Send wait timer | 2.5h | ✓ Done | Channel base signal |
| 4 | L7 | Mnemonic buttons | 2h | ✓ Done | Alt+Key shortcuts |
| 5 | L21 | Low trust commands | 3.5h | ✓ Done | /monitor, /restrict, etc. |
| 6 | H3 | Highlight channel filter | 5h | ✓ Done | Checkbox dialog, model columns |

**Progress:** 6/6 (100%) | **Total Effort:** ~16h
**Completion Date:** 2026-02-20
**Pre-existing Features (Already Done):**
- L13: Stream title in live messages
- L16: Sort tabs alphabetically
- L23: Enhanced /clip with duration
- L9: Avatar menu channel logs
- L18: Close multiple visible tabs

---

### Tier 3 Portable Features — COMPLETE (2026-02-20)

Medium-high effort features extending moderation, badges, and chat customization.

| Phase | ID | Feature | Effort | Status | Notes |
|-------|----|---------|---------|----|-------|
| 1 | D3 | Configurable rate limit delays | 45m | ✓ Done | SpinBox UI controls |
| 2 | L10 | Custom tab colors | 2h | ✓ Done | Right-click color picker, JSON persistence |
| 3 | L2 + H1 | Homies badges + emotes | 3h | ✓ Done | 3-source badges, extended BadgeRegistry |
| 4 | F1 + F2 | Rainbow username colors + default | 4h | ✓ Done | HSL cycling, named color fallback, restore |

**Progress:** 4/4 (100%) | **Total Effort:** ~9.75h
**Completion Date:** 2026-02-20

---

### Tier 4+ Candidate Features — PLANNED

Features identified for future consideration. Prioritized by complexity and demand.

| ID | Feature | Source | Complexity | Notes |
|----|---------|--------|-----------|-------|
| L6 | Message timestamps | leafyrino | Low | Per-message or header stamp |
| L15 | Auto-login remembered channels | leafyrino | Medium | Token + settings storage |
| H5 | Dynamic theme colors | chatterino7 | High | Theme engine refactor |
| C1 | Custom chat sounds | custom | Medium | Audio API + settings |

**Priority Factors:**
- **Complexity:** Code changes and test coverage required
- **Impact:** User benefit and feature adoption
- **Dependencies:** Upstream changes or internal refactors needed

---

## Feature Status Legend

| Symbol | Meaning |
|--------|---------|
| ✓ | Implemented and verified |
| → | In progress |
| ○ | Planned / candidate |
| ✗ | Deferred / blocked |

---

## Architecture Decisions

### Tier 2 Key Decisions

1. **L11 Signal Architecture**
   - `sendWaitUpdate` signal on `Channel` base class (not TwitchChannel-only)
   - Rationale: Allows SplitInput to connect without `dynamic_cast`. Supports Kick automatically.

2. **H3 Channel Filter UI**
   - Checkbox list of joined channels in new `SelectChannelHighlightPopup`
   - Supports both include and exclude scopes
   - Rationale: Matches chatterino7 UX. Checkboxes more discoverable than text input.

3. **D2 Settings Placement**
   - Bridge impersonation UI in Moderation/Ignore tab, not General
   - Rationale: Semantically correct alongside other moderation tools.

4. **L21 Helix Integration**
   - New `LowTrust.hpp/cpp` module for /monitor, /restrict endpoints
   - Verified against leafyrino source before implementation
   - Rationale: Clean separation from general CommandController. Ease future OAuth scoping.

---

## Testing & Validation

### Tier 2 Build Verification

All features verified to compile without errors:
- Settings changes no conflicts
- Signal connections properly typed
- Dialog and UI components render
- API call parameters match Twitch Helix spec
- Highlight serialization backwards compatible

**Build Command:**
```bash
cd /home/stonelukas/Dev/technorino
cmake --build build --config Release
```

---

## Upstream Integration

### Reference Forks
- **leafyrino** (github.com/...) — L2, L5, L7, L11, L15, L21, L23
- **dankerino** (github.com/Mm2PL/dankerino) — D2, D3
- **chatterino7** (github.com/SevenTV/chatterino7) — F4, F6, F7, F8, H3, H4, H5

### Merge Strategy
- Keep technorino as **feature fork**, not long-term divergence
- Track upstream chatterino2 for security updates
- Periodically audit reference forks for breaking changes

---

## Known Issues & Constraints

### Active Issues
- None currently blocking tier 2 or 3 features

### Technical Debt
- H3 SelectChannelHighlightPopup could share code with other channel selection dialogs (future refactor)
- L21 LowTrust module might benefit from oauth scope metadata (defer to tier 3)

### Performance Notes
- H3 checkbox list populated on demand (only joined channels loaded)
- L11 timer updates throttled to 100ms to avoid excessive redraws

---

## Next Steps

1. **After Tier 2:** Evaluate user feedback on implemented features
2. **Tier 3 Planning:** Prioritize from candidate list based on demand signals
3. **Upstream Sync:** Monitor chatterino2 main for breaking changes
4. **Documentation:** Keep this roadmap updated after each milestone

---

## Contact & Feedback

**Repository:** https://github.com/your-username/technorino
**Branch:** feat/ipc-name-tab-sync
**Issue Tracker:** GitHub Issues
