// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_USERS_RESOURCE_H_
#define ACCELBYTE_LOBBY_USERS_RESOURCE_H_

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

// UsersBlockRequest — Blocks a player by user ID
// POST /lobby/v1/public/player/namespaces/{namespace}/users/me/block
struct UsersBlockRequest {
    // Required fields
    models::ModelsBlockPlayerRequest body;

    explicit UsersBlockRequest(models::ModelsBlockPlayerRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBlockedRequest — Lists players blocked by the current user
// GET /lobby/v1/public/player/namespaces/{namespace}/users/me/blocked
struct UsersListBlockedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBlockedByRequest — Lists players who have blocked the current user
// GET /lobby/v1/public/player/namespaces/{namespace}/users/me/blocked-by
struct UsersListBlockedByRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUnblockRequest — Removes the block on a player by user ID
// POST /lobby/v1/public/player/namespaces/{namespace}/users/me/unblock
struct UsersUnblockRequest {
    // Required fields
    models::ModelsUnblockPlayerRequest body;

    explicit UsersUnblockRequest(models::ModelsUnblockPlayerRequest const& body)
        : body(body) {}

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

    /// block — Blocks a player by user ID
    ///
    /// Required valid user authorization
    /// add blocked players in a namespace based on user id
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/public/player/namespaces/{namespace}/users/me/block
    [[nodiscard]] auto block(
        UsersBlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/public/player/namespaces/{namespace}/users/me/block");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_blocked — Lists players blocked by the current user
    ///
    /// Lists players blocked by the current user in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/public/player/namespaces/{namespace}/users/me/blocked
    [[nodiscard]] auto list_blocked(
        UsersListBlockedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllPlayerBlockedUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllPlayerBlockedUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/public/player/namespaces/{namespace}/users/me/blocked");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllPlayerBlockedUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_blocked_by — Lists players who have blocked the current user
    ///
    /// Lists players who have blocked the current user in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/public/player/namespaces/{namespace}/users/me/blocked-by
    [[nodiscard]] auto list_blocked_by(
        UsersListBlockedByRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllPlayerBlockedByUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllPlayerBlockedByUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/public/player/namespaces/{namespace}/users/me/blocked-by");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllPlayerBlockedByUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unblock — Removes the block on a player by user ID
    ///
    /// Required valid user authorization
    /// unblock player in a namespace based on user id
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/public/player/namespaces/{namespace}/users/me/unblock
    [[nodiscard]] auto unblock(
        UsersUnblockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/public/player/namespaces/{namespace}/users/me/unblock");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UsersGetCcuRequest — Retrieves the number of players currently connected to the lobby
// GET /lobby/v1/admin/player/namespaces/{namespace}/ccu
struct UsersGetCcuRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkGetBlockedRequest — Retrieves blocked players for a list of users
// POST /lobby/v1/admin/player/namespaces/{namespace}/users/bulk/blocked
struct UsersBulkGetBlockedRequest {
    // Required fields
    models::ModelsGetBulkAllPlayerBlockedUsersRequest body;

    explicit UsersBulkGetBlockedRequest(models::ModelsGetBulkAllPlayerBlockedUsersRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBlockedRequest — Retrieves blocked players for a specified user
// GET /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked
struct UsersListBlockedRequest {
    // Required fields
    std::string user_id;

    explicit UsersListBlockedRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBlockedByRequest — Retrieves players who have blocked a specified user
// GET /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked-by
struct UsersListBlockedByRequest {
    // Required fields
    std::string user_id;

    explicit UsersListBlockedByRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkBlockRequest — Blocks players in bulk for a specified user
// POST /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/block
struct UsersBulkBlockRequest {
    // Required fields
    std::string user_id;
    models::ModelsListBlockedPlayerRequest body;

    explicit UsersBulkBlockRequest(std::string const& user_id, models::ModelsListBlockedPlayerRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkUnblockRequest — Removes blocked players in bulk for a specified user
// DELETE /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/unblock
struct UsersBulkUnblockRequest {
    // Required fields
    std::string user_id;
    models::ModelsListUnblockPlayerRequest body;

    explicit UsersBulkUnblockRequest(std::string const& user_id, models::ModelsListUnblockPlayerRequest const& body)
        : user_id(user_id), body(body) {}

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

    /// get_ccu — Retrieves the number of players currently connected to the lobby
    ///
    /// Get the number of players connected to the Lobby in the given namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOBBY:CCU [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/admin/player/namespaces/{namespace}/ccu
    [[nodiscard]] auto get_ccu(
        UsersGetCcuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetLobbyCcuResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetLobbyCcuResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/ccu");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetLobbyCcuResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_blocked — Retrieves blocked players for a list of users
    ///
    /// Get blocked players data by bulk user ids in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PLAYER:BLOCK [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/player/namespaces/{namespace}/users/bulk/blocked
    [[nodiscard]] auto bulk_get_blocked(
        UsersBulkGetBlockedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetBulkAllPlayerBlockedUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetBulkAllPlayerBlockedUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/users/bulk/blocked");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetBulkAllPlayerBlockedUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_blocked — Retrieves blocked players for a specified user
    ///
    /// Get blocked players data by user id in a namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PLAYER:BLOCK [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked
    [[nodiscard]] auto list_blocked(
        UsersListBlockedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllPlayerBlockedUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllPlayerBlockedUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllPlayerBlockedUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_blocked_by — Retrieves players who have blocked a specified user
    ///
    /// Load get players who blocked this player in a namespace based on user id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PLAYER:BLOCK [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked-by
    [[nodiscard]] auto list_blocked_by(
        UsersListBlockedByRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetAllPlayerBlockedByUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetAllPlayerBlockedByUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/blocked-by");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetAllPlayerBlockedByUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_block — Blocks players in bulk for a specified user
    ///
    /// Bulk block player in a namespace by list of user id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PLAYER:BLOCK [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/block
    [[nodiscard]] auto bulk_block(
        UsersBulkBlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/block");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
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

    /// bulk_unblock — Removes blocked players in bulk for a specified user
    ///
    /// Bulk unblock player in a namespace by list of user id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PLAYER:BLOCK [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/unblock
    [[nodiscard]] auto bulk_unblock(
        UsersBulkUnblockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/player/namespaces/{namespace}/users/{userId}/bulk/unblock");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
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

} // namespace admin

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_USERS_RESOURCE_H_