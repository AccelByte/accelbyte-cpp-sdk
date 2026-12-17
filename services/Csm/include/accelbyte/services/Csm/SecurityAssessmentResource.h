// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_SECURITY_ASSESSMENT_RESOURCE_H_
#define ACCELBYTE_CSM_SECURITY_ASSESSMENT_RESOURCE_H_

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

// SecurityAssessmentListRequest — Lists security assessment requests for Extend apps in a game namespace
// GET /csm/v1/admin/namespaces/{namespace}/pentestings
struct SecurityAssessmentListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// SecurityAssessmentCreateRequest — Creates a new security assessment request for an Extend app
// POST /csm/v1/admin/namespaces/{namespace}/pentestings
struct SecurityAssessmentCreateRequest {
    // Required fields
    models::ApimodelCreatePentestRequestBody body;

    explicit SecurityAssessmentCreateRequest(models::ApimodelCreatePentestRequestBody const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SecurityAssessmentGetAppEndpointsRequest — Gets the testable endpoints and required permissions for a Service Extension app
// GET /csm/v1/admin/namespaces/{namespace}/pentestings/apps/{appName}/endpoints
struct SecurityAssessmentGetAppEndpointsRequest {
    // Required fields
    std::string app_name;

    explicit SecurityAssessmentGetAppEndpointsRequest(std::string const& app_name)
        : app_name(app_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SecurityAssessmentGetReportRequest — Downloads a completed security assessment report
// GET /csm/v1/admin/namespaces/{namespace}/pentestings/{engagementId}/report
struct SecurityAssessmentGetReportRequest {
    // Required fields
    std::string engagement_id;

    explicit SecurityAssessmentGetReportRequest(std::string const& engagement_id)
        : engagement_id(engagement_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> format;
};

// SecurityAssessmentResource handles admin-scoped security-assessment operations.
class SecurityAssessmentResource {
public:
    explicit SecurityAssessmentResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SecurityAssessmentResource(SecurityAssessmentResource const&) = delete;
    SecurityAssessmentResource(SecurityAssessmentResource&&) = default;
    auto operator=(SecurityAssessmentResource const&) -> SecurityAssessmentResource& = delete;
    auto operator=(SecurityAssessmentResource&&) -> SecurityAssessmentResource& = default;
    ~SecurityAssessmentResource() = default;

    /// list — Lists security assessment requests for Extend apps in a game namespace
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECURITYASSESSMENT [READ]&lt;/code&gt;
    ///
    /// Lists security assessment requests submitted for Extend Apps in this game namespace. This is a live
    /// proxy over ASA&#39;s engagement list -- status and findings always reflect ASA&#39;s current state.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game Namespace
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/pentestings
    [[nodiscard]] auto list(
        SecurityAssessmentListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelPentestingListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelPentestingListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/pentestings");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelPentestingListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new security assessment request for an Extend app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECURITYASSESSMENT [CREATE]&lt;/code&gt;
    ///
    /// Requests a security assessment engagement for an existing, running Extend App. CSM prepares
    /// dedicated IAM test credentials and submits the engagement to ASA (AGS Security Agent)
    /// synchronously; only one active engagement per app is allowed at a time.
    ///
    /// Rejected with &lt;code&gt;409 Conflict&lt;/code&gt; when another security assessment session is already active
    /// for this app. Rejected with &lt;code&gt;400 Bad Request&lt;/code&gt; when the app is not running, a
    /// submitted endpoint is not present in the app&#39;s OpenAPI spec, or a submitted/discovered
    /// endpoint permission is invalid.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game Namespace
    ///
    /// POST /csm/v1/admin/namespaces/{namespace}/pentestings
    [[nodiscard]] auto create(
        SecurityAssessmentCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DomainEngagement, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DomainEngagement, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/pentestings");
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
                return nlohmann::json::parse(resp.body).get<models::DomainEngagement>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_app_endpoints — Gets the testable endpoints and required permissions for a Service Extension app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Returns the endpoint list of a Service Extension app&#39;s exposed API, with each endpoint&#39;s required
    /// permission auto-discovered from the app&#39;s OpenAPI spec (x-required-permission) or, as a fallback,
    /// gRPC server reflection. Used to populate the security assessment request form.
    ///
    /// Rejected with &lt;code&gt;404 Not Found&lt;/code&gt; when the app doesn&#39;t exist in this namespace. When
    /// the app is not running, or has no reachable OpenAPI spec, discovery is skipped and this
    /// still returns &lt;code&gt;200 OK&lt;/code&gt;, with isAppRunning/hasAPISpec reflecting that state rather
    /// than erroring.
    ///
    /// Request fields:
    ///
    /// - `appName`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game Namespace
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/pentestings/apps/{appName}/endpoints
    [[nodiscard]] auto get_app_endpoints(
        SecurityAssessmentGetAppEndpointsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DomainEndpointInfoResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DomainEndpointInfoResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/pentestings/apps/{appName}/endpoints");
            builder = builder.with_path_param("appName", req.app_name);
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
                return nlohmann::json::parse(resp.body).get<models::DomainEndpointInfoResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_report — Downloads a completed security assessment report
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:SECURITYASSESSMENT [READ]&lt;/code&gt;
    ///
    /// Returns a pre-signed URL (1 hour expiry) to download the completed security assessment report, as
    /// PDF or Markdown depending on the &#34;format&#34; query parameter (&#34;pdf&#34; by default, or &#34;md&#34;).
    ///
    /// Rejected with &lt;code&gt;400 Bad Request&lt;/code&gt; for an unsupported &#34;format&#34; value, and
    /// &lt;code&gt;404 Not Found&lt;/code&gt; when the engagement doesn&#39;t exist or doesn&#39;t belong to the
    /// caller&#39;s namespace/studio. The report is only available once the engagement&#39;s status is
    /// COMPLETED.
    ///
    /// Request fields:
    ///
    /// - `engagementId`: Numeric engagement ID, as returned by the create or list endpoints. Expected format: digits only, e.g. "12345"
    /// - `namespace`: Game Namespace
    /// - `format`: Report file format: 'pdf' (default) or 'md' for Markdown
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/pentestings/{engagementId}/report
    [[nodiscard]] auto get_report(
        SecurityAssessmentGetReportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelReportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelReportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/pentestings/{engagementId}/report");
            builder = builder.with_path_param("engagementId", req.engagement_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.format.has_value())
                builder = builder.with_query_param("format", req.format.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelReportResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_SECURITY_ASSESSMENT_RESOURCE_H_