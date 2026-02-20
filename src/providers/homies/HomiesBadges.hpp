// SPDX-FileCopyrightText: 2025 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include "messages/Emote.hpp"

#include <QString>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

namespace chatterino {

struct UserId;

class HomiesBadges
{
public:
    HomiesBadges() = default;

    void load();

    std::vector<EmotePtr> getUserBadges(const UserId &id) const;

private:
    // Load one badge source URL. Each entry in the JSON array has per-user
    // badge assignment embedded in it.  Parsed entries are written into
    // targetMap keyed by Twitch user-id string.
    void loadSource(const QString &url,
                    std::unordered_map<QString, EmotePtr> &targetMap,
                    const QString &defaultTooltip);

    // chatterinohomies.com — one badge per user, userId field directly on entry
    std::unordered_map<QString, EmotePtr> homiesMap_;
    // itzalex.github.io/badges — badges array with embedded "users" arrays
    std::unordered_map<QString, EmotePtr> itzAlexMap_;
    // itzalex.github.io/badges2 — same structure as badges
    std::unordered_map<QString, EmotePtr> itzAlex2Map_;

    mutable std::shared_mutex mutex_;
};

}  // namespace chatterino
