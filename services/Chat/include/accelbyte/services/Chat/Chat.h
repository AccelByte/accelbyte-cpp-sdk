// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_H_
#define ACCELBYTE_CHAT_H_

#include "TopicsResource.h"
#include "ConfigResource.h"
#include "InboxResource.h"
#include "ModerationResource.h"
#include "ProfanityResource.h"
#include "ServiceMessagesResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::chat {

// ---------------------------------------------------------------------------
// ChatAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class ChatAdminAccessor {
public:
    explicit ChatAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChatAdminAccessor(ChatAdminAccessor const&) = delete;
    ChatAdminAccessor(ChatAdminAccessor&&) = default;
    auto operator=(ChatAdminAccessor const&) -> ChatAdminAccessor& = delete;
    auto operator=(ChatAdminAccessor&&) -> ChatAdminAccessor& = default;
    ~ChatAdminAccessor() = default;

    [[nodiscard]] auto topics() -> admin::TopicsResource { return admin::TopicsResource(sdk_); }
    [[nodiscard]] auto config() -> admin::ConfigResource { return admin::ConfigResource(sdk_); }
    [[nodiscard]] auto inbox() -> admin::InboxResource { return admin::InboxResource(sdk_); }
    [[nodiscard]] auto moderation() -> admin::ModerationResource { return admin::ModerationResource(sdk_); }
    [[nodiscard]] auto profanity() -> admin::ProfanityResource { return admin::ProfanityResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// ChatAccessor — top-level entry point for Chat service.
// Usage:
//   sdk->chat().[resource]().[method](req, on_success, on_error)         // public
//   sdk->chat().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class ChatAccessor {
public:
    explicit ChatAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ChatAccessor(ChatAccessor const&) = delete;
    ChatAccessor(ChatAccessor&&) = default;
    auto operator=(ChatAccessor const&) -> ChatAccessor& = delete;
    auto operator=(ChatAccessor&&) -> ChatAccessor& = default;
    ~ChatAccessor() = default;

    [[nodiscard]] auto topics() -> TopicsResource { return TopicsResource(sdk_); }
    [[nodiscard]] auto config() -> ConfigResource { return ConfigResource(sdk_); }
    [[nodiscard]] auto moderation() -> ModerationResource { return ModerationResource(sdk_); }
    [[nodiscard]] auto service_messages() -> ServiceMessagesResource { return ServiceMessagesResource(sdk_); }

    [[nodiscard]] auto admin() -> ChatAdminAccessor { return ChatAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Chat / ChatAdmin instead of the verbose Accessor names.
using Chat = ChatAccessor;
using ChatAdmin = ChatAdminAccessor;

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_H_