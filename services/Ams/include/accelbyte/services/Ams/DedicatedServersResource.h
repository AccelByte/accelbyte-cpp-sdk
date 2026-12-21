// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_DEDICATED_SERVERS_RESOURCE_H_
#define ACCELBYTE_AMS_DEDICATED_SERVERS_RESOURCE_H_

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

// DedicatedServersClaimByFleetIdRequest — Claims a dedicated server from a fleet
// PUT /ams/v1/namespaces/{namespace}/fleets/{fleetID}/claim
struct DedicatedServersClaimByFleetIdRequest {
    // Required fields
    std::string fleet_id;
    models::ApiFleetClaimReq body;

    explicit DedicatedServersClaimByFleetIdRequest(std::string const& fleet_id, models::ApiFleetClaimReq const& body)
        : fleet_id(fleet_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DedicatedServersClaimByKeysRequest — Claims a dedicated server
// PUT /ams/v1/namespaces/{namespace}/servers/claim
struct DedicatedServersClaimByKeysRequest {
    // Required fields
    models::ApiFleetClaimByKeysReq body;

    explicit DedicatedServersClaimByKeysRequest(models::ApiFleetClaimByKeysReq const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DedicatedServersResource handles public-scoped dedicated-servers operations.
class DedicatedServersResource {
public:
    explicit DedicatedServersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DedicatedServersResource(DedicatedServersResource const&) = delete;
    DedicatedServersResource(DedicatedServersResource&&) = default;
    auto operator=(DedicatedServersResource const&) -> DedicatedServersResource& = delete;
    auto operator=(DedicatedServersResource&&) -> DedicatedServersResource& = default;
    ~DedicatedServersResource() = default;

    /// claim_by_fleet_id — Claims a dedicated server from a fleet
    ///
    /// Claims a dedicated server from the specified fleet.
    ///
    /// Required permission: NAMESPACE:{namespace}:AMS:SERVER:CLAIM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet to claim a dedicated server from.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ams/v1/namespaces/{namespace}/fleets/{fleetID}/claim
    [[nodiscard]] auto claim_by_fleet_id(
        DedicatedServersClaimByFleetIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetClaimResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetClaimResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ams/v1/namespaces/{namespace}/fleets/{fleetID}/claim");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetClaimResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// claim_by_keys — Claims a dedicated server
    ///
    /// Claims a dedicated server from fleets with matching claim keys. Claims for regular fleets fail immediately when no server is available, while claims for development fleets can wait briefly for a new server to start before returning `404` if none is ready.
    ///
    /// Required permission: NAMESPACE:{namespace}:AMS:SERVER:CLAIM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /ams/v1/namespaces/{namespace}/servers/claim
    [[nodiscard]] auto claim_by_keys(
        DedicatedServersClaimByKeysRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetClaimResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetClaimResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ams/v1/namespaces/{namespace}/servers/claim");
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
                return nlohmann::json::parse(resp.body).get<models::ApiFleetClaimResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// DedicatedServersGetHistoryByFleetIdRequest — Retrieves history records for a dedicated server in a fleet
// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers/history
struct DedicatedServersGetHistoryByFleetIdRequest {
    // Required fields
    std::string fleet_id;

    explicit DedicatedServersGetHistoryByFleetIdRequest(std::string const& fleet_id)
        : fleet_id(fleet_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> count;
    std::optional<int64_t> offset;
    std::optional<std::string> reason;
    std::optional<std::string> region;
    std::optional<std::string> server_id;
    std::optional<std::string> sort_direction;
    std::optional<std::string> status;
};

// DedicatedServersGetInfoRequest — Retrieves dedicated server details
// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}
struct DedicatedServersGetInfoRequest {
    // Required fields
    std::string server_id;

    explicit DedicatedServersGetInfoRequest(std::string const& server_id)
        : server_id(server_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DedicatedServersGetConnectionInfoRequest — Retrieves dedicated server connection info
// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}/connectioninfo
struct DedicatedServersGetConnectionInfoRequest {
    // Required fields
    std::string server_id;

    explicit DedicatedServersGetConnectionInfoRequest(std::string const& server_id)
        : server_id(server_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DedicatedServersGetHistoryRequest — Retrieves dedicated server history
// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}/history
struct DedicatedServersGetHistoryRequest {
    // Required fields
    std::string server_id;

    explicit DedicatedServersGetHistoryRequest(std::string const& server_id)
        : server_id(server_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DedicatedServersResource handles admin-scoped dedicated-servers operations.
class DedicatedServersResource {
public:
    explicit DedicatedServersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DedicatedServersResource(DedicatedServersResource const&) = delete;
    DedicatedServersResource(DedicatedServersResource&&) = default;
    auto operator=(DedicatedServersResource const&) -> DedicatedServersResource& = delete;
    auto operator=(DedicatedServersResource&&) -> DedicatedServersResource& = default;
    ~DedicatedServersResource() = default;

    /// get_history_by_fleet_id — Retrieves history records for a dedicated server in a fleet
    ///
    /// Retrieves server history records for the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet whose server history to retrieve.
    /// - `namespace`: Game namespace
    /// - `count`: Defines the largest number of records returned in one page. Defaults to 1000 when not provided.
    /// - `offset`: Number of results to skip for pagination
    /// - `reason`: Exit reason
    /// - `region`: Region to filter the dedicated server history by.
    /// - `serverId`: Dedicated server ID
    /// - `sortDirection`: Sort direction for the `createdAt` column. Defaults to `asc` when not provided.
    /// - `status`: Status of the dedicated server
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers/history
    [[nodiscard]] auto get_history_by_fleet_id(
        DedicatedServersGetHistoryByFleetIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiDSHistoryList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiDSHistoryList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/servers/history");
            builder = builder.with_path_param("fleetID", req.fleet_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.reason.has_value())
                builder = builder.with_query_param("reason", req.reason.value());
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            if (req.server_id.has_value())
                builder = builder.with_query_param("serverId", req.server_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiDSHistoryList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_info — Retrieves dedicated server details
    ///
    /// Retrieves details for the specified dedicated server.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `serverID`: The id of the dedicated server
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}
    [[nodiscard]] auto get_info(
        DedicatedServersGetInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetServerInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetServerInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/servers/{serverID}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("serverID", req.server_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetServerInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_connection_info — Retrieves dedicated server connection info
    ///
    /// Retrieves connection information for the specified dedicated server.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:DS:LOGS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `serverID`: The ID of the dedicated server
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}/connectioninfo
    [[nodiscard]] auto get_connection_info(
        DedicatedServersGetConnectionInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetServerConnectionInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetServerConnectionInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/servers/{serverID}/connectioninfo");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("serverID", req.server_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetServerConnectionInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves dedicated server history
    ///
    /// Retrieves history records for the specified dedicated server.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:FLEET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `serverID`: The id of the dedicated server
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/servers/{serverID}/history
    [[nodiscard]] auto get_history(
        DedicatedServersGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetServerHistoryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetServerHistoryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/servers/{serverID}/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("serverID", req.server_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetServerHistoryResponse>();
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

#endif // !ACCELBYTE_AMS_DEDICATED_SERVERS_RESOURCE_H_