# Research: Leafyrino & Homies — Tier 1 Features

Source: `/tmp/leafyrino`, `/tmp/chatterino7` (shallow clones)

---

## L3 — Chatter Count in Usercard

**IvrResolve struct** — new field:
```cpp
const int chatterCount;
// from: arr.at(0).toObject().value("chatterCount").toInt()
// fallback: -1 if null
```

**UserInfoPopup.hpp**:
```cpp
Label *chattersLabel = nullptr;
```

**UserInfoPopup.cpp** — added alongside `rolesLabel`:
```cpp
vbox.emplace<Label>("").assign(&this->ui_.chattersLabel);
// ... in getUserRoles callback:
if (userInfo.chatterCount >= 0) {
    this->ui_.chattersLabel->setText(
        TEXT_CHATTERS.arg(localizeNumbers(userInfo.chatterCount)));
} else {
    this->ui_.chattersLabel->setText(TEXT_CHATTERS.arg(TEXT_UNAVAILABLE));
}
```

Comes free from the **existing `getUserRoles` call** — no new API request needed.

---

## L4 — Last Live Date in Usercard

**IvrResolve struct** — new field:
```cpp
const QString lastBroadcastStartedAt;
// from: arr.at(0).toObject().value("lastBroadcast").toObject().value("startedAt").toString()
```

**UserInfoPopup.hpp**:
```cpp
Label *lastLiveLabel = nullptr;
```

**UserInfoPopup.cpp**:
```cpp
vbox.emplace<Label>("").assign(&this->ui_.lastLiveLabel);
// in getUserRoles callback:
if (!userInfo.lastBroadcastStartedAt.isEmpty()) {
    this->ui_.lastLiveLabel->setText(
        TEXT_LAST_LIVE.arg(userInfo.lastBroadcastStartedAt.section("T", 0, 0)));
    this->ui_.lastLiveLabel->setToolTip(/* "X days ago" relative time */);
    this->ui_.lastLiveLabel->setMouseTracking(true);
} else {
    this->ui_.lastLiveLabel->setText(TEXT_LAST_LIVE.arg(TEXT_UNAVAILABLE));
}
```

Also bundled with L3 — same `getUserRoles` response.

---

## L6 — Blocked User Placeholder Messages

**Leafyrino results showed `setPlaceholderText` for SplitInput (different feature).**
L6 is NOT present in leafyrino — the `Placeholder` enum value in `ShowIgnoredUsersMessages` was described in PORTABLE_FEATURES.md as leafyrino-specific but may not actually be implemented there.

**Alternative source:** The PORTABLE_FEATURES.md describes:
- Add `Placeholder` to `ShowIgnoredUsersMessages` enum in `IgnoreController.hpp`
- In `IrcMessageHandler.cpp`, build a placeholder message ~55 lines
- Add dropdown option in `IgnoresPage.cpp`

No direct code found in leafyrino — will need to implement from scratch based on description.

---

## L8 — Open Profile Picture Menu Hotkey

**ActionNames.hpp** — add to `HotkeyCategory::PopupWindow`:
```cpp
{"openProfilePictureMenu",
 ActionDefinition{"Usercard: Open profile picture menu"}},
```

**UserInfoPopup.cpp** — handler:
```cpp
{"openProfilePictureMenu", [this] {
    this->onKickProfilePictureClick(Qt::RightButton); // or equivalent
}},
```

Leafyrino also registers a default key `QKeySequence("M")` in HotkeyController.

---

## L12 — "Open in Logs" Message Context Action

**ChannelView.cpp** — added inside `addMessageContextMenuItems`:
```cpp
menu->addAction("Open &in logs", [messageID = msg->id, channelName = msg->channelName,
                                   dateTime = QDateTime(msg->serverReceivedTime).toUTC()] {
    QString logsDate = dateTime.toString("yyyy-MM-dd");
    QString logsJumpHash = messageID.isEmpty()
        ? dateTime.toString("yyyy-MM-ddTHH:mm:ssZ")
        : messageID;
    QDesktopServices::openUrl(QUrl(
        u"https://tv.supa.sh/logs?c=" % channelName % u"&d=" % logsDate % u"#" % logsJumpHash));
});
```

**Availability guard:** Only shown for Twitch channels (already implicit from `msg->channelName`).

---

## H2 — Per-Provider Emote Autocomplete Toggles

**Settings.hpp** — new BoolSettings (true by default):
```cpp
BoolSetting enable7TVCompletion  = {"/behaviour/autocompletion/enable7TVCompletion", true};
BoolSetting enableBTTVCompletion = {"/behaviour/autocompletion/enableBTTVCompletion", true};
BoolSetting enableFFZCompletion  = {"/behaviour/autocompletion/enableFFZCompletion", true};
```

**EmoteSource.cpp** — guards in `initializeFromChannel()`:
```cpp
if (getSettings()->enableBTTVCompletion) {
    // add BTTV channel emotes
}
if (getSettings()->enableFFZCompletion) {
    // add FFZ channel emotes
}
if (getSettings()->enable7TVCompletion) {
    // add 7TV emotes
}
```

Homies also guards global emotes (BTTV global, FFZ global) behind the same toggle.

**Settings page:** Checkboxes in a new "Technorino" page or existing General page.

---

## H4 — Moderation Mode Auto-Activate in Usercard

**ChannelView.hpp** — new field + method:
```cpp
void setModerationModeUsercard();
// private:
bool moderationModeUsercard = false;
```

**ChannelView.cpp** — implementation:
```cpp
void ChannelView::setModerationModeUsercard() {
    this->moderationModeUsercard = true;
}
// In getFlags():
if (this->moderationModeUsercard) {
    flags.set(MessageElementFlag::ModeratorUsercard);
}
```

**MessageElement.hpp** — new flag:
```cpp
ModeratorUsercard = (1LL << 60),
```

**MessageElement.cpp** — rendering logic when `ModeratorUsercard` flag set (shows mod tools in usercard).

**UserInfoPopup.cpp** — trigger during `updateLatestMessages()`:
```cpp
auto *twitchChannel = dynamic_cast<TwitchChannel *>(this->channel_.get());
bool isModUsercard = twitchChannel ? twitchChannel->hasModRights() : false;
if (isModUsercard) {
    this->ui_.latestMessages->setModerationModeUsercard();
}
```

---

## Unresolved Questions
- L6: No implementation found in leafyrino; need to build from scratch. Is this in scope for Tier 1?
- H4 `ModeratorUsercard` flag value `(1LL << 60)`: confirm no collision with existing flags in technorino's `MessageElementFlag`
- H2: Should global BTTV/FFZ emotes also be gated behind the same toggle, or only channel emotes?
