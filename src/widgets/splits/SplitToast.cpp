#include "Application.hpp"
#include "providers/twitch/PubSubManager.hpp"
#include "providers/twitch/TwitchChannel.hpp"
#include "singletons/Resources.hpp"
#include "widgets/splits/SplitToast.hpp"
#include "widgets/buttons/LabelButton.hpp"
#include "widgets/splits/Split.hpp"
#include "widgets/BaseWidget.hpp"
#include "widgets/helper/ChannelView.hpp"

#include <QGraphicsEffect>
#include <qabstractanimation.h>
#include <qboxlayout.h>
#include <qdatetime.h>
#include <qfont.h>
#include <qnamespace.h>

namespace chatterino {

SplitToast::SplitToast(ChannelView *parent)
    : BaseWidget(parent),
    parent_(parent)
{
    //
    auto *layout = new QHBoxLayout(this);
    // layout->setContentsMargins(1, 1, 1, 1);
    // layout->setSpacing(1);

    // layout->setRowStretch(1, 1);
    // layout->setRowStretch(3, 1);
    // layout->setColumnStretch(1, 1);
    // layout->setColumnStretch(3, 1);

    // this->move_ = new QPushButton(getResources().split.move, {});
    // this->left_ = new QPushButton(getResources().split.left, {});
    // this->right_ = new QPushButton(getResources().split.right, {});
    // this->up_ = new QPushButton(getResources().split.up, {});
    // this->down_ = new QPushButton(getResources().split.down, {});

    // this->move_->setGraphicsEffect(new QGraphicsOpacityEffect(this));
    // this->left_->setGraphicsEffect(new QGraphicsOpacityEffect(this));
    // this->right_->setGraphicsEffect(new QGraphicsOpacityEffect(this));
    // this->up_->setGraphicsEffect(new QGraphicsOpacityEffect(this));
    // this->down_->setGraphicsEffect(new QGraphicsOpacityEffect(this));

    // this->move_->setFlat(true);
    // this->left_->setFlat(true);
    // this->right_->setFlat(true);
    // this->up_->setFlat(true);
    // this->down_->setFlat(true);

    // layout->addWidget(this->move_, 2, 2);
    // layout->addWidget(this->left_, 2, 0);
    // layout->addWidget(this->right_, 2, 4);
    // layout->addWidget(this->up_, 0, 2);
    // layout->addWidget(this->down_, 4, 2);

    this->setAttribute(Qt::WA_NoMousePropagation);
    this->pinnedChat_->setWordWrap(true);

    this->setContentsMargins(5, 0, 5, 0);
    // auto font = new QFont();
    // auto font = QFont();
    // font.setPixelSize(18);
    // this->pinnedChat_->setFont(font);
    layout->addWidget(this->pinnedChat_);

    // this->move_->setFocusPolicy(Qt::NoFocus);
    // this->left_->setFocusPolicy(Qt::NoFocus);
    // this->right_->setFocusPolicy(Qt::NoFocus);
    // this->up_->setFocusPolicy(Qt::NoFocus);
    // this->down_->setFocusPolicy(Qt::NoFocus);

    // this->move_->setCursor(Qt::SizeAllCursor);
    // this->left_->setCursor(Qt::PointingHandCursor);
    // this->right_->setCursor(Qt::PointingHandCursor);
    // this->up_->setCursor(Qt::PointingHandCursor);
    // this->down_->setCursor(Qt::PointingHandCursor);

    // this->setMouseTracking(true);

    // this->setCursor(Qt::ArrowCursor);


}

SplitToast::~SplitToast()
{
}

void SplitToast::paintEvent(QPaintEvent *event)
{
    (void)event;
    QPainter painter(this);

    // auto channel = this->parent_->underlyingChannel();
    // qDebug() << channel->getDisplayName();
    // qDebug() << channel->isTwitchChannel();

    // auto twitchChannel = std::dynamic_pointer_cast<TwitchChannel>(channel);
    // auto *twitchChannel = dynamic_cast<TwitchChannel *>(channel.get());
    // if (!twitchChannel)
    // {
    //     qDebug() << "not a twitch channel";
    //     return;
    // }

    // auto pinnedChat_ = twitchChannel->getPinnedChat();
    // if (!pinnedChat_.has_value()) {
    //     return;
    // }

    // auto pinnedChat = pinnedChat_.value();

    QRect rect;
    int paddingX = 20;
    int paddingY = 10;
    rect = QRect(0, 0, this->width(), this->height());

    if (rect.isNull())
    {
        return;
    }

    rect.setRight(rect.right() - 1);
    rect.setBottom(rect.bottom() - 1);
    painter.drawRect(rect);

    // painter.drawText(0, 20, pinnedChat.message);



    qDebug() << "paint toast " << ++i;
}

void SplitToast::updatePinnedChat()
{
    qDebug() << "UPDATE PINNED CHAT";

    auto channel = this->parent_->underlyingChannel();

    auto *twitchChannel = dynamic_cast<TwitchChannel *>(channel.get());
    if (!twitchChannel) {
        qDebug() << "not twitch channel";
        return;
    }

    auto pinnedChat = twitchChannel->getPinnedChat();
    if (!pinnedChat.has_value()) {
        qDebug() << "no pinned chat";
        this->setVisible(false);
        return;
    }

    

    this->pinnedChat_->setText(pinnedChat.value().message);
    // qDebug() << 

    this->setVisible(true);

    if (pinnedChat.value().endsAt.has_value()) {
        auto now = QDateTime::currentSecsSinceEpoch();
        auto durationSeconds = (pinnedChat.value().endsAt.value()-now);

        if (durationSeconds <= 0)
        {
            return;
        }
        
        if (this->durationAnimation->state() == QAbstractAnimation::State::Running) {
            qDebug() << "stop animation";
            this->durationAnimation->stop();
        }
        qDebug() << "set start value";
        this->durationAnimation->setStartValue(0);
        qDebug() << "set end value";
        this->durationAnimation->setEndValue(durationSeconds);
        qDebug() << "set duration value";
        this->durationAnimation->setDuration(durationSeconds*1000);
        
        // this->durationAnimation->valueChanged(const QVariant &value)

        
        qDebug() << "connect";
        QObject::connect(this->durationAnimation, &QVariantAnimation::valueChanged,
            [&](const QVariant &value) {
                qDebug() << "value:" << value.toInt();
            });
            
            qDebug() << "start";
        this->durationAnimation->start();

    }

    // this->pinnedChat_->setText(pinnedChat.value().message);
}

} // namespace chatterino