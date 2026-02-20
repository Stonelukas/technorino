// SPDX-FileCopyrightText: 2025 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "providers/homies/HomiesEmotes.hpp"

#include "common/network/NetworkRequest.hpp"
#include "common/network/NetworkResult.hpp"
#include "messages/Emote.hpp"
#include "messages/ImageSet.hpp"

#include <QJsonArray>
#include <QJsonObject>

namespace {

using namespace chatterino;

// Source: https://itzalex.github.io/emotes
// Each emote entry: { "id": "<mongo-oid>", "name": "<EmoteName>", "author": "..." }
// Images are served from the 7TV CDN using the old hex-ID format (HTTP 308 redirect
// works transparently): https://cdn.7tv.app/emote/<id>/<size>.webp
constexpr QStringView EMOTE_CDN = u"https://cdn.7tv.app/emote/%1/%2.webp";
constexpr QStringView EMOTE_PAGE = u"https://7tv.app/emotes/%1";
constexpr QSize EMOTE_BASE_SIZE{28, 28};

EmoteMap parseHomiesGlobalEmotes(const QJsonArray &arr,
                                 const EmoteMap &currentEmotes)
{
    EmoteMap result;

    for (const auto &val : arr)
    {
        auto obj = val.toObject();
        auto id = EmoteId{obj.value("id").toString()};
        auto name = EmoteName{obj.value("name").toString()};
        auto author = EmoteAuthor{obj.value("author").toString()};

        if (id.string.isEmpty() || name.string.isEmpty())
            continue;

        Emote emote{
            .name = name,
            .images =
                ImageSet{
                    Url{EMOTE_CDN.arg(id.string, u"1x")},
                    Url{EMOTE_CDN.arg(id.string, u"2x")},
                    Url{EMOTE_CDN.arg(id.string, u"3x")},
                },
            .tooltip = Tooltip{name.string + "<br>Global Homies Emote<br>By " +
                               author.string},
            .homePage = Url{EMOTE_PAGE.arg(id.string)},
            .author = author,
        };

        result[name] = cachedOrMakeEmotePtr(std::move(emote), currentEmotes);
    }

    return result;
}

}  // namespace

namespace chatterino {

HomiesEmotes::HomiesEmotes()
    : global_(std::make_shared<EmoteMap>())
{
}

void HomiesEmotes::loadGlobalEmotes()
{
    NetworkRequest(QStringLiteral("https://itzalex.github.io/emotes"))
        .onSuccess([this](const NetworkResult &result) {
            auto root = result.parseJson();
            auto arr =
                root.value("data").toObject().value("global_emotes").toArray();

            auto current = this->global_.get();
            auto emotes = parseHomiesGlobalEmotes(arr, *current);
            this->global_.set(
                std::make_shared<const EmoteMap>(std::move(emotes)));
        })
        .execute();
}

std::shared_ptr<const EmoteMap> HomiesEmotes::emotes() const
{
    return this->global_.get();
}

std::optional<EmotePtr> HomiesEmotes::emote(const EmoteName &name) const
{
    auto map = this->global_.get();
    auto it = map->find(name);
    if (it == map->end())
        return std::nullopt;
    return it->second;
}

}  // namespace chatterino
