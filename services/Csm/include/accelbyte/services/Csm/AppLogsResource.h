// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_APP_LOGS_RESOURCE_H_
#define ACCELBYTE_CSM_APP_LOGS_RESOURCE_H_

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

// AppLogsGetLiveStreamRequest — Stream live logs from an extend app
// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs
struct AppLogsGetLiveStreamRequest {
    // Required fields
    std::string app;

    explicit AppLogsGetLiveStreamRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> follow;
    std::optional<int64_t> pods;
    std::optional<bool> previous;
    std::optional<int64_t> since_seconds;
    std::optional<int64_t> tail_lines;
};

// AppLogsStartExportRequest — Start an async historical log export
// POST /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export
struct AppLogsStartExportRequest {
    // Required fields
    std::string app;
    models::ApimodelStartAppLogExportRequest body;

    explicit AppLogsStartExportRequest(std::string const& app, models::ApimodelStartAppLogExportRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppLogsGetExportRequest — Get one historical log export
// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export/{exportId}
struct AppLogsGetExportRequest {
    // Required fields
    std::string app;
    std::string export_id;

    explicit AppLogsGetExportRequest(std::string const& app, std::string const& export_id)
        : app(app), export_id(export_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppLogsListExportsRequest — List historical log exports for an app
// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/exports
struct AppLogsListExportsRequest {
    // Required fields
    std::string app;

    explicit AppLogsListExportsRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// AppLogsResource handles admin-scoped app-logs operations.
class AppLogsResource {
public:
    explicit AppLogsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AppLogsResource(AppLogsResource const&) = delete;
    AppLogsResource(AppLogsResource&&) = default;
    auto operator=(AppLogsResource const&) -> AppLogsResource& = delete;
    auto operator=(AppLogsResource&&) -> AppLogsResource& = default;
    ~AppLogsResource() = default;

    /// get_live_stream — Stream live logs from an extend app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Streams logs from the extend app pods over Server-Sent Events (SSE).
    /// By default only the &lt;code&gt;service&lt;/code&gt; container is streamed.
    ///
    /// Individual log lines larger than 256KiB are not streamed; that pod source
    /// ends with a pod-done error for the oversized line.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    /// - `follow`: Stream continuously
    /// - `pods`: Number of newest running replicas to stream (default: 1; max from CSM_LOG_STREAM_MAX_PODS_PER_REQUEST; soft-capped to available Running pods)
    /// - `previous`: Previously terminated containers
    /// - `sinceSeconds`: Logs newer than N seconds
    /// - `tailLines`: Lines per container before following
    ///
    /// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs
    [[nodiscard]] auto get_live_stream(
        AppLogsGetLiveStreamRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/logs");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.follow.has_value())
                builder = builder.with_query_param("follow", req.follow.value() ? "true" : "false");
            if (req.pods.has_value())
                builder = builder.with_query_param("pods", std::to_string(req.pods.value()));
            if (req.previous.has_value())
                builder = builder.with_query_param("previous", req.previous.value() ? "true" : "false");
            if (req.since_seconds.has_value())
                builder = builder.with_query_param("sinceSeconds", std::to_string(req.since_seconds.value()));
            if (req.tail_lines.has_value())
                builder = builder.with_query_param("tailLines", std::to_string(req.tail_lines.value()));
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

    /// start_export — Start an async historical log export
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [CREATE]&lt;/code&gt;
    ///
    /// Starts an asynchronous export of the app&#39;s logs for the requested
    /// time range. The response is immediate (202 Accepted) with an
    /// &lt;code&gt;exportId&lt;/code&gt; the caller polls via
    /// &lt;code&gt;GET /logs/export/{exportId}&lt;/code&gt;.
    ///
    /// The time range must be RFC3339 UTC with a trailing &lt;code&gt;Z&lt;/code&gt;,
    /// must satisfy &lt;code&gt;endTime &amp;gt; startTime&lt;/code&gt;, cannot start in
    /// the future, and cannot exceed the configured max range (default
    /// 7 days). An &lt;code&gt;endTime&lt;/code&gt; after now is clamped to now.
    /// Included lines are those whose &lt;code&gt;timeUnixNano&lt;/code&gt; is in
    /// the half-open interval &lt;code&gt;[startTime, endTime)&lt;/code&gt; from
    /// the app&#39;s &lt;code&gt;service&lt;/code&gt; container only (same scope as
    /// live stream; sidecar and init containers are not exported).
    /// Glue &lt;code&gt;datehour&lt;/code&gt; is only a partition prune. Quotas:
    /// &lt;ul&gt;
    /// &lt;li&gt;Per-user quota per UTC day (default: 10)&lt;/li&gt;
    /// &lt;li&gt;Concurrent preparing exports per namespace (default: 3)&lt;/li&gt;
    /// &lt;/ul&gt;
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export
    [[nodiscard]] auto start_export(
        AppLogsStartExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelStartAppLogExportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelStartAppLogExportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelStartAppLogExportResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_export — Get one historical log export
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Returns the current status of an export job. On &lt;code&gt;ready&lt;/code&gt;
    /// and within the retention window, the response includes a
    /// presigned &lt;code&gt;downloadUrl&lt;/code&gt;. On &lt;code&gt;failed&lt;/code&gt;, a
    /// short &lt;code&gt;message&lt;/code&gt; is included. There is no
    /// &lt;code&gt;expired&lt;/code&gt; status; compare &lt;code&gt;expiresAt&lt;/code&gt; to
    /// the current time. Poll until &lt;code&gt;status&lt;/code&gt; is
    /// &lt;code&gt;ready&lt;/code&gt; or &lt;code&gt;failed&lt;/code&gt;.
    ///
    /// &lt;code&gt;downloadUrl&lt;/code&gt; is short-lived (default 15 minutes) and is
    /// issued once. The first successful call sets &lt;code&gt;downloadedAt&lt;/code&gt;.
    /// Later calls omit &lt;code&gt;downloadUrl&lt;/code&gt;. &lt;code&gt;expiresAt&lt;/code&gt;
    /// is how long the export stays downloadable before that first call
    /// (default 24 hours from the POST), not the lifetime of the URL.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `exportId`: Export job id returned by the POST endpoint
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export/{exportId}
    [[nodiscard]] auto get_export(
        AppLogsGetExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetAppLogExportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetAppLogExportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/export/{exportId}");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("exportId", req.export_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetAppLogExportResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_exports — List historical log exports for an app
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP [READ]&lt;/code&gt;
    ///
    /// Returns one page of export jobs for the app, newest first.
    /// Default page size is 5 (&lt;code&gt;?limit=5&amp;amp;offset=0&lt;/code&gt;);
    /// the hard cap is 20. The &lt;code&gt;paging&lt;/code&gt; object uses the
    /// same first/last/next/previous shape as other CSM lists.
    /// The response does not include a &lt;code&gt;downloadUrl&lt;/code&gt;.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name. Expected format: (^[A-Za-z](?:[A-Za-z0-9\-]*[A-Za-z0-9])?$)
    /// - `namespace`: Game namespace
    /// - `limit`: Page size. Default 5, max 20.
    /// - `offset`: Number of rows to skip. Default 0.
    ///
    /// GET /csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/exports
    [[nodiscard]] auto list_exports(
        AppLogsListExportsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListAppLogExportResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListAppLogExportResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v4/admin/namespaces/{namespace}/apps/{app}/logs/exports");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelListAppLogExportResponse>();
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

#endif // !ACCELBYTE_CSM_APP_LOGS_RESOURCE_H_