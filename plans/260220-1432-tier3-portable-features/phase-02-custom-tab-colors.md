# Phase 2: Custom Tab Colors (L10)

## Context Links
- Plan: [plan.md](plan.md)
- Research: [researcher-ui-widgets-report.md](research/researcher-ui-widgets-report.md)
- Source: PORTABLE_FEATURES.md §L10

## Overview
- **Priority**: P2
- **Status**: complete
- **Description**: Per-notebook-tab custom color via right-click menu. Persisted in window layout JSON.

## Key Insights
- `NotebookTab.hpp` has `customTitle_` pattern — mirror it exactly for `customTabColor_`
- `paintEvent()` uses theme colors; intercept background fill when custom color set
- `WindowManager.cpp:655` already serializes `customTitle` → add `tabColor` at same point
- `QColor()` (default-constructed) is null/invalid — use as "not set" sentinel
- QColorDialog::getColor() is the standard Qt color picker — no custom widget needed

## Requirements
- Right-click tab → "Tab Color…" → opens color picker → sets custom color
- Right-click tab → "Reset Tab Color" → removes custom color (only shown when color is set)
- Custom color used for tab background when set; falls back to theme colors when not set
- Color persisted as hex string in window layout JSON (`#rrggbb`)
- Color restored on window load

## Architecture
```
NotebookTab.hpp
  + QColor customTabColor_          (null = not set)
  + QAction *tabColorAction_
  + QAction *resetTabColorAction_
  + setCustomTabColor(QColor)
  + resetCustomTabColor()
  + hasCustomTabColor() → bool
  + getCustomTabColor() → QColor

NotebookTab.cpp
  + constructor: add "Tab Color…" and "Reset Tab Color" to menu_
  + paintEvent: if hasCustomTabColor(), use customTabColor_ for fill
  + themeChangedEvent: update() to repaint

WindowManager.cpp:655  (save)
  + if (tab->hasCustomTabColor())
        obj.insert("tabColor", tab->getCustomTabColor().name());

WindowManager.cpp:938  (load)
  + if (obj.contains("tabColor"))
        page->getTab()->setCustomTabColor(QColor(obj["tabColor"].toString()));
```

## Related Code Files
- **Modify**: `src/widgets/helper/NotebookTab.hpp` — add 4 methods + 2 members
- **Modify**: `src/widgets/helper/NotebookTab.cpp` — constructor menu, paintEvent, setters
- **Modify**: `src/singletons/WindowManager.cpp` — lines ~655 (save) and ~938 (load)

## Implementation Steps

1. **NotebookTab.hpp** — add after `hasCustomTitle()` group:
   ```cpp
   void setCustomTabColor(const QColor &color);
   void resetCustomTabColor();
   bool hasCustomTabColor() const;
   QColor getCustomTabColor() const;
   // private:
   QColor customTabColor_;
   QAction *tabColorAction_{};
   QAction *resetTabColorAction_{};
   ```

2. **NotebookTab.cpp constructor** — after existing rename/close menu actions:
   ```cpp
   this->tabColorAction_ = this->menu_.addAction("Tab Color…");
   QObject::connect(this->tabColorAction_, &QAction::triggered, this, [this] {
       QColor color = QColorDialog::getColor(
           this->hasCustomTabColor() ? this->customTabColor_ : Qt::white,
           this, "Choose Tab Color");
       if (color.isValid())
           this->setCustomTabColor(color);
   });
   this->resetTabColorAction_ = this->menu_.addAction("Reset Tab Color");
   this->resetTabColorAction_->setVisible(false);
   QObject::connect(this->resetTabColorAction_, &QAction::triggered, this,
                    &NotebookTab::resetCustomTabColor);
   ```

3. **NotebookTab.cpp setters**:
   ```cpp
   void NotebookTab::setCustomTabColor(const QColor &color) {
       this->customTabColor_ = color;
       this->resetTabColorAction_->setVisible(true);
       this->update();
   }
   void NotebookTab::resetCustomTabColor() {
       this->customTabColor_ = QColor();  // invalid = not set
       this->resetTabColorAction_->setVisible(false);
       this->update();
   }
   bool NotebookTab::hasCustomTabColor() const {
       return this->customTabColor_.isValid();
   }
   QColor NotebookTab::getCustomTabColor() const {
       return this->customTabColor_;
   }
   ```

4. **NotebookTab.cpp paintEvent** — find the block that fills the tab background (uses `theme->tabs.regular.backgrounds.regular` or similar), wrap:
   ```cpp
   if (this->hasCustomTabColor()) {
       painter.fillRect(rect(), this->customTabColor_);
       // Auto-invert text for readability (Validation Session 1)
       // luminance = 0.299*R + 0.587*G + 0.114*B (standard BT.601)
       const auto &c = this->customTabColor_;
       double luminance = 0.299 * c.red() + 0.587 * c.green() + 0.114 * c.blue();
       painter.setPen(luminance > 128 ? QColor(0, 0, 0) : QColor(255, 255, 255));
   } else {
       // existing theme fill + text color code
   }
   ```
   <!-- Updated: Validation Session 1 - auto-invert text color via luminance threshold -->

5. **WindowManager.cpp save** (near line 655):
   ```cpp
   obj.insert("title", tab->getTab()->getCustomTitle());
   if (tab->getTab()->hasCustomTabColor())
       obj.insert("tabColor", tab->getTab()->getCustomTabColor().name());
   ```

6. **WindowManager.cpp load** (near line 938):
   ```cpp
   page->getTab()->setCustomTitle(tab.customTitle_);
   if (!tab.tabColor_.isNull())  // add tabColor_ to tab struct
       page->getTab()->setCustomTabColor(tab.tabColor_);
   ```
   Also update the tab descriptor struct (search for where `customTitle_` is defined in the descriptor) to add `QColor tabColor_`.

7. Build and test: right-click tab, set color, restart, verify color persists.

## Todo List
- [x] Add methods + members to `NotebookTab.hpp`
- [x] Implement setters + constructor menu in `NotebookTab.cpp`
- [x] Intercept tab fill in `paintEvent`
- [x] Update tab descriptor struct with `tabColor_` field
- [x] Serialize in `WindowManager.cpp` (save)
- [x] Deserialize in `WindowManager.cpp` (load)
- [x] Build + verify persistence

## Success Criteria
- Right-clicking a tab shows "Tab Color…" action
- Color picker opens, selected color applied immediately
- "Reset Tab Color" appears only when custom color is set
- Color survives app restart
- Non-colored tabs use theme colors unchanged

## Risk Assessment
- **Risk**: text readability with dark custom colors — mitigate with luminance-based text color
- **Risk**: tab descriptor struct location — search `WindowManager.cpp` for where `customTitle_` is first parsed from JSON

## Security Considerations
- None (local UI state only)

## Next Steps
- Phase 3: Homies Badges + Emotes (independent)
