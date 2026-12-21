// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_USER_DELETION_REQUESTS_S2S_RESOURCE_H_
#define ACCELBYTE_GDPR_USER_DELETION_REQUESTS_S2S_RESOURCE_H_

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

// UserDeletionRequestsS2sListFinishedRequest — Lists finished account deletion requests within a time range
// GET /gdpr/s2s/namespaces/{namespace}/deletions/finished
struct UserDeletionRequestsS2sListFinishedRequest {
    // Required fields
    std::string end;
    std::string start;

    explicit UserDeletionRequestsS2sListFinishedRequest(std::string const& end, std::string const& start)
        : end(end), start(start) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsS2sSubmitRequest — Submits a user's account deletion request via server-to-server
// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsS2sSubmitRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsS2sSubmitRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsS2sResource handles admin-scoped user-deletion-requests-s2s operations.
class UserDeletionRequestsS2sResource {
public:
    explicit UserDeletionRequestsS2sResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserDeletionRequestsS2sResource(UserDeletionRequestsS2sResource const&) = delete;
    UserDeletionRequestsS2sResource(UserDeletionRequestsS2sResource&&) = default;
    auto operator=(UserDeletionRequestsS2sResource const&) -> UserDeletionRequestsS2sResource& = delete;
    auto operator=(UserDeletionRequestsS2sResource&&) -> UserDeletionRequestsS2sResource& = default;
    ~UserDeletionRequestsS2sResource() = default;

    /// list_finished — Lists finished account deletion requests within a time range
    ///
    /// Lists finished account deletion requests based on the specified time interval. The response excludes requests with status Request, Pending, or In-Progress.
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
    /// GET /gdpr/s2s/namespaces/{namespace}/deletions/finished
    [[nodiscard]] auto list_finished(
        UserDeletionRequestsS2sListFinishedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DtoListFinishedDataDeletion, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DtoListFinishedDataDeletion, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/deletions/finished");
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
                return nlohmann::json::parse(resp.body).get<models::DtoListFinishedDataDeletion>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit — Submits a user's account deletion request via server-to-server
    ///
    /// Submits an account deletion request for the specified user. The service accepts only publisher user IDs, not game user IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:S2S:INFORMATION:USER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /gdpr/s2s/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto submit(
        UserDeletionRequestsS2sSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsS2SRequestDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsS2SRequestDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/s2s/namespaces/{namespace}/users/{userId}/deletions");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsS2SRequestDeleteResponse>();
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

#endif // !ACCELBYTE_GDPR_USER_DELETION_REQUESTS_S2S_RESOURCE_H_