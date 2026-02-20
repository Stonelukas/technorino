# Project Roadmap

Strategic roadmap for technorino development, tracking completed milestones and planning future work.

## Current Status

| Item | Status |
|------|--------|
| **Latest Release** | Tier 2 Portable Features (2026-02-20) |
| **Current Branch** | `feat/ipc-name-tab-sync` |
| **Build Status** | All platforms (Linux, macOS, Windows, FreeBSD) ✓ |
| **Next Phase** | Tier 3 Candidate Evaluation (2026-Q1) |

## Completed Milestones

### Milestone 1: Tier 1 Portable Features (2026-02-19)

**Objective:** Port foundational features from upstream forks (chatterino7, leafyrino, dankerino).

**Delivered Features:**

| ID | Feature | Source | Implementation |
|----|---------|--------|-----------------|
| **F4** | 7TV Paints & Cosmetics | chatterino7 | `src/providers/seventv/` — paint rendering in message elements |
| **F6** | FFZ 4x Images | chatterino7 | `src/providers/ffz/` — load 4x resolution emotes |
| **F7** | Personal Emote Preview | chatterino7 | `src/providers/seventv/` — emote preview in picker |
| **F8** | Animated Profile Avatars | chatterino7 | `src/messages/MessageElement.cpp` — animated image support |
| **D1** | Dankerino Cosmetics | dankerino | `src/providers/` — cosmetic badge loading |
| **H2** | Quick Tab Scroll | leafyrino | `src/widgets/Notebook.cpp` — mouse wheel tab navigation |
| **H4** | Split Dragging | leafyrino | `src/widgets/splits/SplitContainer.cpp` — drag-to-reorder splits |
| **L3** | Custom Emote Scale | leafyrino | `src/singletons/Settings.hpp` + `src/messages/Image.cpp` |
| **L4** | Message Hover Actions | leafyrino | `src/widgets/splits/Split.cpp` — context menu on hover |
| **L8** | Automatic Chat Collapse | leafyrino | `src/widgets/splits/Split.cpp` — auto-collapse on unfocus |

**Ancillary Features:**
- **IPC Infrastructure:** `src/singletons/NativeMessaging.cpp` — message queue handling
- **IPC CLI Tool:** `tools/ipc-sender/` — external control of tabs and messaging
- **Pinned Chat Toast:** `src/widgets/splits/SplitToast.cpp` — notification overlay

**Metrics:**
- **Status:** 100% complete
- **Total Features:** 10
- **Lines Added:** ~2,500 (excluding tests)
- **Build Verification:** All platforms passing

**Key Decisions:**
- IPC via Boost.Interprocess (cross-platform message queues)
- Toast notifications as overlay widget (not system tray)
- Pinned message signal in `TwitchChannel` (event-driven, not polling)

---

### Milestone 2: Tier 2 Portable Features (2026-02-20)

**Objective:** Implement advanced features extending moderation, settings, and UX based on user research and upstream forks.

**Delivered Features:**

| Phase | ID | Feature | Effort | Implementation |
|-------|----|---------|----|---|
| 1 | **D2** | Bridge Impersonation Testing | 1h | `src/controllers/ignores/IgnoresController.cpp` — bridge user selection UI in Moderation tab |
| 2 | **L5** | Search Engine Selection | 2h | `src/singletons/Settings.hpp` + `src/widgets/ChannelView.cpp` — context menu selection |
| 3 | **L11** | Send Wait Timer / Slow Mode | 2.5h | `src/common/Channel.hpp` — `sendWaitUpdate` signal; `src/widgets/splits/SplitInput.cpp` — timer UI |
| 4 | **L7** | Mnemonic Button Shortcuts | 2h | `src/widgets/buttons/LabelButton.cpp` — Alt+Key support; rich text labels |
| 5 | **L21** | Low-Trust Commands | 3.5h | `src/providers/twitch/LowTrust.cpp` — `/monitor`, `/restrict`, `/unmonitor`, `/unrestrict` endpoints |
| 6 | **H3** | Highlight Channel Filter | 5h | `src/controllers/highlights/HighlightPhrase.hpp` — channel filter field; `src/widgets/dialogs/SelectChannelHighlightPopup.cpp` — checkbox UI |

**Total Effort:** ~16 hours
**Lines Added:** ~1,200 (excluding tests)

**Metrics:**
- **Status:** 100% complete (2026-02-20)
- **All 6 features tested and building**
- **Signal architecture verified** (no dangling connections)
- **Settings serialization backward compatible**

**Architectural Notes:**

1. **L11 Signal Design**
   - `sendWaitUpdate` signal declared in `Channel` base class (not TwitchChannel-only)
   - Allows `SplitInput` to connect without platform-specific logic
   - Works for both Twitch and Kick seamlessly

2. **H3 Channel Filter UI**
   - New `SelectChannelHighlightPopup` dialog with checkbox list
   - Joined channels loaded on-demand (performance)
   - Supports both include and exclude semantics

3. **D2 Placement**
   - Bridge impersonation setting in Moderation/Ignore tab (not General)
   - Semantically correct alongside other moderation tools

4. **L21 Separation**
   - New `LowTrust.hpp/cpp` module for `/monitor` and `/restrict` endpoints
   - Clean separation from general CommandController
   - Verified against Twitch Helix spec and leafyrino source

---

## Planned Work

### Milestone 3: Tier 3 Candidate Evaluation (2026-Q1)

**Objective:** Evaluate user demand and feasibility for Tier 3 features. Conduct surveys, analyze usage, and prioritize next phase.

**Candidate Features:**

| ID | Feature | Source | Complexity | Priority | Notes |
|----|---------|--------|-----------|----------|-------|
| **L2** | Custom Command Aliases | leafyrino | Low | Medium | Single-pass string substitution; low risk |
| **L6** | Message Timestamps | leafyrino | Low | High | Per-message or header stamp; UX TBD |
| **L10** | Custom Moderation Reasons | leafyrino | Medium | Medium | Persist reasons; UI in moderation button |
| **D3** | Dankerino Theme Export | dankerino | Medium | Low | JSON serialization; advanced feature |
| **L15** | Auto-Login Remembered Channels | leafyrino | Medium | Medium | Token + settings storage; security implications |
| **H5** | Dynamic Theme Colors | chatterino7 | High | Low | Requires theme engine refactor; defer to T4 |
| **C1** | Custom Chat Sounds | custom | Medium | Medium | Audio API integration + settings UI |

**Evaluation Criteria:**
1. **User Demand** — Survey community feedback post-Tier 2 release
2. **Complexity** — Implementation difficulty vs. impact trade-off
3. **Dependencies** — Upstream changes or architectural refactors needed
4. **Maintenance** — Long-term support burden

**Timeline:**
- **March 2026:** Community feedback collection + survey
- **April 2026:** Tier 3 feature selection and design
- **May-June 2026:** Implementation + testing

---

### Milestone 4: Upstream Synchronization (Ongoing)

**Objective:** Keep technorino aligned with Chatterino7 security patches and breaking changes.

**Process:**
1. Monthly rebase against Chatterino7 `main` branch
2. Resolve merge conflicts (feature branches isolated from core)
3. Security patch backports (within 2 weeks of release)
4. Announce breaking changes in CHANGELOG

**Risk Mitigation:**
- Modular feature branches (minimize divergence)
- Pin third-party library versions (CMake)
- Test on all platforms after rebase

---

## Future Work (2026-Q2+)

### Potential Directions

**Plugin API Stabilization**
- Formalize Lua plugin API
- Document breaking changes
- Maintain backward compatibility

**Multi-Platform Support Review**
- Evaluate Kick.tv feature parity
- Consider other platforms (YouTube Gaming, etc.)
- Maintain platform-agnostic base (Channel class)

**Performance Optimization**
- Profile message rendering on large scrollbacks (10K+ messages)
- Optimize emote caching algorithm (LRU vs. LFU)
- Consider GPU acceleration for complex messages

**Community Contribution Framework**
- Document feature submission process
- Create code review checklist
- Establish merge request guidelines

---

## Release Calendar

| Version | Date | Focus |
|---------|------|-------|
| **0.1.0** | 2026-02-19 | Tier 1 (10 features) |
| **0.2.0** | 2026-02-20 | Tier 2 (6 features) |
| **0.3.0** | 2026-05-01 | Tier 3 (TBD) |
| **1.0.0** | 2026-08-01 | Feature-complete, stable API |

---

## Success Metrics

### Quality Indicators

| Metric | Target | Current |
|--------|--------|---------|
| **Compile Time (clean build)** | <5 min | ~3 min ✓ |
| **Test Coverage** | >60% | TBD |
| **Memory Usage (idle)** | <100 MB | ~80 MB ✓ |
| **Crash Severity** | Zero critical | None reported ✓ |

### Adoption Metrics

| Signal | Target | Notes |
|--------|--------|-------|
| **GitHub Stars** | 100+ | Track from release |
| **Active Users** | 50+ | Telemetry (opt-in) |
| **Issue Response Time** | <48h | SLA for bugs |
| **Community PRs** | 3+ | Feature contributions |

### Code Quality

| Check | Status | Notes |
|-------|--------|-------|
| **Compile Warnings** | Zero | All platforms |
| **clang-format compliance** | 100% | Enforced pre-commit |
| **Memory Leaks** | None | Valgrind / ASAN verified |
| **Signal Connections** | All valid | No dangling callbacks |

---

## Known Issues & Constraints

### Current Limitations

| Item | Status | Resolution |
|------|--------|-----------|
| **Lua Plugin API versioning** | Open | Plan for 0.3.0 release |
| **Highlight performance at 10K+ messages** | Needs profiling | Defer to Q2 optimization |
| **Kick emote provider incomplete** | Partial | Complete in Tier 3 |
| **No cloud settings sync** | By design | Not planned (local-first philosophy) |

### Technical Debt

- `MessageBuilder.cpp` (2000+ LOC) — Consider splitting by platform
- `Settings.hpp` (1000+ LOC) — Organize by category (display, behavior, integrations)
- `Notebook.cpp` (1200+ LOC) — Extract tab rendering to separate component

**Refactoring Plan:** Post-1.0 release (non-breaking to users)

---

## Upstream Integration Strategy

### Chatterino7 Relationship

technorino is a **feature fork**, not a long-term divergence:

```
Chatterino7 (upstream)
    ↑ rebase monthly
technorino (feature fork)
    ↓ contribute patches upstream
```

**Features to propose upstream:**
- H3 (Highlight Channel Filter) — Generally useful
- L11 (Send Wait Timer) — Useful for all users
- L21 (Low-Trust Commands) — Moderation tool

**Features to keep local:**
- IPC infrastructure (technorino-specific use case)
- Bridge impersonation (testing feature)
- Custom search engine selection (minimal impact, user-specific)

---

## Feedback & Iteration Loop

### Community Input Channels

1. **GitHub Issues** — Bug reports and feature requests
2. **Discussions** — RFC (Request for Comments) on major changes
3. **User Survey** — Post-release feedback form (link in About dialog)
4. **Discord** — 7TV community server for informal discussion

### Feature Request Evaluation

**Criteria for Tier 3 selection:**
- Requested by 3+ independent users ✓
- Aligns with project scope (Twitch/Kick focus) ✓
- Implementation feasible within 5h effort ✓
- No breaking API changes required ✓

---

## Documentation Roadmap

**Always current:**
- `docs/development-roadmap.md` — This file (updated per milestone)
- `docs/project-changelog.md` — Feature history (append, don't edit past entries)
- `docs/code-standards.md` — Contribution guidelines (versioned)

**To create:**
- `docs/deployment-guide.md` — Build instructions (link to BUILDING_ON_* files)
- `docs/design-guidelines.md` — Qt/C++ UI patterns (defer to Q2)
- `docs/contributor-guide.md` — Feature submission process (defer to 1.0)

---

## Risks & Mitigation

| Risk | Likelihood | Mitigation |
|------|------------|-----------|
| **Upstream breaking change** | Medium | Monthly rebase; test on all platforms |
| **Qt6 API deprecation** | Low | Monitor Qt release notes |
| **Platform-specific bug (Windows)** | Medium | Test Windows builds in CI |
| **Performance regression** | Low | Profile post-Tier-3; optimize if needed |
| **User demand exceeds capacity** | High | Prioritize clearly; manage expectations |

---

## Contact & Governance

**Project Owner:** technorino Team
**Upstream:** Chatterino7 (SevenTV)
**Repository:** [technorino](../../)
**Branch:** `feat/ipc-name-tab-sync`
**Issue Tracker:** GitHub Issues
**Community:** 7TV Discord (#chatterino channel)

**Decision Making:**
- **Tier 1-2:** Project owner decides (based on upstream forks)
- **Tier 3:** Community feedback + owner approval
- **Upstream merges:** Consensus with SevenTV team

---

**Last Updated:** 2026-02-20
**Roadmap Version:** 1.0
**Next Review:** 2026-04-01
