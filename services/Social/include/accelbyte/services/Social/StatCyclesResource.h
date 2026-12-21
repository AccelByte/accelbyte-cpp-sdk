// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_STAT_CYCLES_RESOURCE_H_
#define ACCELBYTE_SOCIAL_STAT_CYCLES_RESOURCE_H_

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

// StatCyclesListRequest — Lists stat cycles
// GET /social/v1/public/namespaces/{namespace}/statCycles
struct StatCyclesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> cycle_type;
    std::optional<int32_t> limit;
    std::optional<std::string> name;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// StatCyclesBulkGetRequest — Retrieves stat cycles in bulk
// POST /social/v1/public/namespaces/{namespace}/statCycles/bulk
struct StatCyclesBulkGetRequest {
    // Required fields
    models::BulkStatCycleRequest body;

    explicit StatCyclesBulkGetRequest(models::BulkStatCycleRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesGetRequest — Retrieves a stat cycle
// GET /social/v1/public/namespaces/{namespace}/statCycles/{cycleId}
struct StatCyclesGetRequest {
    // Required fields
    std::string cycle_id;

    explicit StatCyclesGetRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesResource handles public-scoped stat-cycles operations.
class StatCyclesResource {
public:
    explicit StatCyclesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StatCyclesResource(StatCyclesResource const&) = delete;
    StatCyclesResource(StatCyclesResource&&) = default;
    auto operator=(StatCyclesResource const&) -> StatCyclesResource& = delete;
    auto operator=(StatCyclesResource&&) -> StatCyclesResource& = default;
    ~StatCyclesResource() = default;

    /// list — Lists stat cycles
    ///
    /// Lists stat cycles by pagination.
    ///
    /// Required permission: NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `cycleType`: Filters results by cycle type.
    /// - `limit`: Number of results to return
    /// - `name`: Filters results by the stat cycle name.
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `start`, `start:asc`, `start:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `status`: Filters results by cycle status.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/statCycles
    [[nodiscard]] auto list(
        StatCyclesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCyclePagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCyclePagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statCycles");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.cycle_type.has_value())
                builder = builder.with_query_param("cycleType", req.cycle_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatCyclePagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves stat cycles in bulk
    ///
    /// Retrieves stat cycles by their IDs.
    ///
    /// Required permission: NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/public/namespaces/{namespace}/statCycles/bulk
    [[nodiscard]] auto bulk_get(
        StatCyclesBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkStatCycleResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkStatCycleResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statCycles/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::BulkStatCycleResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a stat cycle
    ///
    /// Retrieves a stat cycle by its ID.
    ///
    /// Required permission: NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    ///
    /// GET /social/v1/public/namespaces/{namespace}/statCycles/{cycleId}
    [[nodiscard]] auto get(
        StatCyclesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCycleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCycleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statCycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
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
                return nlohmann::json::parse(resp.body).get<models::StatCycleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// StatCyclesListRequest — Lists stat cycles
// GET /social/v1/admin/namespaces/{namespace}/statCycles
struct StatCyclesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> cycle_type;
    std::optional<int32_t> limit;
    std::optional<std::string> name;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> status;
};

// StatCyclesCreateRequest — Creates a stat cycle
// POST /social/v1/admin/namespaces/{namespace}/statCycles
struct StatCyclesCreateRequest {
    // Required fields
    models::StatCycleCreate body;

    explicit StatCyclesCreateRequest(models::StatCycleCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesBulkGetRequest — Retrieves stat cycles in bulk
// POST /social/v1/admin/namespaces/{namespace}/statCycles/bulk
struct StatCyclesBulkGetRequest {
    // Required fields
    models::BulkStatCycleRequest body;

    explicit StatCyclesBulkGetRequest(models::BulkStatCycleRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesExportRequest — Exports all stat cycle configurations
// GET /social/v1/admin/namespaces/{namespace}/statCycles/export
struct StatCyclesExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesImportRequest — Imports stat cycle configurations
// POST /social/v1/admin/namespaces/{namespace}/statCycles/import
struct StatCyclesImportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> replace_existing;
    std::optional<accelbyte::FilePart> file;
};

// StatCyclesGetRequest — Retrieves a stat cycle
// GET /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
struct StatCyclesGetRequest {
    // Required fields
    std::string cycle_id;

    explicit StatCyclesGetRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesUpdateRequest — Updates a stat cycle
// PUT /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
struct StatCyclesUpdateRequest {
    // Required fields
    std::string cycle_id;
    models::StatCycleUpdate body;

    explicit StatCyclesUpdateRequest(std::string const& cycle_id, models::StatCycleUpdate const& body)
        : cycle_id(cycle_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesDeleteRequest — Deletes stat cycle
// DELETE /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
struct StatCyclesDeleteRequest {
    // Required fields
    std::string cycle_id;

    explicit StatCyclesDeleteRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesResetRequest — Reset stat cycle
// POST /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/reset
struct StatCyclesResetRequest {
    // Required fields
    std::string cycle_id;

    explicit StatCyclesResetRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesBulkAddRequest — Adds a stat cycle to stats in bulk
// POST /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stats/add/bulk
struct StatCyclesBulkAddRequest {
    // Required fields
    std::string cycle_id;
    models::BulkCycleStatsAdd body;

    explicit StatCyclesBulkAddRequest(std::string const& cycle_id, models::BulkCycleStatsAdd const& body)
        : cycle_id(cycle_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesStopRequest — Stops a stat cycle
// PUT /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stop
struct StatCyclesStopRequest {
    // Required fields
    std::string cycle_id;

    explicit StatCyclesStopRequest(std::string const& cycle_id)
        : cycle_id(cycle_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StatCyclesResource handles admin-scoped stat-cycles operations.
class StatCyclesResource {
public:
    explicit StatCyclesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StatCyclesResource(StatCyclesResource const&) = delete;
    StatCyclesResource(StatCyclesResource&&) = default;
    auto operator=(StatCyclesResource const&) -> StatCyclesResource& = delete;
    auto operator=(StatCyclesResource&&) -> StatCyclesResource& = default;
    ~StatCyclesResource() = default;

    /// list — Lists stat cycles
    ///
    /// Lists stat cycles by pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `cycleType`: Filters results by cycle type.
    /// - `limit`: Number of results to return
    /// - `name`: Filters results by the stat cycle name.
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `start`, `start:asc`, `start:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas, e.g. `start:asc,createdAt:desc`. Defaults to unsorted.
    /// - `status`: Filters results by cycle status.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/statCycles
    [[nodiscard]] auto list(
        StatCyclesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCyclePagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCyclePagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.cycle_type.has_value())
                builder = builder.with_query_param("cycleType", req.cycle_type.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatCyclePagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a stat cycle
    ///
    /// Creates a stat cycle. The `id` field accepts alphanumeric characters up to 32 characters; if omitted, the system generates one automatically. The `name` field must not exceed 128 characters. The `resetTime` field must be in HH:mm 24-hour format. The `resetDay` field follows ISO-8601 day numbering (1=Monday, 7=Sunday); `WEEKLY` cycles require it. The `resetDate` field (1–31) is mandatory for `MONTHLY` and `ANNUALLY` cycles. The `resetMonth` field (1–12) is mandatory for `ANNUALLY` cycles. The `seasonPeriod` field specifies the period in days (at least 1); `SEASONAL` cycles require it. The `start` and `end` fields must be RFC 3339 timestamps; `start` must be present.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/statCycles
    [[nodiscard]] auto create(
        StatCyclesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCycleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCycleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles");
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
                return nlohmann::json::parse(resp.body).get<models::StatCycleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves stat cycles in bulk
    ///
    /// Retrieves stat cycles by their IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/statCycles/bulk
    [[nodiscard]] auto bulk_get(
        StatCyclesBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkStatCycleResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkStatCycleResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::BulkStatCycleResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports all stat cycle configurations
    ///
    /// Exports all stat cycle configurations for the namespace to a file. The operation supports only JSON format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/statCycles/export
    [[nodiscard]] auto export_(
        StatCyclesExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/export");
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

    /// import — Imports stat cycle configurations
    ///
    /// Imports stat cycle configurations for the namespace from a file. The operation supports only JSON format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `replaceExisting`: Whether to replace existing stat cycles with the same ID. Defaults to false.
    /// - `file`: JSON file containing stat cycle configurations to import.
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/statCycles/import
    [[nodiscard]] auto import(
        StatCyclesImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatImportInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatImportInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/import");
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

    /// get — Retrieves a stat cycle
    ///
    /// Retrieves a stat cycle by its ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [READ]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
    [[nodiscard]] auto get(
        StatCyclesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCycleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCycleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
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
                return nlohmann::json::parse(resp.body).get<models::StatCycleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a stat cycle
    ///
    /// Updates the configuration of an existing stat cycle.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
    [[nodiscard]] auto update(
        StatCyclesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCycleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCycleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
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
                return nlohmann::json::parse(resp.body).get<models::StatCycleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes stat cycle
    ///
    /// Deletes the stat cycle.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}
    [[nodiscard]] auto delete_(
        StatCyclesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}");
            builder = builder.with_path_param("cycleId", req.cycle_id);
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

    /// reset — Reset stat cycle
    ///
    /// Reset stat cycle.<br>Other detail info:<ul><li>This endpoint will reset the cycle immediately</li></ul>
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: cycle id
    /// - `namespace`: namespace
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/reset
    [[nodiscard]] auto reset(
        StatCyclesResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/reset");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// bulk_add — Adds a stat cycle to stats in bulk
    ///
    /// Adds a stat cycle to stats in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle.
    /// - `namespace`: Game namespace
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stats/add/bulk
    [[nodiscard]] auto bulk_add(
        StatCyclesBulkAddRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatCycleOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatCycleOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stats/add/bulk");
            builder = builder.with_path_param("cycleId", req.cycle_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatCycleOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// stop — Stops a stat cycle
    ///
    /// Stops the stat cycle, transitioning it to a stopped state.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STAT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `cycleId`: The unique identifier of the stat cycle to stop.
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stop
    [[nodiscard]] auto stop(
        StatCyclesStopRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatCycleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatCycleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statCycles/{cycleId}/stop");
            builder = builder.with_path_param("cycleId", req.cycle_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatCycleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::social

#endif // !ACCELBYTE_SOCIAL_STAT_CYCLES_RESOURCE_H_