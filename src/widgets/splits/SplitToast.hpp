// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include "widgets/BaseWidget.hpp"

#include <QDateTime>
#include <QLabel>
#include <QTimer>

#include <optional>

namespace chatterino {

class Split;
class SvgButton;

class SplitToast : public BaseWidget
{
public:
    explicit SplitToast(Split *parent);

    void showPinnedChat(const QString &pinnerName, const QString &message,
                        std::optional<int> endsAt);
    void clearPinnedChat();
    void updateEndsAt(std::optional<int> endsAt);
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
    SvgButton *closeButton_;
    QTimer countdownTimer_;
    std::optional<int> endsAt_;
};

}  // namespace chatterino
