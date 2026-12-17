// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_APPS_RESOURCE_H_
#define ACCELBYTE_CSM_APPS_RESOURCE_H_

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

// AppsGetReleaseInfoRequest — Gets the Latest Release Version info of this App
// GET /csm/v1/admin/namespaces/{namespace}/apps/{app}/release
struct AppsGetReleaseInfoRequest {
    // Required fields
    std::string app;

    explicit AppsGetReleaseInfoRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsGetStatusProgressV4Request — Get in-progress long-running operation steps for the extend app (stepper)
// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/status-progress
struct AppsGetStatusProgressV4Request {
    // Required fields
    std::string app;

    explicit AppsGetStatusProgressV4Request(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsListRequest — Get list of extend apps on a given game namespace (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps
struct AppsListRequest {
    // Required fields
    models::ApimodelListAppsV5Request body;

    explicit AppsListRequest(models::ApimodelListAppsV5Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// AppsGetRequest — Get extend app by name (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}
struct AppsGetRequest {
    // Required fields
    std::string app;

    explicit AppsGetRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsCreateRequest — Create new extend app (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}
struct AppsCreateRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateAppV5Request body;

    explicit AppsCreateRequest(std::string const& app, models::ApimodelCreateAppV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsDeleteRequest — Delete an extend app and all of its resources (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}
struct AppsDeleteRequest {
    // Required fields
    std::string app;

    explicit AppsDeleteRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> forced;
};

// AppsUpdateRequest — Update extend app (v5)
// PATCH /csm/v5/admin/namespaces/{namespace}/apps/{app}
struct AppsUpdateRequest {
    // Required fields
    std::string app;
    models::ApimodelUpdateAppV5Request body;

    explicit AppsUpdateRequest(std::string const& app, models::ApimodelUpdateAppV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsApplyRequest — Declaratively create or update an extend app from a spec (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/apply
struct AppsApplyRequest {
    // Required fields
    std::string app;
    models::ApimodelApplyAppConfigV5Request body;

    explicit AppsApplyRequest(std::string const& app, models::ApimodelApplyAppConfigV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsUpdateResourceRequest — Update extend app resources (v5)
// PATCH /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources
struct AppsUpdateResourceRequest {
    // Required fields
    std::string app;
    models::ApimodelUpdateAppResourcesV5Request body;

    explicit AppsUpdateResourceRequest(std::string const& app, models::ApimodelUpdateAppResourcesV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsRequestResourceLimitIncreaseRequest — Request an extend app replica-limit increase (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/form
struct AppsRequestResourceLimitIncreaseRequest {
    // Required fields
    std::string app;
    models::ApimodelIncreaseLimitFormV5Request body;

    explicit AppsRequestResourceLimitIncreaseRequest(std::string const& app, models::ApimodelIncreaseLimitFormV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsGetResourceRecommendationRequest — Get a CPU/memory sizing recommendation for an extend app (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/recommendation
struct AppsGetResourceRecommendationRequest {
    // Required fields
    std::string app;

    explicit AppsGetResourceRecommendationRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> target_hpa_cpu_pct;
};

// AppsStartRequest — Start an extend app from its latest deployment (v5)
// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/start
struct AppsStartRequest {
    // Required fields
    std::string app;

    explicit AppsStartRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsGetStatusProgressRequest — Get in-progress long-running operation steps for the extend app (stepper)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/status-progress
struct AppsGetStatusProgressRequest {
    // Required fields
    std::string app;

    explicit AppsGetStatusProgressRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsStopRequest — Stop a running extend app (v5)
// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/stop
struct AppsStopRequest {
    // Required fields
    std::string app;

    explicit AppsStopRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppsResource handles admin-scoped apps operations.
class AppsResource {
public:
    explicit AppsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AppsResource(AppsResource const&) = delete;
    AppsResource(AppsResource&&) = default;
    auto operator=(AppsResource const&) -> AppsResource& = delete;
    auto operator=(AppsResource&&) -> AppsResource& = default;
    ~AppsResource() = default;

    /// get_release_info — Gets the Latest Release Version info of this App
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]`
    ///
    /// Gets the Latest Release Version info of this App
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/apps/{app}/release
    [[nodiscard]] auto get_release_info(
        AppsGetReleaseInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GeneratedGetAppReleaseV1Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GeneratedGetAppReleaseV1Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/apps/{app}/release");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::GeneratedGetAppReleaseV1Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_status_progress_v4 — Get in-progress long-running operation steps for the extend app (stepper)
    ///
    /// Returns step rows for the current or last tracked operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/status-progress
    [[nodiscard]] [[deprecated("Deprecated: use get_status_progress() instead. This is API v4, an older version kept for compatibility.")]] auto get_status_progress_v4(
        AppsGetStatusProgressV4Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetAppStatusProgressResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetAppStatusProgressResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/status-progress");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetAppStatusProgressResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Get list of extend apps on a given game namespace (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Available scenario:
    /// - scenario 1: &lt;code&gt;function-override&lt;/code&gt;
    /// - scenario 2: &lt;code&gt;service-extension&lt;/code&gt;
    /// - scenario 3: &lt;code&gt;event-handler&lt;/code&gt;
    ///
    ///
    /// Available app status:
    /// - &lt;code&gt;app-creating&lt;/code&gt;
    /// - &lt;code&gt;app-creation-failed&lt;/code&gt;
    /// - &lt;code&gt;app-creation-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-undeployed&lt;/code&gt;
    /// - &lt;code&gt;deployment-in-progress&lt;/code&gt;
    /// - &lt;code&gt;deployment-failed&lt;/code&gt;
    /// - &lt;code&gt;deployment-timeout&lt;/code&gt;
    /// - &lt;code&gt;deployment-running&lt;/code&gt;
    /// - &lt;code&gt;deployment-down&lt;/code&gt;
    /// - &lt;code&gt;app-stopping&lt;/code&gt;
    /// - &lt;code&gt;app-stop-failed&lt;/code&gt;
    /// - &lt;code&gt;app-stop-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-stopped&lt;/code&gt;
    /// - &lt;code&gt;app-removing&lt;/code&gt;
    /// - &lt;code&gt;app-removed&lt;/code&gt;
    /// - &lt;code&gt;app-remove-timeout&lt;/code&gt;
    ///
    ///
    /// Put empty object {} for no filter
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Limit
    /// - `offset`: Offset
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps
    [[nodiscard]] auto list(
        AppsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListAppsV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListAppsV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelListAppsV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Get extend app by name (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Get extend app by name
    ///
    /// Available scenario:
    /// - scenario 3: &lt;code&gt;event-handler&lt;/code&gt;
    /// - scenario 1: &lt;code&gt;function-override&lt;/code&gt;
    /// - scenario 2: &lt;code&gt;service-extension&lt;/code&gt;
    ///
    ///
    /// Available app status:
    /// - &lt;code&gt;app-creating&lt;/code&gt;
    /// - &lt;code&gt;app-creation-failed&lt;/code&gt;
    /// - &lt;code&gt;app-creation-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-undeployed&lt;/code&gt;
    /// - &lt;code&gt;deployment-in-progress&lt;/code&gt;
    /// - &lt;code&gt;deployment-failed&lt;/code&gt;
    /// - &lt;code&gt;deployment-timeout&lt;/code&gt;
    /// - &lt;code&gt;deployment-running&lt;/code&gt;
    /// - &lt;code&gt;deployment-down&lt;/code&gt;
    /// - &lt;code&gt;app-stopping&lt;/code&gt;
    /// - &lt;code&gt;app-stop-failed&lt;/code&gt;
    /// - &lt;code&gt;app-stop-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-stopped&lt;/code&gt;
    /// - &lt;code&gt;app-removing&lt;/code&gt;
    /// - &lt;code&gt;app-removed&lt;/code&gt;
    /// - &lt;code&gt;app-remove-timeout&lt;/code&gt;
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}
    [[nodiscard]] auto get(
        AppsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Create new extend app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [CREATE]&lt;/code&gt;
    ///
    /// Create new extend app with name provided by {app} path parameter and specified scenario type
    ///
    /// Available scenario:
    /// - scenario 1: &lt;code&gt;function-override&lt;/code&gt;
    /// - scenario 2: &lt;code&gt;service-extension&lt;/code&gt;
    /// - scenario 3: &lt;code&gt;event-handler&lt;/code&gt;
    ///
    ///
    /// Available app status:
    /// - &lt;code&gt;app-creating&lt;/code&gt;
    /// - &lt;code&gt;app-creation-failed&lt;/code&gt;
    /// - &lt;code&gt;app-creation-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-undeployed&lt;/code&gt;
    /// - &lt;code&gt;deployment-in-progress&lt;/code&gt;
    /// - &lt;code&gt;deployment-failed&lt;/code&gt;
    /// - &lt;code&gt;deployment-timeout&lt;/code&gt;
    /// - &lt;code&gt;deployment-running&lt;/code&gt;
    /// - &lt;code&gt;deployment-down&lt;/code&gt;
    /// - &lt;code&gt;app-stopping&lt;/code&gt;
    /// - &lt;code&gt;app-stop-failed&lt;/code&gt;
    /// - &lt;code&gt;app-stop-timeout&lt;/code&gt;
    /// - &lt;code&gt;app-stopped&lt;/code&gt;
    /// - &lt;code&gt;app-removing&lt;/code&gt;
    /// - &lt;code&gt;app-removed&lt;/code&gt;
    /// - &lt;code&gt;app-remove-timeout&lt;/code&gt;
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}
    [[nodiscard]] auto create(
        AppsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Delete an extend app and all of its resources (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [DELETE]&lt;/code&gt;
    ///
    /// Removes the app&#39;s deployments, helm releases, stored manifests,
    /// secrets, ECR repository, configuration (DB + SSM), and — when the
    /// last app of a game namespace or studio is removed — the namespace
    /// and provisioner infrastructure. The cascade runs asynchronously;
    /// the app row transitions app-removing and is deleted on completion
    /// (app-remove-timeout after 1 hour).
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `forced`: Force deletion (true|false) — bypasses the status guard only
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}
    [[nodiscard]] auto delete_(
        AppsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.forced.has_value())
                builder = builder.with_query_param("forced", req.forced.value());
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

    /// update — Update extend app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Updates the app description. The enableDebugMode field is accepted
    /// for compatibility but ignored — use the debug-mode endpoint instead.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// PATCH /csm/v5/admin/namespaces/{namespace}/apps/{app}
    [[nodiscard]] auto update(
        AppsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// apply — Declaratively create or update an extend app from a spec (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP []&lt;/code&gt;
    ///
    /// Idempotent endpoint that creates or updates an Extend app from a declarative spec.
    /// Uses three-way merge semantics (kubectl apply) for variables, secrets, and permissions.
    ///
    /// Note: preferred_k8s_namespace is only used on the initial create call; it is ignored on subsequent apply calls.
    /// On the first apply after creation the deletion phase is skipped (no prior apply state recorded).
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/apply
    [[nodiscard]] auto apply(
        AppsApplyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/apply");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_resource — Update extend app resources (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Updates the app&#39;s requested cpu/memory/replica/autoscaling values
    /// and VM sharing configuration. When the app is currently running, a
    /// redeploy is triggered automatically to apply the new values.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// PATCH /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources
    [[nodiscard]] auto update_resource(
        AppsUpdateResourceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppItem, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/resources");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppItem>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// request_resource_limit_increase — Request an extend app replica-limit increase (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Sends an email to the ops team with the app details and requested
    /// replica limit. Response is 204 No Content on success; the request
    /// is best-effort — no DB record is created.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/form
    [[nodiscard]] auto request_resource_limit_increase(
        AppsRequestResourceLimitIncreaseRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/form");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// get_resource_recommendation — Get a CPU/memory sizing recommendation for an extend app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Returns a deterministic, Prometheus/Mimir-backed CPU/memory sizing
    /// recommendation: current values, observed usage, the recommendation
    /// itself, confidence/reasoning/warnings, and a single-app cost
    /// impact estimate. Sparse or unmatched usage data never fails the
    /// request — it lowers Confidence to Low and adds a warning instead.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `target_hpa_cpu_pct`: Override the app's deployed HPA target CPU utilization percent (10-500) for the CPU formula
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/recommendation
    [[nodiscard]] auto get_resource_recommendation(
        AppsGetResourceRecommendationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppResourceRecommendationV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppResourceRecommendationV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/resources/recommendation");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.target_hpa_cpu_pct.has_value())
                builder = builder.with_query_param("target_hpa_cpu_pct", req.target_hpa_cpu_pct.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppResourceRecommendationV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start — Start an extend app from its latest deployment (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Re-applies the helm release of the app&#39;s latest deployment (no
    /// re-render — configuration changes require a redeploy) and
    /// transitions to deployment-in-progress; the async workflow completes
    /// the start (deployment-running) or times out after 1 hour. Apps in
    /// creating/stopping/removing states cannot be started (400).
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/start
    [[nodiscard]] auto start(
        AppsStartRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/start");
            builder = builder.with_path_param("app", req.app);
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

    /// get_status_progress — Get in-progress long-running operation steps for the extend app (stepper)
    ///
    /// Returns step rows for the current or last tracked operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/status-progress
    [[nodiscard]] auto get_status_progress(
        AppsGetStatusProgressRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetAppStatusProgressResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetAppStatusProgressResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/status-progress");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetAppStatusProgressResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// stop — Stop a running extend app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [UPDATE]&lt;/code&gt;
    ///
    /// Uninstalls the helm release of the app&#39;s latest deployment and
    /// transitions the app to app-stopping; the async workflow completes
    /// the stop (app-stopped) or times out after 1 hour (app-stop-timeout).
    /// Apps must be in deployment-running, deployment-down, or
    /// deployment-in-progress state (400 otherwise).
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/stop
    [[nodiscard]] auto stop(
        AppsStopRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/stop");
            builder = builder.with_path_param("app", req.app);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_APPS_RESOURCE_H_