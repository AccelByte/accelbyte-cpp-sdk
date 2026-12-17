// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEADERBOARD_VISIBILITY_RESOURCE_H_
#define ACCELBYTE_LEADERBOARD_VISIBILITY_RESOURCE_H_

#include "models/LeaderboardModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::leaderboard {

namespace admin {

// VisibilityListHiddenV2Request — Retrieves hidden users on a leaderboard
// GET /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden
struct VisibilityListHiddenV2Request {
    // Required fields
    std::string leaderboard_code;

    explicit VisibilityListHiddenV2Request(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// VisibilityGetUserStatusV2Request — Retrieves a user's visibility status on a leaderboard
// GET /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
struct VisibilityGetUserStatusV2Request {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit VisibilityGetUserStatusV2Request(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilitySetUserStatusV2Request — Sets a user's visibility status on a specific leaderboard
// PUT /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
struct VisibilitySetUserStatusV2Request {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;
    models::ModelsSetUserVisibilityRequest body;

    explicit VisibilitySetUserStatusV2Request(std::string const& leaderboard_code, std::string const& user_id, models::ModelsSetUserVisibilityRequest const& body)
        : leaderboard_code(leaderboard_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilitySetUserStatusAllV2Request — Sets a user's visibility status across all leaderboards
// PUT /leaderboard/v2/admin/namespaces/{namespace}/users/{userId}/visibility
struct VisibilitySetUserStatusAllV2Request {
    // Required fields
    std::string user_id;
    models::ModelsSetUserVisibilityRequest body;

    explicit VisibilitySetUserStatusAllV2Request(std::string const& user_id, models::ModelsSetUserVisibilityRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilityListHiddenRequest — Retrieves hidden users on a leaderboard
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden
struct VisibilityListHiddenRequest {
    // Required fields
    std::string leaderboard_code;

    explicit VisibilityListHiddenRequest(std::string const& leaderboard_code)
        : leaderboard_code(leaderboard_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// VisibilityGetUserStatusRequest — Retrieves a user's visibility status on a leaderboard
// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
struct VisibilityGetUserStatusRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;

    explicit VisibilityGetUserStatusRequest(std::string const& leaderboard_code, std::string const& user_id)
        : leaderboard_code(leaderboard_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilitySetUserStatusRequest — Sets a user's visibility status on a specific leaderboard
// PUT /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
struct VisibilitySetUserStatusRequest {
    // Required fields
    std::string leaderboard_code;
    std::string user_id;
    models::ModelsSetUserVisibilityRequest body;

    explicit VisibilitySetUserStatusRequest(std::string const& leaderboard_code, std::string const& user_id, models::ModelsSetUserVisibilityRequest const& body)
        : leaderboard_code(leaderboard_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilitySetUserStatusAllRequest — Sets a user's visibility status across all leaderboards
// PUT /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/visibility
struct VisibilitySetUserStatusAllRequest {
    // Required fields
    std::string user_id;
    models::ModelsSetUserVisibilityRequest body;

    explicit VisibilitySetUserStatusAllRequest(std::string const& user_id, models::ModelsSetUserVisibilityRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VisibilityResource handles admin-scoped visibility operations.
class VisibilityResource {
public:
    explicit VisibilityResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    VisibilityResource(VisibilityResource const&) = delete;
    VisibilityResource(VisibilityResource&&) = default;
    auto operator=(VisibilityResource const&) -> VisibilityResource& = delete;
    auto operator=(VisibilityResource&&) -> VisibilityResource& = default;
    ~VisibilityResource() = default;

    /// list_hidden_v2 — Retrieves hidden users on a leaderboard
    ///
    /// Retrieves users with hidden entries on the specified leaderboard. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden
    [[nodiscard]] [[deprecated("Deprecated: use list_hidden() instead. This is API v2, an older version kept for compatibility.")]] auto list_hidden_v2(
        VisibilityListHiddenV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetHiddenUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetHiddenUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetHiddenUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user_status_v2 — Retrieves a user's visibility status on a leaderboard
    ///
    /// Returns the user's current visibility status on the leaderboard. When visibility is false, the user's entry has the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
    [[nodiscard]] [[deprecated("Deprecated: use get_user_status() instead. This is API v2, an older version kept for compatibility.")]] auto get_user_status_v2(
        VisibilityGetUserStatusV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_user_status_v2 — Sets a user's visibility status on a specific leaderboard
    ///
    /// Sets the user's visibility status on the specified leaderboard. When set to false, the user's entry has the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
    [[nodiscard]] [[deprecated("Deprecated: use set_user_status() instead. This is API v2, an older version kept for compatibility.")]] auto set_user_status_v2(
        VisibilitySetUserStatusV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v2/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_user_status_all_v2 — Sets a user's visibility status across all leaderboards
    ///
    /// Sets the user's visibility status across all leaderboards. When set to false, the user's entries have the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /leaderboard/v2/admin/namespaces/{namespace}/users/{userId}/visibility
    [[nodiscard]] [[deprecated("Deprecated: use set_user_status_all() instead. This is API v2, an older version kept for compatibility.")]] auto set_user_status_all_v2(
        VisibilitySetUserStatusAllV2Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v2/admin/namespaces/{namespace}/users/{userId}/visibility");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_hidden — Retrieves hidden users on a leaderboard
    ///
    /// Retrieves users with hidden entries on the specified leaderboard. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden
    [[nodiscard]] auto list_hidden(
        VisibilityListHiddenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetHiddenUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetHiddenUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/hidden");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetHiddenUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user_status — Retrieves a user's visibility status on a leaderboard
    ///
    /// Returns the user's current visibility status on the leaderboard. When visibility is false, the user's entry has the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
    [[nodiscard]] auto get_user_status(
        VisibilityGetUserStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_user_status — Sets a user's visibility status on a specific leaderboard
    ///
    /// Sets the user's visibility status on the specified leaderboard. When set to false, the user's entry has the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `leaderboardCode`: Human-readable unique code identifying the leaderboard. Must be lowercase, up to 48 characters.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility
    [[nodiscard]] auto set_user_status(
        VisibilitySetUserStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/leaderboards/{leaderboardCode}/users/{userId}/visibility");
            builder = builder.with_path_param("leaderboardCode", req.leaderboard_code);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_user_status_all — Sets a user's visibility status across all leaderboards
    ///
    /// Sets the user's visibility status across all leaderboards. When set to false, the user's entries have the hidden attribute set to true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEADERBOARD [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/visibility
    [[nodiscard]] auto set_user_status_all(
        VisibilitySetUserStatusAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserVisibilityResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/leaderboard/v3/admin/namespaces/{namespace}/users/{userId}/visibility");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserVisibilityResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::leaderboard

#endif // !ACCELBYTE_LEADERBOARD_VISIBILITY_RESOURCE_H_