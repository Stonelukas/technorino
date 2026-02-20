---
title: "Phase 4: Mnemonic Button Support (L7)"
status: pending
priority: P2
effort: 2h
---

# Phase 4: Mnemonic Button Support (L7)

**Context:** [Parent plan](plan.md) | [UI/Search research](research/researcher-ui-search-tab.md)

## Overview

Add Alt+key mnemonic shortcuts to buttons in `UserInfoPopup`. `LabelButton` gains rich-text underline rendering for `&X` patterns. `UserInfoPopup` registers Alt+key bindings that trigger button actions.

## Key Insights

- Source: `/tmp/leafyrino/src/`
- `mnemonicToDisplayText("&Open")` → `"<u>O</u>pen"` — uses `QLabel::setTextFormat(Qt::RichText)`
- `registerMnemonicButton(button, action)` extracts the `&` char, stores `Alt+key → (press, release)` pair in `mnemonicActions_`
- `keyPressEvent` / `keyReleaseEvent` on UserInfoPopup look up the key and simulate button click
- The map key is the `int` value of the mnemonic character (e.g., `'o'` for `&Open`)

## Requirements

- `LabelButton`: new static `mnemonicToDisplayText(const QString &)` that converts `&X` to `<u>X</u>` rich text; `setText()` routes through it
- `UserInfoPopup`: new `QMap<int, std::pair<...>> mnemonicActions_`, `registerMnemonicButton()`, override `keyPressEvent`

## Architecture

Files to modify:
- `src/widgets/buttons/LabelButton.hpp` — declare `mnemonicToDisplayText()`
- `src/widgets/buttons/LabelButton.cpp` — implement; update `setText()` to call it
- `src/widgets/dialogs/UserInfoPopup.hpp` — add `mnemonicActions_`, `registerMnemonicButton()` decl, `keyPressEvent` override
- `src/widgets/dialogs/UserInfoPopup.cpp` — implement all three; add registration calls for existing buttons

## Related Code Files

- `src/widgets/buttons/LabelButton.hpp` / `.cpp`
- `src/widgets/dialogs/UserInfoPopup.hpp` / `.cpp`

## Implementation Steps

1. In `LabelButton.hpp`, add:
   ```cpp
   static QString mnemonicToDisplayText(const QString &text);
   ```

2. In `LabelButton.cpp`, implement:
   ```cpp
   QString LabelButton::mnemonicToDisplayText(const QString &text)
   {
       QString out = text;
       int idx = out.indexOf('&');
       if (idx >= 0 && idx + 1 < out.size())
       {
           out.remove(idx, 1);  // remove '&'
           out.insert(idx, "<u>");
           out.insert(idx + 4, "</u>");
       }
       return out;
   }
   ```
   Update `setText()` to call `mnemonicToDisplayText()` and set `Qt::RichText` format.

3. In `UserInfoPopup.hpp`, add:
   ```cpp
   QMap<int, std::pair<std::function<void()>, std::function<void()>>> mnemonicActions_;
   void registerMnemonicButton(LabelButton *button, QAction *action);
   protected:
   void keyPressEvent(QKeyEvent *event) override;
   ```

4. In `UserInfoPopup.cpp`, implement `registerMnemonicButton()`:
   - Find `&` in button text, extract mnemonic char
   - Store `{char → {press lambda, release lambda}}` in `mnemonicActions_`

5. Implement `keyPressEvent()`:
   - Check `event->modifiers() & Qt::AltModifier`
   - Look up `event->key()` (lowercased) in `mnemonicActions_`
   - Call `press` lambda if found

6. Add registration calls in `UserInfoPopup`'s setup (after buttons are created):
   ```cpp
   this->registerMnemonicButton(this->ui_.usercardLabel, openUsercard);
   this->registerMnemonicButton(this->ui_.userlogsLabel, openLogs);
   // etc. for other LabelButtons
   ```

7. Compile and test: open UserInfoPopup, hold Alt, verify buttons show underlined letter, press Alt+key to trigger.

## Todo

- [ ] Add `mnemonicToDisplayText` to LabelButton
- [ ] Update `setText()` in LabelButton to use rich text
- [ ] Add `mnemonicActions_` + `registerMnemonicButton` to UserInfoPopup.hpp
- [ ] Implement `registerMnemonicButton` in UserInfoPopup.cpp
- [ ] Implement `keyPressEvent` in UserInfoPopup.cpp
- [ ] Register existing popup buttons
- [ ] Compile check

## Success Criteria

- LabelButton renders `&Open` as `<u>O</u>pen` (underlined O)
- Alt+O triggers the button's action in UserInfoPopup
- No crash when no mnemonic char present in button text

## Risk Assessment

- **Low**: Fully self-contained, no external dependencies
- **Low**: Rich text rendering in QLabel is standard Qt

## Next Steps

After done: proceed to Phase 5 (L21 — low trust commands). L21 is the 2nd most complex phase.
