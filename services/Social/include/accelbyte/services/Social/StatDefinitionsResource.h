// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_STAT_DEFINITIONS_RESOURCE_H_
#define ACCELBYTE_SOCIAL_STAT_DEFINITIONS_RESOURCE_H_

#include "models/SocialModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::social {

// StatDefinitionsCreateRequest — Creates a stat
// POST /social/v1/public/namespaces/{namespace}/stats
struct StatDefinitionsCreateRequest {
    // Required fields
    models::StatCreate body;

    explicit StatDefinitionsCreateRequest(models::StatCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsResource handles public-scoped stat-definitions operations.
class StatDefinitionsResource {
public:
    explicit StatDefinitionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StatDefinitionsResource(StatDefinitionsResource const&) = delete;
    StatDefinitionsResource(StatDefinitionsResource&&) = default;
    auto operator=(StatDefinitionsResource const&) -> StatDefinitionsResource& = delete;
    auto operator=(StatDefinitionsResource&&) -> StatDefinitionsResource& = default;
    ~StatDefinitionsResource() = default;

    /// create — Creates a stat
    ///
    /// Creates a stat template in the specified namespace. The lower bound defaults to 0 and the upper bound to the float ceiling. The `globalAggregationMethod` field has no effect when `setAsGlobal` is false.
    ///
    /// Required permission: NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/public/namespaces/{namespace}/stats
    [[nodiscard]] auto create(
        StatDefinitionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/stats");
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
                return nlohmann::json::parse(resp.body).get<models::StatInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// StatDefinitionsListRequest — Lists stats
// GET /social/v1/admin/namespaces/{namespace}/stats
struct StatDefinitionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> cycle_ids;
    std::optional<bool> is_global;
    std::optional<bool> is_public;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// StatDefinitionsCreateRequest — Creates a stat
// POST /social/v1/admin/namespaces/{namespace}/stats
struct StatDefinitionsCreateRequest {
    // Required fields
    models::StatCreate body;

    explicit StatDefinitionsCreateRequest(models::StatCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsExportRequest — Exports all stat configurations
// GET /social/v1/admin/namespaces/{namespace}/stats/export
struct StatDefinitionsExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsImportRequest — Imports stat configurations
// POST /social/v1/admin/namespaces/{namespace}/stats/import
struct StatDefinitionsImportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> replace_existing;
    std::optional<accelbyte::FilePart> file;
};

// StatDefinitionsSearchRequest — Searches stats by keyword
// GET /social/v1/admin/namespaces/{namespace}/stats/search
struct StatDefinitionsSearchRequest {
    // Required fields
    std::string keyword;

    explicit StatDefinitionsSearchRequest(std::string const& keyword)
        : keyword(keyword) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_global;
    std::optional<bool> is_public;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// StatDefinitionsGetRequest — Retrieves a stat by stat code
// GET /social/v1/admin/namespaces/{namespace}/stats/{statCode}
struct StatDefinitionsGetRequest {
    // Required fields
    std::string stat_code;

    explicit StatDefinitionsGetRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsDeleteRequest — Deletes stat
// DELETE /social/v1/admin/namespaces/{namespace}/stats/{statCode}
struct StatDefinitionsDeleteRequest {
    // Required fields
    std::string stat_code;

    explicit StatDefinitionsDeleteRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsUpdateRequest — Updates a stat
// PATCH /social/v1/admin/namespaces/{namespace}/stats/{statCode}
struct StatDefinitionsUpdateRequest {
    // Required fields
    std::string stat_code;
    models::StatUpdate body;

    explicit StatDefinitionsUpdateRequest(std::string const& stat_code, models::StatUpdate const& body)
        : stat_code(stat_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsDeleteTiedRequest — Deletes tied stat
// DELETE /social/v1/admin/namespaces/{namespace}/stats/{statCode}/tied
struct StatDefinitionsDeleteTiedRequest {
    // Required fields
    std::string stat_code;

    explicit StatDefinitionsDeleteTiedRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatDefinitionsResource handles admin-scoped stat-definitions operations.
class StatDefinitionsResource {
public:
    explicit StatDefinitionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StatDefinitionsResource(StatDefinitionsResource const&) = delete;
    StatDefinitionsResource(StatDefinitionsResource&&) = default;
    auto operator=(StatDefinitionsResource const&) -> StatDefinitionsResource& = delete;
    auto operator=(StatDefinitionsResource&&) -> StatDefinitionsResource& = default;
    ~StatDefinitionsResource() = default;

    /// list — Lists stats
    ///
    /// Lists stats by pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `cycleIds`: Comma separated cycleId
    /// - `isGlobal`: Flag to filter global statcode
    /// - `isPublic`: Flag to filter public/private statcode
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/stats
    [[nodiscard]] auto list(
        StatDefinitionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.cycle_ids.has_value())
                builder = builder.with_query_param("cycleIds", req.cycle_ids.value());
            if (req.is_global.has_value())
                builder = builder.with_query_param("isGlobal", req.is_global.value() ? "true" : "false");
            if (req.is_public.has_value())
                builder = builder.with_query_param("isPublic", req.is_public.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::StatPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a stat
    ///
    /// Creates a stat configuration. The lower bound defaults to 0 and the upper bound to the float64 ceiling. The `globalAggregationMethod` field has no effect when `setAsGlobal` is false.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/stats
    [[nodiscard]] auto create(
        StatDefinitionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats");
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
                return nlohmann::json::parse(resp.body).get<models::StatInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports all stat configurations
    ///
    /// Exports all stat configurations for the namespace to a file. The operation supports only JSON format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/stats/export
    [[nodiscard]] auto export_(
        StatDefinitionsExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/export");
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports stat configurations
    ///
    /// Imports stat configurations for the namespace from a file. The operation supports only JSON format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `replaceExisting`: Whether to replace existing stats with the same code. Defaults to false.
    /// - `file`: JSON file containing stat configurations to import.
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/stats/import
    [[nodiscard]] auto import(
        StatDefinitionsImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatImportInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatImportInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.replace_existing.has_value())
                builder = builder.with_query_param("replaceExisting", req.replace_existing.value() ? "true" : "false");
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatImportInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search — Searches stats by keyword
    ///
    /// Searches stats by keyword, returning paginated results. Use `limit` and `offset` to navigate pages.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isGlobal`: Flag to filter global statcode
    /// - `isPublic`: Flag to filter public/private statecode
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `keyword`: The keyword to search for in stat codes and names.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/stats/search
    [[nodiscard]] auto search(
        StatDefinitionsSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/search");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("keyword", req.keyword);
            if (req.is_global.has_value())
                builder = builder.with_query_param("isGlobal", req.is_global.value() ? "true" : "false");
            if (req.is_public.has_value())
                builder = builder.with_query_param("isPublic", req.is_public.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::StatPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a stat by stat code
    ///
    /// Retrieves a stat configuration by its stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The unique code identifying the stat.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/stats/{statCode}
    [[nodiscard]] auto get(
        StatDefinitionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/{statCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes stat
    ///
    /// Deletes the stat configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat to delete.
    ///
    /// DELETE /social/v1/admin/namespaces/{namespace}/stats/{statCode}
    [[nodiscard]] auto delete_(
        StatDefinitionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/{statCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

    /// update — Updates a stat
    ///
    /// Updates a stat configuration. Updating a TIED stat affects existing user data; changes take effect in the next evaluation. The `globalAggregationMethod` field has no effect when the stat is not set as global.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat to update.
    ///
    /// PATCH /social/v1/admin/namespaces/{namespace}/stats/{statCode}
    [[nodiscard]] auto update(
        StatDefinitionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/{statCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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
                return nlohmann::json::parse(resp.body).get<models::StatInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_tied — Deletes tied stat
    ///
    /// Deletes stat template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the tied stat to delete.
    ///
    /// DELETE /social/v1/admin/namespaces/{namespace}/stats/{statCode}/tied
    [[nodiscard]] auto delete_tied(
        StatDefinitionsDeleteTiedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/{statCode}/tied");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

} // namespace admin

} // namespace accelbyte::social

#endif // !ACCELBYTE_SOCIAL_STAT_DEFINITIONS_RESOURCE_H_