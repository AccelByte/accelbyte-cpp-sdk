// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_USER_DELETION_REQUESTS_RESOURCE_H_
#define ACCELBYTE_GDPR_USER_DELETION_REQUESTS_RESOURCE_H_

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

// UserDeletionRequestsSubmitRequest — Submits an account deletion request for the specified user
// POST /gdpr/public/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsSubmitRequest {
    // Required fields
    std::string user_id;
    std::string password;

    explicit UserDeletionRequestsSubmitRequest(std::string const& user_id, std::string const& password)
        : user_id(user_id), password(password) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserDeletionRequestsCancelAllRequest — Cancels a user's pending account deletion request
// DELETE /gdpr/public/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsCancelAllRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsCancelAllRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsGetRequest — Retrieves the account deletion status for the specified user
// GET /gdpr/public/namespaces/{namespace}/users/{userId}/deletions/status
struct UserDeletionRequestsGetRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsSubmitMyRequest — Submits an account deletion request for the current user
// POST /gdpr/public/users/me/deletions
struct UserDeletionRequestsSubmitMyRequest {
    // Required fields
    std::string platform_id;
    std::string platform_token;

    explicit UserDeletionRequestsSubmitMyRequest(std::string const& platform_id, std::string const& platform_token)
        : platform_id(platform_id), platform_token(platform_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsCancelAllMyRequest — Cancels the current user's pending account deletion request
// DELETE /gdpr/public/users/me/deletions
struct UserDeletionRequestsCancelAllMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsGetMyRequest — Retrieves the current user's account deletion status
// GET /gdpr/public/users/me/deletions/status
struct UserDeletionRequestsGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsSubmitHeadlessMyRequest — Submit my headless account deletion request
// POST /gdpr/public/users/me/headless/deletions
struct UserDeletionRequestsSubmitHeadlessMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsResource handles public-scoped user-deletion-requests operations.
class UserDeletionRequestsResource {
public:
    explicit UserDeletionRequestsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserDeletionRequestsResource(UserDeletionRequestsResource const&) = delete;
    UserDeletionRequestsResource(UserDeletionRequestsResource&&) = default;
    auto operator=(UserDeletionRequestsResource const&) -> UserDeletionRequestsResource& = delete;
    auto operator=(UserDeletionRequestsResource&&) -> UserDeletionRequestsResource& = default;
    ~UserDeletionRequestsResource() = default;

    /// submit — Submits an account deletion request for the specified user
    ///
    /// Submit user's account deletion request.
    /// Requires valid user access token and password
    /// Scope: account
    ///
    /// ### Request Header:
    /// - **Content-Type: application/x-www-form-urlencoded**
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `languageTag`: IETF language tag for the notification email, such as `en` or `fr`.
    /// - `password`: IAM password of the user
    ///
    /// POST /gdpr/public/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto submit(
        UserDeletionRequestsSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/deletions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_form_param("languageTag", req.language_tag.value());
            builder = builder.with_form_param("password", req.password);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRequestDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_all — Cancels a user's pending account deletion request
    ///
    /// Cancel user's account deletion request
    /// Requires valid user access token
    /// Scope: account
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /gdpr/public/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto cancel_all(
        UserDeletionRequestsCancelAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/deletions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// get — Retrieves the account deletion status for the specified user
    ///
    /// Retrieve specific user's account deletion status
    /// Requires valid user access token
    /// Scope: account
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /gdpr/public/namespaces/{namespace}/users/{userId}/deletions/status
    [[nodiscard]] auto get(
        UserDeletionRequestsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDeletionStatus, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDeletionStatus, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/deletions/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDeletionStatus>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit_my — Submits an account deletion request for the current user
    ///
    /// Submits an account deletion request for the current user. Requires a valid platform ID and platform token; for accounts not linked to a third-party platform, use the namespace-scoped deletion operation instead.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `platformToken`: Platform token of current logged platform
    ///
    /// POST /gdpr/public/users/me/deletions
    [[nodiscard]] auto submit_my(
        UserDeletionRequestsSubmitMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/deletions");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("platformId", req.platform_id);
            builder = builder.with_form_param("platformToken", req.platform_token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsRequestDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_all_my — Cancels the current user's pending account deletion request
    ///
    /// Cancel my account deletion request
    /// Requires valid user access token
    ///
    /// DELETE /gdpr/public/users/me/deletions
    [[nodiscard]] auto cancel_all_my(
        UserDeletionRequestsCancelAllMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/deletions");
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

    /// get_my — Retrieves the current user's account deletion status
    ///
    /// Retrieve my account deletion status
    /// Requires valid user access token
    ///
    /// GET /gdpr/public/users/me/deletions/status
    [[nodiscard]] auto get_my(
        UserDeletionRequestsGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDeletionStatus, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDeletionStatus, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/deletions/status");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDeletionStatus>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit_headless_my — Submit my headless account deletion request
    ///
    /// Submit an Account Deletion Request for headless account scenario (without a password).
    /// **Typically used by web portal** to invoke headless player GDPR using 3rd platform web authentication.
    /// Requires a valid access token and a fresh **gdpr_token** cookie (max-age 10 seconds).
    /// The gdpr_token is issued by the IAM service during 3rd platform web authentication.
    ///
    /// If a full account is available, use &lt;code&gt;POST /gdpr/public/namespaces/{namespace}/users/{userId}/deletions&lt;/code&gt; instead.
    ///
    /// POST /gdpr/public/users/me/headless/deletions
    [[nodiscard]] auto submit_headless_my(
        UserDeletionRequestsSubmitHeadlessMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/headless/deletions");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsRequestDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserDeletionRequestsListAllRequest — Retrieves all account deletion requests for a specified date
// GET /gdpr/admin/namespaces/{namespace}/deletions
struct UserDeletionRequestsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> request_date;
};

// UserDeletionRequestsGetRequest — Retrieves the account deletion request for a specific user
// GET /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsGetRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsSubmitRequest — Submits an account deletion request for a specific user
// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsSubmitRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsSubmitRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsCancelAllRequest — Cancels a user's pending account deletion request
// DELETE /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
struct UserDeletionRequestsCancelAllRequest {
    // Required fields
    std::string user_id;

    explicit UserDeletionRequestsCancelAllRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserDeletionRequestsResource handles admin-scoped user-deletion-requests operations.
class UserDeletionRequestsResource {
public:
    explicit UserDeletionRequestsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserDeletionRequestsResource(UserDeletionRequestsResource const&) = delete;
    UserDeletionRequestsResource(UserDeletionRequestsResource&&) = default;
    auto operator=(UserDeletionRequestsResource const&) -> UserDeletionRequestsResource& = delete;
    auto operator=(UserDeletionRequestsResource&&) -> UserDeletionRequestsResource& = default;
    ~UserDeletionRequestsResource() = default;

    /// list_all — Retrieves all account deletion requests for a specified date
    ///
    /// Lists account deletion requests across all users in the namespace for the specified date. Supports cursor-based pagination via the `after` and `before` query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `requestDate`: The day in UTC of the deletion request. format : YYYY-MM-DD. Default : today time in UTC.
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/deletions
    [[nodiscard]] auto list_all(
        UserDeletionRequestsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListDeletionDataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListDeletionDataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/deletions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.request_date.has_value())
                builder = builder.with_query_param("requestDate", req.request_date.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListDeletionDataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the account deletion request for a specific user
    ///
    /// Retrieve specific user's account deletion request
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto get(
        UserDeletionRequestsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDeletionData, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDeletionData, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/deletions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDeletionData>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit — Submits an account deletion request for a specific user
    ///
    /// Submit user's account deletion request.
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto submit(
        UserDeletionRequestsSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsRequestDeleteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/deletions");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsRequestDeleteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_all — Cancels a user's pending account deletion request
    ///
    /// Cancel user's account deletion request
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/users/{userId}/deletions
    [[nodiscard]] auto cancel_all(
        UserDeletionRequestsCancelAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/deletions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

} // namespace accelbyte::gdpr

#endif // !ACCELBYTE_GDPR_USER_DELETION_REQUESTS_RESOURCE_H_