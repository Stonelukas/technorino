# Phase 2: UserInfoPopup Enhancements

**Context:** [Plan](plan.md) | [Research F/D](research/researcher-forserino-dankerino-report.md) | [Research L/H](research/researcher-leafyrino-homies-report.md)
**Depends on:** Phase 1 (IVR/Helix extensions), Phase 4 (H4 ChannelView method)

## Overview
- **Priority:** P1
- **Status:** complete
- **Features:** F4 (ban reason), F6 (user bio), F7 (user color), F8 (extended sub), L3 (chatter count), L4 (last live), L8 (profile hotkey), H4 (mod auto-activate)

## Key Insights
- All IVR fields (F4, F6, L3, L4) come from the **existing** `getUserRoles()` call — no extra network requests
- F8 fields come from the **existing** `getSubage()` call
- F7 adds one new Helix call (`getUserColor`) per usercard open
- H4 triggers `setModerationModeUsercard()` (added in Phase 4) during `updateLatestMessages()`
- L8 adds one entry to the PopupWindow hotkey map

## Related Code Files
- `src/widgets/dialogs/UserInfoPopup.hpp` — add label members
- `src/widgets/dialogs/UserInfoPopup.cpp` — label creation, API callbacks
- `src/controllers/hotkeys/ActionNames.hpp` — L8 hotkey entry

## Implementation Steps

### 1. Add new label members to `UserInfoPopup::ui_` struct (`UserInfoPopup.hpp`)

```cpp
Label *bannedReasonLabel = nullptr;   // F4
Label *userBioLabel = nullptr;        // F6
Label *userColorLabel = nullptr;      // F7
Label *daysRemainingLabel = nullptr;  // F8
Label *endsAtLabel = nullptr;         // F8
Label *chattersLabel = nullptr;       // L3
Label *lastLiveLabel = nullptr;       // L4
```

### 2. Create labels in constructor (`UserInfoPopup.cpp`)

Inside the userinfo layout section, after `rolesLabel`:

**F4 (guarded by setting):**
```cpp
if (getSettings()->showBannedReason) {
    vbox.emplace<Label>("").assign(&this->ui_.bannedReasonLabel);
}
```

**F6 (guarded by setting):**
```cpp
if (getSettings()->showUserBio) {
    vbox.emplace<Label>("").assign(&this->ui_.userBioLabel);
}
```

**F7 (always shown):**
```cpp
this->ui_.userColorLabel = addCopyableLabel(box, "Copy Color");
```

**F8 (after existing subageLabel):**
```cpp
vbox.emplace<Label>("").assign(&this->ui_.daysRemainingLabel);
vbox.emplace<Label>("").assign(&this->ui_.endsAtLabel);
```

**L3 + L4 (always shown):**
```cpp
vbox.emplace<Label>("").assign(&this->ui_.chattersLabel);
vbox.emplace<Label>("").assign(&this->ui_.lastLiveLabel);
```

### 3. Populate labels in `getUserRoles` callback

Find the existing `getUserRoles` callback (around line 1217 in current code) and add:

```cpp
// F4
if (getSettings()->showBannedReason && !userInfo.banReason.isEmpty()) {
    this->ui_.bannedReasonLabel->setText("Ban reason: " + userInfo.banReason);
}

// F6
if (getSettings()->showUserBio) {
    QString truncated = userInfo.userBio.left(50);
    if (userInfo.userBio.size() > 50) truncated += "…";
    this->ui_.userBioLabel->setText("Bio: " + truncated);
    this->ui_.userBioLabel->setToolTip(userInfo.userBio);
    this->ui_.userBioLabel->setMouseTracking(true);
}

// L3
if (userInfo.chatterCount >= 0) {
    this->ui_.chattersLabel->setText(
        "Chatters: " + localizeNumbers(userInfo.chatterCount));
} else {
    this->ui_.chattersLabel->setText("Chatters: N/A");
}

// L4
if (!userInfo.lastBroadcastStartedAt.isEmpty()) {
    QString dateStr = userInfo.lastBroadcastStartedAt.section("T", 0, 0);
    this->ui_.lastLiveLabel->setText("Last live: " + dateStr);
    // tooltip: relative time
    QDateTime dt = QDateTime::fromString(
        userInfo.lastBroadcastStartedAt, Qt::ISODate);
    int days = dt.daysTo(QDateTime::currentDateTimeUtc());
    this->ui_.lastLiveLabel->setToolTip(
        QString("%1 days ago").arg(days));
    this->ui_.lastLiveLabel->setMouseTracking(true);
} else {
    this->ui_.lastLiveLabel->setText("Last live: N/A");
}
```

### 4. Populate extended sub info in `getSubage` callback (F8)

Find the existing `getSubage` callback and extend the subbed branch:

```cpp
if (subageInfo.isSubbed && !subageInfo.isGifted) {
    this->ui_.daysRemainingLabel->setText(
        QString("★ Days until anniversary: %1").arg(subageInfo.daysRemaining));
    this->ui_.endsAtLabel->setText(
        subageInfo.endsAt.isEmpty()
            ? "★ Permanent subscription"
            : "★ Ends: " + subageInfo.endsAt.left(10) + " " +
              subageInfo.endsAt.mid(11, 5) + " UTC");
} else if (subageInfo.isSubbed && subageInfo.isGifted) {
    this->ui_.daysRemainingLabel->setVisible(false);
    this->ui_.endsAtLabel->setText("★ Gifted by: " + subageInfo.giftedBy);
} else {
    this->ui_.daysRemainingLabel->setVisible(false);
    this->ui_.endsAtLabel->setVisible(false);
}
```

### 5. Add Helix `getUserColor` call (F7)

In `updateUserData()`, after the existing API calls:
```cpp
getHelix().getUserColor(
    this->userId_,
    [this, hack](const HelixColor &color) {
        runInGuiThread([this, hack, color]() {
            if (!hack.lock()) return;
            if (!color.userColor.isEmpty()) {
                this->ui_.userColorLabel->setText("Color: " + color.userColor);
                // optionally set label background
            } else {
                this->ui_.userColorLabel->setText("Color: Default");
            }
            this->ui_.userColorLabel->setProperty("copy-text", color.userColor);
        });
    },
    [this, hack](auto) {
        runInGuiThread([this, hack]() {
            if (!hack.lock()) return;
            this->ui_.userColorLabel->setText("Color: N/A");
        });
    });
```

### 6. Add profile picture hotkey (L8) in `ActionNames.hpp`

In `HotkeyCategory::PopupWindow` map, add after `"pin"`:
```cpp
{"openProfilePictureMenu",
 ActionDefinition{"Usercard: Open profile picture menu"}},
```

In `UserInfoPopup.cpp`, register handler (in the hotkey registration block):
```cpp
{"openProfilePictureMenu", [this] {
    this->onKickProfilePictureClick(Qt::RightButton);
}},
```

### 7. Mod mode auto-activate (H4) in `updateLatestMessages()`

After creating `this->ui_.latestMessages`, add:
```cpp
auto *twitchChannel = dynamic_cast<TwitchChannel *>(this->channel_.get());
if (twitchChannel && twitchChannel->hasModRights()) {
    this->ui_.latestMessages->setModerationModeUsercard();
}
```

> Requires Phase 4 to add `setModerationModeUsercard()` to ChannelView.

## Todo List
- [x]Add 7 new Label members to `ui_` struct in `UserInfoPopup.hpp`
- [x]Create labels in constructor (F4, F6, F7, F8, L3, L4)
- [x]Populate F4, F6, L3, L4 in `getUserRoles` callback
- [x]Populate F8 in `getSubage` callback
- [x]Add `getUserColor` Helix call (F7)
- [x]Add `openProfilePictureMenu` to `ActionNames.hpp` (L8)
- [x]Register L8 hotkey handler in UserInfoPopup
- [x]Add H4 mod check in `updateLatestMessages()`
- [x]Compile check

## Success Criteria
- Usercard shows: ban reason (when set), bio (when set), color, extended sub dates, chatter count, last live date
- Profile pic hotkey registered in hotkey settings
- Opening usercard in a channel where you're mod auto-shows mod tools in message list

## Risk Assessment
- **Settings guards (F4, F6):** Labels created conditionally in constructor — if setting changes at runtime, labels won't exist. Accept this limitation (restart required) or connect to setting signal.
- **H4 mod check timing:** `hasModRights()` may not be true immediately on channel join. Acceptable since usercard is typically opened well after joining.
