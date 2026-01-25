#pragma once

#include <magic_enum/magic_enum.hpp>
#include <QJsonObject>
#include <QString>

namespace chatterino {

struct PubSubPinnedChatV1Message {
    enum class Type {
        PinMessage,
        UpdateMessage,
        UnpinMessage,

        INVALID,
    };

    QString typeString;
    Type type = Type::INVALID;

    QJsonObject data;

    PubSubPinnedChatV1Message(const QJsonObject &root);
};

}  // namespace chatterino

template <>
constexpr magic_enum::customize::customize_t magic_enum::customize::enum_name<
    chatterino::PubSubPinnedChatV1Message::Type>(
    chatterino::PubSubPinnedChatV1Message::Type value) noexcept
{
    switch (value)
    {
        case chatterino::PubSubPinnedChatV1Message::Type::
            PinMessage:
            return "pin-message";
        case chatterino::PubSubPinnedChatV1Message::Type::
            UpdateMessage:
            return "update-message";
        case chatterino::PubSubPinnedChatV1Message::Type::
            UnpinMessage:
            return "unpin-message";
        default:
            return default_tag;
    }
}