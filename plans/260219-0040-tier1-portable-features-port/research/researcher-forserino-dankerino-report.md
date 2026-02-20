# Research: Forserino & Dankerino — Tier 1 Features

Source: `/tmp/Forserino`, `/tmp/dankerino` (shallow clones)

---

## F4 — Banned Reason in Usercard

**Setting:** `showBannedReason` (BoolSetting, default false)

**IvrResolve struct** (`IvrApi.hpp`):
```cpp
const QString banReason;
// from: arr.at(0).toObject().value("banReason").toString()
// fallback: "User does not exist"
```

**UserInfoPopup.hpp** — new member:
```cpp
Label *bannedReasonLabel = nullptr;
```

**UserInfoPopup.cpp** — label creation (inside getUserRoles block):
```cpp
if (getSettings()->showBannedReason) {
    vbox.emplace<Label>("").assign(&this->ui_.bannedReasonLabel);
}
// ...inside getUserRoles callback:
if (getSettings()->showBannedReason) {
    this->ui_.bannedReasonLabel->setText(banReason);
}
```

---

## F6 — User Bio in Usercard

**Setting:** `showUserBio` (BoolSetting, default false)

**IvrResolve struct** — new field:
```cpp
const QString userBio;
// from: arr.at(0).toObject().value("bio").toString()
// fallback: "Empty"
```

**UserInfoPopup** — label with tooltip (full bio):
```cpp
if (getSettings()->showUserBio) {
    vbox.emplace<Label>("").assign(&this->ui_.userBioLabel);
}
// in callback:
QString fullUserBio = userInfo.userBio;
if (getSettings()->showUserBio) {
    this->ui_.userBioLabel->setMouseTracking(true);
    this->ui_.userBioLabel->setToolTip(fullUserBio);
    // truncated display text (50 chars) set separately
}
```

---

## F7 — User Color in Usercard

**No setting** — always displayed

Uses existing Helix `getUserColor` API (already in technorino).

**UserInfoPopup.cpp** — label created inline, palette colored:
```cpp
this->ui_.userColorLabel = addCopyableLabel(box, "Copy Color");
this->ui_.userColorLabel->setPalette(palette); // colored to match

// in Helix callback:
auto userColorSuccess = [this, hack](const HelixColor &color) {
    if (!color.userColor.isEmpty()) {
        this->ui_.userColorLabel->setText(QString("Color: %1").arg(color.userColor));
    } else {
        this->ui_.userColorLabel->setText("Color: Default/None");
    }
    this->ui_.userColorLabel->setProperty("copy-text", color.userColor);
};
```

**UserInfoPopup.hpp** — new member:
```cpp
Label *userColorLabel = nullptr;
```

---

## F8 — Extended Sub Info

**IvrSubage struct** — new fields:
```cpp
const int daysRemaining;   // cumulative.daysRemaining
const QString endsAt;      // meta.endsAt
const bool isGifted;       // !meta.giftMeta.isNull()
const QString giftedBy;    // meta.giftMeta.gifter.login or "anonymous"
```

**UserInfoPopup.hpp** — new members:
```cpp
Label *daysRemainingLabel = nullptr;
Label *endsAtLabel = nullptr;
```

**UserInfoPopup.cpp** — display logic:
```cpp
if (subageInfo.isSubbed && !subageInfo.isGifted) {
    daysRemainingLabel->setText(
        QString("★ Days until anniversary: %1").arg(subageInfo.daysRemaining));
    if (subageInfo.endsAt.isNull())
        endsAtLabel->setText("★ Permanent subscription");
    else
        endsAtLabel->setText("★ Ends at: " + endsAt.left(10) + " " + endsAt.mid(11,5) + " UTC");
} else if (subageInfo.isSubbed && subageInfo.isGifted) {
    // show gifted by info
}
```

---

## D1 — Lowercase Tab-Completed Usernames

**Setting:** `lowercaseUsernames` (BoolSetting, default false)

**Dankerino approach:** adds `bool lowercaseUsernames` param to `formatUserMention()` in `Helpers.hpp/cpp`:
```cpp
// Helpers.hpp
QString formatUserMention(const QString &userName, bool isFirstWord,
                          bool mentionUsersWithComma, bool lowercaseUsernames);

// Helpers.cpp - at end of function:
if (lowercaseUsernames) { result = result.toLower(); }
```

**Call sites** pass `getSettings()->lowercaseUsernames`:
- `SplitInput.cpp:949` — completion handler
- `ChannelView.cpp:2527` — context menu mention

**Important:** technorino's `formatUserMention()` currently has 3 params. Need to add the 4th.

---

## Unresolved Questions
- F7: Does technorino have `HelixColor` struct and `getUserColor`? Need to verify in src/providers/twitch/TwitchApi.hpp
- F6: Bio truncation to 50 chars — is there a shared truncation helper, or inline?
