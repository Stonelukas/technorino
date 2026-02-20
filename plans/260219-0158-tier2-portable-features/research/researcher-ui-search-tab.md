# UI / Search / Tab Features — Research Report

## Status Pre-Check (already done in technorino)

| Feature | Status | Evidence |
|---------|--------|----------|
| L13: Stream title in live messages | ✅ DONE | `showTitleInLiveMessage` setting in Settings.hpp; `makeLiveMessage` at MessageBuilder.cpp:1287 |
| L16: Sort tabs alphabetically | ✅ DONE | `sortTabsAlphabeticallyAction_` in Notebook.cpp:1252 |
| L23: Enhanced /clip | ✅ DONE | Misc.cpp:208-244 supports title + `-d` duration via QCommandLineParser |

## L5 — Search Engine Selection + Context Menu

**Source:** `/tmp/leafyrino/src/` and `/tmp/chatterino7/src/`

**Settings (4 new in Settings.hpp):**
```
BoolSetting searchEnabled = {"/misc/searchEnabled", false};
QStringSetting searchEngineUrl = {"/misc/searchEngineUrl", ""};
QStringSetting searchEngineName = {"/misc/searchEngineName", ""};
BoolSetting searchIncognito = {"/misc/searchIncognito", false};
```

**ChannelView.cpp implementation** (around line 2726 in leafyrino):
```cpp
if (!this->selection_.isEmpty() && getSettings()->searchEnabled.getValue())
{
    QString searchURL = getSettings()->searchEngineUrl.getValue();
    QString searchName = getSettings()->searchEngineName.getValue();
    if (!searchURL.isEmpty())
    {
        QString actionText = searchName.isEmpty() ? "&Search" : "&Search with " + searchName;
        if (getSettings()->searchIncognito && supportsIncognitoLinks())
            actionText += " in private mode";
        menu->addAction(actionText, [this, searchURL] {
            QString encodedQuery = QUrl::toPercentEncoding(this->getSelectedText().trimmed());
            QString url = searchURL + encodedQuery;
            if (getSettings()->searchIncognito && supportsIncognitoLinks())
                openLinkIncognito(url);
            else
                QDesktopServices::openUrl(QUrl(url));
        });
    }
}
```

**GeneralPage.cpp:** Dropdown with presets (Google, Bing, DDG, Qwant, etc.) + custom URL text field + engine name field + incognito checkbox.

**Files to modify in technorino:**
- `src/singletons/Settings.hpp` — 4 settings
- `src/widgets/helper/ChannelView.cpp` — add context menu action
- `src/widgets/settingspages/GeneralPage.cpp` — add settings UI

---

## L7 — Mnemonic Button Support

**Source:** `/tmp/leafyrino/src/`

**LabelButton.cpp/hpp additions:**
- `static QString mnemonicToDisplayText(const QString &text)` — converts `&X` to `<u>X</u>` rich text
- `setText()` calls `mnemonicToDisplayText()` internally

**UserInfoPopup.cpp/hpp additions:**
- `QMap<int, std::pair<std::function<void()>, std::function<void()>>> mnemonicActions_`
- `void registerMnemonicButton(LabelButton *button, QAction *action)` — extracts `&` key, binds Alt+key
- `keyPressEvent(QKeyEvent *event)` — looks up key in `mnemonicActions_` and triggers it

**Registration example** (leafyrino:476):
```cpp
this->registerMnemonicButton(this->ui_.usercardLabel, openUsercard);
this->registerMnemonicButton(this->ui_.userlogsLabel, openLogs);
```

**Files to modify in technorino:**
- `src/widgets/buttons/LabelButton.hpp` — add `mnemonicToDisplayText()` declaration
- `src/widgets/buttons/LabelButton.cpp` — implement rich text conversion
- `src/widgets/dialogs/UserInfoPopup.hpp` — add `mnemonicActions_` + `registerMnemonicButton()` decl
- `src/widgets/dialogs/UserInfoPopup.cpp` — implement + `keyPressEvent`

---

## L11 — Send Wait Timer

**Source:** `/tmp/leafyrino/src/`

**Settings:**
```
BoolSetting showSendWaitTimer = {"/appearance/messages/showSendWaitTimer", false};
```

**SplitInput.cpp:** Adds `QLabel* sendWaitStatus` to the input box HBox. Connects to channel's `sendWaitUpdate` signal. Shows countdown like "15s".

**TwitchChannel.cpp:** Adds `QTimer sendWaitTimer_` (1s interval) and `std::optional<QDateTime> sendWaitEnd_`. Timer fires every second, emits `sendWaitUpdate(formattedTime)`. Set when a message is rate-limited.

**KickChannel.cpp:** Same pattern for Kick channels.

**Files to modify in technorino:**
- `src/singletons/Settings.hpp` — 1 setting
- `src/widgets/splits/SplitInput.hpp` / `.cpp` — add label + connection
- `src/providers/twitch/TwitchChannel.hpp` / `.cpp` — add timer + sendWaitEnd_ + sendWaitUpdate signal
- `src/providers/kick/KickChannel.hpp` / `.cpp` — same for Kick
- `src/widgets/settingspages/GeneralPage.cpp` — add checkbox

---

## L9 — Avatar Menu: Add Logs Entry

**Current state:** Avatar right-click menu (UserInfoPopup.cpp:331-393) has Open Avatar, Copy avatar, Chat Vault, Open in popup, Open in tab. No logs entry.

**Addition needed:**
```cpp
menu->addAction("Open channel logs in browser", [username] {
    QDesktopServices::openUrl(QUrl("https://tv.supa.sh/logs?c=" + username));
});
```

Place after "Copy avatar link" entry (~line 351).

**Files to modify:** `src/widgets/dialogs/UserInfoPopup.cpp` — ~3 lines

---

## L18 — Close Multiple Visible Tabs

**Source:** `/tmp/leafyrino/src/widgets/helper/NotebookTab.cpp`

**Implementation:**
- Add `QMenu* closeMultipleTabsMenu_` to NotebookTab header
- `recreateCloseMultipleTabsMenu(NotebookTabLocation)` method
- Menu options: "Close All Visible Tabs", "Close All To The Left/Right", "Close All Other Visible"

**Files to modify in technorino:**
- `src/widgets/helper/NotebookTab.hpp` — add `closeMultipleTabsMenu_` member + method decl
- `src/widgets/helper/NotebookTab.cpp` — initialize in constructor, implement `recreateCloseMultipleTabsMenu()`
- `src/widgets/Notebook.hpp` / `.cpp` — add helper methods for closing sets of tabs
