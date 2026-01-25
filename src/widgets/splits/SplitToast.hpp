#pragma once

#include "widgets/BaseWidget.hpp"


#include <QPushButton>
#include <pajlada/signals/connection.hpp>
#include <qlabel.h>
#include <qvariantanimation.h>

namespace chatterino {

class ChannelView;

class SplitToast : public BaseWidget
{
public:
    explicit SplitToast(ChannelView *parent);
    ~SplitToast();

    void updatePinnedChat();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int i = 0;

    ChannelView *parent_;
    QLabel *pinnedChat_ = new QLabel("foobar");
    QVariantAnimation *durationAnimation = new QVariantAnimation();
};

}  // namespace chatterino
