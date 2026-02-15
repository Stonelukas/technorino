// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "widgets/splits/SplitToast.hpp"

#include "singletons/Theme.hpp"
#include "widgets/buttons/SvgButton.hpp"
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
    , closeButton_(new SvgButton(
          SvgButton::Src{
              .dark = ":/buttons/cancel.svg",
              .light = ":/buttons/cancelDark.svg",
          },
          this, QSize{4, 0}))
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

    this->closeButton_->setScaleIndependentSize(16, 16);
    this->closeButton_->setToolTip("Dismiss pinned message");

    layout->addWidget(this->pinnerLabel_);
    layout->addWidget(this->messageLabel_, 1);
    layout->addWidget(this->countdownLabel_);
    layout->addWidget(this->closeButton_);

    QObject::connect(this->closeButton_, &SvgButton::leftClicked, this,
                     [this] {
                         this->hide();
                     });

    QObject::connect(&this->countdownTimer_, &QTimer::timeout, this,
                     &SplitToast::updateCountdown);
}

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

    painter.fillRect(this->rect(), theme->splits.header.background);

    painter.setPen(theme->accent);
    painter.drawLine(0, this->height() - 1, this->width(),
                     this->height() - 1);
}

void SplitToast::scaleChangedEvent(float newScale)
{
    auto font = this->font();
    font.setPointSizeF(9.0 * newScale);
    this->pinnerLabel_->setFont(font);
    this->messageLabel_->setFont(font);
    this->countdownLabel_->setFont(font);

    auto *theme = getTheme();
    auto textColor = theme->splits.header.text.name();
    auto style = QStringLiteral("color: %1;").arg(textColor);
    this->pinnerLabel_->setStyleSheet(
        QStringLiteral("font-weight: bold; %1").arg(style));
    this->messageLabel_->setStyleSheet(style);
    this->countdownLabel_->setStyleSheet(style);

    BaseWidget::scaleChangedEvent(newScale);
}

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
