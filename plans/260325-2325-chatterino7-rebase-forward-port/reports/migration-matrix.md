# Migration Matrix: technorino → current SevenTV/chatterino7

This report converts the validated migration plan into an execution-oriented matrix.

## Validated Constraints

- **Primary strategy:** controlled forward-port from latest `SevenTV/chatterino7`
- **First branch goal:** minimal viable migration first
- **Sidebar:** allowed to defer
- **History:** prefer clean new migration commits
- **Docs:** keep alongside runtime migration, but do not let docs block runtime stability

## Delivery Rule

For the first upstream-based branch, treat features as one of:
- **Migrate now** — part of the minimal viable branch
- **Migrate if cheap** — include only if it lands with low conflict cost
- **Defer** — preserve as follow-up work after the new base is stable
- **Drop** — intentionally do not carry forward unless a new reason appears

---

## Phase-ordered Migration Matrix

| Order | Group / subfeature | Source | First-pass decision | Port method | Why |
|------|---------------------|--------|---------------------|-------------|-----|
| 1 | IPC queue naming + tab select/create | `e2853a060` | Migrate now | **Manual-port** | Small, high-value workflow feature; touches app startup and native messaging |
| 2 | `technorino-ipc` CLI tool | `856f0b1f8` | Migrate now | **Cherry-pick or manual-port** | Self-contained tool; very strong candidate for clean replay |
| 3 | Pinned chat plumbing (PubSub + channel state) | `361e1eec4`, `e0aa9c980` | Migrate now | **Manual-port** | Valuable user-facing feature; upstream Twitch internals likely drifted |
| 4 | Pinned chat toast UI | `361e1eec4`, `e0aa9c980` | Migrate now | **Manual-port** | Depends on split/widget internals; likely conflict-prone but isolated enough |
| 5 | Tier 1 usercard enhancements (F4/F6/F7/F8, L3/L4) | `849697807` | Migrate now | **Split + manual-port** | High user value; clustered mostly around `UserInfoPopup`, IVR, Helix |
| 6 | Tier 1 autocomplete/provider toggles (D1, H2, L8) | `849697807` | Migrate if cheap | **Split; cherry-pick small hunks or manual-port** | Useful but less critical than IPC/pinned chat/usercard |
| 7 | Tier 1 moderation-mode usercard behavior (H4) | `849697807` | Migrate if cheap | **Manual-port** | Small feature, but depends on current channel view behavior |
| 8 | Tier 2 bridge impersonation (D2) | `02ae481a2` | Migrate now | **Manual-port** | Small, localized, distinct behavior in `MessageBuilder` |
| 9 | Tier 2 search engine selection (L5) | `02ae481a2` | Migrate if cheap | **Manual-port** | Settings/UI/context-menu touchpoints; useful but not core migration blocker |
| 10 | Tier 2 mnemonic buttons (L7) | `02ae481a2` | Defer | **Manual-port later** | UI polish, not core parity |
| 11 | Tier 2 send wait timer (L11) | `02ae481a2` | Migrate if cheap | **Manual-port** | Nice UX, but touches Twitch/Kick and input timing state |
| 12 | Tier 2 low-trust commands (L21) | `02ae481a2` | Defer | **Manual-port later** | New command surface + Helix API wiring; lower priority than baseline migration |
| 13 | Tier 2 highlight channel filter (H3) | `02ae481a2` | Defer | **Manual-port later** | Heavy settings/model/dialog work; not minimal viable |
| 14 | Tier 3 custom tab colors (L10) | `03c586847` | Migrate if cheap | **Manual-port** | User-visible and contained enough to consider early if notebook internals cooperate |
| 15 | Tier 3 configurable send delays (D3) | `03c586847` | Defer | **Manual-port later** | Adjacent to Twitch send logic; not essential for first branch |
| 16 | Tier 3 Homies badges/emotes (L2/H1) | `03c586847` | Defer | **Manual-port later** | New providers + network integration; medium maintenance cost |
| 17 | Tier 3 rainbow/default colors (F1/F2) | `03c586847` | Defer | **Manual-port later** | Large Twitch send-path/settings feature; attractive but not baseline-critical |
| 18 | Sidebar integration | `08dde2366` | Defer | **Manual-port later** | Validated as optional for first branch; high overlap with window/notebook code |
| 19 | Docs/plans for migrated features | multiple | Migrate alongside | **Selective copy/manual update** | Keep docs in scope, but only for features actually migrated |

---

## Concrete Recommendations by Group

## 1) IPC foundation

### Includes
- `--ipc-name` support
- native message queue naming override
- tab-select behavior that focuses existing tab or creates one
- standalone `technorino-ipc` sender tool

### Source commits
- `e2853a060`
- `856f0b1f8`

### Files
- `src/Application.cpp`
- `src/common/Args.cpp`
- `src/common/Args.hpp`
- `src/singletons/NativeMessaging.cpp`
- `src/singletons/NativeMessaging.hpp`
- `CMakeLists.txt`
- `tools/ipc-sender/CMakeLists.txt`
- `tools/ipc-sender/main.cpp`

### Conflict outlook
- **Low to medium**
- Likely conflicts in `Application.cpp`, `Args.cpp`, and `NativeMessaging.cpp`
- CLI tool is mostly isolated

### Recommended method
- **Manual-port** `e2853a060`
- **Try cherry-pick first** for `856f0b1f8`; fall back to manual-port if build wiring changed

### Verification checkpoint
- Build app + CLI tool
- Confirm external `select <channel>` can focus an existing tab and create one if missing

---

## 2) Pinned chat flow

### Includes
- PubSub topic subscription and message decode
- channel state updates for pinned messages
- split toast rendering and timer/dismiss behavior

### Source commits
- `361e1eec4`
- `e0aa9c980`

### Files
- `src/providers/twitch/PubSubClient.cpp`
- `src/providers/twitch/PubSubManager.cpp`
- `src/providers/twitch/PubSubManager.hpp`
- `src/providers/twitch/PubSubMessages.hpp`
- `src/providers/twitch/pubsubmessages/PinnedChat.cpp`
- `src/providers/twitch/pubsubmessages/PinnedChat.hpp`
- `src/providers/twitch/TwitchChannel.cpp`
- `src/providers/twitch/TwitchChannel.hpp`
- `src/providers/twitch/TwitchIrcServer.cpp`
- `src/widgets/splits/Split.cpp`
- `src/widgets/splits/Split.hpp`
- `src/widgets/splits/SplitToast.cpp`
- `src/widgets/splits/SplitToast.hpp`
- `src/CMakeLists.txt`

### Conflict outlook
- **High**
- PubSub/Twitch internals are likely to have changed upstream
- Split/widget surfaces also tend to drift

### Recommended method
- **Manual-port only**
- Treat backend plumbing and toast UI as two sub-steps with a build/test boundary between them

### Verification checkpoint
- Build after backend wiring
- Smoke test pinned message appear/update/unpin/expiry flows
- Verify dismiss is local-only and does not break future pin events

---

## 3) Tier 1: usercard and user-facing baseline improvements

### Still pending as dedicated follow-up feature group
- F4 banned reason
- F6 user bio
- F7 user color
- F8 extended sub info
- L3 chatter count
- L4 last live date
- broader `UserInfoPopup` / usercard polish and workflow enhancements

### Migrate if cheap
- D1 lowercase tab-completed usernames
- H2 per-provider emote autocomplete toggles
- L8 open profile picture menu hotkey
- H4 moderation mode auto-activate in usercard

### Source commit
- `849697807`

### Files
- `src/widgets/dialogs/UserInfoPopup.cpp`
- `src/widgets/dialogs/UserInfoPopup.hpp`
- `src/providers/IvrApi.hpp`
- `src/providers/twitch/api/Helix.cpp`
- `src/providers/twitch/api/Helix.hpp`
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/TechnorinoPage.cpp`
- `src/controllers/completion/sources/EmoteSource.cpp`
- `src/util/Helpers.cpp`
- `src/util/Helpers.hpp`
- `src/widgets/helper/ChannelView.cpp`
- `src/widgets/helper/ChannelView.hpp`
- `src/controllers/hotkeys/ActionNames.hpp`
- `src/widgets/splits/SplitInput.cpp`

### Conflict outlook
- **Medium to high** overall
- **Medium** for `UserInfoPopup`, `IvrApi`, `Helix`, settings additions
- **Low to medium** for completion toggles and small helper changes

### Recommended method
- Split this old aggregate commit into at least 3 migration commits:
  1. usercard data model/API extensions
  2. usercard UI rendering
  3. completion/hotkey/moderation extras
- Mostly **manual-port**, with selective hunk reuse where obvious

### Verification checkpoint
- Usercard opens cleanly for normal/mod/banned/subbed users
- No empty-label layout breakage
- Completion settings still function and do not break upstream defaults

---

## 4) Tier 2: selective migration only

### Migrate now
- D2 bridge impersonation

### Migrate if cheap
- L5 search engine selection
- L11 send wait timer

### Defer
- L7 mnemonic buttons
- L21 low-trust commands
- H3 highlight channel filter

### Source commit
- `02ae481a2`

### Files by subfeature

#### D2 bridge impersonation
- `src/messages/MessageBuilder.cpp`
- `src/messages/MessageBuilder.hpp`
- `src/widgets/settingspages/IgnoresPage.cpp`
- `src/singletons/Settings.hpp`

**Conflict:** low to medium  
**Method:** manual-port  
**Why now:** localized, distinctive, cheap enough

#### L5 search engine selection
- `src/widgets/settingspages/GeneralPage.cpp`
- `src/singletons/Settings.hpp`
- `src/widgets/dialogs/UserInfoPopup.cpp`
- possibly related selected-text handling

**Conflict:** medium  
**Method:** manual-port if current upstream selection flow is still close  
**Why not mandatory:** convenience feature, not baseline

#### L11 send wait timer
- `src/providers/twitch/TwitchChannel.cpp`
- `src/providers/twitch/TwitchChannel.hpp`
- `src/providers/kick/KickChannel.cpp`
- `src/providers/kick/KickChannel.hpp`
- `src/providers/twitch/IrcMessageHandler.cpp`
- `src/providers/kick/KickMessageBuilder.cpp`
- `src/widgets/splits/SplitInput.cpp`
- `src/widgets/splits/SplitInput.hpp`

**Conflict:** high  
**Method:** manual-port only  
**Why only if cheap:** touches timing/event flows in both Twitch and Kick

#### Deferred Tier 2 items
- L7 mnemonic buttons → defer as polish
- L21 low-trust commands → defer until base Helix/command surfaces stabilize
- H3 highlight channel filter → defer because it spans controller/model/settings/dialog serialization

---

## 5) Tier 3: mostly follow-up territory

### Migrate if cheap
- L10 custom tab colors

### Defer
- D3 configurable rate limit delays
- L2/H1 Homies badges/emotes
- F1/F2 rainbow/default username colors

### Source commit
- `03c586847`

### Files by subfeature

#### L10 custom tab colors
- `src/widgets/helper/NotebookTab.cpp`
- `src/widgets/helper/NotebookTab.hpp`
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/TechnorinoPage.cpp`
- maybe `src/common/WindowDescriptors.*`

**Conflict:** medium to high  
**Method:** manual-port  
**Reasonable early candidate:** self-contained visual feature if notebook APIs still align

#### D3 configurable rate limit delays
- `src/providers/twitch/TwitchIrcServer.cpp`
- `src/singletons/Settings.hpp`
- settings UI

**Conflict:** medium  
**Method:** manual-port later  
**Why defer:** not essential to baseline parity

#### L2/H1 Homies badges/emotes
- `src/Application.cpp`
- `src/Application.hpp`
- `src/providers/homies/HomiesBadges.*`
- `src/providers/homies/HomiesEmotes.*`
- `src/messages/MessageBuilder.*`
- `src/CMakeLists.txt`

**Conflict:** medium  
**Method:** manual-port later  
**Why defer:** new providers/network logic; maintenance cost higher than immediate value

#### F1/F2 rainbow/default username colors
- `src/providers/twitch/TwitchIrcServer.cpp`
- `src/singletons/Settings.hpp`
- `src/widgets/settingspages/TechnorinoPage.cpp`

**Conflict:** high  
**Method:** manual-port later  
**Why defer:** large send-path behavior change with many settings

---

## 6) Sidebar integration

### Includes
- sidebar window role and persistence
- IPC routing differences between main/select/follow/sidebar flows
- window manager changes for integrated sidebar behavior

### Source commit
- `08dde2366`

### Runtime files
- `src/common/WindowDescriptors.cpp`
- `src/singletons/NativeMessaging.cpp`
- `src/singletons/NativeMessaging.hpp`
- `src/singletons/WindowManager.cpp`
- `src/singletons/WindowManager.hpp`
- `src/widgets/Window.cpp`
- `src/widgets/Window.hpp`
- `src/widgets/dialogs/UserInfoPopup.cpp`
- `src/widgets/dialogs/UserInfoPopup.hpp`
- `tools/ipc-sender/main.cpp`

### Conflict outlook
- **Very high**
- This sits directly on window/notebook/routing internals that are likely to have evolved upstream

### Recommended method
- **Manual-port later** only
- Strip out `.trellis`, `AGENTS.md`, brainstorm/planning artifacts from runtime migration commits

### Verification checkpoint
- Only after base migration is stable
- Validate persistence, reopen behavior, IPC routing, and external workflow end-to-end

---

## 7) Cherry-pick vs manual-port shortlist

## Safe to try cherry-pick first
- `856f0b1f8` — IPC sender tool
- selected small hunks from `849697807` affecting helper/settings/hotkey glue only

## Manual-port by default
- `e2853a060` — touches startup + native messaging behavior
- `361e1eec4`, `e0aa9c980` — Twitch PubSub + split UI
- most of `849697807` — usercard/API/settings integration
- most of `02ae481a2` — settings/UI/provider coordination
- all of `03c586847` runtime portions — large aggregate with notebook/Twitch/provider changes
- `08dde2366` — window manager/sidebar routing

---

## Suggested first migration slice

If the goal is to get to a credible first upstream-based branch quickly, I would target this exact first slice:

1. IPC queue naming + `technorino-ipc`
2. Pinned chat backend + toast UI
3. Tier 1 usercard enhancements (F4/F6/F7/F8/L3/L4)
4. Bridge impersonation (D2)
5. Optional if still cheap: lowercase usernames (D1), provider autocomplete toggles (H2), tab colors (L10)

Everything else becomes an explicit follow-up milestone.

---

## Recommended follow-up milestones

### Milestone A — Baseline migration
- IPC foundation
- pinned chat
- usercard baseline enhancements
- bridge impersonation
- docs for migrated features

### Milestone B — Quality-of-life restoration
- search engine selection
- send wait timer
- lowercase username completion
- provider autocomplete toggles
- custom tab colors

### Milestone C — Advanced feature restoration
- low-trust commands
- highlight channel filters
- Homies badges/emotes
- rainbow/default color system

### Milestone D — Sidebar restoration
- full integrated sidebar workflow

---

## Explicit non-goals for the first branch

- exact history preservation
- full Tier 2/Tier 3 parity
- sidebar parity
- carrying over planning/trellis/agent artifacts verbatim
