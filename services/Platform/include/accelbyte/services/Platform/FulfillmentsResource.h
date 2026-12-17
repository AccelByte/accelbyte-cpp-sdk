// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_FULFILLMENTS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_FULFILLMENTS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// FulfillmentsRedeemCodeRequest — Redeems a campaign code for a user
// POST /platform/public/namespaces/{namespace}/users/{userId}/fulfillment/code
struct FulfillmentsRedeemCodeRequest {
    // Required fields
    std::string user_id;
    models::FulfillCodeRequest body;

    explicit FulfillmentsRedeemCodeRequest(std::string const& user_id, models::FulfillCodeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsResource handles public-scoped fulfillments operations.
class FulfillmentsResource {
public:
    explicit FulfillmentsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FulfillmentsResource(FulfillmentsResource const&) = delete;
    FulfillmentsResource(FulfillmentsResource&&) = default;
    auto operator=(FulfillmentsResource const&) -> FulfillmentsResource& = delete;
    auto operator=(FulfillmentsResource&&) -> FulfillmentsResource& = default;
    ~FulfillmentsResource() = default;

    /// redeem_code — Redeems a campaign code for a user
    ///
    /// Redeem campaign code, this api have rate limit, default: only allow request once per user in 2 seconds Other detail info: Returns: fulfillment result
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/public/namespaces/{namespace}/users/{userId}/fulfillment/code
    [[nodiscard]] auto redeem_code(
        FulfillmentsRedeemCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/fulfillment/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// FulfillmentsGetHistoryRequest — Queries fulfillment histories in the namespace
// GET /platform/admin/namespaces/{namespace}/fulfillment/history
struct FulfillmentsGetHistoryRequest {
    // Required fields
    std::string user_id;

    explicit FulfillmentsGetHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
};

// FulfillmentsRedeemCodeRequest — Redeems a campaign code for a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/code
struct FulfillmentsRedeemCodeRequest {
    // Required fields
    std::string user_id;
    models::FulfillCodeRequest body;

    explicit FulfillmentsRedeemCodeRequest(std::string const& user_id, models::FulfillCodeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsCheckRequest — Checks fulfillment items before processing
// POST /platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/preCheck
struct FulfillmentsCheckRequest {
    // Required fields
    std::string user_id;
    models::PreCheckFulfillmentRequest body;

    explicit FulfillmentsCheckRequest(std::string const& user_id, models::PreCheckFulfillmentRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsListRequest — Lists fulfillments in a namespace
// GET /platform/v2/admin/namespaces/{namespace}/fulfillments
struct FulfillmentsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> start_time;
    std::optional<std::string> state;
    std::optional<std::string> transaction_id;
    std::optional<std::string> user_id;
};

// FulfillmentsBulkGrantRequest — Fulfill multiple transactions
// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/bulk
struct FulfillmentsBulkGrantRequest {
    // Required fields
    std::string user_id;
    std::vector<models::FulfillmentV3Request> body;

    explicit FulfillmentsBulkGrantRequest(std::string const& user_id, std::vector<models::FulfillmentV3Request> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsGrantTransactionRequest — Fulfills items for a transaction
// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}
struct FulfillmentsGrantTransactionRequest {
    // Required fields
    std::string transaction_id;
    std::string user_id;
    models::FulfillmentV2Request body;

    explicit FulfillmentsGrantTransactionRequest(std::string const& transaction_id, std::string const& user_id, models::FulfillmentV2Request const& body)
        : transaction_id(transaction_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsGetLatestHistoryRequest — Get latest execution history of a fulfilled transaction
// GET /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/history/latest
struct FulfillmentsGetLatestHistoryRequest {
    // Required fields
    std::string transaction_id;
    std::string user_id;

    explicit FulfillmentsGetLatestHistoryRequest(std::string const& transaction_id, std::string const& user_id)
        : transaction_id(transaction_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsRetryRequest — Retries a fulfillment by transaction ID
// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/retry
struct FulfillmentsRetryRequest {
    // Required fields
    std::string transaction_id;
    std::string user_id;

    explicit FulfillmentsRetryRequest(std::string const& transaction_id, std::string const& user_id)
        : transaction_id(transaction_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsRevokeRequest — Revokes items for a transaction
// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/revoke
struct FulfillmentsRevokeRequest {
    // Required fields
    std::string transaction_id;
    std::string user_id;

    explicit FulfillmentsRevokeRequest(std::string const& transaction_id, std::string const& user_id)
        : transaction_id(transaction_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FulfillmentsResource handles admin-scoped fulfillments operations.
class FulfillmentsResource {
public:
    explicit FulfillmentsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FulfillmentsResource(FulfillmentsResource const&) = delete;
    FulfillmentsResource(FulfillmentsResource&&) = default;
    auto operator=(FulfillmentsResource const&) -> FulfillmentsResource& = delete;
    auto operator=(FulfillmentsResource&&) -> FulfillmentsResource& = default;
    ~FulfillmentsResource() = default;

    /// get_history — Queries fulfillment histories in the namespace
    ///
    /// Lists fulfillment histories for the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:FULFILLMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Fulfillment status to filter results by.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/fulfillment/history
    [[nodiscard]] auto get_history(
        FulfillmentsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/fulfillment/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("userId", req.user_id);
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// redeem_code — Redeems a campaign code for a user
    ///
    /// Redeem campaign code. Other detail info: Returns: fulfillment result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/code
    [[nodiscard]] auto redeem_code(
        FulfillmentsRedeemCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check — Checks fulfillment items before processing
    ///
    /// Retrieve and check fulfillment items based on the provided request. Other detail info: Returns: list of fulfillment items
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/preCheck
    [[nodiscard]] auto check(
        FulfillmentsCheckRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FulfillmentItem>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FulfillmentItem>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/fulfillment/preCheck");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::FulfillmentItem>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists fulfillments in a namespace
    ///
    /// [Not supported yet in AGS Shared Cloud] Lists fulfillments in a namespace within a time range. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:FULFILLMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `state`: Fulfillment state to filter by.
    /// - `transactionId`: Transaction ID to filter by.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/v2/admin/namespaces/{namespace}/fulfillments
    [[nodiscard]] auto list(
        FulfillmentsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/v2/admin/namespaces/{namespace}/fulfillments");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.state.has_value())
                builder = builder.with_query_param("state", req.state.value());
            if (req.transaction_id.has_value())
                builder = builder.with_query_param("transactionId", req.transaction_id.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FulfillmentPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_grant — Fulfill multiple transactions
    ///
    /// Fulfill multiple transactions.&lt;br&gt;Other detail info: &lt;ul&gt;&lt;li&gt;&lt;i&gt;Request body&lt;/i&gt;: list of fulfillment v3 requests. storeId, region, language, and entitlementCollectionId can be ignored.&lt;/li&gt;&lt;li&gt;SUBSCRIPTION, SEASON (Season Pass and Season Tier), and EXTENSION items support fulfillment only; revocation is not currently supported.&lt;/li&gt;&lt;li&gt;&lt;i&gt;Returns&lt;/i&gt;: list of fulfillment v2 results. Each result contains summaries only for grants executed by this invocation, not previous attempts.&lt;/li&gt;&lt;/ul&gt;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [UPDATE]
    ///
    /// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/bulk
    [[nodiscard]] auto bulk_grant(
        FulfillmentsBulkGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::FulfillmentV2Result>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::FulfillmentV2Result>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::FulfillmentV2Result>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_transaction — Fulfills items for a transaction
    ///
    /// [Not supported yet in AGS Shared Cloud] Fulfills items for a transaction ID. The storeId, region, language, and entitlementCollectionId fields in the input are not used.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `transactionId`: Transaction ID.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}
    [[nodiscard]] auto grant_transaction(
        FulfillmentsGrantTransactionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentV2Result, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentV2Result, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("transactionId", req.transaction_id);
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentV2Result>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_latest_history — Get latest execution history of a fulfilled transaction
    ///
    /// Returns the history referenced by the latest action of a currently FULFILLED transaction. Does not aggregate previous attempts or return revoked grants. Intended for caller recovery after a no-op retry.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [READ]
    ///
    /// GET /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/history/latest
    [[nodiscard]] auto get_latest_history(
        FulfillmentsGetLatestHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentHistoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentHistoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/history/latest");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("transactionId", req.transaction_id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentHistoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// retry — Retries a fulfillment by transaction ID
    ///
    /// [Not supported yet in AGS Shared Cloud] Retries a fulfillment by transaction ID without resending the original request data.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `transactionId`: Transaction ID.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/retry
    [[nodiscard]] auto retry(
        FulfillmentsRetryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FulfillmentV2Result, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FulfillmentV2Result, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/retry");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("transactionId", req.transaction_id);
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
                return nlohmann::json::parse(resp.body).get<models::FulfillmentV2Result>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke — Revokes items for a transaction
    ///
    /// [Not supported yet in AGS Shared Cloud] Revokes items associated with a transaction ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FULFILLMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `transactionId`: Transaction ID.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/revoke
    [[nodiscard]] auto revoke(
        FulfillmentsRevokeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevokeFulfillmentV2Result, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevokeFulfillmentV2Result, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v3/admin/namespaces/{namespace}/users/{userId}/fulfillments/{transactionId}/revoke");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("transactionId", req.transaction_id);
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
                return nlohmann::json::parse(resp.body).get<models::RevokeFulfillmentV2Result>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_FULFILLMENTS_RESOURCE_H_