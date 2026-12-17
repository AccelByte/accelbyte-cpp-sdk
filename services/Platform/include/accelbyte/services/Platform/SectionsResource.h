// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_SECTIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_SECTIONS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// SectionsListActiveRequest — Lists active section contents
// GET /platform/public/namespaces/{namespace}/users/{userId}/sections
struct SectionsListActiveRequest {
    // Required fields
    std::string user_id;

    explicit SectionsListActiveRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> auto_calc_estimated_price;
    std::optional<std::string> language;
    std::optional<std::string> region;
    std::optional<std::string> store_id;
    std::optional<std::string> view_id;
};

// SectionsResource handles public-scoped sections operations.
class SectionsResource {
public:
    explicit SectionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SectionsResource(SectionsResource const&) = delete;
    SectionsResource(SectionsResource&&) = default;
    auto operator=(SectionsResource const&) -> SectionsResource& = delete;
    auto operator=(SectionsResource&&) -> SectionsResource& = default;
    ~SectionsResource() = default;

    /// list_active — Lists active section contents
    ///
    /// Lists active section contents for a user. Users with PREVIEW permission can view draft sections.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `autoCalcEstimatedPrice`: Whether to include estimated prices for items in the sections.
    /// - `language`: Language code for localized content.
    /// - `region`: Region code for regional pricing.
    /// - `storeId`: Store to retrieve sections from; defaults to the published store.
    /// - `viewId`: View ID to filter sections by.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/sections
    [[nodiscard]] auto list_active(
        SectionsListActiveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::SectionInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::SectionInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/sections");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.auto_calc_estimated_price.has_value())
                builder = builder.with_query_param("autoCalcEstimatedPrice", req.auto_calc_estimated_price.value() ? "true" : "false");
            if (req.language.has_value())
                builder = builder.with_query_param("language", req.language.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            if (req.view_id.has_value())
                builder = builder.with_query_param("viewId", req.view_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::SectionInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// SectionsListRequest — Lists sections in a namespace
// GET /platform/admin/namespaces/{namespace}/sections
struct SectionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> start;
    std::optional<std::string> store_id;
    std::optional<std::string> view_id;
};

// SectionsCreateRequest — Creates a section
// POST /platform/admin/namespaces/{namespace}/sections
struct SectionsCreateRequest {
    // Required fields
    std::string store_id;
    models::SectionCreate body;

    explicit SectionsCreateRequest(std::string const& store_id, models::SectionCreate const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SectionsDeleteExpiredRequest — Purges expired sections from a store
// DELETE /platform/admin/namespaces/{namespace}/sections/purge/expired
struct SectionsDeleteExpiredRequest {
    // Required fields
    std::string store_id;

    explicit SectionsDeleteExpiredRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SectionsGetRequest — Retrieves a section by identifier
// GET /platform/admin/namespaces/{namespace}/sections/{sectionId}
struct SectionsGetRequest {
    // Required fields
    std::string section_id;

    explicit SectionsGetRequest(std::string const& section_id)
        : section_id(section_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
};

// SectionsUpdateRequest — Updates a section
// PUT /platform/admin/namespaces/{namespace}/sections/{sectionId}
struct SectionsUpdateRequest {
    // Required fields
    std::string section_id;
    std::string store_id;
    models::SectionUpdate body;

    explicit SectionsUpdateRequest(std::string const& section_id, std::string const& store_id, models::SectionUpdate const& body)
        : section_id(section_id), store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SectionsDeleteRequest — Deletes a section permanently
// DELETE /platform/admin/namespaces/{namespace}/sections/{sectionId}
struct SectionsDeleteRequest {
    // Required fields
    std::string section_id;
    std::string store_id;

    explicit SectionsDeleteRequest(std::string const& section_id, std::string const& store_id)
        : section_id(section_id), store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SectionsResource handles admin-scoped sections operations.
class SectionsResource {
public:
    explicit SectionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SectionsResource(SectionsResource const&) = delete;
    SectionsResource(SectionsResource&&) = default;
    auto operator=(SectionsResource const&) -> SectionsResource& = delete;
    auto operator=(SectionsResource&&) -> SectionsResource& = default;
    ~SectionsResource() = default;

    /// list — Lists sections in a namespace
    ///
    /// Lists sections in the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `end`: Section active range time end, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `start`: Section active range time start , using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `storeId`: Store identifier to query. Defaults to the published store.
    /// - `viewId`: View identifier to filter sections by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/sections
    [[nodiscard]] auto list(
        SectionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SectionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SectionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end.has_value())
                builder = builder.with_query_param("end", req.end.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start.has_value())
                builder = builder.with_query_param("start", req.start.value());
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            if (req.view_id.has_value())
                builder = builder.with_query_param("viewId", req.view_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SectionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a section
    ///
    /// Creates a section in the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store to create the section in. Defaults to the published store.
    ///
    /// POST /platform/admin/namespaces/{namespace}/sections
    [[nodiscard]] auto create(
        SectionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullSectionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullSectionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullSectionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_expired — Purges expired sections from a store
    ///
    /// Purges all expired sections from the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to purge expired sections from.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/sections/purge/expired
    [[nodiscard]] auto delete_expired(
        SectionsDeleteExpiredRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections/purge/expired");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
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

    /// get — Retrieves a section by identifier
    ///
    /// Retrieves a section from the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sectionId`: Section identifier to retrieve.
    /// - `storeId`: Store identifier to query. Defaults to the published store.
    ///
    /// GET /platform/admin/namespaces/{namespace}/sections/{sectionId}
    [[nodiscard]] auto get(
        SectionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullSectionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullSectionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections/{sectionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sectionId", req.section_id);
            builder = builder.with_bearer_token();
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullSectionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a section
    ///
    /// Updates a section in the specified store. Extension and localization keys cannot use '.' in their name or '$' as a prefix.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sectionId`: Section identifier to update.
    /// - `storeId`: Store identifier where the section resides.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/sections/{sectionId}
    [[nodiscard]] auto update(
        SectionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FullSectionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FullSectionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections/{sectionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sectionId", req.section_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FullSectionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a section permanently
    ///
    /// Deletes the specified section permanently.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sectionId`: Section identifier to delete.
    /// - `storeId`: Store identifier where the section resides.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/sections/{sectionId}
    [[nodiscard]] auto delete_(
        SectionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/sections/{sectionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sectionId", req.section_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("storeId", req.store_id);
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

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_SECTIONS_RESOURCE_H_