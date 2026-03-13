# System Architecture

## Overview

technorino is a **multi-window, multi-split chat client** built on Qt6 with a signal-based reactive architecture. The system follows a layered design:

```
┌─────────────────────────────────────────────┐
│         UI Layer (Qt Widgets)               │
│  ┌──────────────────────────────────────┐   │
│  │ Notebook (Tabs) → SplitContainer → Split
│  │ ├─ ChannelView (Rendering)          │   │
│  │ ├─ SplitInput (Composition)         │   │
│  │ └─ SplitHeader (Metadata)           │   │
│  └──────────────────────────────────────┘   │
├─────────────────────────────────────────────┤
│   Controller Layer (Business Logic)         │
│  ┌──────────────────────────────────────┐   │
│  │ CommandController | HighlightCtrl    │   │
│  │ CompletionCtrl    | AccountCtrl      │   │
│  │ PluginController  | NotificationCtrl │   │
│  └──────────────────────────────────────┘   │
├─────────────────────────────────────────────┤
│     Singleton Layer (Global State)          │
│  ┌──────────────────────────────────────┐   │
│  │ Application | Settings | WindowMgr   │   │
│  │ Theme | Fonts | NativeMessaging      │   │
│  └──────────────────────────────────────┘   │
├─────────────────────────────────────────────┤
│    Provider Layer (Data Sources)            │
│  ┌──────────────────────────────────────┐   │
│  │ TwitchChannel    | KickChannel       │   │
│  │ Helix API        | Twitch IRC        │   │
│  │ 7TV / BTTV / FFZ | Emote Loaders     │   │
│  └──────────────────────────────────────┘   │
├─────────────────────────────────────────────┤
│     Network Layer (HTTP + WebSocket)        │
│  ┌──────────────────────────────────────┐   │
│  │ NetworkRequest | WebSocket | IRC     │   │
│  └──────────────────────────────────────┘   │
└─────────────────────────────────────────────┘
```

## Component Interactions

### Message Flow: IRC Input → UI Display

```
Twitch IRC Server
    ↓
TwitchIrc::parseMessage()
    ↓
TwitchChannel::addMessage()
    ↓
[Signal: Channel::messageAppended]
    ↓
Split::onMessageAppended()
    ↓
ChannelView::addMessage()
    ↓
MessageLayout::addElement()
    ↓
QPaintEvent → ChannelView::paintEvent()
    ↓
User sees message in chat
```

### Settings Change → UI Update

```
User changes setting in Settings Page
    ↓
Settings::setValue()
    ↓
[Signal: Setting::changed]
    ↓
Connected slots in affected widgets
    ↓
Widget::updateDisplay() (e.g., emote size, font)
    ↓
QWidget::update() → paintEvent()
    ↓
Visual change applied immediately
```

### Command Execution Flow

```
User types message in SplitInput
    ↓
SplitInput::submit()
    ↓
CommandController::handleCommand()
    ↓
├─ Built-in command (e.g., /me) → message formatting
├─ Custom command → string substitution → IRC send
└─ Plugin command → Lua VM execution
    ↓
TwitchIrc::send()
    ↓
Twitch Server receives message
```

## Subsystem Details

### 1. UI Subsystem (Qt Widgets)

**Notebook Structure:**
- Top-level container managing multiple tabs
- Each tab holds a `SplitContainer`
- Signals for tab selection, creation, closing

**Split Hierarchy:**
```
Notebook (1..N tabs)
  └─ SplitContainer (recursive: H-split or V-split)
      ├─ SplitContainer (left)
      │   └─ Split (chat view)
      └─ SplitContainer (right)
          └─ Split (chat view)
```

**Split Components:**
- `ChannelView` — Message rendering with layout engine
- `SplitInput` — Message composition, emote picker, send timer
- `SplitHeader` — Channel name, viewer count, streaming status
- `SplitToast` — Overlay notifications (pinned messages)

**Key Signals:**
```cpp
// Notebook signals
Notebook::selectSplitRequested(Split*);
Notebook::tabCloseRequested(int index);
Notebook::tabMoved(int from, int to);

// Split signals
Split::messageAppended();
Split::focusRequested();

// ChannelView signals
ChannelView::linkClicked(const Link& link);
ChannelView::userMentionClicked(const QString& user);
```

### 2. Data Provider Subsystem

**Channel Architecture:**
```cpp
Channel (base abstract class)
├─ TwitchChannel
│  ├─ [Connection: IRC → TwitchIrc]
│  ├─ [Connection: WebSocket → TwitchEventSub]
│  ├─ [Connection: REST → Helix API]
│  └─ [Emotes: 7TV, BTTV, FFZ, Twitch]
└─ KickChannel
   ├─ [Connection: Kick WebSocket]
   ├─ [Connection: Kick REST API]
   └─ [Emotes: Kick native]
```

**Observable Signals (per Channel):**
```cpp
pajlada::Signals<MessagePtr> messageAppended;
pajlada::Signals<QString> titleChanged;
pajlada::Signals<int> viewerCountChanged;
pajlada::Signals<int> sendWaitUpdate;  // L11: Slow mode timer
pajlada::Signals<MessagePtr> pinnedMessageChanged;  // Toast trigger
```

**Message Lifecycle:**
1. Raw IRC data received
2. `MessageBuilder` parses and constructs `Message` with elements
3. `Message::elements` contains `MessageElement` objects (badges, emotes, text, links)
4. `messageAppended` signal emitted
5. UI renders via `ChannelView::paintEvent()` and layout engine

### 3. Controller Subsystem

**CommandController:**
- Parses `/command` messages
- Built-in commands: `/me`, `/whisper`, `/ban`, `/timeout`, etc.
- Custom commands: string substitution with variables
- Plugin commands: Lua VM execution (if plugins enabled)

**HighlightController:**
- Maintains highlight rules (phrases, regex, patterns)
- Each rule has optional channel filter (H3 feature)
- Matches incoming messages against rules
- Signals for new highlight event

**CompletionController:**
- Auto-complete for users, emotes, commands
- Context-aware suggestions (e.g., `@username` triggers user completion)
- Cached for performance

**AccountController:**
- OAuth token management
- Account switching
- Token refresh via Twitch OAuth flow

### 4. Singleton Layer

**Application (implicit global):**
```cpp
auto app = getApp();  // Singleton instance
app->windows;         // WindowManager
app->settings;        // Settings
app->fonts;           // Fonts singleton
```

**Settings (pajlada-backed):**
- JSON serialized to `~/.chatterino/settings.json`
- Type-safe access: `getSettings()->someKey.getValue()`
- Signals on value change: `getSettings()->someKey.changed.connect(...)`
- New settings should follow naming: `/category/settingName`

**WindowManager:**
- Tracks open `BaseWindow` instances
- Persists window geometry and position
- Handles multi-window coordination
- IPC message routing (technorino-ipc)
- Restores the dedicated in-process sidebar window and caches its descriptor when the sidebar is closed independently so it can be reopened without losing tabs during the same app session

### Integrated Sidebar + Twitch Workspace Flow

The Twitch workspace workflow now runs inside a single Technorino process with two coordinated windows:
- **Main window** — normal notebook plus the existing `/watching` channel surface
- **Sidebar window** — separate notebook/tab set with the title suffix ` - Sidebar`

Key implementation points:
- `WindowType::Sidebar` is a first-class window role persisted in `window-layout.json`
- `NativeMessaging` now supports:
  - `select <channel>` — compatibility path for main-window tab selection
  - `follow <channel>` — update main `/watching` and focus/create the matching sidebar tab
  - `sidebar` — ensure/show the integrated sidebar window
- The external `dotctl twitch` workflow targets the single running Technorino instance instead of launching a second process
- Hyprland should target the sidebar by class `com.chatterino.chatterino` plus the deterministic title suffix ` - Sidebar`

**Theme:**
- Color palette loaded from theme files
- Dynamic theme switching
- Widget styling via stylesheet delegation

### 5. Network Layer

**Callback-Based HTTP (NetworkRequest):**
```cpp
// Asynchronous, callback-based pattern
getHelix()->getUser(userId, [this](const Helix::User& user) {
    // Result posted to GUI thread automatically
    this->displayUser(user);
});
```

**IRC Connection (TwitchIrc):**
- Persistent connection to Twitch IRC
- Automatic reconnection with exponential backoff
- Message parsing and routing

**WebSocket (TwitchEventSub):**
- Subscribe to events: chat.message, channel.follow, etc.
- Real-time event delivery (replaces polling)

**IPC (Boost.Interprocess):**
- Message queue-based communication
- `NativeMessaging` singleton handles incoming messages
- Commands: list notebooks, select tab, send message
- External tool: `technorino-ipc` CLI

## Data Flow Examples

### Example 1: User Sends Message with Emote

```
User types ":)" in SplitInput
    ↓
SplitInput::onEmoteInserted() triggers
    ↓
Message builder adds EMOTE element for smiley
    ↓
User clicks "Send"
    ↓
TwitchIrc::send(message)
    ↓
Twitch server echoes message back
    ↓
TwitchIrc::parseMessage() receives echo
    ↓
MessageBuilder constructs message with emote
    ↓
Channel::messageAppended emitted
    ↓
Split::onMessageAppended()
    ↓
ChannelView renders with emote pixmap
    ↓
User sees their message with rendered emote
```

### Example 2: Low-Trust Command (L21 Feature)

```
User types "/monitor username"
    ↓
SplitInput::submit()
    ↓
CommandController::handleCommand()
    ↓
LowTrust::sendMonitor(channelId, userId)
    ↓
Helix::POST /moderation/monitors
    ↓
Twitch API responds (success or error)
    ↓
Callback posts result to GUI thread
    ↓
SplitInput displays confirmation or error toast
    ↓
User sees result in chat
```

### Example 3: Highlight Channel Filter (H3 Feature)

```
User edits Highlight Rule in HighlightingPage
    ↓
Clicks "Select Channels" button
    ↓
SelectChannelHighlightPopup opens
    ↓
Dialog displays joined channels with checkboxes
    ↓
User checks/unchecks channels
    ↓
Dialog::accepted()
    ↓
HighlightPhrase::channelNames updated
    ↓
HighlightController::_updateRules()
    ↓
Next message check includes channel filter
    ↓
If channel matches: highlight applied; else: normal render
```

### Example 4: IPC Tab Selection (technorino-ipc)

```
External process runs: technorino-ipc --select-tab "channel name"
    ↓
IPC message written to message queue
    ↓
NativeMessaging::run() polls queue
    ↓
Message received: action=SELECT_TAB, data="channel name"
    ↓
WindowManager::selectTab(name)
    ↓
Notebook::selectTab() locates matching split
    ↓
Split::focusRequested() emitted
    ↓
Split receives focus; scroll to top
    ↓
User sees tab selected
```

## Threading Model

### Main Thread (GUI Thread)
- All Qt widget operations
- UI events (mouse, keyboard)
- Paint events

### Worker Threads
- Network requests (HTTP, IRC, WebSocket) via `NetworkRequest::send()`
- File I/O (settings loading, image loading)
- Long-running tasks (plugin execution, message search)

### Thread Safety
- `postToThread()` helper posts lambda to GUI thread from worker
- `pajlada::Signals` handle cross-thread delivery
- `std::shared_ptr<Message>` safe to pass between threads
- Qt's signal/slot mechanism queues cross-thread signals automatically

**Example:**
```cpp
// Worker thread response
auto request = NetworkRequest(url)
    .onSuccess([this](const auto& response) {
        // Called from worker thread!
        auto result = parseResponse(response);

        // Post to GUI thread
        postToThread([this, result]() {
            // Now in GUI thread; safe to update widgets
            this->displayResult(result);
        });
    })
    .get();
```

## State Management

### Immutable Messages
- `Message` objects created once, never modified
- Elements (badges, emotes) resolved at creation time
- Safe to reference from any thread

### Mutable Settings
- `pajlada::SettingData<T>` with change notifications
- Settings read/write always on main thread
- Persisted to disk periodically

### Observable Channels
- `Channel` emits signals for all state changes
- Listeners (UI, controllers) react via signal connections
- No polling; event-driven updates

## Performance Considerations

### Message Rendering
- **Scroll backlog limit:** Configurable (default 1000 messages)
- **Layout caching:** Message height cached; recomputed on font/width changes
- **Emote caching:** LRU cache with configurable size
- **Image loading:** Asynchronous; placeholder shown while loading

### Network Efficiency
- **Rate limiting:** Helix API respect rate limits; exponential backoff on 429
- **EventSub:** Replaces polling; single WebSocket for all events
- **Connection pooling:** Single IRC connection per platform

### Memory Usage
- **Message queue:** Limited to scrollback setting (~10MB for 1000 messages)
- **Emote cache:** LRU bounds memory; old emotes evicted
- **Settings:** Loaded once at startup; updated incrementally

## Extension Points

### Adding a New Signal
1. Declare in base class header (e.g., `Channel.hpp`)
2. Emit from concrete implementation (e.g., `TwitchChannel.cpp`)
3. Connect in UI component (e.g., `SplitInput` for send timer)

### Adding a New Setting
1. Declare in `Settings.hpp` with namespace path (e.g., `/features/myFeature`)
2. Default value and type specified
3. Access via `getSettings()->myFeature.getValue()`
4. Listen to changes via `.changed.connect(...)`

### Adding a New Command
1. Declare in `CommandController::registerCommand()`
2. Implement logic or route to Helix API
3. Add help text to completion system
4. Test with `/help mycommand`

### Adding a New Settings Page
1. Create `settings/MySettingsPage.hpp` class
2. Build UI in constructor using `LayoutCreator`
3. Register in `SettingsDialog` constructor
4. Connect settings to UI elements

## Security Architecture

### OAuth & Authentication
- Tokens stored in system keychain (QtKeychain)
- Expired tokens auto-refreshed via Helix API
- No tokens logged or printed

### Input Validation
- All user input to commands validated
- IRC message length capped (Twitch limit 500 chars)
- XSS prevention: Links rendered as Qt Rich Text, not raw HTML

### API Safety
- All Helix API calls verified against spec
- Parameter validation before API call
- Rate limiting prevents abuse
- Error responses logged (no sensitive data)

## Known Limitations

| Limitation | Reason | Workaround |
|-----------|--------|-----------|
| Single platform session | OAuth tied to one account | Switch accounts in settings |
| No encrypted history | Chat not persisted to disk | Use chat logger plugin |
| IRC-only (no REST chat) | Twitch IRC is primary source | Falls back to EventSub for backup |
| 1000-message scrollback default | Memory/performance trade-off | Increase in settings (impacts performance) |

---

**Last Updated:** 2026-02-20
**Architecture Version:** 1.0
**Key Components:** Notebook, Split, Channel, Provider, Controller, Singleton
