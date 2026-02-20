# Messaging / Moderation / Highlight Features — Research Report

## D2 — Bridge User Impersonation

**Source:** `/tmp/dankerino/src/messages/MessageBuilder.cpp:1673-1708`

**Settings (2 new):**
```
BoolSetting allowBridgeImpersonation = {"/misc/allowBridgeImpersonation", false};
QStringSetting bridgeUser = {"/misc/bridgeUser", "supabridge"};
```

**MessageBuilder.cpp insertion** (in `buildMessage()` or equivalent, after loginName extraction):
```cpp
bool isBridged = false;
if (getSettings()->allowBridgeImpersonation &&
    builder->loginName == getSettings()->bridgeUser)
{
    QRegularExpression bridgeMeta(R"(^(\[.\]) <(.+?)> (.*)$)");
    auto m = bridgeMeta.match(content);
    if (m.hasMatch())
    {
        auto platform = m.captured(1);
        auto user = m.captured(2);
        content = m.captured(3);
        builder->loginName = user + platform;
        isBridged = true;
    }
}
```

Also gates nonce fuckery check behind `!isBridged`.

**Files to modify in technorino:**
- `src/singletons/Settings.hpp` — 2 settings
- `src/messages/MessageBuilder.cpp` — ~20 lines at message building stage
- `src/widgets/settingspages/GeneralPage.cpp` (or DanPage) — 2 UI fields

**Risk:** Must insert at the right point in message parsing (before display name is shown). Find where `builder->loginName` is assigned from IRC tags.

---

## L21 — /monitor, /restrict, /unmonitor, /unrestrict Commands

**Source:** `/tmp/leafyrino/src/controllers/commands/builtin/twitch/LowTrust.cpp`

**Implementation pattern:** Follows exact same structure as Ban.cpp, AddModerator.cpp, etc.

```cpp
// LowTrust.cpp
void addSuspiciousTreatment(ctx, command, usage, bool restrict) {
    // validate twitchChannel, words.size() >= 2, not anon
    getHelix()->getUserByName(words[1],
        [roomId, modId, restrict](const auto &u) {
            getHelix()->addSuspiciousUser(roomId, modId, u.id, restrict,
                [] { /* handled by eventsub */ },
                [](const auto &err) { /* error msg */ });
        }, errorCallback);
}

// Exposes: monitorUser, restrictUser, unmonitorUser, unrestrictUser
```

**Helix API methods MISSING from technorino — must add:**
```cpp
// Helix.hpp
virtual void addSuspiciousUser(QString broadcasterID, QString moderatorID,
    QString userID, bool restrict,
    ResultCallback<> successCallback,
    FailureCallback<HelixError> failureCallback) = 0;

virtual void removeSuspiciousUser(QString broadcasterID, QString moderatorID,
    QString userID,
    ResultCallback<> successCallback,
    FailureCallback<HelixError> failureCallback) = 0;
```

**Helix.cpp:** `PATCH https://api.twitch.tv/helix/moderation/low_trust_users` (add) and `DELETE` (remove).

**Files to create:**
- `src/controllers/commands/builtin/twitch/LowTrust.hpp`
- `src/controllers/commands/builtin/twitch/LowTrust.cpp`

**Files to modify:**
- `src/providers/twitch/api/Helix.hpp` — 2 virtual + 2 impl declarations
- `src/providers/twitch/api/Helix.cpp` — implement HTTP calls
- `src/controllers/commands/CommandController.cpp` — register 4 commands
- `CMakeLists.txt` — add LowTrust.cpp

**Risk:** Helix `suspicious_status` API is not well-documented. The `restrict` bool maps to `"restricted"` treatment, `false` maps to `"monitored"`.

---

## H3 — Highlight Channel Select/Exclude

**Source:** `/tmp/chatterino7/src/controllers/highlights/`

**HighlightPhrase additions:**
```cpp
// Constructor gains 2 new params
HighlightPhrase(..., bool isGlobal, std::vector<std::string> channels,
                std::vector<std::string> excludedChannels);

bool isGlobalHighlight() const;  // true = fire in all channels
const std::vector<std::string> &getChannels() const;
const std::vector<std::string> &getExcludedChannels() const;

// Serialization adds "global", "channels", "excluded_channels" keys
```

**HighlightController.cpp filter logic:**
```cpp
auto channels = highlight.getChannels();
auto excludedChannels = highlight.getExcludedChannels();

bool inChannel = highlight.isGlobalHighlight() ||
    std::any_of(channels.begin(), channels.end(),
        [&channelName](const auto &ch) { return ch == channelName.toStdString(); });

bool excluded = std::any_of(excludedChannels.begin(), excludedChannels.end(),
    [&channelName](const auto &ch) { return ch == channelName.toStdString(); });

if (!inChannel || excluded) continue;
```

**HighlightModel changes:**
- Add 2 new columns: "Select Channels" (button), "Exclude Channels" (button)
- Serialize/deserialize new fields
- Each row shows "All Channels" or comma-joined channel list

**HighlightingPage changes:**
- Add "Select Channels" and "Exclude Channels" per-row buttons
- Opens a dialog with a list of channels to include/exclude
- SelectChannelWidget / ExcludeChannelWidget dialogs (can be one widget with a mode)

**Files to modify in technorino:**
- `src/controllers/highlights/HighlightPhrase.hpp` / `.cpp` — 3 new fields + methods
- `src/controllers/highlights/HighlightController.cpp` — channel filter in 2 places
- `src/controllers/highlights/HighlightModel.hpp` / `.cpp` — 2 new columns
- `src/widgets/settingspages/HighlightingPage.cpp` — 2 new per-row buttons
- New dialogs (or reuse existing channel selection widget)

**Risk:** Most complex feature. HighlightModel serialization must be backward-compatible.
Requires persistent channel lists per highlight rule (JSON array in settings).

## Unresolved Questions

1. Does dankerino's bridge impersonation also need to handle display names (vs loginName)?
2. H3: Can we reuse `SelectChannelDialog` or do we need a custom list-edit widget?
3. L21: The `addSuspiciousUser` Twitch API endpoint — is it actually `PATCH /helix/moderation/low_trust_users`?
4. L11: Should the `sendWaitUpdate` signal be added to `Channel` base or only to `TwitchChannel`/`KickChannel`?
