// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_PRESENCE_RESOURCE_H_
#define ACCELBYTE_LOBBY_PRESENCE_RESOURCE_H_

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

// PresenceListRequest — Queries presence status for a list of users
// GET /lobby/v1/public/presence/namespaces/{namespace}/users/presence
struct PresenceListRequest {
    // Required fields
    std::string user_ids;

    explicit PresenceListRequest(std::string const& user_ids)
        : user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> count_only;
};

// PresenceBulkGetRequest — Queries presence status for a list of users
// POST /lobby/v1/public/presence/namespaces/{namespace}/users/presence
struct PresenceBulkGetRequest {
    // Required fields
    models::ModelRequestUserPresence body;

    explicit PresenceBulkGetRequest(models::ModelRequestUserPresence const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> count_only;
};

// PresenceResource handles public-scoped presence operations.
class PresenceResource {
public:
    explicit PresenceResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PresenceResource(PresenceResource const&) = delete;
    PresenceResource(PresenceResource&&) = default;
    auto operator=(PresenceResource const&) -> PresenceResource& = delete;
    auto operator=(PresenceResource&&) -> PresenceResource& = default;
    ~PresenceResource() = default;

    /// list — Queries presence status for a list of users
    ///
    /// Query users presence with given namespace and userIds.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `countOnly`: Return only number of players for each availability status
    /// - `userIds`: Comma separated value of userIds
    ///
    /// GET /lobby/v1/public/presence/namespaces/{namespace}/users/presence
    [[nodiscard]] auto list(
        PresenceListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::HandlersGetUsersPresenceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::HandlersGetUsersPresenceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/public/presence/namespaces/{namespace}/users/presence");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("userIds", req.user_ids);
            if (req.count_only.has_value())
                builder = builder.with_query_param("countOnly", req.count_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::HandlersGetUsersPresenceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Queries presence status for a list of users
    ///
    /// Query users presence with given namespace and userIds.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `countOnly`: Return only number of players for each availability status
    ///
    /// POST /lobby/v1/public/presence/namespaces/{namespace}/users/presence
    [[nodiscard]] auto bulk_get(
        PresenceBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::HandlersGetUsersPresenceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::HandlersGetUsersPresenceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/public/presence/namespaces/{namespace}/users/presence");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.count_only.has_value())
                builder = builder.with_query_param("countOnly", req.count_only.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::HandlersGetUsersPresenceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_PRESENCE_RESOURCE_H_