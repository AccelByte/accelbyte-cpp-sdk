// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_ORDERS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_ORDERS_RESOURCE_H_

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

// OrdersListUserRequest — Lists a user's orders
// GET /platform/public/namespaces/{namespace}/users/{userId}/orders
struct OrdersListUserRequest {
    // Required fields
    std::string user_id;

    explicit OrdersListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> discounted;
    std::optional<std::string> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
};

// OrdersCreateRequest — Creates an order for a user
// POST /platform/public/namespaces/{namespace}/users/{userId}/orders
struct OrdersCreateRequest {
    // Required fields
    std::string user_id;
    models::OrderCreate body;

    explicit OrdersCreateRequest(std::string const& user_id, models::OrderCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersPreviewPriceRequest — Previews an order price after applying a discount code
// POST /platform/public/namespaces/{namespace}/users/{userId}/orders/discount/preview
struct OrdersPreviewPriceRequest {
    // Required fields
    std::string user_id;
    models::OrderDiscountPreviewRequest body;

    explicit OrdersPreviewPriceRequest(std::string const& user_id, models::OrderDiscountPreviewRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetUserRequest — Retrieves a user order by order number
// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}
struct OrdersGetUserRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersGetUserRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersCancelRequest — Cancels a user order
// PUT /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/cancel
struct OrdersCancelRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersCancelRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetHistoryRequest — Retrieves the history of a user order
// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history
struct OrdersGetHistoryRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersGetHistoryRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersDownloadReceiptRequest — Downloads the receipt PDF for a user order
// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf
struct OrdersDownloadReceiptRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersDownloadReceiptRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersResource handles public-scoped orders operations.
class OrdersResource {
public:
    explicit OrdersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    OrdersResource(OrdersResource const&) = delete;
    OrdersResource(OrdersResource&&) = default;
    auto operator=(OrdersResource const&) -> OrdersResource& = delete;
    auto operator=(OrdersResource&&) -> OrdersResource& = default;
    ~OrdersResource() = default;

    /// list_user — Lists a user's orders
    ///
    /// Lists a user's orders sorted by most recent. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `discounted`: Filters to only return discounted orders.
    /// - `itemId`: Item ID to filter orders by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Order status to filter by.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/orders
    [[nodiscard]] auto list_user(
        OrdersListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.discounted.has_value())
                builder = builder.with_query_param("discounted", req.discounted.value() ? "true" : "false");
            if (req.item_id.has_value())
                builder = builder.with_query_param("itemId", req.item_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::OrderPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an order for a user
    ///
    /// Creates an order and returns the checkout link and payment token. Users with the SANDBOX permission create sandbox orders, which skip real payment for xsolla and alipay, and skip price validation for wxpay.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/public/namespaces/{namespace}/users/{userId}/orders
    [[nodiscard]] auto create(
        OrdersCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders");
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// preview_price — Previews an order price after applying a discount code
    ///
    /// Calculates the order price after applying a discount code. Does not perform full order validation; only validates the discount code and computes the discounted price.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/public/namespaces/{namespace}/users/{userId}/orders/discount/preview
    [[nodiscard]] auto preview_price(
        OrdersPreviewPriceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderDiscountPreviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderDiscountPreviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders/discount/preview");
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
                return nlohmann::json::parse(resp.body).get<models::OrderDiscountPreviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user — Retrieves a user order by order number
    ///
    /// Get user order. Other detail info: Returns: get order
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}
    [[nodiscard]] auto get_user(
        OrdersGetUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel — Cancels a user order
    ///
    /// Cancel user order. Other detail info: Returns: cancelled order
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/cancel
    [[nodiscard]] auto cancel(
        OrdersCancelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/cancel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves the history of a user order
    ///
    /// Get user order histories. Other detail info: Returns: get order history
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history
    [[nodiscard]] auto get_history(
        OrdersGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::OrderHistoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::OrderHistoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::OrderHistoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// download_receipt — Downloads the receipt PDF for a user order
    ///
    /// Download user order receipt by orderNo. Other detail info: Returns: order receipt pdf
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf
    [[nodiscard]] auto download_receipt(
        OrdersDownloadReceiptRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// OrdersListRequest — Queries orders in a namespace
// GET /platform/admin/namespaces/{namespace}/orders
struct OrdersListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::vector<std::string>> order_nos;
    std::optional<std::string> sort_by;
    std::optional<std::string> start_time;
    std::optional<std::string> status;
    std::optional<bool> with_total;
};

// OrdersGetStatisticsRequest — Retrieves order statistics for a namespace
// GET /platform/admin/namespaces/{namespace}/orders/stats
struct OrdersGetStatisticsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetRequest — Retrieves an order by order number
// GET /platform/admin/namespaces/{namespace}/orders/{orderNo}
struct OrdersGetRequest {
    // Required fields
    std::string order_no;

    explicit OrdersGetRequest(std::string const& order_no)
        : order_no(order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersRefundRequest — Refunds an order
// PUT /platform/admin/namespaces/{namespace}/orders/{orderNo}/refund
struct OrdersRefundRequest {
    // Required fields
    std::string order_no;
    models::OrderRefundCreate body;

    explicit OrdersRefundRequest(std::string const& order_no, models::OrderRefundCreate const& body)
        : order_no(order_no), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersListUserRequest — Queries orders for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders
struct OrdersListUserRequest {
    // Required fields
    std::string user_id;

    explicit OrdersListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> discounted;
    std::optional<std::string> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
};

// OrdersCreateRequest — Creates an order for a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/orders
struct OrdersCreateRequest {
    // Required fields
    std::string user_id;
    models::AdminOrderCreate body;

    explicit OrdersCreateRequest(std::string const& user_id, models::AdminOrderCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetItemCountRequest — Retrieves the count of purchased items for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/countOfItem
struct OrdersGetItemCountRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit OrdersGetItemCountRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetUserRequest — Retrieves an order
// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}
struct OrdersGetUserRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersGetUserRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersUpdateStatusRequest — Updates the status of an order
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}
struct OrdersUpdateStatusRequest {
    // Required fields
    std::string order_no;
    std::string user_id;
    models::OrderUpdate body;

    explicit OrdersUpdateStatusRequest(std::string const& order_no, std::string const& user_id, models::OrderUpdate const& body)
        : order_no(order_no), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGrantRequest — Fulfills a charged but unfulfilled order
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/fulfill
struct OrdersGrantRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersGrantRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersGetHistoryRequest — Retrieves order history for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history
struct OrdersGetHistoryRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersGetHistoryRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersProcessNotificationRequest — Processes a payment notification webhook
// POST /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/notifications
struct OrdersProcessNotificationRequest {
    // Required fields
    std::string order_no;
    std::string user_id;
    models::TradeNotification body;

    explicit OrdersProcessNotificationRequest(std::string const& order_no, std::string const& user_id, models::TradeNotification const& body)
        : order_no(order_no), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersDownloadReceiptRequest — Downloads an order receipt as PDF
// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf
struct OrdersDownloadReceiptRequest {
    // Required fields
    std::string order_no;
    std::string user_id;

    explicit OrdersDownloadReceiptRequest(std::string const& order_no, std::string const& user_id)
        : order_no(order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// OrdersSyncRequest — Syncs orders within a time range
// GET /platform/admin/orders
struct OrdersSyncRequest {
    // Required fields
    std::string end;
    std::string start;

    explicit OrdersSyncRequest(std::string const& end, std::string const& start)
        : end(end), start(start) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> next_evaluated_key;
};

// OrdersResource handles admin-scoped orders operations.
class OrdersResource {
public:
    explicit OrdersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    OrdersResource(OrdersResource const&) = delete;
    OrdersResource(OrdersResource&&) = default;
    auto operator=(OrdersResource const&) -> OrdersResource& = delete;
    auto operator=(OrdersResource&&) -> OrdersResource& = default;
    ~OrdersResource() = default;

    /// list — Queries orders in a namespace
    ///
    /// Queries orders in the namespace. Filters by status, order numbers, and time range. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `orderNos`: Comma-separated list of order numbers to filter by.
    /// - `sortBy`: Default is createdTime:desc, support sort group, e.g. sortBy=status:asc,createdTime:desc
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `status`: Order status filter (e.g., INIT, CHARGED, FULFILLED, REFUNDED).
    /// - `withTotal`: Return total in slice result when true
    ///
    /// GET /platform/admin/namespaces/{namespace}/orders
    [[nodiscard]] auto list(
        OrdersListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderPagingResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderPagingResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/orders");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order_nos.has_value()) {
                std::string joined;
                for (auto const& v : req.order_nos.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("orderNos", joined);
            }
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.with_total.has_value())
                builder = builder.with_query_param("withTotal", req.with_total.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OrderPagingResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_statistics — Retrieves order statistics for a namespace
    ///
    /// Get Order Statistics. Other detail info: Returns: order statistics
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/orders/stats
    [[nodiscard]] auto get_statistics(
        OrdersGetStatisticsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderStatistics, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderStatistics, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/orders/stats");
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
                return nlohmann::json::parse(resp.body).get<models::OrderStatistics>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an order by order number
    ///
    /// Get order by orderNo. Other detail info: Returns: order instance
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to retrieve.
    ///
    /// GET /platform/admin/namespaces/{namespace}/orders/{orderNo}
    [[nodiscard]] auto get(
        OrdersGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/orders/{orderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// refund — Refunds an order
    ///
    /// Refund order by orderNo.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ORDER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to refund.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/orders/{orderNo}/refund
    [[nodiscard]] auto refund(
        OrdersRefundRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/orders/{orderNo}/refund");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_user — Queries orders for a user
    ///
    /// Queries orders for a user. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `discounted`: Filter to return only discounted orders.
    /// - `itemId`: Filter by item identifier.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Filter by order status.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders
    [[nodiscard]] auto list_user(
        OrdersListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.discounted.has_value())
                builder = builder.with_query_param("discounted", req.discounted.value() ? "true" : "false");
            if (req.item_id.has_value())
                builder = builder.with_query_param("itemId", req.item_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::OrderPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an order for a user
    ///
    /// Creates an order for a user. Returns the checkout link and payment token. Users with the SANDBOX permission create sandbox orders that bypass real payment for xsolla and alipay, and skip price validation for wxpay.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/orders
    [[nodiscard]] auto create(
        OrdersCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders");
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_item_count — Retrieves the count of purchased items for a user
    ///
    /// Retrieves the number of times a user has purchased an item.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `itemId`: Item identifier to count purchases for.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/countOfItem
    [[nodiscard]] auto get_item_count(
        OrdersGetItemCountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PurchasedItemCount, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PurchasedItemCount, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/countOfItem");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PurchasedItemCount>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user — Retrieves an order
    ///
    /// Get an order. Other detail info: Returns: get order
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to retrieve.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}
    [[nodiscard]] auto get_user(
        OrdersGetUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates the status of an order
    ///
    /// Update order status. Other detail info: Returns: updated order
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}
    [[nodiscard]] auto update_status(
        OrdersUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant — Fulfills a charged but unfulfilled order
    ///
    /// Fulfills a charged order awaiting fulfillment.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to fulfill.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/fulfill
    [[nodiscard]] auto grant(
        OrdersGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/fulfill");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<models::OrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves order history for a user
    ///
    /// Get user order history. Other detail info: Returns: get order history
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to retrieve history for.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history
    [[nodiscard]] auto get_history(
        OrdersGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::OrderHistoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::OrderHistoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::OrderHistoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// process_notification — Processes a payment notification webhook
    ///
    /// [SERVICE COMMUNICATION ONLY] Receives payment notification webhooks from the justice payment service. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number associated with the notification.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/notifications
    [[nodiscard]] auto process_notification(
        OrdersProcessNotificationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/notifications");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// download_receipt — Downloads an order receipt as PDF
    ///
    /// Download user order receipt by orderNo. Other detail info: Returns: order receipt pdf
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `orderNo`: Order number to download the receipt for.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf
    [[nodiscard]] auto download_receipt(
        OrdersDownloadReceiptRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/orders/{orderNo}/receipt.pdf");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("orderNo", req.order_no);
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync — Syncs orders within a time range
    ///
    /// [Not supported yet in AGS Shared Cloud] Sync orders. If response contains nextEvaluatedKey, please use it as query param in the next call to fetch the next batch, a batch has 1000 elements or less. Other detail info: Returns: sync orders
    ///
    /// Required permission: ADMIN:ORDER [READ]
    ///
    /// Request fields:
    ///
    /// - `nextEvaluatedKey`: Pagination cursor from the previous response for fetching the next page.
    /// - `end`: Exclude ISODateTimeFormat no millis like yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `start`: Include ISODateTimeFormat no millis like yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /platform/admin/orders
    [[nodiscard]] auto sync(
        OrdersSyncRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OrderSyncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OrderSyncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/orders");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("end", req.end);
            builder = builder.with_query_param("start", req.start);
            if (req.next_evaluated_key.has_value())
                builder = builder.with_query_param("nextEvaluatedKey", req.next_evaluated_key.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OrderSyncResult>();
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

#endif // !ACCELBYTE_PLATFORM_ORDERS_RESOURCE_H_