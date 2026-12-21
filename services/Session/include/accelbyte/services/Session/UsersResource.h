// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_USERS_RESOURCE_H_
#define ACCELBYTE_SESSION_USERS_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

// UsersBulkGetPlatformsRequest — Retrieves the current platform for a list of players
// POST /session/v1/public/namespaces/{namespace}/users/bulk/platform
struct UsersBulkGetPlatformsRequest {
    // Required fields
    models::ApimodelsPlayersCurrentPlatformRequest body;

    explicit UsersBulkGetPlatformsRequest(models::ApimodelsPlayersCurrentPlatformRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListMyAttributesRequest — Retrieves the current user's player attributes
// GET /session/v1/public/namespaces/{namespace}/users/me/attributes
struct UsersListMyAttributesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateMyAttributesRequest — Saves the current user's player attributes
// POST /session/v1/public/namespaces/{namespace}/users/me/attributes
struct UsersCreateMyAttributesRequest {
    // Required fields
    models::ApimodelsPlayerAttributesRequestBody body;

    explicit UsersCreateMyAttributesRequest(models::ApimodelsPlayerAttributesRequestBody const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersDeleteAttributesRequest — Removes the current user's player attributes
// DELETE /session/v1/public/namespaces/{namespace}/users/me/attributes
struct UsersDeleteAttributesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersResource handles public-scoped users operations.
class UsersResource {
public:
    explicit UsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UsersResource(UsersResource const&) = delete;
    UsersResource(UsersResource&&) = default;
    auto operator=(UsersResource const&) -> UsersResource& = delete;
    auto operator=(UsersResource&&) -> UsersResource& = default;
    ~UsersResource() = default;

    /// bulk_get_platforms — Retrieves the current platform for a list of players
    ///
    /// Get bulk players current platform.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/users/bulk/platform
    [[nodiscard]] auto bulk_get_platforms(
        UsersBulkGetPlatformsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPlayersCurrentPlatformResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPlayersCurrentPlatformResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/bulk/platform");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPlayersCurrentPlatformResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_attributes — Retrieves the current user's player attributes
    ///
    /// Get player attributes.
    ///
    /// Field descriptions:
    /// - userID : user who owns the attributes.
    /// - crossplayEnabled : set to true if the player wants to enable crossplay to their session (default: false).
    /// - platforms : list of the player's 3rd party platform account information.
    /// - name : platform name. supported platforms: STEAM, XBOX, PSN
    /// - userID : platform userID
    /// - data : other data that the player wants to store.
    /// - PSN_PUSH_CONTEXT_ID: if provided, session will refer to this when performing session sync with PSN, otherwise will populate from session attributes
    /// - currentPlatform : latest user game platform.
    /// - roles : user role for matchmaking role base support.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /session/v1/public/namespaces/{namespace}/users/me/attributes
    [[nodiscard]] auto list_my_attributes(
        UsersListMyAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/me/attributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPlayerAttributesResponseBody>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_my_attributes — Saves the current user's player attributes
    ///
    /// Behaves to upsert player's attributes.
    ///
    /// Field descriptions:
    /// - userID : user who owns the attributes.
    /// - crossplayEnabled : set to true if the player wants to enable crossplay to their session (default: false).
    /// - platforms : list of the player's 3rd party platform account information.
    /// - name : platform name. supported platforms: STEAM, XBOX, PSN
    /// - userID : platform userID
    /// - data : other data that the player wants to store.
    /// - PSN_PUSH_CONTEXT_ID: if provided, session will refer to this when performing session sync with PSN, otherwise will populate from session attributes
    /// - currentPlatform : latest user game platform.
    /// - roles : user role for matchmaking role base support.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/users/me/attributes
    [[nodiscard]] auto create_my_attributes(
        UsersCreateMyAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/me/attributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPlayerAttributesResponseBody>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_attributes — Removes the current user's player attributes
    ///
    /// Removes all player attributes for the current user, resetting them to defaults.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/users/me/attributes
    [[nodiscard]] auto delete_attributes(
        UsersDeleteAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/me/attributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UsersBulkGetAttributesRequest — Retrieves player attributes for a list of users
// GET /session/v1/admin/namespaces/{namespace}/users/attributes
struct UsersBulkGetAttributesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> users;
};

// UsersListAttributesRequest — Retrieves player attributes for a user
// GET /session/v1/admin/namespaces/{namespace}/users/{userId}/attributes
struct UsersListAttributesRequest {
    // Required fields
    std::string user_id;

    explicit UsersListAttributesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersResource handles admin-scoped users operations.
class UsersResource {
public:
    explicit UsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UsersResource(UsersResource const&) = delete;
    UsersResource(UsersResource&&) = default;
    auto operator=(UsersResource const&) -> UsersResource& = delete;
    auto operator=(UsersResource&&) -> UsersResource& = default;
    ~UsersResource() = default;

    /// bulk_get_attributes — Retrieves player attributes for a list of users
    ///
    /// Admin get attributes of players.
    ///
    /// Field descriptions:
    /// - userID : user who owns the attributes.
    /// - crossplayEnabled : set to true if the player wants to enable crossplay to their session (default: false).
    /// - platforms : list of the player's 3rd party platform account information.
    /// - name : platform name. supported platforms: STEAM, XBOX, PSN
    /// - userID : platform userID
    /// - data : other data that the player wants to store.
    /// - PSN_PUSH_CONTEXT_ID: if provided, session will refer to this when performing session sync with PSN, otherwise will populate from session attributes, otherwise will populate from session attributes
    /// - currentPlatform : latest user game platform.
    /// - roles : user role for matchmaking role base support.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLAYER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `users`: Comma-separated userIDs
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/users/attributes
    [[nodiscard]] auto bulk_get_attributes(
        UsersBulkGetAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ApimodelsPlayerAttributesResponseBody>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ApimodelsPlayerAttributesResponseBody>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/users/attributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.users.has_value())
                builder = builder.with_query_param("users", req.users.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ApimodelsPlayerAttributesResponseBody>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_attributes — Retrieves player attributes for a user
    ///
    /// Admin get attributes of a player.
    ///
    /// Field descriptions:
    /// - userID : user who owns the attributes.
    /// - crossplayEnabled : set to true if the player wants to enable crossplay to their session (default: false).
    /// - platforms : list of the player's 3rd party platform account information.
    /// - name : platform name. supported platforms: STEAM, XBOX, PSN
    /// - userID : platform userID
    /// - data : other data that the player wants to store.
    /// - PSN_PUSH_CONTEXT_ID: if provided, session will refer to this when performing session sync with PSN, otherwise will populate from session attributes
    /// - currentPlatform : latest user game platform.
    /// - roles : user role for matchmaking role base support.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PLAYER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/users/{userId}/attributes
    [[nodiscard]] auto list_attributes(
        UsersListAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPlayerAttributesResponseBody, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/users/{userId}/attributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPlayerAttributesResponseBody>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_USERS_RESOURCE_H_