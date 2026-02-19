// SPDX-FileCopyrightText: 2026 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "widgets/splits/SplitToast.hpp"

#include "common/LinkParser.hpp"
#include "singletons/Theme.hpp"
#include "widgets/buttons/SvgButton.hpp"
#include "widgets/splits/Split.hpp"

#include <QFontMetrics>
#include <QHBoxLayout>
#include <QPainter>
#include <QTimer>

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
    , expandButton_(new SvgButton(
          SvgButton::Src{
              .dark = ":/buttons/chevronDown.svg",
              .light = ":/buttons/chevronDownDark.svg",
          },
          this, QSize{4, 0}))
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(8, 2, 4, 2);
    layout->setSpacing(6);

    this->pinnerLabel_->setStyleSheet("font-weight: bold;");
    this->messageLabel_->setSizePolicy(QSizePolicy::Expanding,
                                       QSizePolicy::Preferred);
    this->messageLabel_->setTextFormat(Qt::RichText);
    this->messageLabel_->setTextInteractionFlags(Qt::TextBrowserInteraction);
    this->messageLabel_->setOpenExternalLinks(true);

    this->countdownLabel_->setFixedWidth(40);
    this->countdownLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    this->expandButton_->setScaleIndependentSize(16, 16);
    this->expandButton_->setToolTip("Expand message");
    this->expandButton_->hide();

    this->closeButton_->setScaleIndependentSize(16, 16);
    this->closeButton_->setToolTip("Dismiss pinned message");

    layout->addWidget(this->pinnerLabel_);
    layout->addWidget(this->messageLabel_, 1);
    layout->addWidget(this->expandButton_);
    layout->addWidget(this->countdownLabel_);
    layout->addWidget(this->closeButton_);

    QObject::connect(this->expandButton_, &SvgButton::leftClicked, this,
                     &SplitToast::toggleExpanded);

    QObject::connect(this->closeButton_, &SvgButton::leftClicked, this,
                     [this] {
                         this->hide();
                     });

    QObject::connect(&this->countdownTimer_, &QTimer::timeout, this,
                     &SplitToast::updateCountdown);
}

void SplitToast::showPinnedChat(const QString &pinnerName,
                                const QString &senderName,
                                const QString &message,
                                std::optional<int> endsAt)
{
    // Reset expanded state for new pin
    this->expanded_ = false;
    this->expandButton_->setSource(SvgButton::Src{
        .dark = ":/buttons/chevronDown.svg",
        .light = ":/buttons/chevronDownDark.svg",
    });
    this->expandButton_->setToolTip("Expand message");
    this->messageLabel_->setWordWrap(false);

    // Show who pinned and who wrote the message
    if (!senderName.isEmpty() && senderName != pinnerName)
    {
        this->pinnerLabel_->setText(
            QStringLiteral("%1 pinned %2:").arg(pinnerName, senderName));
    }
    else
    {
        this->pinnerLabel_->setText(pinnerName + u" pinned:");
    }
    this->rawMessage_ = message;
    this->messageLabel_->setText(this->linkifyMessage(message));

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

    this->updateExpandButtonVisibility();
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
    if (!this->expanded_)
    {
        return static_cast<int>(this->scale() * 28);
    }

    // Expanded: grow to fit content, cap at half the parent height
    int labelHeight = this->messageLabel_->heightForWidth(this->width());
    int padding = static_cast<int>(this->scale() * 16);
    int maxHeight = this->parentWidget()
                        ? this->parentWidget()->height() / 2
                        : static_cast<int>(this->scale() * 300);

    return std::min(labelHeight + padding, maxHeight);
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

    // Re-linkify with updated theme colors
    if (!this->rawMessage_.isEmpty())
    {
        this->messageLabel_->setText(this->linkifyMessage(this->rawMessage_));
        this->updateExpandButtonVisibility();
    }

    BaseWidget::scaleChangedEvent(newScale);
}

void SplitToast::toggleExpanded()
{
    this->expanded_ = !this->expanded_;

    if (this->expanded_)
    {
        this->expandButton_->setSource(SvgButton::Src{
            .dark = ":/buttons/chevronUp.svg",
            .light = ":/buttons/chevronUpDark.svg",
        });
        this->expandButton_->setToolTip("Collapse message");
        this->messageLabel_->setWordWrap(true);
    }
    else
    {
        this->expandButton_->setSource(SvgButton::Src{
            .dark = ":/buttons/chevronDown.svg",
            .light = ":/buttons/chevronDownDark.svg",
        });
        this->expandButton_->setToolTip("Expand message");
        this->messageLabel_->setWordWrap(false);
    }

    if (!this->rawMessage_.isEmpty())
    {
        this->messageLabel_->setText(this->linkifyMessage(this->rawMessage_));
    }

    Q_EMIT this->heightChanged();
}

void SplitToast::updateExpandButtonVisibility()
{
    if (this->messageLabel_->width() <= 0)
    {
        QTimer::singleShot(0, this, [this]() {
            this->updateExpandButtonVisibility();
        });
        return;
    }

    QFontMetrics fm(this->messageLabel_->font());
    int textWidth = fm.horizontalAdvance(this->rawMessage_);
    int availableWidth = this->messageLabel_->width();

    if (textWidth > availableWidth)
    {
        this->expandButton_->show();
    }
    else
    {
        this->expandButton_->hide();
    }
}

QString SplitToast::linkifyMessage(const QString &text) const
{
    auto words = text.split(u' ');
    QStringList result;

    auto *theme = getTheme();
    auto color = theme->accent.name();

    for (const auto &word : words)
    {
        auto parsed = linkparser::parse(QStringView(word));
        if (parsed.has_value())
        {
            auto link = parsed->link;
            QString url;
            if (parsed->protocol.isEmpty())
            {
                url = QStringLiteral("https://") + link.toString();
            }
            else
            {
                url = link.toString();
            }

            result.append(
                QStringLiteral("<a href=\"%1\" style=\"color: %2; "
                               "text-decoration: underline;\">%3</a>")
                    .arg(url.toHtmlEscaped(), color,
                         word.toHtmlEscaped()));
        }
        else
        {
            result.append(word.toHtmlEscaped());
        }
    }

    return result.join(u' ');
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
