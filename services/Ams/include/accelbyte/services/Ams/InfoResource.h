// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_INFO_RESOURCE_H_
#define ACCELBYTE_AMS_INFO_RESOURCE_H_

#include "models/AmsModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ams {

// InfoGetUploadUrlRequest — Retrieves an upload URL for an image
// GET /ams/v1/upload-url
struct InfoGetUploadUrlRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InfoResource handles public-scoped info operations.
class InfoResource {
public:
    explicit InfoResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InfoResource(InfoResource const&) = delete;
    InfoResource(InfoResource&&) = default;
    auto operator=(InfoResource const&) -> InfoResource& = delete;
    auto operator=(InfoResource&&) -> InfoResource& = default;
    ~InfoResource() = default;

    /// get_upload_url — Retrieves an upload URL for an image
    ///
    /// Returns a temporary URL that clients can use to upload an image.
    ///
    /// GET /ams/v1/upload-url
    [[nodiscard]] auto get_upload_url(
        InfoGetUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/upload-url");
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

// InfoListRegionsRequest — Retrieves available AMS regions
// GET /ams/v1/admin/namespaces/{namespace}/regions
struct InfoListRegionsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InfoListSupportedInstancesRequest — Retrieves available instance types for the current account
// GET /ams/v1/admin/namespaces/{namespace}/supported-instances
struct InfoListSupportedInstancesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InfoResource handles admin-scoped info operations.
class InfoResource {
public:
    explicit InfoResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InfoResource(InfoResource const&) = delete;
    InfoResource(InfoResource&&) = default;
    auto operator=(InfoResource const&) -> InfoResource& = delete;
    auto operator=(InfoResource&&) -> InfoResource& = default;
    ~InfoResource() = default;

    /// list_regions — Retrieves available AMS regions
    ///
    /// Retrieves the AMS regions available to the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/regions
    [[nodiscard]] auto list_regions(
        InfoListRegionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAMSRegionsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAMSRegionsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/regions");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAMSRegionsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_supported_instances — Retrieves available instance types for the current account
    ///
    /// Retrieves the supported instance types for the current account in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/supported-instances
    [[nodiscard]] auto list_supported_instances(
        InfoListSupportedInstancesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiInstanceTypesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiInstanceTypesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/supported-instances");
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
                return nlohmann::json::parse(resp.body).get<models::ApiInstanceTypesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_INFO_RESOURCE_H_