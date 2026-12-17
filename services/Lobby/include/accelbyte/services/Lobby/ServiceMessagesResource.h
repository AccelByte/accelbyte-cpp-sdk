// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_SERVICE_MESSAGES_RESOURCE_H_
#define ACCELBYTE_LOBBY_SERVICE_MESSAGES_RESOURCE_H_

#include "models/LobbyModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::lobby {

// ServiceMessagesListRequest — Retrieves service messages
// GET /lobby/v1/messages
struct ServiceMessagesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ServiceMessagesResource handles public-scoped service-messages operations.
class ServiceMessagesResource {
public:
    explicit ServiceMessagesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ServiceMessagesResource(ServiceMessagesResource const&) = delete;
    ServiceMessagesResource(ServiceMessagesResource&&) = default;
    auto operator=(ServiceMessagesResource const&) -> ServiceMessagesResource& = delete;
    auto operator=(ServiceMessagesResource&&) -> ServiceMessagesResource& = default;
    ~ServiceMessagesResource() = default;

    /// list — Retrieves service messages
    ///
    /// Get the list of messages.
    ///
    /// GET /lobby/v1/messages
    [[nodiscard]] auto list(
        ServiceMessagesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::LogAppMessageDeclaration>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::LogAppMessageDeclaration>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/messages");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::LogAppMessageDeclaration>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_SERVICE_MESSAGES_RESOURCE_H_