# Codebase Summary

## Project Statistics

| Metric | Value |
|--------|-------|
| **Total LOC (cpp/hpp)** | ~39,165 |
| **Source Directories** | 8 |
| **Main Files** | 150+ |
| **Language** | C++17 |
| **Framework** | Qt6 |
| **Build System** | CMake 3.15+ |

## Directory Structure

```
technorino/
├── src/
│   ├── widgets/          [47K LOC] UI components & dialogs
│   ├── providers/        [32K LOC] Twitch, Kick, emote APIs
│   ├── controllers/      [26K LOC] Commands, plugins, highlights
│   ├── messages/         [13K LOC] Message building & rendering
│   ├── singletons/       [7.4K LOC] App state & settings
│   ├── common/           [7.6K LOC] Base types & utilities
│   ├── util/             [484K LOC] Helper functions & algorithms
│   └── debug/            [12K LOC] Benchmarking & assertions
├── lib/                  Third-party libraries (vcpkg)
├── tools/ipc-sender/     IPC CLI tool for tab control
├── tests/                Unit & integration tests
├── CMakeLists.txt        Build configuration
├── .clang-format         Code formatting rules
└── docs/                 Documentation & guides
```

## Subsystems Overview

### 1. Widgets (`src/widgets/` — 47K LOC)

**Core UI Container:**
- `Notebook.hpp/cpp` — Tab container managing notebook structure, tab operations
- `NotebookEnums.hpp` — Tab side, ordering constants
- `Window.cpp/hpp` — Main application window, window management

**Split Layout System:**
- `splits/` — Split widget hierarchy
  - `Split.cpp/hpp` — Individual chat view; handles rendering, input, header
  - `SplitContainer.cpp/hpp` — Recursive tree layout (horizontal/vertical splits)
  - `SplitInput.cpp/hpp` — Message composition area; emote selector, send timer
  - `SplitHeader.cpp/hpp` — Channel metadata header
  - `SplitToast.cpp/hpp` — Notification overlay (pinned messages)

**Dialogs & Settings:**
- `dialogs/` — Modal popups
  - `SelectChannelHighlightPopup.cpp` — Channel filter dialog for highlights (H3 feature)
  - `EditableModelView.cpp` — Generic model-view dialog editor
- `settingspages/` — Settings UI tabs
  - `GeneralPage.cpp` — Basic settings (search engine selection from L5)
  - `TechnorinoPage.cpp` — technorino-specific settings (218 LOC)

**Helper Components:**
- `buttons/` — Custom button types (label, icon buttons with mnemonics)
- `helper/` — Popup menus, layout utilities
- `listview/` — Custom list view implementations
- `BaseWindow.cpp/hpp` — Window base class (styling, frameless support)
- `BaseWidget.cpp/hpp` — Widget base class

**Utility Widgets:**
- `Label.cpp/hpp` — Rich text label
- `Scrollbar.cpp/hpp` — Custom scrollbar styling
- `TooltipWidget.cpp/hpp` — Hover tooltips
- `ChatterListWidget.cpp/hpp` — Chatter list UI

**Key Signals & Events:**
- Tab selection changed → notebook emits `selectSplitRequested(Split*)`
- Split created/destroyed → layout recalculation
- Channel joined → new split added to active notebook
- Window closed → cleanup via `BaseWindow::closeEvent()`

### 2. Providers (`src/providers/` — 32K LOC)

**Platform Channels:**
- `twitch/` — Twitch integration
  - `TwitchChannel.cpp/hpp` — Channel data, chat retrieval, emotes
  - `Helix.cpp/hpp` — REST API (auth, moderation, clips, low-trust commands)
  - `TwitchEventSub.cpp/hpp` — WebSocket subscription (chat events, raids, follows)
  - `TwitchIrc.cpp/hpp` — IRC protocol handler
  - `LowTrust.cpp/hpp` — `/monitor`, `/restrict` command endpoints (L21 feature)
- `kick/` — Kick.tv support
  - `KickChannel.cpp/hpp` — Channel implementation, chat handling
  - Similar API structure to Twitch

**Emote Providers:**
- `seventv/` — 7TV paints, cosmetics, personal emotes
- `bttv/` — BTTV emotes
- `ffz/` — FFZ emotes (including 4x images from F6)
- `emoji/` — Emoji provider

**Utilities:**
- `IvrApi.cpp/hpp` — Supplementary API (user info, channel state)
- `NetworkConfigurationProvider.cpp/hpp` — Proxy, DNS settings
- `colors/` — Color palette management
- `pronouns/` — Pronoun provider
- `links/` — Link resolution

**Key Signals:**
- `Channel::messageAppended(MessagePtr)` — New message received
- `TwitchChannel::sendWaitUpdate(int ms)` — Send cooldown timer (L11 feature)
- `Channel::pinnedMessageChanged(MessagePtr)` — Pinned message update (toast trigger)

### 3. Controllers (`src/controllers/` — 26K LOC)

**Command Processing:**
- `commands/CommandController.cpp/hpp` — Command parsing, execution
- `commands/CommandModel.cpp/hpp` — Serialization, settings persistence

**Plugin System:**
- `plugins/PluginController.cpp/hpp` — Lua plugin loader
- `plugins/LuaAPI.cpp` — Lua bindings to chat operations

**Message Filtering & Highlights:**
- `highlights/HighlightController.cpp/hpp` — Highlight rules management
- `highlights/HighlightPhrase.hpp` — Rule definition with channel filter (H3 feature)
- `highlights/HighlightModel.cpp` — UI model for settings page

**Moderation & Filtering:**
- `ignores/` — Ignore list (user, keyword) + bridge impersonation (D2 feature)
- `filters/` — Chat filters (regex, word-level)
- `moderationactions/` — Custom moderation button actions
- `hotkeys/` — Keyboard shortcuts and keybindings

**User Experience:**
- `completion/CompletionController.cpp` — Auto-completion for users, emotes, commands
- `accounts/AccountController.cpp` — Account switching, OAuth storage
- `notifications/NotificationController.cpp` — Desktop notifications
- `sound/SoundController.cpp` — Alert sounds

### 4. Messages (`src/messages/` — 13K LOC)

**Message Construction:**
- `MessageBuilder.cpp/hpp` — Converts IRC/API responses to UI messages
  - Emote parsing, badge resolution
  - Platform-specific formatting (Twitch vs Kick)
  - D2 bridge impersonation formatting

**Rendering:**
- `MessageElement.cpp/hpp` — Individual message components
  - `TEXT`, `EMOTE`, `IMAGE`, `BADGE`, `LINK`, `USERNAME` types
  - Custom rendering logic per element type
- `Message.cpp/hpp` — Message container (text, elements, timestamp)

**Layout & Search:**
- `layouts/` — Message layout algorithms (word wrap, height calculation)
- `search/` — Full-text message search with filters

**Utilities:**
- `Emote.cpp/hpp` — Emote metadata (URL, size, provider)
- `Image.cpp/hpp` — Image caching and rendering
- `Link.cpp/hpp` — URL parsing and metadata
- `MessageColor.cpp/hpp` — Color management

### 5. Singletons (`src/singletons/` — 7.4K LOC)

**Application State:**
- `Settings.cpp/hpp` — Persistent user settings (pajlada/settings backed)
- `Application.cpp/hpp` — Main app instance (implicit, via `getApp()`)

**Window & Theme:**
- `WindowManager.cpp/hpp` — Multi-window tracking, IPC integration, sidebar descriptor caching/restoration
- `Theme.cpp/hpp` — Color scheme loading, dynamic theme switching
- `Fonts.cpp/hpp` — Font caching, font size management

**Integrated Sidebar Notes:**
- `Window.cpp/hpp` now includes a dedicated `WindowType::Sidebar` role and a deterministic ` - Sidebar` title suffix
- `WindowDescriptors.cpp/hpp` persists sidebar windows in `window-layout.json`
- `NativeMessaging.cpp/hpp` routes browser-follow events to both main `/watching` and the sidebar notebook
- `tools/ipc-sender/main.cpp` now supports `select`, `follow`, and `sidebar`

**Notifications & Updates:**
- `Toasts.cpp/hpp` — Toast notification queue (pinned message toast)
- `Updates.cpp/hpp` — Version check and auto-update support

**Platform Integration:**
- `NativeMessaging.cpp/hpp` — IPC message queue handler (technorino-ipc tool)
- `Logging.cpp/hpp` — Debug logging

### 6. Common (`src/common/` — 7.6K LOC)

**Base Types:**
- `Channel.hpp/cpp` — Base channel class
  - Observable signals: `messageAppended`, `sendWaitUpdate`, `pinnedMessageChanged`
  - Subclasses: `TwitchChannel`, `KickChannel`
- `ChatterinoSetting.hpp` — Settings wrapper

**Networking:**
- `network/` — HTTP client, WebSocket utilities
- `websockets/` — WebSocket protocol handling

**Utilities:**
- `Args.cpp/hpp` — Command-line argument parsing
- `Credentials.cpp/hpp` — OAuth token management
- `Version.cpp/hpp` — Version information
- `WindowDescriptors.cpp/hpp` — Window state serialization

### 7. Utilities (`src/util/` — 484K LOC)

**Core Helpers:**
- `Helpers.cpp/hpp` — String manipulation, URL encoding, time formatting
- `ChannelHelpers.hpp` — Channel utility functions
- `IrcHelpers.cpp/hpp` — IRC protocol utilities
- `StreamLink.cpp/hpp` — Twitch stream metadata

**Qt Integration:**
- `QMagicEnum.hpp` — Magic enum for Qt properties
- `RapidjsonHelpers.cpp/hpp` — JSON serialization
- `WidgetHelpers.cpp/hpp` — Qt widget utilities

**IPC & System:**
- `IpcQueue.cpp/hpp` — Message queue wrapper (Boost.Interprocess)
- `XDGHelper.cpp/hpp` — Linux XDG directory support
- `WindowsHelper.cpp/hpp` — Windows-specific utilities

**Algorithms & Data Structures:**
- `SignalListener.hpp` — Signal connection management
- `SignalVector.hpp` — Observable vector with change notifications
- `SignalVectorModel.hpp` — Qt model adapter for vectors
- `LimitedQueue.hpp` — Bounded FIFO queue
- `RatelimitBucket.cpp/hpp` — Rate limiting

**Media & Rendering:**
- `LoadPixmap.cpp/hpp` — Image loading with caching
- `BadgeRegistry.cpp/hpp` — Badge sprite sheet management
- `SampleData.cpp` — Sample message/emote data for testing

## Key Patterns & Conventions

### Signal Architecture
```cpp
// Example: Listen to channel messages
channel->messageAppended.connect([this](MessagePtr msg) {
    this->onMessageReceived(msg);
});

// Example: Observable settings with signals
auto& setting = getSettings()->customEmoteScale;
setting.changed.connect([this]() {
    this->updateEmoteSize();
});
```

### Settings Usage
```cpp
// Define setting (in Settings.hpp)
pajlada::SettingData<int> myNewSetting{"/my/setting", 5};

// Access with change notifications
getSettings()->myNewSetting.set(10);
auto value = getSettings()->myNewSetting.getValue();
```

### Message Building
```cpp
// TwitchChannel or MessageBuilder adds elements
auto builder = MessageBuilder()
    .emote(emote)
    .badge(badge, "version")
    .text("message content");
auto message = builder.release();
```

### Async Operations
```cpp
// Helix API call (callback-based)
getHelix()->getUser(userId, [this](Helix::User user) {
    // Update UI (automatically posts to GUI thread if needed)
    this->displayUserInfo(user);
});
```

## Feature Implementation Locations

| Feature | Files | Tier |
|---------|-------|------|
| **7TV Paints** | `providers/seventv/` | T1 |
| **FFZ 4x Images** | `providers/ffz/`, `messages/Image.cpp` | T1 |
| **Animated Avatars** | `messages/MessageElement.cpp`, `providers/seventv/` | T1 |
| **Quick Tab Scroll** | `widgets/Notebook.cpp` (mouse wheel) | T1 |
| **Split Dragging** | `widgets/splits/SplitContainer.cpp` | T1 |
| **Custom Emote Scale** | `singletons/Settings.hpp`, `messages/Image.cpp` | T1 |
| **Message Hover Actions** | `widgets/splits/Split.cpp` | T1 |
| **Auto Chat Collapse** | `widgets/splits/Split.cpp` | T1 |
| **IPC Tab Sync** | `singletons/NativeMessaging.cpp`, `tools/ipc-sender/` | T1 |
| **Pinned Chat Toast** | `widgets/splits/SplitToast.cpp`, `providers/twitch/` | T1 |
| **Bridge Impersonation** | `controllers/ignores/`, `messages/MessageBuilder.cpp` | T2 |
| **Search Engine Selection** | `singletons/Settings.hpp`, `widgets/ChannelView.cpp` | T2 |
| **Send Wait Timer** | `common/Channel.hpp`, `widgets/splits/SplitInput.cpp` | T2 |
| **Mnemonic Buttons** | `widgets/buttons/LabelButton.cpp` | T2 |
| **Low-Trust Commands** | `providers/twitch/LowTrust.cpp`, `controllers/commands/` | T2 |
| **Highlight Channel Filter** | `controllers/highlights/`, `widgets/dialogs/SelectChannelHighlightPopup.cpp` | T2 |

## File Naming Conventions

| Category | Style | Example |
|----------|-------|---------|
| Classes/Components | PascalCase | `TwitchChannel.hpp`, `SplitInput.cpp` |
| Functions | camelCase | `getUser()`, `onMessageReceived()` |
| Constants | UPPER_SNAKE_CASE | `DEFAULT_EMOTE_SIZE`, `MAX_CONNECTIONS` |
| Private Methods | _camelCase | `_handleError()`, `_parseIrc()` |
| Files | PascalCase | `MessageBuilder.cpp`, `Settings.hpp` |

## Code Size Management

| File | LOC | Purpose |
|------|-----|---------|
| `Messages/MessageBuilder.cpp` | 2000+ | Large message construction switch; refactor candidate |
| `Singletons/Settings.hpp` | 1000+ | Settings definitions; split by category (display, behavior, integrations) |
| `widgets/Notebook.cpp` | 1200+ | Tab management; consider moving tab rendering to separate component |
| `widgets/dialogs/EditableModelView.cpp` | 300+ | Generic model editor; suitable size |

**Strategy:** Files >200 LOC are flagged for refactoring, but currently maintained for stability.

## Testing

- `tests/` — Unit & integration tests
- Build with `-DBUILD_TESTS=ON` for test suite
- Run: `cmake --build build --target ctest`

## Build & Dependencies

**CMake Options:**
- `BUILD_WITH_QT6=ON` — Use Qt6 (required)
- `BUILD_WITH_QTKEYCHAIN=ON` — Password keychain support
- `BUILD_TESTS=ON` — Include tests
- `CHATTERINO_NO_AVIF_PLUGIN=ON` — Disable AVIF image support

**vcpkg Libraries:** Qt6, rapidjson, boost, websocketpp, libcommuni, sol2, pajlada/settings, pajlada/signals

## Documentation Files

- `docs/project-overview-pdr.md` — Goals, architecture, requirements
- `docs/code-standards.md` — C++ conventions, naming, patterns
- `docs/system-architecture.md` — Data flow, subsystem interactions
- `docs/development-roadmap.md` — Feature timeline, decisions
- `docs/project-changelog.md` — Feature history by tier

---

**Last Updated:** 2026-02-20
**Language:** C++17 | **Framework:** Qt6 | **Build:** CMake 3.15+
