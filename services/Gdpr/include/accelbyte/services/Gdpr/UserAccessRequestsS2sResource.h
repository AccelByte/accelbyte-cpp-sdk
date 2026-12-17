// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_S2S_RESOURCE_H_
#define ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_S2S_RESOURCE_H_

#include "models/GdprModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::gdpr {

namespace admin {

// UserAccessRequestsS2sListFinishedRequest — Lists finished personal data requests within a time range
// GET /gdpr/s2s/namespaces/{namespace}/requests/finished
struct UserAccessRequestsS2sListFinishedRequest {
    // Required fields
    std::string end;
    std::string start;

    explicit UserAccessRequestsS2sListFinishedRequest(std::string const& end, std::string const& start)
        : end(end), start(start) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsS2sGetRequest — Retrieves a personal data request by its ID
// GET /gdpr/s2s/namespaces/{namespace}/requests/{requestId}
struct UserAccessRequestsS2sGetRequest {
    // Required fields
    std::string request_id;

    explicit UserAccessRequestsS2sGetRequest(std::string const& request_id)
        : request_id(request_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsS2sSubmitRequest — Submits a personal data retrieval request via server-to-server
// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/requests
struct UserAccessRequestsS2sSubmitRequest {
    // Required fields
    std::string user_id;

    explicit UserAccessRequestsS2sSubmitRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsS2sGenerateDownloadUrlRequest — Generates a personal data download URL via server-to-server
// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
struct UserAccessRequestsS2sGenerateDownloadUrlRequest {
    // Required fields
    std::string request_date;
    std::string user_id;

    explicit UserAccessRequestsS2sGenerateDownloadUrlRequest(std::string const& request_date, std::string const& user_id)
        : request_date(request_date), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsS2sResource handles admin-scoped user-access-requests-s2s operations.
class UserAccessRequestsS2sResource {
public:
    explicit UserAccessRequestsS2sResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserAccessRequestsS2sResource(UserAccessRequestsS2sResource const&) = delete;
    UserAccessRequestsS2sResource(UserAccessRequestsS2sResource&&) = default;
    auto operator=(UserAccessRequestsS2sResource const&) -> UserAccessRequestsS2sResource& = delete;
    auto operator=(UserAccessRequestsS2sResource&&) -> UserAccessRequestsS2sResource& = default;
    ~UserAccessRequestsS2sResource() = default;

    /// list_finished — Lists finished personal data requests within a time range
    ///
    /// Lists finished personal data requests based on the specified time interval. The response excludes requests with status Pending, In-Progress, or Canceled.
    ///
    /// For deleted accounts, the system anonymizes the user ID in the response.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:S2S:INFORMATION:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `end`: Finished end time (RFC3339 format, example: 2024-01-01T01:30:59.12Z). Cannot exceed current time. End time is exclusive
    /// - `start`: Finished start time (RFC3339 format, example: 2024-01-01T01:30:59.12Z). Start time is inclusive
    ///
    /// GET /gdpr/s2s/namespaces/{namespace}/requests/finished
    [[nodiscard]] auto list_finished(
        UserAccessRequestsS2sListFinishedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoListFinishedDataRequests, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoListFinishedDataRequests, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/requests/finished");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("end", req.end);
            builder = builder.with_query_param("start", req.start);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DtoListFinishedDataRequests>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a personal data request by its ID
    ///
    /// Retrieves a personal data request by its ID. When the request is complete, returns a download URL for the data package.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:S2S:INFORMATION:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestId`: Unique identifier of the personal data request.
    ///
    /// GET /gdpr/s2s/namespaces/{namespace}/requests/{requestId}
    [[nodiscard]] auto get(
        UserAccessRequestsS2sGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoS2SDataRequestSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoS2SDataRequestSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/requests/{requestId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestId", req.request_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DtoS2SDataRequestSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit — Submits a personal data retrieval request via server-to-server
    ///
    /// Submits a personal data retrieval request for the specified user. The service accepts only publisher user IDs, not game user IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:S2S:INFORMATION:USER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/requests
    [[nodiscard]] auto submit(
        UserAccessRequestsS2sSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsS2SDataRetrievalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsS2SDataRetrievalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/users/{userId}/requests");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsS2SDataRetrievalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_download_url — Generates a personal data download URL via server-to-server
    ///
    /// Generates a download URL for the requested personal data. The service accepts only publisher user IDs, not game user IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:S2S:INFORMATION:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestDate`: Request date in RFC3339 format
    /// - `userId`: AccelByte user ID
    ///
    /// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
    [[nodiscard]] auto generate_download_url(
        UserAccessRequestsS2sGenerateDownloadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsS2SUserDataURL, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsS2SUserDataURL, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestDate", req.request_date);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsS2SUserDataURL>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::gdpr

#endif // !ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_S2S_RESOURCE_H_