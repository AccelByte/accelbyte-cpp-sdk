// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_FLEETS_RESOURCE_H_
#define ACCELBYTE_AMS_FLEETS_RESOURCE_H_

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

// FleetsListRequest — Lists all fleets in a namespace
// GET /ams/v1/admin/namespaces/{namespace}/fleets
struct FleetsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active;
    std::optional<int64_t> count;
    std::optional<bool> include_inactive_regions;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> region;
    std::optional<std::string> sort_by;
    std::optional<std::string> sort_direction;
};

// FleetsCreateRequest — Creates a fleet
// POST /ams/v1/admin/namespaces/{namespace}/fleets
struct FleetsCreateRequest {
    // Required fields
    models::ApiFleetParameters body;

    explicit FleetsCreateRequest(models::ApiFleetParameters const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetsBulkDeleteRequest — Deletes one or more fleets
// DELETE /ams/v1/admin/namespaces/{namespace}/fleets
struct FleetsBulkDeleteRequest {
    // Required fields
    models::ApiFleetBulkDeleteRequest body;

    explicit FleetsBulkDeleteRequest(models::ApiFleetBulkDeleteRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetsGetRequest — Retrieves a fleet
// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
struct FleetsGetRequest {
    // Required fields
    std::string fleet_id;

    explicit FleetsGetRequest(std::string const& fleet_id)
        : fleet_id(fleet_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_inactive_regions;
};

// FleetsUpdateRequest — Updates a fleet
// PUT /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
struct FleetsUpdateRequest {
    // Required fields
    std::string fleet_id;
    models::ApiFleetParameters body;

    explicit FleetsUpdateRequest(std::string const& fleet_id, models::ApiFleetParameters const& body)
        : fleet_id(fleet_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetsDeleteRequest — Deletes a fleet
// DELETE /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
struct FleetsDeleteRequest {
    // Required fields
    std::string fleet_id;

    explicit FleetsDeleteRequest(std::string const& fleet_id)
        : fleet_id(fleet_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetsGetDedicatedServerRequest — Retrieves server details and counts for a fleet
// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers
struct FleetsGetDedicatedServerRequest {
    // Required fields
    std::string fleet_id;

    explicit FleetsGetDedicatedServerRequest(std::string const& fleet_id)
        : fleet_id(fleet_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> count;
    std::optional<int64_t> offset;
    std::optional<std::string> region;
    std::optional<std::string> server_id;
    std::optional<std::string> sort_by;
    std::optional<std::string> sort_direction;
    std::optional<std::string> status;
};

// FleetsResource handles admin-scoped fleets operations.
class FleetsResource {
public:
    explicit FleetsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FleetsResource(FleetsResource const&) = delete;
    FleetsResource(FleetsResource&&) = default;
    auto operator=(FleetsResource const&) -> FleetsResource& = delete;
    auto operator=(FleetsResource&&) -> FleetsResource& = default;
    ~FleetsResource() = default;

    /// list — Lists all fleets in a namespace
    ///
    /// Lists fleets in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `active`: Filter fleets by active status
    /// - `count`: The number of fleets to return
    /// - `includeInactiveRegions`: include inactive regions in the response
    /// - `name`: Filter fleets by name
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Filter fleets by region
    /// - `sortBy`: Sort fleets by column name
    /// - `sortDirection`: Sort direction (ascending or descending)
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/fleets
    [[nodiscard]] auto list(
        FleetsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active.has_value())
                builder = builder.with_query_param("active", req.active.value() ? "true" : "false");
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.include_inactive_regions.has_value())
                builder = builder.with_query_param("includeInactiveRegions", req.include_inactive_regions.value() ? "true" : "false");
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sort_direction.has_value())
                builder = builder.with_query_param("sortDirection", req.sort_direction.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a fleet
    ///
    /// Creates a fleet for the namespace using the provided fleet configuration. You can also include sampling rules for fleet artifacts.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ams/v1/admin/namespaces/{namespace}/fleets
    [[nodiscard]] auto create(
        FleetsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets");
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
                return nlohmann::json::parse(resp.body).get<models::ApiFleetCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete — Deletes one or more fleets
    ///
    /// Deletes up to 1000 fleets in a single request using the fleet IDs sent with the request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/fleets
    [[nodiscard]] auto bulk_delete(
        FleetsBulkDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetBulkDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetBulkDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets");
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
                return nlohmann::json::parse(resp.body).get<models::ApiFleetBulkDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a fleet
    ///
    /// Retrieves the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet to retrieve.
    /// - `namespace`: Game namespace
    /// - `includeInactiveRegions`: include inactive regions in the response
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
    [[nodiscard]] auto get(
        FleetsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetGetResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetGetResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}");
            builder = builder.with_path_param("fleetID", req.fleet_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.include_inactive_regions.has_value())
                builder = builder.with_query_param("includeInactiveRegions", req.include_inactive_regions.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetGetResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a fleet
    ///
    /// Updates the fleet configuration and replaces the current fleet settings with the values in the request. You can also update the fleet artifact sampling rules.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
    [[nodiscard]] auto update(
        FleetsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}");
            builder = builder.with_path_param("fleetID", req.fleet_id);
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

    /// delete — Deletes a fleet
    ///
    /// Deletes the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [DELETE]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}
    [[nodiscard]] auto delete_(
        FleetsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}");
            builder = builder.with_path_param("fleetID", req.fleet_id);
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

    /// get_dedicated_server — Retrieves server details and counts for a fleet
    ///
    /// Retrieves server details and counts for the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet whose servers to retrieve.
    /// - `namespace`: Game namespace
    /// - `count`: The data limit
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: The servers region
    /// - `serverId`: Unique identifier for the server to filter by.
    /// - `sortBy`: The field by which to order the data
    /// - `sortDirection`: The data ordering direction
    /// - `status`: The servers status
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers
    [[nodiscard]] auto get_dedicated_server(
        FleetsGetDedicatedServerRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetServersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetServersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers");
            builder = builder.with_path_param("fleetID", req.fleet_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.server_id.has_value())
                builder = builder.with_query_param("serverId", req.server_id.value());
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sort_direction.has_value())
                builder = builder.with_query_param("sortDirection", req.sort_direction.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiFleetServersResponse>();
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

#endif // !ACCELBYTE_AMS_FLEETS_RESOURCE_H_