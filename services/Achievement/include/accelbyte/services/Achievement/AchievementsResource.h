// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_ACHIEVEMENT_ACHIEVEMENTS_RESOURCE_H_
#define ACCELBYTE_ACHIEVEMENT_ACHIEVEMENTS_RESOURCE_H_

#include "models/AchievementModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::achievement {

// AchievementsListRequest — Lists achievements
// GET /achievement/v1/public/namespaces/{namespace}/achievements
struct AchievementsListRequest {
    // Required fields
    std::string language;

    explicit AchievementsListRequest(std::string const& language)
        : language(language) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> global;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// AchievementsGetRequest — Retrieves an achievement
// GET /achievement/v1/public/namespaces/{namespace}/achievements/{achievementCode}
struct AchievementsGetRequest {
    // Required fields
    std::string achievement_code;
    std::string language;

    explicit AchievementsGetRequest(std::string const& achievement_code, std::string const& language)
        : achievement_code(achievement_code), language(language) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsResource handles public-scoped achievements operations.
class AchievementsResource {
public:
    explicit AchievementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AchievementsResource(AchievementsResource const&) = delete;
    AchievementsResource(AchievementsResource&&) = default;
    auto operator=(AchievementsResource const&) -> AchievementsResource& = delete;
    auto operator=(AchievementsResource&&) -> AchievementsResource& = default;
    ~AchievementsResource() = default;

    /// list — Lists achievements
    ///
    /// Lists achievements in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `global`: Filter by global achievement flag
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `listOrder:asc`. Valid values: `listOrder`, `listOrder:asc`, `listOrder:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`.
    /// - `tags`: Tags used to filter achievements.
    /// - `language`: Language to use for localized achievement fields. Falls back to the default language when unavailable.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/achievements
    [[nodiscard]] auto list(
        AchievementsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPublicAchievementsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPublicAchievementsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("language", req.language);
            if (req.global.has_value())
                builder = builder.with_query_param("global", req.global.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPublicAchievementsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an achievement
    ///
    /// Retrieves an achievement from the namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to retrieve.
    /// - `namespace`: Game namespace
    /// - `language`: Language to use for localized achievement fields. Falls back to the default language when unavailable.
    ///
    /// GET /achievement/v1/public/namespaces/{namespace}/achievements/{achievementCode}
    [[nodiscard]] auto get(
        AchievementsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPublicAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPublicAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/public/namespaces/{namespace}/achievements/{achievementCode}");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("language", req.language);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPublicAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// AchievementsListRequest — Lists achievements
// GET /achievement/v1/admin/namespaces/{namespace}/achievements
struct AchievementsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> global;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> tags;
};

// AchievementsCreateRequest — Creates a new achievement
// POST /achievement/v1/admin/namespaces/{namespace}/achievements
struct AchievementsCreateRequest {
    // Required fields
    models::ModelsAchievementRequest body;

    explicit AchievementsCreateRequest(models::ModelsAchievementRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsExportRequest — Exports achievement configuration
// GET /achievement/v1/admin/namespaces/{namespace}/achievements/export
struct AchievementsExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> tags;
};

// AchievementsImportRequest — Imports achievement configuration
// POST /achievement/v1/admin/namespaces/{namespace}/achievements/import
struct AchievementsImportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
    std::optional<std::string> strategy;
};

// AchievementsGetRequest — Retrieves an achievement
// GET /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
struct AchievementsGetRequest {
    // Required fields
    std::string achievement_code;

    explicit AchievementsGetRequest(std::string const& achievement_code)
        : achievement_code(achievement_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsUpdateRequest — Updates an achievement
// PUT /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
struct AchievementsUpdateRequest {
    // Required fields
    std::string achievement_code;
    models::ModelsAchievementUpdateRequest body;

    explicit AchievementsUpdateRequest(std::string const& achievement_code, models::ModelsAchievementUpdateRequest const& body)
        : achievement_code(achievement_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsDeleteRequest — Deletes an achievement
// DELETE /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
struct AchievementsDeleteRequest {
    // Required fields
    std::string achievement_code;

    explicit AchievementsDeleteRequest(std::string const& achievement_code)
        : achievement_code(achievement_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsReorderRequest — Updates achievement list order
// PATCH /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
struct AchievementsReorderRequest {
    // Required fields
    std::string achievement_code;
    models::ModelsAchievementOrderUpdateRequest body;

    explicit AchievementsReorderRequest(std::string const& achievement_code, models::ModelsAchievementOrderUpdateRequest const& body)
        : achievement_code(achievement_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AchievementsResource handles admin-scoped achievements operations.
class AchievementsResource {
public:
    explicit AchievementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AchievementsResource(AchievementsResource const&) = delete;
    AchievementsResource(AchievementsResource&&) = default;
    auto operator=(AchievementsResource const&) -> AchievementsResource& = delete;
    auto operator=(AchievementsResource&&) -> AchievementsResource& = default;
    ~AchievementsResource() = default;

    /// list — Lists achievements
    ///
    /// Lists achievements in the namespace. Supports offset-based pagination with the `limit` and `offset` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `global`: Filter by global achievement flag
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort field and direction. Default: `listOrder:asc`. Valid values: `listOrder`, `listOrder:asc`, `listOrder:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`.
    /// - `tags`: Tags used to filter achievements.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/achievements
    [[nodiscard]] auto list(
        AchievementsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.global.has_value())
                builder = builder.with_query_param("global", req.global.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new achievement
    ///
    /// Creates an achievement in the namespace. The request defines the achievement code, localized name and description, progression settings, icons, and related metadata.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /achievement/v1/admin/namespaces/{namespace}/achievements
    [[nodiscard]] auto create(
        AchievementsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports achievement configuration
    ///
    /// Exports achievement configuration for the namespace as a JSON file. The response includes a `content-disposition` header with the filename `achievement_<namespace>_config.json`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `tags`: Tags used to filter exported achievements.
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/achievements/export
    [[nodiscard]] auto export_(
        AchievementsExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/export");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports achievement configuration
    ///
    /// Imports achievement configuration from a file and merges it with existing achievements in the namespace. Use `leaveOut` to keep existing achievements with matching keys, or `replace` to overwrite them with the imported configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: Achievement configuration file to import.
    /// - `strategy`: Strategy for import
    ///
    /// POST /achievement/v1/admin/namespaces/{namespace}/achievements/import
    [[nodiscard]] auto import(
        AchievementsImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ServiceImportConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ServiceImportConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            if (req.strategy.has_value())
                builder = builder.with_form_param("strategy", req.strategy.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ServiceImportConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an achievement
    ///
    /// Retrieves an achievement from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
    [[nodiscard]] auto get(
        AchievementsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates an achievement
    ///
    /// Updates an existing achievement in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
    [[nodiscard]] auto update(
        AchievementsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAchievementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAchievementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an achievement
    ///
    /// Deletes an achievement from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
    [[nodiscard]] auto delete_(
        AchievementsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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

    /// reorder — Updates achievement list order
    ///
    /// Updates the list order for an achievement in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ACHIEVEMENT [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `achievementCode`: Achievement code to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}
    [[nodiscard]] auto reorder(
        AchievementsReorderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/achievement/v1/admin/namespaces/{namespace}/achievements/{achievementCode}");
            builder = builder.with_path_param("achievementCode", req.achievement_code);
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

} // namespace admin

} // namespace accelbyte::achievement

#endif // !ACCELBYTE_ACHIEVEMENT_ACHIEVEMENTS_RESOURCE_H_