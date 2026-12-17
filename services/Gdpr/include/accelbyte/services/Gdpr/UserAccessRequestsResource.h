// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_RESOURCE_H_
#define ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_RESOURCE_H_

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

// UserAccessRequestsListRequest — Retrieves personal data requests for the specified user
// GET /gdpr/public/namespaces/{namespace}/users/{userId}/requests
struct UserAccessRequestsListRequest {
    // Required fields
    std::string user_id;

    explicit UserAccessRequestsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UserAccessRequestsSubmitRequest — Submits a personal data retrieval request for the specified user
// POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests
struct UserAccessRequestsSubmitRequest {
    // Required fields
    std::string user_id;
    std::string password;

    explicit UserAccessRequestsSubmitRequest(std::string const& user_id, std::string const& password)
        : user_id(user_id), password(password) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserAccessRequestsCancelRequest — Cancels a user's pending personal data request
// DELETE /gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}
struct UserAccessRequestsCancelRequest {
    // Required fields
    std::string request_date;
    std::string user_id;

    explicit UserAccessRequestsCancelRequest(std::string const& request_date, std::string const& user_id)
        : request_date(request_date), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsGenerateDownloadUrlRequest — Generates a personal data download URL for the specified request
// POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
struct UserAccessRequestsGenerateDownloadUrlRequest {
    // Required fields
    std::string request_date;
    std::string user_id;
    std::string password;

    explicit UserAccessRequestsGenerateDownloadUrlRequest(std::string const& request_date, std::string const& user_id, std::string const& password)
        : request_date(request_date), user_id(user_id), password(password) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsSubmitHeadlessMyRequest — Submit my headless personal data request
// POST /gdpr/public/users/me/headless/requests
struct UserAccessRequestsSubmitHeadlessMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> email;
    std::optional<std::string> language_tag;
};

// UserAccessRequestsGenerateHeadlessDownloadUrlMyRequest — Generate my headless personal data download url
// POST /gdpr/public/users/me/headless/requests/{requestDate}/generate
struct UserAccessRequestsGenerateHeadlessDownloadUrlMyRequest {
    // Required fields
    std::string request_date;

    explicit UserAccessRequestsGenerateHeadlessDownloadUrlMyRequest(std::string const& request_date)
        : request_date(request_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsListMyRequest — Get my personal data requests
// GET /gdpr/public/users/me/requests
struct UserAccessRequestsListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsSubmitMyRequest — Submit my personal data request
// POST /gdpr/public/users/me/requests
struct UserAccessRequestsSubmitMyRequest {
    // Required fields
    std::string platform_id;
    std::string platform_token;

    explicit UserAccessRequestsSubmitMyRequest(std::string const& platform_id, std::string const& platform_token)
        : platform_id(platform_id), platform_token(platform_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> email;
    std::optional<std::string> language_tag;
};

// UserAccessRequestsCancelMyRequest — Cancel my personal data request
// DELETE /gdpr/public/users/me/requests/{requestDate}
struct UserAccessRequestsCancelMyRequest {
    // Required fields
    std::string request_date;

    explicit UserAccessRequestsCancelMyRequest(std::string const& request_date)
        : request_date(request_date) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsResource handles public-scoped user-access-requests operations.
class UserAccessRequestsResource {
public:
    explicit UserAccessRequestsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserAccessRequestsResource(UserAccessRequestsResource const&) = delete;
    UserAccessRequestsResource(UserAccessRequestsResource&&) = default;
    auto operator=(UserAccessRequestsResource const&) -> UserAccessRequestsResource& = delete;
    auto operator=(UserAccessRequestsResource&&) -> UserAccessRequestsResource& = default;
    ~UserAccessRequestsResource() = default;

    /// list — Retrieves personal data requests for the specified user
    ///
    /// Lists personal data requests for the specified user. Supports offset-based pagination using the `limit` and `offset` parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /gdpr/public/namespaces/{namespace}/users/{userId}/requests
    [[nodiscard]] auto list(
        UserAccessRequestsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/requests");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserPersonalDataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit — Submits a personal data retrieval request for the specified user
    ///
    /// Submit personal data retrieval request.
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
    /// POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests
    [[nodiscard]] auto submit(
        UserAccessRequestsSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/requests");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDataRetrievalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel — Cancels a user's pending personal data request
    ///
    /// Cancel user's personal data requests
    /// Requires valid user access token
    /// Scope: account
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestDate`: Request date in RFC3339 format
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}
    [[nodiscard]] auto cancel(
        UserAccessRequestsCancelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestDate", req.request_date);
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

    /// generate_download_url — Generates a personal data download URL for the specified request
    ///
    /// Generates a download URL for the requested personal data. The caller must be authenticated with a valid user access token.
    ///
    /// ### Request Header:
    /// - **Content-Type: application/x-www-form-urlencoded**
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestDate`: Request date in RFC3339 format
    /// - `userId`: AccelByte user ID
    /// - `password`: IAM password of the user
    ///
    /// POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
    [[nodiscard]] auto generate_download_url(
        UserAccessRequestsGenerateDownloadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestDate", req.request_date);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("password", req.password);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserDataURL>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit_headless_my — Submit my headless personal data request
    ///
    /// Submit a Personal Data Request for headless account scenario (without a password).
    /// **Typically used by web portal** to invoke headless player GDPR using 3rd platform web authentication.
    /// Requires a valid access token and a fresh **gdpr_token** cookie (max-age 5 minutes).
    /// The gdpr_token is issued by the IAM service during 3rd platform web authentication.
    ///
    /// If a full account is available, use &lt;code&gt;POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests&lt;/code&gt; instead.
    ///
    /// ### Request Header:
    /// - **Content-Type: application/x-www-form-urlencoded**
    ///
    /// Request fields:
    ///
    /// - `email`: Email address to receive notifications and download links when the generated data is ready.
    /// - `languageTag`: Language tag for the notification email
    ///
    /// POST /gdpr/public/users/me/headless/requests
    [[nodiscard]] auto submit_headless_my(
        UserAccessRequestsSubmitHeadlessMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/headless/requests");
            builder = builder.with_bearer_token();
            if (req.email.has_value())
                builder = builder.with_form_param("email", req.email.value());
            if (req.language_tag.has_value())
                builder = builder.with_form_param("languageTag", req.language_tag.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDataRetrievalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_headless_download_url_my — Generate my headless personal data download url
    ///
    /// Generate a download url for a completed Personal Data Request for headless account scenario (without a password).
    /// **Typically used by web portal** to invoke headless player GDPR using 3rd platform web authentication.
    /// Requires a valid access token and a fresh **gdpr_token** cookie (max-age 5 minutes).
    /// The gdpr_token is issued by the IAM service during 3rd platform web authentication.
    ///
    /// If a full account is available, use &lt;code&gt;POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate&lt;/code&gt; instead.
    ///
    /// Request fields:
    ///
    /// - `requestDate`: Request date in RFC3339 format
    ///
    /// POST /gdpr/public/users/me/headless/requests/{requestDate}/generate
    [[nodiscard]] auto generate_headless_download_url_my(
        UserAccessRequestsGenerateHeadlessDownloadUrlMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/headless/requests/{requestDate}/generate");
            builder = builder.with_path_param("requestDate", req.request_date);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserDataURL>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my — Get my personal data requests
    ///
    /// List my personal data requests. Requires a valid access token.
    ///
    /// GET /gdpr/public/users/me/requests
    [[nodiscard]] auto list_my(
        UserAccessRequestsListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/requests");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserPersonalDataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit_my — Submit my personal data request
    ///
    /// Submit a Personal Data Request authenticated by a platform token.
    /// Requires a valid access token.
    ///
    /// This endpoint is intended for **in-game use** only and requires a valid platformId and platform token.
    /// If a full account is available, use &lt;code&gt;POST /gdpr/public/namespaces/{namespace}/users/{userId}/requests&lt;/code&gt; instead.
    ///
    /// ### Request Header:
    /// - **Content-Type: application/x-www-form-urlencoded**
    ///
    /// Request fields:
    ///
    /// - `email`: Email address to receive notifications and download links when the generated data is ready.
    /// - `languageTag`: Language tag for the notification email
    /// - `platformId`: Platform ID
    /// - `platformToken`: Platform token
    ///
    /// POST /gdpr/public/users/me/requests
    [[nodiscard]] auto submit_my(
        UserAccessRequestsSubmitMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/requests");
            builder = builder.with_bearer_token();
            if (req.email.has_value())
                builder = builder.with_form_param("email", req.email.value());
            if (req.language_tag.has_value())
                builder = builder.with_form_param("languageTag", req.language_tag.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsDataRetrievalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_my — Cancel my personal data request
    ///
    /// Cancel a pending Personal Data Request by its request date. Requires a valid access token.
    ///
    /// Request fields:
    ///
    /// - `requestDate`: Request date (RFC3339 format)
    ///
    /// DELETE /gdpr/public/users/me/requests/{requestDate}
    [[nodiscard]] auto cancel_my(
        UserAccessRequestsCancelMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/public/users/me/requests/{requestDate}");
            builder = builder.with_path_param("requestDate", req.request_date);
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

namespace admin {

// UserAccessRequestsListAllRequest — Lists personal data requests across the namespace
// GET /gdpr/admin/namespaces/{namespace}/requests
struct UserAccessRequestsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> request_date;
};

// UserAccessRequestsListRequest — Retrieves personal data requests for a specific user
// GET /gdpr/admin/namespaces/{namespace}/users/{userId}/requests
struct UserAccessRequestsListRequest {
    // Required fields
    std::string user_id;

    explicit UserAccessRequestsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UserAccessRequestsSubmitRequest — Submits a personal data retrieval request for a user
// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/requests
struct UserAccessRequestsSubmitRequest {
    // Required fields
    std::string user_id;

    explicit UserAccessRequestsSubmitRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> password;
};

// UserAccessRequestsCancelRequest — Cancels a user's pending personal data request
// DELETE /gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}
struct UserAccessRequestsCancelRequest {
    // Required fields
    std::string request_date;
    std::string user_id;

    explicit UserAccessRequestsCancelRequest(std::string const& request_date, std::string const& user_id)
        : request_date(request_date), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserAccessRequestsGenerateDownloadUrlRequest — Generates a personal data download URL for the specified request
// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
struct UserAccessRequestsGenerateDownloadUrlRequest {
    // Required fields
    std::string request_date;
    std::string user_id;

    explicit UserAccessRequestsGenerateDownloadUrlRequest(std::string const& request_date, std::string const& user_id)
        : request_date(request_date), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> password;
};

// UserAccessRequestsResource handles admin-scoped user-access-requests operations.
class UserAccessRequestsResource {
public:
    explicit UserAccessRequestsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserAccessRequestsResource(UserAccessRequestsResource const&) = delete;
    UserAccessRequestsResource(UserAccessRequestsResource&&) = default;
    auto operator=(UserAccessRequestsResource const&) -> UserAccessRequestsResource& = delete;
    auto operator=(UserAccessRequestsResource&&) -> UserAccessRequestsResource& = default;
    ~UserAccessRequestsResource() = default;

    /// list_all — Lists personal data requests across the namespace
    ///
    /// Lists personal data requests across all users in the namespace for the specified date. Supports offset-based pagination using the `limit` and `offset` parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `requestDate`: Request date with format YYYY-MM-DD. Default value today UTC
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/requests
    [[nodiscard]] auto list_all(
        UserAccessRequestsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListPersonalDataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListPersonalDataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/requests");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListPersonalDataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves personal data requests for a specific user
    ///
    /// Lists personal data requests for the specified user. Supports offset-based pagination using the `limit` and `offset` parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /gdpr/admin/namespaces/{namespace}/users/{userId}/requests
    [[nodiscard]] auto list(
        UserAccessRequestsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserPersonalDataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/requests");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserPersonalDataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit — Submits a personal data retrieval request for a user
    ///
    /// Submits a personal data retrieval request for the specified user.
    ///
    /// ### Request Header:
    /// - **Content-Type: application/x-www-form-urlencoded**
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `password`: IAM password of the user, required if admin requests their own data
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/requests
    [[nodiscard]] auto submit(
        UserAccessRequestsSubmitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsDataRetrievalResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/requests");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.password.has_value())
                builder = builder.with_form_param("password", req.password.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsDataRetrievalResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel — Cancels a user's pending personal data request
    ///
    /// Cancel user's personal data requests
    /// Scope: account
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestDate`: Request date in RFC3339 format
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}
    [[nodiscard]] auto cancel(
        UserAccessRequestsCancelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestDate", req.request_date);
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

    /// generate_download_url — Generates a personal data download URL for the specified request
    ///
    /// Generates a download URL for the requested personal data. When the requesting admin is the same user as the target, the admin must provide the password parameter.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestDate`: Request date in RFC3339 format
    /// - `userId`: AccelByte user ID
    /// - `password`: Required when the requesting admin is the same user as the target.
    ///
    /// POST /gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate
    [[nodiscard]] auto generate_download_url(
        UserAccessRequestsGenerateDownloadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserDataURL, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/gdpr/admin/namespaces/{namespace}/users/{userId}/requests/{requestDate}/generate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestDate", req.request_date);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.password.has_value())
                builder = builder.with_form_param("password", req.password.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUserDataURL>();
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

#endif // !ACCELBYTE_GDPR_USER_ACCESS_REQUESTS_RESOURCE_H_