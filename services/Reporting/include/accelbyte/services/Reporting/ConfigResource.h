// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_CONFIG_RESOURCE_H_
#define ACCELBYTE_REPORTING_CONFIG_RESOURCE_H_

#include "models/ReportingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::reporting {

namespace admin {

// ConfigGetRequest — Retrieves the reporting configuration for a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/configurations
struct ConfigGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
};

// ConfigUpsertRequest — Creates or updates the reporting configuration for a namespace
// POST /reporting/v1/admin/namespaces/{namespace}/configurations
struct ConfigUpsertRequest {
    // Required fields
    models::RestapiReportingLimit body;

    explicit ConfigUpsertRequest(models::RestapiReportingLimit const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles admin-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// get — Retrieves the reporting configuration for a namespace
    ///
    /// Retrieves the reporting rate-limit configuration for the namespace. Time intervals use nanoseconds. Without a configuration, the response returns service default values.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REPORTINGCONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `category`: Configuration category flag. 			set this to 'all' to retrieve all category configurations 			set this to 'extension' to retrieve [EXTENSION] category configurations 			leave it blank to retrieve core categories [UGC,USER,CHAT] configurations
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/configurations
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/configurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert — Creates or updates the reporting configuration for a namespace
    ///
    /// Creates or updates the reporting rate-limit configuration for the namespace. Time intervals use nanoseconds.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REPORTINGCONFIG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/configurations
    [[nodiscard]] auto upsert(
        ConfigUpsertRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/configurations");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::reporting

#endif // !ACCELBYTE_REPORTING_CONFIG_RESOURCE_H_