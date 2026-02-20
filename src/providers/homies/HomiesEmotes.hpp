// SPDX-FileCopyrightText: 2025 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include "common/Atomic.hpp"
#include "messages/Emote.hpp"

#include <memory>
#include <optional>

namespace chatterino {

class EmoteMap;

class HomiesEmotes
{
public:
    HomiesEmotes();

    void loadGlobalEmotes();

    std::shared_ptr<const EmoteMap> emotes() const;
    std::optional<EmotePtr> emote(const EmoteName &name) const;

private:
    // Source: https://itzalex.github.io/emotes
    // Format: { "data": { "global_emotes": [ { "id", "name", "author" }, ... ] } }
    // Images hosted on 7TV CDN: https://cdn.7tv.app/emote/<id>/<size>.webp
    Atomic<std::shared_ptr<const EmoteMap>> global_;
};

}  // namespace chatterino
