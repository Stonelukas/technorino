---
title: "Phase 3: SplitToast UI Widget"
status: pending
priority: P2
effort: 60m
---

# Phase 3: SplitToast UI Widget

## Context Links

- Parent plan: [plan.md](./plan.md)
- Depends on: [Phase 2](./phase-02-twitch-channel-integration.md) (`TwitchChannel::pinnedChatChanged` signal)

## Overview

Create a `SplitToast` widget that floats at the top of a `Split`, displays the pinned chat message text and who pinned it, shows a countdown timer until expiry, and hides when the pin is cleared. The widget is a child of `Split` (not in the VBoxLayout), manually positioned in `Split::resizeEvent` -- same pattern as `SplitOverlay`.

## Key Insights

- **SplitOverlay pattern**: Created as `new SplitOverlay(this)` in Split constructor, not added to `vbox_`. Positioned via `this->overlay_->setGeometry(this->rect())` in `Split::resizeEvent`. Hidden by default.
- **goToBottom pattern** (ChannelView): `new LabelButton("text", this)`, manually positioned in `resizeEvent` at bottom of the view. Uses inline stylesheet for colors.
- **Recommendation**: SplitToast should follow the SplitOverlay approach -- a `BaseWidget` child of `Split`, not in layout, positioned at the top of the split below the header, auto-sized to content height.
- **Theme colors available**: `splits.header.background`, `splits.header.text`, `overlayMessages.background`, `accent` -- use header background with slight transparency for the toast bar.
- **Countdown**: Use a `QTimer` that fires every 1s to update remaining time. When `endsAt` is reached or pin is cleared, hide the toast.
- **Height**: Fixed height (~32px scaled), full width of split. Positioned just below the SplitHeader.

## Requirements

### Functional
- Show pinned message text, pinner display name, and countdown
- Auto-hide when countdown expires or pin is cleared
- Update countdown on `update-message` events (new `endsAt`)
- Truncate long messages with ellipsis
- Clickable close button (dismiss locally without unpin)

### Non-Functional
- Smooth show/hide (can be instant for v1, animate later)
- Theme-aware colors
- Scale-aware sizing via `scaleChangedEvent`
- Must not interfere with SplitOverlay or ChannelView interaction

## Architecture

```
Split (parent)
  |-- vbox_ (QVBoxLayout)
  |     |-- header_
  |     |-- view_
  |     |-- input_
  |-- overlay_ (floating, full split rect)
  |-- toast_ (floating, top strip below header)  <-- NEW

Split::resizeEvent:
  toast_->setGeometry(0, header_->height(), width(), toast_->preferredHeight())

Split constructor:
  toast_ = new SplitToast(this)
  toast_->hide()

Split channel change:
  connect TwitchChannel::pinnedChatChanged --> updateToast()
```

### SplitToast internal layout

```
+--------------------------------------------------------------+
| [pin icon]  @PinnerName pinned: "message text..."   3:45  [x] |
+--------------------------------------------------------------+
```

- Horizontal layout: icon label, text label (elided), countdown label, close button
- Background: `splits.header.background` with alpha or `overlayMessages.background`
- Text: `splits.header.text`
- Border-bottom: 1px `accent` color

## Related Code Files

### Files to Create
- `src/widgets/splits/SplitToast.hpp`
- `src/widgets/splits/SplitToast.cpp`

### Files to Modify
- `src/widgets/splits/Split.hpp` (line 169) - Add `SplitToast *toast_` member, forward declare
- `src/widgets/splits/Split.cpp` (line 89-213) - Create toast in constructor, connect signals, position in resizeEvent
- `src/widgets/splits/Split.cpp` (line 1028-1034) - Position toast in resizeEvent

## Implementation Steps

### Step 1: Create `SplitToast.hpp`

```cpp
// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include "widgets/BaseWidget.hpp"

#include <QDateTime>
#include <QLabel>
#include <QTimer>

namespace chatterino {

class Split;
class Button;

class SplitToast : public BaseWidget
{
public:
    explicit SplitToast(Split *parent);

    /// Show the toast with pinned chat data
    <!-- Updated: Validation Session 1 - std::optional<int> for endsAt -->
    void showPinnedChat(const QString &pinnerName, const QString &message,
                        std::optional<int> endsAt);

    /// Hide and clear the toast
    void clearPinnedChat();

    /// Update the expiry time (from update-message)
    void updateEndsAt(std::optional<int> endsAt);

    /// Preferred height for positioning by the parent Split
    int preferredHeight() const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void scaleChangedEvent(float newScale) override;

private:
    void updateCountdown();

    Split *split_;
    QLabel *pinnerLabel_;
    QLabel *messageLabel_;
    QLabel *countdownLabel_;
    Button *closeButton_;
    QTimer countdownTimer_;
    // Updated: Validation Session 1 - epoch int
    std::optional<int> endsAt_;
};

}  // namespace chatterino
```

### Step 2: Create `SplitToast.cpp`

```cpp
// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "widgets/splits/SplitToast.hpp"

#include "Application.hpp"
#include "singletons/Theme.hpp"
#include "widgets/buttons/Button.hpp"
#include "widgets/splits/Split.hpp"

#include <QHBoxLayout>
#include <QPainter>

namespace chatterino {

SplitToast::SplitToast(Split *parent)
    : BaseWidget(parent)
    , split_(parent)
    , pinnerLabel_(new QLabel(this))
    , messageLabel_(new QLabel(this))
    , countdownLabel_(new QLabel(this))
    , closeButton_(new Button(this))
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(8, 2, 4, 2);
    layout->setSpacing(6);

    this->pinnerLabel_->setStyleSheet("font-weight: bold;");
    this->messageLabel_->setSizePolicy(QSizePolicy::Expanding,
                                       QSizePolicy::Preferred);
    this->messageLabel_->setTextFormat(Qt::PlainText);

    this->countdownLabel_->setFixedWidth(40);
    this->countdownLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    this->closeButton_->setPixmap(QPixmap(":/buttons/cancel.svg"));
    this->closeButton_->setScaleIndependantSize(16, 16);
    this->closeButton_->setToolTip("Dismiss pinned message");

    layout->addWidget(this->pinnerLabel_);
    layout->addWidget(this->messageLabel_, 1);
    layout->addWidget(this->countdownLabel_);
    layout->addWidget(this->closeButton_);

    QObject::connect(this->closeButton_, &Button::leftClicked, this,
                     [this] {
                         this->hide();
                     });

    QObject::connect(&this->countdownTimer_, &QTimer::timeout, this,
                     &SplitToast::updateCountdown);
}

<!-- Updated: Validation Session 1 - std::optional<int> endsAt -->
void SplitToast::showPinnedChat(const QString &pinnerName,
                                const QString &message,
                                std::optional<int> endsAt)
{
    this->pinnerLabel_->setText(pinnerName + u" pinned:");
    this->messageLabel_->setText(message);

    this->endsAt_ = endsAt;

    if (this->endsAt_.has_value())
    {
        this->updateCountdown();
        this->countdownTimer_.start(1000);
    }
    else
    {
        this->countdownLabel_->setText({});
        this->countdownTimer_.stop();
    }

    this->show();
    this->raise();
}

void SplitToast::clearPinnedChat()
{
    this->countdownTimer_.stop();
    this->hide();
}

void SplitToast::updateEndsAt(std::optional<int> endsAt)
{
    this->endsAt_ = endsAt;
    if (this->endsAt_.has_value() && this->isVisible())
    {
        this->updateCountdown();
        if (!this->countdownTimer_.isActive())
        {
            this->countdownTimer_.start(1000);
        }
    }
}

int SplitToast::preferredHeight() const
{
    return static_cast<int>(this->scale() * 28);
}

void SplitToast::paintEvent(QPaintEvent * /*event*/)
{
    QPainter painter(this);
    auto *theme = getTheme();

    // Background
    painter.fillRect(this->rect(), theme->splits.header.background);

    // Bottom accent border
    painter.setPen(theme->accent);
    painter.drawLine(0, this->height() - 1, this->width(),
                     this->height() - 1);
}

void SplitToast::scaleChangedEvent(float newScale)
{
    // Update font sizing
    auto font = this->font();
    font.setPointSizeF(9.0 * newScale);
    this->pinnerLabel_->setFont(font);
    this->messageLabel_->setFont(font);
    this->countdownLabel_->setFont(font);

    // Apply text colors from theme
    auto *theme = getTheme();
    auto textColor = theme->splits.header.text.name();
    auto style = QStringLiteral("color: %1;").arg(textColor);
    this->pinnerLabel_->setStyleSheet(
        QStringLiteral("font-weight: bold; %1").arg(style));
    this->messageLabel_->setStyleSheet(style);
    this->countdownLabel_->setStyleSheet(style);

    BaseWidget::scaleChangedEvent(newScale);
}

<!-- Updated: Validation Session 1 - epoch seconds countdown -->
void SplitToast::updateCountdown()
{
    if (!this->endsAt_.has_value())
    {
        this->countdownLabel_->setText({});
        return;
    }

    auto now = QDateTime::currentSecsSinceEpoch();
    auto remaining = this->endsAt_.value() - now;

    if (remaining <= 0)
    {
        this->clearPinnedChat();
        return;
    }

    auto minutes = remaining / 60;
    auto seconds = remaining % 60;
    this->countdownLabel_->setText(
        QStringLiteral("%1:%2").arg(minutes).arg(seconds, 2, 10,
                                                 QLatin1Char('0')));
}

}  // namespace chatterino
```

### Step 3: Add toast_ member to Split.hpp

Add forward declaration near line 27 (after `class SplitOverlay;`):

```cpp
class SplitToast;
```

Add member near line 169 (after `SplitOverlay *const overlay_;`):

```cpp
SplitToast *const toast_;
```

### Step 4: Create toast in Split constructor

In `Split::Split()` constructor initializer list (line 89-98), add after `overlay_` init:

```cpp
, toast_(new SplitToast(this))
```

After `this->overlay_->hide();` (line 213), add:

```cpp
this->toast_->hide();
```

### Step 5: Connect pinnedChatChanged signal in Split

In `Split.cpp`, inside the `setChannel` method or in the constructor's channel-change connection area, add a connection to the `channelSignalHolder_` so it reconnects when the channel changes. Find where `channelSignalHolder_` connections are made (search for `channelSignalHolder_.managedConnect`). Add:

```cpp
// In the section where channel signals are connected after channel change:
if (auto *tc = dynamic_cast<TwitchChannel *>(this->getChannel().get()))
{
    this->channelSignalHolder_.managedConnect(
        tc->pinnedChatChanged, [this, tc] {
            auto pin = tc->getPinnedChat();
            if (pin.has_value())
            {
                this->toast_->showPinnedChat(
                    pin->pinnedBy.displayName, pin->message,
                    pin->endsAt);
            }
            else
            {
                this->toast_->clearPinnedChat();
            }
        });

    // Also check current state immediately
    auto pin = tc->getPinnedChat();
    if (pin.has_value())
    {
        this->toast_->showPinnedChat(pin->pinnedBy.displayName,
                                     pin->message, pin->endsAt);
    }
}
```

### Step 6: Position toast in Split::resizeEvent

In `Split::resizeEvent()` (line 1028-1034), after `this->overlay_->setGeometry(this->rect());`, add:

```cpp
if (this->toast_->isVisible())
{
    this->toast_->setGeometry(0, this->header_->height(), this->width(),
                              this->toast_->preferredHeight());
    this->toast_->raise();
}
```

### Step 7: Add include in Split.cpp

Add at the top of `Split.cpp` includes:

```cpp
#include "widgets/splits/SplitToast.hpp"
```

## Todo List

- [ ] Create `SplitToast.hpp` with class declaration
- [ ] Create `SplitToast.cpp` with full implementation
- [ ] Add `SplitToast` forward declaration and member to `Split.hpp`
- [ ] Initialize `toast_` in Split constructor, hide by default
- [ ] Connect `pinnedChatChanged` signal to show/hide toast
- [ ] Position toast in `Split::resizeEvent`
- [ ] Add include for `SplitToast.hpp` in `Split.cpp`
- [ ] Verify close button dismisses toast locally
- [ ] Verify countdown timer updates and auto-hides on expiry

## Success Criteria

- Toast appears at top of split when pin event fires
- Toast displays pinner name, message text, and countdown
- Countdown decrements every second and auto-hides at 0
- Close button hides toast without affecting pin state
- Toast repositions correctly on split resize
- Toast disappears on unpin event
- Toast updates countdown on update event
- Theme colors match split header style

## Risk Assessment

| Risk | Impact | Mitigation |
|------|--------|------------|
| Button pixmap path `:/buttons/cancel.svg` doesn't exist | Medium | Check available resources; fall back to text "x" button or use existing close icon from resources |
| Toast overlaps with SplitOverlay when ctrl+alt held | Low | SplitOverlay has higher z-order (`raise()`); toast will be behind it, which is acceptable |
| Long pinned messages overflow | Low | `QLabel` with `Expanding` policy + layout handles elision; can add `setWordWrap(false)` and text elide mode |
| Font scaling mismatch with rest of UI | Low | Using `scaleChangedEvent` same as other widgets |

## Unresolved Questions

- Exact path for close button icon resource -- need to check `resources/` directory for available SVGs or use an existing icon from `getResources()`
- Whether `SplitToast` should use `QLabel::setTextElideMode` or rely on layout constraints for text truncation
