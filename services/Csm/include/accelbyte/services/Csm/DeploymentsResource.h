// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_DEPLOYMENTS_RESOURCE_H_
#define ACCELBYTE_CSM_DEPLOYMENTS_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// DeploymentsCreateRequest — Create new deployment for an extend app (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/deployments
struct DeploymentsCreateRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateDeploymentV5Request body;

    explicit DeploymentsCreateRequest(std::string const& app, models::ApimodelCreateDeploymentV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DeploymentsListRequest — Fetches the list of deployments (v5)
// POST /csm/v5/admin/namespaces/{namespace}/deployments
struct DeploymentsListRequest {
    // Required fields
    models::ApimodelListDeploymentsV5Request body;

    explicit DeploymentsListRequest(models::ApimodelListDeploymentsV5Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// DeploymentsGetRequest — Get deployment by deployment ID (v5)
// GET /csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}
struct DeploymentsGetRequest {
    // Required fields
    std::string deployment_id;

    explicit DeploymentsGetRequest(std::string const& deployment_id)
        : deployment_id(deployment_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DeploymentsDeleteRequest — Delete deployment by deployment ID (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}
struct DeploymentsDeleteRequest {
    // Required fields
    std::string deployment_id;

    explicit DeploymentsDeleteRequest(std::string const& deployment_id)
        : deployment_id(deployment_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DeploymentsResource handles admin-scoped deployments operations.
class DeploymentsResource {
public:
    explicit DeploymentsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DeploymentsResource(DeploymentsResource const&) = delete;
    DeploymentsResource(DeploymentsResource&&) = default;
    auto operator=(DeploymentsResource const&) -> DeploymentsResource& = delete;
    auto operator=(DeploymentsResource&&) -> DeploymentsResource& = default;
    ~DeploymentsResource() = default;

    /// create — Create new deployment for an extend app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:DEPLOYMENT [CREATE]&lt;/code&gt;
    ///
    /// Creates a new deployment for the given app + game namespace using the
    /// specified imageTag. The image tag MUST already exist in the app&#39;s ECR
    /// repository.
    ///
    /// Async behavior: the helm release install + status polling happen via
    /// the saga workflow &#34;csmv5_createDeployment&#34;. v5 does NOT enqueue the v2-era Redis worker
    /// message — both endpoints coexist; pick one per client.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/deployments
    [[nodiscard]] auto create(
        DeploymentsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelCreateDeploymentV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelCreateDeploymentV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/deployments");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelCreateDeploymentV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Fetches the list of deployments (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:DEPLOYMENT [READ]&lt;/code&gt;
    ///
    /// Filters the list of deployments for the given namespace.
    /// Request body: appIds, deploymentIds, statuses
    /// (deployment-in-progress, deployment-failed, deployment-timeout,
    /// deployment-running, deployment-down).
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Limit
    /// - `offset`: Offset
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/deployments
    [[nodiscard]] auto list(
        DeploymentsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListDeploymentsV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListDeploymentsV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/deployments");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelListDeploymentsV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Get deployment by deployment ID (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:DEPLOYMENT [READ]&lt;/code&gt;
    ///
    /// Get deployment information by the given deploymentID.
    ///
    /// Request fields:
    ///
    /// - `deploymentId`: Deployment ID
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}
    [[nodiscard]] auto get(
        DeploymentsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelDeploymentV5DataItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelDeploymentV5DataItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}");
            builder = builder.with_path_param("deploymentId", req.deployment_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelDeploymentV5DataItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Delete deployment by deployment ID (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:DEPLOYMENT [DELETE]&lt;/code&gt;
    ///
    /// Deletes the helm release for the deployment in the cluster,
    /// removes the stored release manifest, and deletes the deployment
    /// record. Deployments in deployment-in-progress state cannot be
    /// deleted (400).
    ///
    /// Request fields:
    ///
    /// - `deploymentId`: Deployment ID
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}
    [[nodiscard]] auto delete_(
        DeploymentsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/deployments/{deploymentId}");
            builder = builder.with_path_param("deploymentId", req.deployment_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_DEPLOYMENTS_RESOURCE_H_