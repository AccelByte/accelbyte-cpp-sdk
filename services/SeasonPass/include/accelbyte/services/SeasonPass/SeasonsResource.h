// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SEASON_PASS_SEASONS_RESOURCE_H_
#define ACCELBYTE_SEASON_PASS_SEASONS_RESOURCE_H_

#include "models/SeasonPassModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::season_pass {

// SeasonsGetCurrentRequest — Retrieves the current published season
// GET /seasonpass/public/namespaces/{namespace}/seasons/current
struct SeasonsGetCurrentRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language;
};

// SeasonsResource handles public-scoped seasons operations.
class SeasonsResource {
public:
    explicit SeasonsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SeasonsResource(SeasonsResource const&) = delete;
    SeasonsResource(SeasonsResource&&) = default;
    auto operator=(SeasonsResource const&) -> SeasonsResource& = delete;
    auto operator=(SeasonsResource&&) -> SeasonsResource& = default;
    ~SeasonsResource() = default;

    /// get_current — Retrieves the current published season
    ///
    /// Retrieves the current published season for the namespace, with fields localized to the requested language.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `language`: BCP 47 language tag for localizing season content. Defaults to the season's default language.
    ///
    /// GET /seasonpass/public/namespaces/{namespace}/seasons/current
    [[nodiscard]] auto get_current(
        SeasonsGetCurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LocalizedSeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LocalizedSeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/public/namespaces/{namespace}/seasons/current");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::LocalizedSeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// SeasonsExportRequest — Exports season service data
// GET /seasonpass/admin/namespace/{namespace}/export
struct SeasonsExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsListRequest — Lists seasons in the namespace
// GET /seasonpass/admin/namespaces/{namespace}/seasons
struct SeasonsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::vector<std::string>> status;
};

// SeasonsCreateRequest — Creates a season in the namespace
// POST /seasonpass/admin/namespaces/{namespace}/seasons
struct SeasonsCreateRequest {
    // Required fields
    models::SeasonCreate body;

    explicit SeasonsCreateRequest(models::SeasonCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsGetCurrentRequest — Retrieves the current published season summary
// GET /seasonpass/admin/namespaces/{namespace}/seasons/current
struct SeasonsGetCurrentRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsGetRequest — Retrieves a season by ID
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
struct SeasonsGetRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsGetRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsDeleteRequest — Deletes a season permanently
// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
struct SeasonsDeleteRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsDeleteRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsUpdateRequest — Updates a season
// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
struct SeasonsUpdateRequest {
    // Required fields
    std::string season_id;
    models::SeasonUpdate body;

    explicit SeasonsUpdateRequest(std::string const& season_id, models::SeasonUpdate const& body)
        : season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsCloneRequest — Clones a season
// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/clone
struct SeasonsCloneRequest {
    // Required fields
    std::string season_id;
    models::SeasonCloneRequest body;

    explicit SeasonsCloneRequest(std::string const& season_id, models::SeasonCloneRequest const& body)
        : season_id(season_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsGetFullRequest — Retrieves the full content of a season
// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/full
struct SeasonsGetFullRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsGetFullRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsPublishRequest — Publishes a season
// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/publish
struct SeasonsPublishRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsPublishRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsRetireRequest — Retires a published season
// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/retire
struct SeasonsRetireRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsRetireRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force;
};

// SeasonsUnpublishRequest — Unpublishes a season
// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/unpublish
struct SeasonsUnpublishRequest {
    // Required fields
    std::string season_id;

    explicit SeasonsUnpublishRequest(std::string const& season_id)
        : season_id(season_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force;
};

// SeasonsCheckPurchaseableRequest — Checks if a pass or tier is purchasable
// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/purchasable
struct SeasonsCheckPurchaseableRequest {
    // Required fields
    std::string user_id;
    models::UserPurchasable body;

    explicit SeasonsCheckPurchaseableRequest(std::string const& user_id, models::UserPurchasable const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SeasonsResource handles admin-scoped seasons operations.
class SeasonsResource {
public:
    explicit SeasonsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SeasonsResource(SeasonsResource const&) = delete;
    SeasonsResource(SeasonsResource&&) = default;
    auto operator=(SeasonsResource const&) -> SeasonsResource& = delete;
    auto operator=(SeasonsResource&&) -> SeasonsResource& = default;
    ~SeasonsResource() = default;

    /// export — Exports season service data
    ///
    /// Exports all season service data files in CSV format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /seasonpass/admin/namespace/{namespace}/export
    [[nodiscard]] auto export_(
        SeasonsExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespace/{namespace}/export");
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

    /// list — Lists seasons in the namespace
    ///
    /// Lists seasons in the namespace. Excludes publisher namespaces. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Filters seasons by status. Valid values: DRAFT, PUBLISHED, RETIRED.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons
    [[nodiscard]] auto list(
        SeasonsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ListSeasonInfoPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ListSeasonInfoPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.status.has_value()) {
                std::string joined;
                for (auto const& v : req.status.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("status", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ListSeasonInfoPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a season in the namespace
    ///
    /// Creates a season. Requires a non-publisher namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons
    [[nodiscard]] auto create(
        SeasonsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons");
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
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_current — Retrieves the current published season summary
    ///
    /// Retrieves the current published season summary, including the previous season summary if one exists. Excludes publisher namespaces. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/current
    [[nodiscard]] auto get_current(
        SeasonsGetCurrentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/current");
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
                return nlohmann::json::parse(resp.body).get<models::SeasonSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a season by ID
    ///
    /// Retrieves a season by ID. Excludes publisher namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to retrieve.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
    [[nodiscard]] auto get(
        SeasonsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a season permanently
    ///
    /// Permanently deletes a season. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to delete.
    ///
    /// DELETE /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
    [[nodiscard]] auto delete_(
        SeasonsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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

    /// update — Updates a season
    ///
    /// Updates a season. Requires the season to be in DRAFT status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to update.
    ///
    /// PATCH /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}
    [[nodiscard]] auto update(
        SeasonsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// clone — Clones a season
    ///
    /// Creates a copy of an existing season with a new time range.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to clone.
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/clone
    [[nodiscard]] auto clone(
        SeasonsCloneRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/clone");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_full — Retrieves the full content of a season
    ///
    /// Retrieves the full content of a season including passes, rewards, and tiers. Excludes publisher namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to retrieve.
    ///
    /// GET /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/full
    [[nodiscard]] auto get_full(
        SeasonsGetFullRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullSeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullSeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/full");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullSeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// publish — Publishes a season
    ///
    /// Publishes a draft season. Each namespace may have at most one published season at a time.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to publish.
    ///
    /// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/publish
    [[nodiscard]] auto publish(
        SeasonsPublishRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/publish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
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
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// retire — Retires a published season
    ///
    /// Retires a published season. Fails if the season end date has not passed, unless force is true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to retire.
    /// - `force`: When true, retires the season even if it has not ended. Defaults to false.
    ///
    /// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/retire
    [[nodiscard]] auto retire(
        SeasonsRetireRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/retire");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unpublish — Unpublishes a season
    ///
    /// Unpublishes a published season. Fails if the season has already started, unless force is true.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SEASONPASS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `seasonId`: Unique identifier of the season to unpublish.
    /// - `force`: When true, unpublishes the season even if it has already started. Defaults to false.
    ///
    /// PUT /seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/unpublish
    [[nodiscard]] auto unpublish(
        SeasonsUnpublishRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SeasonInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SeasonInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/seasons/{seasonId}/unpublish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("seasonId", req.season_id);
            builder = builder.with_bearer_token();
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SeasonInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_purchaseable — Checks if a pass or tier is purchasable
    ///
    /// Checks whether the specified pass or tier is purchasable for the user in the current season.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SEASONPASS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/purchasable
    [[nodiscard]] auto check_purchaseable(
        SeasonsCheckPurchaseableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/seasonpass/admin/namespaces/{namespace}/users/{userId}/seasons/current/purchasable");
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

} // namespace accelbyte::season_pass

#endif // !ACCELBYTE_SEASON_PASS_SEASONS_RESOURCE_H_