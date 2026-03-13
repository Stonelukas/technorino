# Project Overview & Product Development Requirements

## Vision

**technorino** is a curated feature fork of Chatterino7 designed to serve power users and streamers who want a best-of-breed chat client with carefully selected features from across the Chatterino ecosystem.

The fork maintains strict **quality standards** (no experimental features), **clean architecture** (modular, easy to review), and **focused scope** (portable, mergeable features only).

## Target Users

- **Twitch Streamers** — Power users wanting advanced moderation, custom commands, and rich chat customization
- **Chat Moderators** — Managers using low-trust commands, highlight filters, and moderation automation
- **7TV Enthusiasts** — Users who want name paints, animated avatars, and advanced emote features
- **Multi-Platform Chatters** — Those switching between Twitch and Kick.tv
- **Customization-Focused Users** — Seeking fine-grained control over chat appearance and input behavior

## Goals

### Primary Goals
1. **Integrate Best-of-Breed Features** — Carefully ported from leafyrino, dankerino, and chatterino7
2. **Maintain Upstream Compatibility** — Stay synchronized with Chatterino7 security patches and architecture
3. **Support Moderation & Creator Tools** — Highlight filters, low-trust commands, bridge impersonation testing
4. **Enable Tab & Instance Control** — IPC infrastructure for scripting and external automation, including integrated multi-window workflows
5. **Preserve Code Quality** — Clean, reviewable, well-documented architecture

### Secondary Goals
6. **Enable Portability** — Features should be mergeable upstream or to other forks if requested
7. **Minimize Technical Debt** — Avoid shortcuts; prefer proper architecture over quick fixes
8. **Support Community Feedback** — Tier 3 candidates driven by user demand signals

## Current Integration Notes

### Integrated Sidebar Workflow
- The Twitch workspace no longer depends on a second Technorino process for the sidebar.
- A dedicated in-process sidebar window is now part of the product architecture.
- The sidebar keeps its own tab set and can be reopened in the same running app session without discarding its saved tabs.
- Browser-driven stream focus updates use `technorino-ipc follow <channel>` to update the main `/watching` surface and the sidebar together.
- `technorino-ipc sidebar` ensures/shows the integrated sidebar window for external automation.
- Hyprland integration relies on the normal class `com.chatterino.chatterino` plus the deterministic title suffix ` - Sidebar`.

## Non-Goals

- Become a feature-dumping ground for experimental UI changes
- Diverge significantly from upstream Chatterino (prefer staying in sync)
- Add undocumented or unmaintainable code
- Support platforms beyond Twitch and Kick.tv
- Implement features incompatible with Qt6 or C++17

## Feature Philosophy

### Tiers

**Tier 1 — Foundation (Complete)**
Portable, tested features from upstream forks. Low risk, high impact.
- Examples: 7TV cosmetics, FFZ 4x images, quick tab scroll, split dragging

**Tier 2 — Advanced (Complete)**
Feature extensions requiring moderate architectural integration. User-requested, well-vetted.
- Examples: Low-trust commands, highlight channel filters, send wait timer, search engine selection

**Tier 3 — Candidate**
Future features pending user demand evaluation and architectural review.
- Examples: Custom command aliases, dynamic theme colors, auto-login remembered channels

### Acceptance Criteria for New Features

1. **Alignment** — Must serve target users (creators, moderators, 7TV fans, customizers)
2. **Portability** — Should be mergeable upstream or suitable for community forks
3. **Quality** — Full implementation (not mock/partial), proper error handling, signal architecture
4. **Documentation** — Changelog, code comments, architecture notes
5. **Testing** — Compiles without errors; signal connections verified; edge cases handled

## Architecture Principles

### Signal-Based Design
- Use **pajlada::Signals** (not Qt signals) for observable properties
- Avoid tight coupling between layers
- Keep base classes (`Channel`, `Settings`) free of platform-specific logic

### Singleton Management
- `Application`, `WindowManager`, `Settings`, `Theme`, `Fonts` — global state holders
- Initialize early, access via `getApp()` or similar
- Prefer dependency injection over global lookups

### Asynchronous Operations
- Use **pajlada networking** (callback-based HTTP)
- Post results to GUI thread via `postToThread()`
- Handle timeouts, errors, and cancellation

### Settings Serialization
- Use **pajlada/settings** (JSON-backed, type-safe, RAII)
- Settings tied to observable properties via signals
- Settings persist to `~/.chatterino/` on disk

### Message Processing
- **MessageBuilder** constructs messages with elements (badges, emotes, text, links)
- **MessageElement** types handle rendering and interaction
- Use LRU caching for emote and image loads

## Technical Constraints

| Constraint | Rationale |
|-----------|-----------|
| **Qt6+** | Modern UI framework, Wayland support, C++17 compatibility |
| **C++17** | STL features (optional, string_view), clang-format compatible |
| **CMake 3.15+** | Upstream-aligned, vcpkg integration support |
| **No Lua/Plugin Breaking Changes** | Maintain compatibility with existing Lua plugins |
| **Clang-format enforcement** | Prevent bikeshedding, focus on functionality |

## Success Metrics

### Feature Adoption
- Usage telemetry from nightly builds (when available)
- Community feedback on Tier 2 features (planned post-release survey)
- GitHub stars / fork adoption rate

### Code Quality
- Zero compile errors on all supported platforms (Linux, Windows, macOS, FreeBSD)
- All signals properly connected; no dangling callbacks
- Codebase remains <50K LOC (excluding dependencies and generated code)

### Upstream Alignment
- Able to rebase against Chatterino7 main monthly without major conflicts
- Security patches from upstream applied within 2 weeks
- No blocking divergence in core subsystems

## Development Roadmap

**2026-02-19** — Tier 1 complete (10 features)
**2026-02-20** — Tier 2 complete (6 advanced features)
**2026-Q1** — Tier 3 planning (user feedback evaluation)
**2026-Q2+** — Potential upstream collaboration for mergeable features

See `docs/development-roadmap.md` for detailed phase breakdown.

## Dependencies & Integrations

### External Services
- **Twitch Helix API** — Channel info, moderation actions, emotes, user data
- **Kick.tv API** — Alternative platform support (chat, emotes)
- **7TV API** — Paints, cosmetics, personal emotes, avatars
- **BTTV, FFZ APIs** — Additional emote sources

### Key Libraries
- **Qt6** — UI framework (Core, Gui, Widgets, Network)
- **rapidjson** — JSON parsing and serialization
- **pajlada/settings** — Persistent settings with signals
- **pajlada/signals** — Observable property pattern
- **websocketpp** — WebSocket client for IRC and EventSub
- **boost::interprocess** — IPC message queues (technorino-ipc tool)
- **libcommuni** — IRC protocol implementation

## Open Questions

- **Tier 3 Prioritization** — How do we collect user demand signals post-release?
- **Upstream Merge Path** — Which Tier 2 features could be upstreamed to Chatterino7?
- **Plugin Stability** — Do plugin APIs need updates for new signals?
- **Localization** — Does technorino need non-English support?

---

**Last Updated:** 2026-02-20
**Status:** Tier 1 & 2 Complete; Tier 3 Planned
**Owner:** technorino Team
