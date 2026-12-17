// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_USER_PROGRESS_RESOURCE_H_
#define ACCELBYTE_ACHIEVEMENT_USER_PROGRESS_RESOURCE_H_

#include "models/AchievementModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::achievement {

// UserProgressListRequest — Lists user achievements
// GET /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements
struct UserProgressListRequest {
    // Required fields
    std::string user_id;

    explicit UserProgressListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<bool> prefer_unlocked;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// UserProgressBulkUnlockRequest — Unlocks achievements in bulk
// PUT /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock
struct UserProgressBulkUnlockRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkUnlockAchievementRequest body;

    explicit UserProgressBulkUnlockRequest(std::string const& user_id, models::ModelsBulkUnlockAchievementRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressUnlockRequest — Unlocks an achievement
// PUT /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock
struct UserProgressUnlockRequest {
    // Required fields
    std::string achievement_code;
    std::string user_id;

    explicit UserProgressUnlockRequest(std::string const& achievement_code, std::string const& user_id)
        : achievement_code(achievement_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressResource handles public-scoped user-progress operations.
class UserProgressResource {
public:
    explicit UserProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserProgressResource(UserProgressResource const&) = delete;
    UserProgressResource(UserProgressResource&&) = default;
    auto operator=(UserProgressResource const&) -> UserProgressResource& = delete;
    auto operator=(UserProgressResource&&) -> UserProgressResource& = default;
    ~UserProgressResource() = default;

    /// list — Lists user achievements
    ///
    /// Lists achievements for the user in the namespace, including achievements that are in progress or unlocked. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `preferUnlocked`: Prefer to query achieved
    /// - `sortBy`: Sort field and direction. Valid values: `achievedAt`, `achievedAt:asc`, `achievedAt:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    /// - `tags`: Tags used to filter user achievements.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements
    [[nodiscard]] auto list(
        UserProgressListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedUserAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedUserAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.prefer_unlocked.has_value())
                builder = builder.with_query_param("preferUnlocked", req.prefer_unlocked.value() ? "true" : "false");
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedUserAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_unlock — Unlocks achievements in bulk
    ///
    /// Unlocks achievements for the user in the namespace in a single request.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock
    [[nodiscard]] auto bulk_unlock(
        UserProgressBulkUnlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsBulkUnlockAchievementResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsBulkUnlockAchievementResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsBulkUnlockAchievementResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unlock — Unlocks an achievement
    ///
    /// Unlocks the achievement for the user in the namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to unlock.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock
    [[nodiscard]] auto unlock(
        UserProgressUnlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

// UserProgressListRequest — Lists user achievements
// GET /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements
struct UserProgressListRequest {
    // Required fields
    std::string user_id;

    explicit UserProgressListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<bool> prefer_unlocked;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// UserProgressBatchQueryRequest — Batch Query user achievements
// POST /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/batchQuery
struct UserProgressBatchQueryRequest {
    // Required fields
    std::string user_id;
    models::ModelsBatchQueryUserAchievementRequest body;

    explicit UserProgressBatchQueryRequest(std::string const& user_id, models::ModelsBatchQueryUserAchievementRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressBulkUnlockRequest — Unlocks achievements in bulk
// PUT /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock
struct UserProgressBulkUnlockRequest {
    // Required fields
    std::string user_id;
    models::ModelsBulkUnlockAchievementRequest body;

    explicit UserProgressBulkUnlockRequest(std::string const& user_id, models::ModelsBulkUnlockAchievementRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressResetRequest — Resets an achievement
// DELETE /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/reset
struct UserProgressResetRequest {
    // Required fields
    std::string achievement_code;
    std::string user_id;

    explicit UserProgressResetRequest(std::string const& achievement_code, std::string const& user_id)
        : achievement_code(achievement_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressUnlockRequest — Unlocks an achievement
// PUT /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock
struct UserProgressUnlockRequest {
    // Required fields
    std::string achievement_code;
    std::string user_id;

    explicit UserProgressUnlockRequest(std::string const& achievement_code, std::string const& user_id)
        : achievement_code(achievement_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserProgressResource handles admin-scoped user-progress operations.
class UserProgressResource {
public:
    explicit UserProgressResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserProgressResource(UserProgressResource const&) = delete;
    UserProgressResource(UserProgressResource&&) = default;
    auto operator=(UserProgressResource const&) -> UserProgressResource& = delete;
    auto operator=(UserProgressResource&&) -> UserProgressResource& = default;
    ~UserProgressResource() = default;

    /// list — Lists user achievements
    ///
    /// Lists achievements for the user in the namespace, including achievements that are in progress or unlocked. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `preferUnlocked`: Prefer to query achieved
    /// - `sortBy`: Sort field and direction. Valid values: `achievedAt`, `achievedAt:asc`, `achievedAt:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`.
    /// - `tags`: Tags used to filter user achievements.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements
    [[nodiscard]] auto list(
        UserProgressListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedUserAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedUserAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.prefer_unlocked.has_value())
                builder = builder.with_query_param("preferUnlocked", req.prefer_unlocked.value() ? "true" : "false");
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedUserAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// batch_query — Batch Query user achievements
    ///
    /// &lt;p&gt;Required permission
    /// 			&lt;code&gt;ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [READ]&lt;/code&gt; and scope &lt;code&gt;social&lt;/code&gt;&lt;/p&gt;
    /// 			&lt;p&gt;Note:&lt;/p&gt;
    /// 			&lt;p&gt; User Achievement status value mean: &lt;code&gt;status = 1 (in progress)&lt;/code&gt; and &lt;code&gt;status = 2 (unlocked)&lt;/code&gt;&lt;/p&gt;
    /// 			&lt;p&gt; &lt;code&gt;achievedAt&lt;/code&gt; value will return default value: &lt;code&gt;0001-01-01T00:00:00Z&lt;/code&gt; for user achievement that locked or in progress&lt;/p&gt;
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: user id
    ///
    /// POST /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/batchQuery
    [[nodiscard]] auto batch_query(
        UserProgressBatchQueryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsUserAchievementResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsUserAchievementResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/batchQuery");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsUserAchievementResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_unlock — Unlocks achievements in bulk
    ///
    /// Unlocks achievements for the user in the namespace in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock
    [[nodiscard]] auto bulk_unlock(
        UserProgressBulkUnlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsBulkUnlockAchievementResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsBulkUnlockAchievementResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/bulkUnlock");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsBulkUnlockAchievementResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Resets an achievement
    ///
    /// [TEST FACILITY ONLY] Resets the user's progress for the achievement in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to reset.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/reset
    [[nodiscard]] auto reset(
        UserProgressResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/reset");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// unlock — Unlocks an achievement
    ///
    /// Unlocks the achievement for the user in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to unlock.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock
    [[nodiscard]] auto unlock(
        UserProgressUnlockRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/users/{userId}/achievements/{achievementCode}/unlock");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

} // namespace accelbyte::achievement

#endif // !ACCELBYTE_ACHIEVEMENT_USER_PROGRESS_RESOURCE_H_