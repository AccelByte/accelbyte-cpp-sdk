// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_ARTIFACTS_RESOURCE_H_
#define ACCELBYTE_AMS_ARTIFACTS_RESOURCE_H_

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

// ArtifactsGetRequest — Retrieves all artifacts that match the provided criteria
// GET /ams/v1/admin/namespaces/{namespace}/artifacts
struct ArtifactsGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> artifact_type;
    std::optional<int64_t> count;
    std::optional<std::string> end_date;
    std::optional<std::string> fleet_id;
    std::optional<std::string> image_id;
    std::optional<int64_t> max_size;
    std::optional<int64_t> min_size;
    std::optional<int64_t> offset;
    std::optional<std::string> region;
    std::optional<std::string> server_id;
    std::optional<std::string> sort_by;
    std::optional<std::string> sort_direction;
    std::optional<std::string> start_date;
    std::optional<std::string> status;
};

// ArtifactsBulkDeleteRequest — Deletes artifacts in bulk that match any of the provided criteria
// DELETE /ams/v1/admin/namespaces/{namespace}/artifacts
struct ArtifactsBulkDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> artifact_type;
    std::optional<std::string> fleet_id;
    std::optional<std::string> uploaded_before;
};

// ArtifactsGetUsageRequest — Retrieves artifact storage usage for the namespace
// GET /ams/v1/admin/namespaces/{namespace}/artifacts/usage
struct ArtifactsGetUsageRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ArtifactsDeleteRequest — Deletes a specified artifact
// DELETE /ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}
struct ArtifactsDeleteRequest {
    // Required fields
    std::string artifact_id;

    explicit ArtifactsDeleteRequest(std::string const& artifact_id)
        : artifact_id(artifact_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ArtifactsGetDownloadUrlRequest — Retrieves a signed URL for a specific artifact
// GET /ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}/url
struct ArtifactsGetDownloadUrlRequest {
    // Required fields
    std::string artifact_id;

    explicit ArtifactsGetDownloadUrlRequest(std::string const& artifact_id)
        : artifact_id(artifact_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ArtifactsGetFleetSamplingRulesRequest — Returns the sampling rules for a fleet
// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules
struct ArtifactsGetFleetSamplingRulesRequest {
    // Required fields
    std::string fleet_id;

    explicit ArtifactsGetFleetSamplingRulesRequest(std::string const& fleet_id)
        : fleet_id(fleet_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ArtifactsSetFleetSamplingRulesRequest — Sets sampling rules for a fleet
// PUT /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules
struct ArtifactsSetFleetSamplingRulesRequest {
    // Required fields
    std::string fleet_id;
    models::ApiFleetArtifactsSampleRules body;

    explicit ArtifactsSetFleetSamplingRulesRequest(std::string const& fleet_id, models::ApiFleetArtifactsSampleRules const& body)
        : fleet_id(fleet_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ArtifactsResource handles admin-scoped artifacts operations.
class ArtifactsResource {
public:
    explicit ArtifactsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ArtifactsResource(ArtifactsResource const&) = delete;
    ArtifactsResource(ArtifactsResource&&) = default;
    auto operator=(ArtifactsResource const&) -> ArtifactsResource& = delete;
    auto operator=(ArtifactsResource&&) -> ArtifactsResource& = default;
    ~ArtifactsResource() = default;

    /// get — Retrieves all artifacts that match the provided criteria
    ///
    /// Returns artifacts that match the provided search criteria. When you omit a filter, the operation does not filter results by that field.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `artifactType`: Artifact type to include. Valid values: log, coredump.
    /// - `count`: Defines the largest number of records returned in one page.
    /// - `endDate`: Omit artifacts with collection dates newer than
    /// - `fleetID`: Fleet ID filter for the artifact query.
    /// - `imageID`: Image ID filter for the artifact query.
    /// - `maxSize`: Largest artifact size to include, in bytes.
    /// - `minSize`: Smallest artifact size to include, in bytes.
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Region filter for the artifact query.
    /// - `serverId`: Server ID filter for the artifact query.
    /// - `sortBy`: Field name to sort the artifact
    /// - `sortDirection`: Sort order for the returned artifacts.
    /// - `startDate`: Omit artifacts with collection dates older than
    /// - `status`: Artifact processing status. Valid values: success, skipped_sample, skipped_usage, failed.
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/artifacts
    [[nodiscard]] auto get(
        ArtifactsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiArtifactListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiArtifactListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/artifacts");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.artifact_type.has_value())
                builder = builder.with_query_param("artifactType", req.artifact_type.value());
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.fleet_id.has_value())
                builder = builder.with_query_param("fleetID", req.fleet_id.value());
            if (req.image_id.has_value())
                builder = builder.with_query_param("imageID", req.image_id.value());
            if (req.max_size.has_value())
                builder = builder.with_query_param("maxSize", std::to_string(req.max_size.value()));
            if (req.min_size.has_value())
                builder = builder.with_query_param("minSize", std::to_string(req.min_size.value()));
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
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiArtifactListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete — Deletes artifacts in bulk that match any of the provided criteria
    ///
    /// Deletes artifacts in bulk that match the provided filters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `artifactType`: Artifact type filter. Repeat this parameter to target more than one artifact type.
    /// - `fleetId`: Fleet ID filter. Repeat this parameter to target artifacts from more than one fleet.
    /// - `uploadedBefore`: Uploaded before date
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/artifacts
    [[nodiscard]] auto bulk_delete(
        ArtifactsBulkDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/artifacts");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.artifact_type.has_value())
                builder = builder.with_query_param("artifactType", req.artifact_type.value());
            if (req.fleet_id.has_value())
                builder = builder.with_query_param("fleetId", req.fleet_id.value());
            if (req.uploaded_before.has_value())
                builder = builder.with_query_param("uploadedBefore", req.uploaded_before.value());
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

    /// get_usage — Retrieves artifact storage usage for the namespace
    ///
    /// Retrieves artifact storage usage for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/artifacts/usage
    [[nodiscard]] auto get_usage(
        ArtifactsGetUsageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiArtifactUsageResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiArtifactUsageResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/artifacts/usage");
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
                return nlohmann::json::parse(resp.body).get<models::ApiArtifactUsageResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a specified artifact
    ///
    /// Deletes the specified artifact.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `artifactID`: Unique identifier for the artifact to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}
    [[nodiscard]] auto delete_(
        ArtifactsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}");
            builder = builder.with_path_param("artifactID", req.artifact_id);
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

    /// get_download_url — Retrieves a signed URL for a specific artifact
    ///
    /// Retrieves a signed URL for the specified artifact.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [READ]
    ///
    /// Request fields:
    ///
    /// - `artifactID`: Unique identifier for the artifact to download.
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}/url
    [[nodiscard]] auto get_download_url(
        ArtifactsGetDownloadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiArtifactURLResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiArtifactURLResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/artifacts/{artifactID}/url");
            builder = builder.with_path_param("artifactID", req.artifact_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApiArtifactURLResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_fleet_sampling_rules — Returns the sampling rules for a fleet
    ///
    /// Retrieves artifact sampling rules for the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [READ]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet.
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules
    [[nodiscard]] auto get_fleet_sampling_rules(
        ArtifactsGetFleetSamplingRulesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetArtifactsSampleRules, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetArtifactsSampleRules, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiFleetArtifactsSampleRules>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_fleet_sampling_rules — Sets sampling rules for a fleet
    ///
    /// Sets artifact sampling rules for the specified fleet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:ARTIFACT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `fleetID`: Unique identifier for the fleet whose artifact sampling rules to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules
    [[nodiscard]] auto set_fleet_sampling_rules(
        ArtifactsSetFleetSamplingRulesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiFleetArtifactsSampleRules, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiFleetArtifactsSampleRules, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/fleets/{fleetID}/artifacts-sampling-rules");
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
                return nlohmann::json::parse(resp.body).get<models::ApiFleetArtifactsSampleRules>();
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

#endif // !ACCELBYTE_AMS_ARTIFACTS_RESOURCE_H_