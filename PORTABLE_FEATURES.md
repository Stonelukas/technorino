# Portable Features from Other Forks

Features identified from Forserino (felyp7/Forserino), dankerino (Mm2PL/dankerino),
patcherino7 (ByteZ1337/patcherino), leafyrino (Leafyzito/leafyrino), and
Homies (itzAlex/chatterino7) that could be ported to technorino.

Legend: `[x]` = already in technorino, `[ ]` = missing, `[~]` = partially present

---

## Master Summary

### Forserino / Dankerino Features

| # | Feature | Origin | Status | Effort |
|---|---------|--------|--------|--------|
| F1 | Rainbow Username Colors | Forserino | `[ ]` Missing | Medium |
| F2 | Default Color Setting | Forserino | `[ ]` Missing | Trivial |
| F3 | Disable 20msg/30s Rate Limit | Forserino | `[~]` Different approach | Trivial |
| F4 | Banned Reason in Usercard | Forserino | `[x]` Done | Low |
| F5 | Toggle User Roles in Usercard | Forserino | `[~]` Always shows, no toggle | Trivial |
| F6 | User Bio in Usercard | Forserino | `[x]` Done | Low |
| F7 | User Color in Usercard | Forserino | `[x]` Done | Low |
| F8 | Extended Sub Info (gift, expiry, days left) | Forserino | `[x]` Done | Low |
| D1 | Lowercase Tab Completions | Dankerino | `[x]` Done | Trivial |
| D2 | Bridge User Impersonation | Dankerino | `[ ]` Missing | Low |
| D3 | Configurable Rate Limit Delays (ms) | Dankerino | `[ ]` Missing | Low |
| D4 | Supibot Whisper Shortcut (`/$`) | Dankerino | `[ ]` Missing | Trivial |
| D5 | Ctrl+L Clear Chat Shortcut | Dankerino | `[ ]` Missing | Trivial |
| D6 | IVR Bulk Emote Set Lookup | Dankerino | `[ ]` Missing | Low |

### Leafyrino Features

| # | Feature | Origin | Status | Effort |
|---|---------|--------|--------|--------|
| L1 | Folhinha Badges | Leafyrino | `[ ]` Missing | Medium |
| L2 | Homies Badges (triple-source) | Leafyrino | `[ ]` Missing | Medium |
| L3 | Chatter Count in Usercard | Leafyrino | `[x]` Done | Low |
| L4 | Last Live Date in Usercard | Leafyrino | `[x]` Done | Trivial |
| L5 | Search Engine Selection + Context Menu | Leafyrino | `[ ]` Missing | Medium |
| L6 | Blocked User Placeholder Messages | Leafyrino | `[ ]` Missing | Low |
| L7 | Mnemonic Button Support (Alt+key) | Leafyrino | `[ ]` Missing | Low |
| L8 | Open Profile Picture Menu Hotkey | Leafyrino | `[x]` Done | Trivial |
| L9 | Avatar Menu Refactor + Logs Entry | Leafyrino | `[~]` No logs, no mnemonics | Low |
| L10 | Custom Tab Colors | Leafyrino | `[ ]` Missing | Medium |
| L11 | Send Wait Timer (slow mode countdown) | Leafyrino | `[ ]` Missing | Medium |
| L12 | "Open in Logs" Message Context Action | Leafyrino | `[x]` Already present | Trivial |
| L13 | Stream Title in Live Messages | Leafyrino | `[ ]` Missing | Low |
| L14 | Separate Watchstreak Highlight | Leafyrino | `[ ]` Missing | Low |
| L15 | Character Limit for Deleted Messages | Leafyrino | `[ ]` Missing | Low |
| L16 | Sort Tabs Alphabetically | Leafyrino | `[ ]` Missing | Low |
| L17 | Markdown in User Notes | Leafyrino | `[ ]` Missing | Medium |
| L18 | Close Multiple Visible Tabs | Leafyrino | `[ ]` Missing | Low |
| L19 | Badges Link to Homepage in Context Menu | Leafyrino | `[ ]` Missing | Low |
| L20 | Emoji Viewer Categories | Leafyrino | `[ ]` Missing | Medium |
| L21 | /monitor, /restrict Mod Commands | Leafyrino | `[ ]` Missing | Low |
| L22 | /prediction, /poll Broadcaster Commands | Leafyrino | `[ ]` Missing | Medium |
| L23 | Enhanced /clip Command | Leafyrino | `[ ]` Missing | Low |

### Homies (itzAlex/chatterino7) Features

| # | Feature | Origin | Status | Effort |
|---|---------|--------|--------|--------|
| H1 | Homies Emotes (global + channel) | Homies | `[ ]` Missing | Medium |
| H2 | Per-Provider Emote Autocomplete Toggles | Homies | `[x]` Done | Low |
| H3 | Highlight Channel Select / Exclude | Homies | `[ ]` Missing | Medium |
| H4 | Moderation Mode Auto-Activate in Usercard | Homies | `[x]` Done | Low |

### Already in Technorino (no action needed)

| Feature | Origin |
|---------|--------|
| Nonce/Client Detection | Dankerino |
| Bot Rate Limits for JOINs | Dankerino |
| Placeholder Text Toggle | Dankerino |
| Gray-out Recent Messages Toggle | Dankerino (upstream) |
| mentionUsersWithAt | Homies |

---

## Forserino-Specific Features

### F1. Rainbow Username Colors — MISSING
Cycles the user's Twitch chat color before each sent message to create a rainbow
effect. Supports per-channel whitelisting, HSL controls (hue/saturation/lightness),
speed, starting hue, and a "true rainbow" mode requiring Turbo/Prime for the
extended color palette.

**Settings:** `rainbowMessages`, `rainbowMethod`, `rainbowMessagesPrime`,
`rainbowSpeed`, `rainbowStartingHue`, `rainbowSaturation`, `rainbowLight`,
`allowRainbowChannels`, `rainbowChannels`

**Files:**
- `src/providers/twitch/TwitchIrcServer.cpp` — Color change logic around `sendMessage()`
- `src/singletons/Settings.hpp` — ~10 new settings
- Settings page — Full UI section with color controls

**Notes:** ~300 lines of logic in TwitchIrcServer. Uses existing Helix `updateUserColor` API.

---

### F2. Default Color Setting — MISSING
Sets a "home" color to return to (useful alongside rainbow).

**Settings:** `enableDefaultColor`, `defaultColor`

**Files:** `src/singletons/Settings.hpp`, `src/providers/twitch/TwitchIrcServer.cpp`

---

### F3. Disable 20msg/30s Rate Limit — PARTIAL
`ignoreMaxMessageRateLimit` completely bypasses the 20-message cap check.
Technorino has `useBotLimitsMessage` (boolean toggle) but not a full bypass.

**Settings:** `ignoreMaxMessageRateLimit`

**Files:** `src/providers/twitch/TwitchIrcServer.cpp` — Two `if` guards around the cap check

---

### F4. Banned Reason in Usercard — MISSING
Shows why a user was banned via IVR API (`/v2/twitch/user/chat-properties`).

**Settings:** `showBannedReason`

**Files:**
- `src/providers/IvrApi.hpp` — Add `banReason` field to `IvrResolve`
- `src/widgets/dialogs/UserInfoPopup.cpp` — `bannedReasonLabel` display
- `src/widgets/dialogs/UserInfoPopup.hpp` — Label member

---

### F5. Toggle User Roles in Usercard — PARTIAL
Technorino already shows roles unconditionally. Forserino adds a toggle to hide them.

**Settings:** `showUserRoles`

**Files:** `src/widgets/dialogs/UserInfoPopup.cpp` — Wrap existing role display in `if` check

---

### F6. User Bio in Usercard — MISSING
Shows user's Twitch bio, truncated to 50 chars with full text in tooltip.

**Settings:** `showUserBio`

**Files:**
- `src/providers/IvrApi.hpp` — Add `userBio` to `IvrResolve`
- `src/widgets/dialogs/UserInfoPopup.cpp` — `userBioLabel` with truncation + tooltip

---

### F7. User Color in Usercard — MISSING
Displays the user's chat color as a colored label. Uses Helix `getUserColor` API
(already available in technorino).

**Files:**
- `src/widgets/dialogs/UserInfoPopup.cpp` — `userColorLabel` + Helix callback
- `src/widgets/dialogs/UserInfoPopup.hpp` — Label member

---

### F8. Extended Subscription Info — PARTIAL
Adds to the existing sub display:
- `daysRemaining` — Days until sub anniversary
- `endsAt` — Sub expiry timestamp (permanent subs show as "permanent")
- `isGifted` / `giftedBy` — Gift attribution

Technorino has basic sub info (tier, months) but lacks these fields.

**Files:**
- `src/providers/IvrApi.hpp` — Add `daysRemaining`, `endsAt`, `isGifted`, `giftedBy` to `IvrSubage`
- `src/widgets/dialogs/UserInfoPopup.cpp` — `daysRemainingLabel`, `endsAtLabel`

---

## Dankerino Features (inherited by Forserino)

### D1. Lowercase Tab-Completed Usernames — MISSING
Forces tab-completed usernames to lowercase.

**Settings:** `lowercaseUsernames`

**Files:** Completion handler — one `.toLower()` call

---

### D2. Bridge User Impersonation — MISSING
Messages from a configurable bridge bot (e.g. `supabridge`) are parsed with regex
`[I] <user> text` to extract the bridged user's name, making messages appear
as if sent by the original user.

**Settings:** `allowBridgeImpersonation`, `bridgeUser`

**Files:** `src/messages/MessageBuilder.cpp` — ~20 lines of regex parsing in message build

---

### D3. Configurable Rate Limit Delays — MISSING
Fine-grained ms control over message send delays:
- `twitchHighRateLimitDelay` (mod/VIP, default 100ms)
- `twitchLowRateLimitDelay` (regular user, default 1100ms)

Technorino only has a boolean `useBotLimitsMessage` toggle.

**Files:** `src/providers/twitch/TwitchIrcServer.cpp`, Settings page — Two IntInput widgets

---

### D4. Supibot Whisper Shortcut (`/$`) — MISSING
Typing `/$` auto-expands to `/w supibot `. ~6 lines in SplitInput.cpp.

---

### D5. Ctrl+L Clear Chat Shortcut — MISSING
Keyboard shortcut to clear the current split's messages.
May already be achievable via technorino's hotkey system.

---

### D6. IVR Bulk Emote Set Lookup — MISSING
API endpoint to look up Twitch emote sets in bulk by set IDs.

**Files:**
- `src/providers/IvrApi.hpp` — `IvrEmoteSet`, `IvrEmote` structs
- `src/providers/IvrApi.cpp` — `getBulkEmoteSets()` method

**Notes:** Low priority unless there's a consumer for this data.

---

## Leafyrino Features

**Note:** Leafyrino is built on top of technorino + chatterino7, so base features
are shared. These are the additions unique to leafyrino.

### L1. Folhinha Badges — MISSING
Displays badges from FolhinhaBot (Brazilian Twitch bot). Supports four tiers
with priority resolution: Plus, Plus Founder, Admin, Dev.
Fetches from `https://api.folhinhabot.com/plus`.

**Settings:** `showBadgesFolhinha`

**Files:**
- `src/providers/folhinha/FolhinhaBadges.hpp` / `.cpp` — New badge provider
- `src/Application.cpp` — Register badge provider
- `src/messages/MessageBuilder.cpp` — Hook into badge rendering
- Settings page — UI toggle

**Notes:** Follows same pattern as existing badge providers (7TV, BTTV, FFZ).

---

### L2. Homies Badges (triple-source) — MISSING
Displays badges from three sources simultaneously:
- ChatterinoHomies API (`https://chatterinohomies.com/api/badges/list`)
- itzAlex badges (`https://itzalex.github.io/badges`)
- itzAlex badges2 (`https://itzalex.github.io/badges2`)

Each user can have up to 3 simultaneous badges from different sources.

**Settings:** `showBadgesHomies`

**Files:**
- `src/providers/homies/HomiesBadges.hpp` / `.cpp` — New badge provider (3 API sources)
- Same registration pattern as Folhinha

---

### L3. Chatter Count in Usercard — MISSING
Shows the number of chatters in a user's channel in the usercard popup.
Uses IVR API `getUserRoles` endpoint which already returns `chatterCount`.

**Files:**
- `src/providers/IvrApi.hpp` — Add `chatterCount` field to `IvrResolve`
- `src/widgets/dialogs/UserInfoPopup.hpp` — Add `chattersLabel`
- `src/widgets/dialogs/UserInfoPopup.cpp` — Create label, populate from IVR callback

---

### L4. Last Live Date in Usercard — MISSING
Shows when a user was last live (e.g. "Last Live: 2025-01-15") with tooltip
showing "X days ago". Parsed from IVR `lastBroadcast.startedAt` field.

**Files:**
- `src/providers/IvrApi.hpp` — Add `lastBroadcastStartedAt` to `IvrResolve`
- `src/widgets/dialogs/UserInfoPopup.hpp` — Add `lastLiveLabel`
- `src/widgets/dialogs/UserInfoPopup.cpp` — Label with tooltip

**Notes:** Bundled with L3 — same IVR response, same change set.

---

### L5. Search Engine Selection + Context Menu Search — MISSING
Configurable search engine for right-click "Search with [engine]" on selected text.
Supports DuckDuckGo, Bing, Google, or custom URL. Includes incognito search option.

**Settings:** `searchEnabled`, `searchEngineUrl`, `searchEngineName`, `searchIncognito`

**Files:**
- `src/singletons/Settings.hpp` — 4 new settings
- `src/widgets/settingspages/GeneralPage.cpp` — Dropdown for engine presets + text fields
- `src/widgets/helper/ChannelView.cpp` — Context menu action

---

### L6. Blocked User Placeholder Messages — MISSING
Adds a "Placeholder" option to blocked users display. Instead of hiding messages
entirely, shows "Message from blocked user (show user)" where "(show user)" is
a clickable link that opens the usercard.

**Files:**
- `src/controllers/ignores/IgnoreController.hpp` — Add `Placeholder` to `ShowIgnoredUsersMessages` enum
- `src/controllers/ignores/IgnoreController.cpp` — Add case
- `src/providers/twitch/IrcMessageHandler.cpp` — Placeholder message building (~55 lines)
- `src/widgets/settingspages/IgnoresPage.cpp` — Add dropdown option

---

### L7. Mnemonic Button Support (Alt+key) — MISSING
Adds keyboard mnemonic support to usercard buttons. E.g. "&Logs" becomes Alt+L.
`LabelButton` enhanced with `mnemonicToDisplayText()` for underlined letter rendering.

**Files:**
- `src/widgets/buttons/LabelButton.hpp` / `.cpp` — `mnemonicToDisplayText()` static method
- `src/widgets/dialogs/UserInfoPopup.hpp` — `registerMnemonicButton()`, `mnemonicActions_` map
- `src/widgets/dialogs/UserInfoPopup.cpp` — Registration + `keyPressEvent` handler

---

### L8. Open Profile Picture Menu Hotkey — MISSING
Adds `openProfilePictureMenu` hotkey action to PopupWindow category.
Open the profile picture context menu with a keyboard shortcut instead of right-click.

**Files:**
- `src/controllers/hotkeys/ActionNames.hpp` — Add action
- `src/widgets/dialogs/UserInfoPopup.cpp` — Hotkey handler

---

### L9. Avatar Menu Refactor + Logs Entry — PARTIAL
Extracts the profile picture right-click menu into `showProfilePictureContextMenu()`.
Adds "Open channel logs in browser" entry (links to `tv.supa.sh/logs?c=username`).
Adds mnemonic shortcuts to all menu entries.

Technorino has the avatar menu inline but without logs entry or mnemonics.

**Files:**
- `src/widgets/dialogs/UserInfoPopup.hpp` — `showProfilePictureContextMenu()` declaration
- `src/widgets/dialogs/UserInfoPopup.cpp` — Implementation + logs entry + mnemonics

---

### L10. Custom Tab Colors — MISSING
Set custom colors per notebook tab via right-click > Tab Color.

**Files:**
- `src/widgets/helper/NotebookTab.hpp` — `setCustomTabColor()`, `resetCustomTabColor()`,
  `hasCustomTabColor()`, `getCustomTabColor()`, `customTabColor_` member
- `src/widgets/helper/NotebookTab.cpp` — Implementation + right-click menu + painting

**Notes:** Also needs persistence in window layout descriptors.

---

### L11. Send Wait Timer (Slow Mode Countdown) — MISSING
Shows a timer/countdown in the chat input area indicating when you can send
your next message (slow mode, timeouts). Disabled by default.

**Settings:** `showSendWaitTimer`

**Files:**
- `src/singletons/Settings.hpp` — Setting
- `src/widgets/splits/SplitInput.cpp` — `sendWaitStatus` label, timer logic

---

### L12. "Open in Logs" Message Context Action — MISSING
Right-click a message to open it in logs (links to Supatv logs).

**Files:** `src/widgets/helper/ChannelView.cpp` — Context menu action

---

### L13. Stream Title in Live Messages — MISSING
Setting to display the stream title when a channel goes live.

**Files:** Settings + live message builder

---

### L14. Separate Watchstreak Highlight — MISSING
Separate highlight color/option for watchstreak notifications
(distinct from other highlights).

**Files:** Settings + `MessageLayout.cpp` highlight logic

---

### L15. Character Limit for Deleted Messages — MISSING
Setting to configure how many characters of deleted messages to show.

**Files:** Settings + message display logic

---

### L16. Sort Tabs Alphabetically — MISSING
Menu action to sort all tabs A-Z.

**Files:** `src/widgets/Notebook.cpp` — Sort action in tab context menu

---

### L17. Markdown in User Notes — MISSING
User notes now support Markdown formatting/rendering.

**Files:** User notes dialog — Markdown parser integration

---

### L18. Close Multiple Visible Tabs — MISSING
Batch-close tabs option.

**Files:** `src/widgets/Notebook.cpp` — Menu action

---

### L19. Badges Link to Homepage in Context Menu — MISSING
Like emotes, badges now have clickable links to their homepage in the context menu.

**Files:** Badge tooltip/context menu logic

---

### L20. Emoji Viewer Categories — MISSING
Emojis organized by category in the emoji picker.

**Files:** Emoji viewer widget

---

### L21. /monitor, /restrict Mod Commands — MISSING
New moderation commands: `/(un)monitor` and `/(un)restrict` for moderators.

**Files:** Command registration + Helix API calls

---

### L22. /prediction, /poll Broadcaster Commands — MISSING
Full prediction management: `/prediction`, `/cancelprediction`, `/lockprediction`,
`/completeprediction`. Full poll management: `/poll`, `/cancelpoll`, `/endpoll`.
Broadcaster-only commands.

**Files:** Command registration + Helix API calls

**Notes:** Significant — requires Helix prediction/poll API integration.

---

### L23. Enhanced /clip Command — MISSING
`/clip` command with title and duration options.

**Files:** Command registration + Helix clip API enhancement

---

## Homies (itzAlex/chatterino7) Features

### H1. Homies Emotes — MISSING
Global and per-channel emotes fetched from `itzalex.github.io/emotes`.
Displayed in chat alongside BTTV/FFZ/7TV emotes.

**Files:**
- `src/providers/homies/HomiesEmotes.hpp` / `.cpp` — New emote provider
- `src/Application.cpp` — Register provider
- `src/messages/MessageBuilder.cpp` — Hook into emote rendering

---

### H2. Per-Provider Emote Autocomplete Toggles — MISSING
Individual on/off settings for each emote provider in tab-completion:
`enableHomiesCompletion`, `enable7TVCompletion`, `enableBTTVCompletion`,
`enableFFZCompletion`.

**Files:**
- `src/singletons/Settings.hpp` — 4 new `BoolSetting`s
- `src/controllers/completion/strategies/SmartTabCompletionStrategy.cpp` (or similar) — Guard each provider behind its setting
- Settings page — 4 checkboxes

---

### H3. Highlight Channel Select / Exclude — MISSING
Per-highlight-rule channel whitelist and blacklist. Each `HighlightPhrase` can
be configured to only fire in specific channels, or to be excluded from specific
channels. Adds "Select Channels" and "Exclude Channels" buttons to each row
in the Highlighting settings page.

**Files:**
- `src/controllers/highlights/HighlightPhrase.hpp` — Add `isGlobalHighlight`, `getChannels()`, `getExcludedChannels()`
- `src/controllers/highlights/HighlightController.cpp` — Apply channel filter during evaluation
- `src/widgets/settingspages/HighlightingPage.cpp` — Two new per-row buttons
- New dialogs: `SelectChannelWidget`, `ExcludeChannelWidget`

**Notes:** Most useful for streamers/mods who follow many channels.

---

### H4. Moderation Mode Auto-Activate in Usercard — MISSING
When a usercard is opened in a channel where you're a moderator, the embedded
recent-messages view automatically enables moderation mode
(`setModerationModeUsercard()` / `ModeratorUsercard` flag on ChannelView).

**Files:**
- `src/widgets/dialogs/UserInfoPopup.cpp` — Check mod status, call `setModerationModeUsercard()`
- `src/widgets/splits/ChannelView.hpp` / `.cpp` — `ModeratorUsercard` flag

---

## Recommended Porting Order (All Forks Combined)

### Tier 1: High value, low effort — port first
1. **Usercard IVR enhancements** (F4, F6, F7, F8, L3, L4) — Banned reason, bio,
   color, extended sub info, chatter count, last live date. All use existing IVR/Helix
   APIs, just add fields + labels.
2. **Blocked user placeholder** (L6) — Nice UX, one enum value + ~55 lines
3. **"Open in Logs" context action** (L12) — Trivial, one menu item
4. **Profile picture menu hotkey** (L8) — Trivial
5. **Lowercase tab completions** (D1) — One `.toLower()` call
6. **Moderation mode auto-activate in usercard** (H4) — Check mod status, set flag
7. **Per-provider emote autocomplete toggles** (H2) — 4 settings + guards

### Tier 2: Medium value, low-medium effort
8. **Search engine selection** (L5) — 4 settings + context menu action
9. **Avatar menu refactor + logs** (L9) — Extract + add logs entry
10. **Mnemonic shortcuts** (L7) — Small LabelButton + UserInfoPopup changes
11. **Bridge impersonation** (D2) — ~20 lines regex parsing
12. **Sort tabs alphabetically** (L16) — Simple sort action
13. **Close multiple tabs** (L18) — Menu action
14. **Send wait timer** (L11) — Countdown in input area
15. **Stream title in live messages** (L13) — Setting + message builder
16. **Mod commands /monitor /restrict** (L21) — Helix API calls
17. **Enhanced /clip** (L23) — Title + duration params
18. **Highlight channel select/exclude** (H3) — Per-rule channel whitelist/blacklist

### Tier 3: Medium value, medium-high effort
19. **Custom tab colors** (L10) — Storage, painting, persistence
20. **Rainbow colors** (F1, F2) — ~300 lines, fun but complex
21. **Prediction/poll commands** (L22) — Full Helix API integration
22. **Badges: Folhinha + Homies** (L1, L2, H1) — New badge + emote providers
23. **Rate limit controls** (F3, D3) — Power user feature
24. **Markdown in user notes** (L17) — Markdown parser integration
25. **Emoji viewer categories** (L20) — Widget restructuring

### Tier 4: Low priority / niche
26. **Badges link to homepage** (L19) — Nice-to-have
27. **Watchstreak highlight** (L14) — Separate highlight color
28. **Deleted message char limit** (L15) — Setting
29. **Bot shortcuts** (D4) — Niche
30. **Ctrl+L clear** (D5) — Achievable via hotkey system
31. **IVR emote sets** (D6) — No clear consumer
