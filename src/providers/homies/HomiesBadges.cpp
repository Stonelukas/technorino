// SPDX-FileCopyrightText: 2025 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "providers/homies/HomiesBadges.hpp"

#include "common/Aliases.hpp"
#include "common/network/NetworkRequest.hpp"
#include "common/network/NetworkResult.hpp"
#include "messages/Emote.hpp"
#include "messages/Image.hpp"

using namespace Qt::StringLiterals;

#include <QJsonArray>
#include <QJsonObject>

namespace chatterino {

// ---------------------------------------------------------------------------
// chatterinohomies.com/api/badges/list
//
// JSON structure (one object per user):
// {
//   "badges": [
//     {
//       "badgeId":   "68d98dd2...",
//       "image1":    "https://cdn.chatterinohomies.com/.../18.webp",
//       "image2":    "https://cdn.chatterinohomies.com/.../36.webp",
//       "image3":    "https://cdn.chatterinohomies.com/.../72.webp",
//       "tooltip":   "usVesper Badge",
//       "userId":    "95700563",
//       "username":  "usVesper"
//     }, ...
//   ]
// }
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// itzalex.github.io/badges  (and /badges2)
//
// JSON structure (one badge type with list of user IDs):
// {
//   "badges": [
//     {
//       "id":      "1",         // present in /badges, absent in /badges2
//       "tooltip": "Homies Developer",
//       "image1":  "https://itzalex.github.io/badgesusers/dev/badge.png",
//       "image2":  "...",
//       "image3":  "...",
//       "users":   ["59842770", "536387934"]
//     }, ...
//   ]
// }
// ---------------------------------------------------------------------------

namespace {

// Build an EmotePtr from image1/2/3 URLs and a tooltip string.
EmotePtr makeHomiesBadgeEmote(const QString &image1, const QString &image2,
                               const QString &image3, const QString &tooltip)
{
    constexpr QSize baseSize{18, 18};

    return std::make_shared<const Emote>(Emote{
        .name = EmoteName{u"homies:" + tooltip},
        .images =
            ImageSet{
                Image::fromUrl({image1}, 1.0, baseSize),
                Image::fromUrl({image2}, 0.5, baseSize * 2),
                Image::fromUrl({image3}, 0.25, baseSize * 4),
            },
        .tooltip = Tooltip{tooltip},
        .homePage = Url{u"https://chatterinohomies.com/"_s},
    });
}

}  // namespace

// ---------------------------------------------------------------------------

void HomiesBadges::loadSource(
    const QString &url,
    std::unordered_map<QString, EmotePtr> &targetMap,
    const QString &defaultTooltip)
{
    NetworkRequest(url)
        .onSuccess([this, &targetMap,
                    defaultTooltip](const NetworkResult &result) {
            auto root = result.parseJson();
            auto badgesArray = root.value("badges").toArray();

            std::unique_lock lock(this->mutex_);

            for (const auto &badgeVal : badgesArray)
            {
                auto badge = badgeVal.toObject();

                auto image1 = badge.value("image1").toString();
                auto image2 = badge.value("image2").toString();
                auto image3 = badge.value("image3").toString();
                auto tooltip = badge.value("tooltip").toString();

                if (image1.isEmpty())
                    continue;
                if (tooltip.isEmpty())
                    tooltip = defaultTooltip;

                // chatterinohomies.com: each entry has a "userId" field
                auto userId = badge.value("userId").toString();
                if (!userId.isEmpty())
                {
                    targetMap[userId] =
                        makeHomiesBadgeEmote(image1, image2, image3, tooltip);
                    continue;
                }

                // itzalex endpoints: each entry has a "users" array
                auto emote =
                    makeHomiesBadgeEmote(image1, image2, image3, tooltip);
                for (const auto &userVal : badge.value("users").toArray())
                {
                    auto uid = userVal.toString();
                    if (!uid.isEmpty())
                        targetMap[uid] = emote;
                }
            }
        })
        .execute();
}

void HomiesBadges::load()
{
    this->loadSource("https://chatterinohomies.com/api/badges/list",
                     this->homiesMap_, "Chatterino Homie");
    this->loadSource("https://itzalex.github.io/badges", this->itzAlexMap_,
                     "itzAlex Badge");
    this->loadSource("https://itzalex.github.io/badges2", this->itzAlex2Map_,
                     "itzAlex Badge 2");
}

std::vector<EmotePtr> HomiesBadges::getUserBadges(const UserId &id) const
{
    std::shared_lock lock(this->mutex_);

    std::vector<EmotePtr> result;
    for (auto *map :
         {&this->homiesMap_, &this->itzAlexMap_, &this->itzAlex2Map_})
    {
        auto it = map->find(id.string);
        if (it != map->end())
            result.push_back(it->second);
    }
    return result;
}

}  // namespace chatterino
