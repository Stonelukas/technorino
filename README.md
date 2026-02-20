# technorino

A curated personal fork of **Chatterino7** — a feature-rich chat client for Twitch and Kick.tv built with C++ and Qt6.

## What is technorino?

technorino is a **feature fork** that integrates carefully selected features from the Chatterino ecosystem:
- **Chatterino7** (SevenTV) — 7TV paints, cosmetics, animated avatars, FFZ 4x images
- **leafyrino** — UX enhancements (quick tab scroll, split dragging, custom emote scales, auto-collapse)
- **dankerino** — Moderation and cosmetics extensions
- **Plus original features** — IPC tab sync, pinned chat toasts, low-trust moderation commands, and more

**Base:** Chatterino7 (`feat/ipc-name-tab-sync` branch)
**Language:** C++17 | **UI Framework:** Qt6 | **Build:** CMake + vcpkg

## Key Features

### Tier 1 — Core Enhancements
- **7TV Integration:** Name paints, cosmetics, animated profile avatars
- **Extended Emotes:** FFZ 4x images, personal emote preview
- **Dankerino Cosmetics:** Additional visual customization
- **UX Improvements:** Quick tab scroll, split dragging, custom scales, message hover actions, auto chat collapse
- **IPC Control:** `technorino-ipc` CLI tool for tab selection and external messaging

### Tier 2 — Advanced Features
- **Bridge Impersonation:** Test commands with bridge-only permissions (Moderation/Ignore tab)
- **Search Engine Selection:** Choose default search backend (Quick menu + Settings)
- **Send Wait Timer:** Visual cooldown feedback in chat input during slow mode
- **Mnemonic Shortcuts:** Alt+Key navigation for quick actions
- **Low-Trust Commands:** `/monitor`, `/restrict`, `/unmonitor`, `/unrestrict` moderation tools
- **Highlight Filters:** Per-rule channel inclusion/exclusion for highlights

### Pinned Chat & Toast System
Real-time notifications for pinned Twitch messages with desktop integration.

## Downloads

| Platform | Link | Status |
|----------|------|--------|
| **GitHub Releases** | [Latest Release](../../releases/latest) | Stable builds |
| **Nightly Build** | [Nightly](../../releases/tag/nightly-build) | Latest features |
| **Windows (Chocolatey)** | `choco install chatterino7` | Community package |

For detailed build instructions, see:
- [Building on Linux](BUILDING_ON_LINUX.md)
- [Building on Windows](BUILDING_ON_WINDOWS.md)
- [Building on macOS](BUILDING_ON_MAC.md)
- [Building on FreeBSD](BUILDING_ON_FREEBSD.md)

## Quick Start

### Clone & Build
```bash
git clone --recurse-submodules https://github.com/stonelukas/technorino.git
cd technorino
cmake -B build -DBUILD_WITH_QT6=ON
cmake --build build --config Release
```

### With vcpkg (Windows recommended)
```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

For detailed platform-specific setup, read the `BUILDING_ON_*` guides in the repository root.

## IPC Command Line Tool

Control technorino windows and tabs externally:

```bash
# List open notebooks
technorino-ipc --list-notebooks

# Select a tab by name
technorino-ipc --select-tab "channel name"

# Send a message
technorino-ipc --send-message "Hello!"
```

See `tools/ipc-sender/` for full documentation.

## Development

### Code Standards
- **Formatting:** clang-format (config: `.clang-format`)
- **File Size:** Keep code files under 200 lines
- **Naming:** PascalCase (classes), camelCase (functions), UPPER_SNAKE_CASE (constants)
- **Contribution Guide:** See [CONTRIBUTING.md](CONTRIBUTING.md)

### Architecture
```
Notebook (Tab Container)
  ├─ SplitContainer (Layout Tree)
  │  └─ Split (Chat View)
  │     ├─ ChannelView (Message Rendering)
  │     ├─ SplitInput (Compose Area)
  │     └─ SplitHeader (Metadata)
  └─ Providers (Data Layer)
     ├─ TwitchChannel
     ├─ KickChannel
     └─ Emote Loaders (7TV, BTTV, FFZ)
```

For detailed architecture, see `docs/system-architecture.md`.

### Project Structure
- `src/widgets/` — UI components (tabs, splits, settings, dialogs)
- `src/providers/` — Twitch, Kick, emote providers (7TV, BTTV, FFZ)
- `src/controllers/` — Commands, plugins, highlights, hotkeys, filters
- `src/messages/` — Message rendering and AST
- `src/singletons/` — Application state, settings, theme, fonts
- `src/common/` — Base channel types, network stack, utilities
- `tools/ipc-sender/` — IPC CLI tool

For complete codebase reference, see `docs/codebase-summary.md`.

## Roadmap & Progress

**Current:** Tier 2 features (100% complete as of 2026-02-20)
**Next:** Tier 3 candidate features (planned)

See:
- `docs/development-roadmap.md` — Feature milestones and architecture decisions
- `docs/project-changelog.md` — Detailed changelog with Tier 1 & 2 features
- `plans/260220-1432-tier3-portable-features/` — Tier 3 planning documents

## Issues & Support

- **technorino-specific issues:** [Report here](../../issues)
- **Upstream (Chatterino7/2 issues):** [SevenTV tracker](https://github.com/SevenTV/chatterino7/issues) or [Chatterino2 tracker](https://github.com/Chatterino/chatterino2/issues)
- **Community:** [7TV Discord](https://discord.com/invite/7tv)

## Documentation

- [Project Overview & Requirements](docs/project-overview-pdr.md)
- [Codebase Summary](docs/codebase-summary.md)
- [Code Standards & Conventions](docs/code-standards.md)
- [System Architecture](docs/system-architecture.md)
- [Development Roadmap](docs/development-roadmap.md)
- [Build & Release Guides](docs/make-release.md)

## License

Chatterino7 and technorino inherit the MIT License from the original Chatterino2 project. See LICENSE file for details.

## Acknowledgments

Built on the shoulders of giants:
- **Chatterino2** — Original chat client by the Chatterino team
- **Chatterino7** — 7TV integration and advanced features (SevenTV)
- **leafyrino** — UX refinements and custom features
- **dankerino** — Extended cosmetics and moderation tools

---

**Repository:** [technorino](../../)
**Upstream:** [Chatterino7](https://github.com/SevenTV/chatterino7) → [Chatterino2](https://github.com/Chatterino/chatterino2)
