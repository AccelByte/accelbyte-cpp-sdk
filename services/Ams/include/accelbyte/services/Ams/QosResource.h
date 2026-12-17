// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_QOS_RESOURCE_H_
#define ACCELBYTE_AMS_QOS_RESOURCE_H_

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

namespace admin {

// QosListRegionsRequest — Retrieves available AMS QoS regions
// GET /ams/v1/admin/namespaces/{namespace}/qos
struct QosListRegionsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> status;
};

// QosUpdateRegionRequest — Updates a QoS region status
// PATCH /ams/v1/admin/namespaces/{namespace}/qos/{region}
struct QosUpdateRegionRequest {
    // Required fields
    std::string region;
    models::ApiUpdateServerRequest body;

    explicit QosUpdateRegionRequest(std::string const& region, models::ApiUpdateServerRequest const& body)
        : region(region), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// QosResource handles admin-scoped qos operations.
class QosResource {
public:
    explicit QosResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    QosResource(QosResource const&) = delete;
    QosResource(QosResource&&) = default;
    auto operator=(QosResource const&) -> QosResource& = delete;
    auto operator=(QosResource&&) -> QosResource& = default;
    ~QosResource() = default;

    /// list_regions — Retrieves available AMS QoS regions
    ///
    /// Lists the available AMS QoS services for each region. Game clients can ping the returned IP and port pairs to measure latency, help players choose a region, or send latency results to matchmaking.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:QOS:SERVER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `status`: QoS status, available value: ACTIVE, INACTIVE
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/qos
    [[nodiscard]] auto list_regions(
        QosListRegionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiQoSEndpointResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiQoSEndpointResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/qos");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ApiQoSEndpointResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_region — Updates a QoS region status
    ///
    /// Updates the configurable status for the QoS service registered in the specified region.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:QOS:SERVER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `region`: Region of the QoS
    ///
    /// PATCH /ams/v1/admin/namespaces/{namespace}/qos/{region}
    [[nodiscard]] auto update_region(
        QosUpdateRegionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/qos/{region}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("region", req.region);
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

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_QOS_RESOURCE_H_