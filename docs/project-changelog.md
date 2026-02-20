# Project Changelog

All notable changes to technorino are documented here.

## [Unreleased]

### Added

#### Tier 3 Portable Features (2026-02-20)
- **D3 Configurable Rate Limit Delays** — User-tunable send delay settings replacing hardcoded Twitch rate limits. SpinBox controls in settings. [Settings.hpp, TwitchIrcServer.cpp, TechnorinoPage.cpp]
- **L10 Custom Tab Colors** — Right-click tab context menu to set custom background color. Luminance-based auto-inverting text. Color persisted in window layout JSON. [NotebookTab.hpp/cpp, WindowManager.cpp, SplitContainer.cpp]
- **L2+H1 Homies Badges and Emotes** — Multi-source badge provider (chatterinohomies.com, itzalex badges x2). Extended BadgeRegistry with virtual multi-badge support. Global Homies emotes with autocomplete. [BadgeRegistry.hpp, HomiesBadges.hpp/cpp, HomiesEmotes.hpp/cpp, Application.hpp/cpp, MessageBuilder.cpp, Settings.hpp]
- **F1+F2 Rainbow Username Colors** — HSL-based cyclic Twitch chat color updates. Named color fallback for non-Prime users. Default color restore (F2) on toggle. Per-channel whitelist support. [Settings.hpp, TwitchIrcServer.hpp/cpp, TechnorinoPage.cpp]

#### Tier 2 Portable Features (2026-02-20)
- **D2 Bridge Impersonation** — Settings UI in Moderation/Ignore tab for bridge user selection. Allows testing bridge-only commands. [Settings.hpp, MessageBuilder.cpp, IgnoresPage.cpp]
- **L5 Search Engine Selection** — Choose default search engine from settings. Quick reference context menu on search terms. [Settings.hpp, ChannelView.cpp, GeneralPage.cpp]
- **L11 Send Wait Timer** — Cooldown timer displayed in SplitInput. Visual feedback for slow mode / anti-spam delays. Signal-based architecture in Channel base class. [Channel.hpp/cpp, TwitchChannel.cpp, KickChannel.cpp, SplitInput.cpp, Split.cpp]
- **L7 Mnemonic Button Support** — Alt+Key shortcuts for common chat actions. Rich text formatting in button labels. [LabelButton.cpp, UserInfoPopup.cpp]
- **L21 Low Trust Commands** — `/monitor`, `/restrict`, `/unmonitor`, `/unrestrict` moderation tools. Helix API POST/DELETE endpoints. [Helix.cpp, LowTrust.hpp/cpp, CommandController.cpp]
- **H3 Highlight Channel Filter** — Per-highlight channel inclusion/exclusion. New SelectChannelHighlightPopup dialog with checkbox list. Channel filter columns in highlight model. [HighlightPhrase.hpp, HighlightController.cpp, HighlightModel.cpp, SelectChannelHighlightPopup.cpp, HighlightingPage.cpp, EditableModelView.cpp]

### Fixed

### Changed

### Deprecated

### Removed

## [0.1.0] — Tier 1 Portable Features (2026-02-19)

### Added
- **Pinned Chat Toast Overlay** — Desktop notification for pinned messages in Twitch channels. [Split.cpp, TwitchChannel.cpp]
- **IPC Name and Tab Sync** — CLI tool `technorino-ipc` for external IPC messaging and tab selection. [IpcDataStructures.hpp, IpcChannels.cpp, Notebook.cpp]
- **Tier 1 Features Port** (F4, F6, F7, F8, D1, H2, H4, L3, L4, L8) — Foundation features from leafyrino/dankerino/chatterino7

---

## Release Notes Template

**Version X.Y.Z** — YYYY-MM-DD
- Summary of changes
- Major features or fixes
- Breaking changes (if any)
