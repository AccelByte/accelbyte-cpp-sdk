// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PAYMENT_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PAYMENT_RESOURCE_H_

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

namespace admin {

// PaymentListNotificationsRequest — Queries payment notifications
// GET /platform/admin/namespaces/{namespace}/payment/notifications
struct PaymentListNotificationsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_date;
    std::optional<std::string> external_id;
    std::optional<int32_t> limit;
    std::optional<std::string> notification_source;
    std::optional<std::string> notification_type;
    std::optional<int32_t> offset;
    std::optional<std::string> payment_order_no;
    std::optional<std::string> start_date;
    std::optional<std::string> status;
};

// PaymentListOrdersRequest — Queries payment orders
// GET /platform/admin/namespaces/{namespace}/payment/orders
struct PaymentListOrdersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> channel;
    std::optional<std::string> ext_tx_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
};

// PaymentListOrdersByExternalTransactionIdRequest — Lists payment order numbers by external transaction ID
// GET /platform/admin/namespaces/{namespace}/payment/orders/byExtTxId
struct PaymentListOrdersByExternalTransactionIdRequest {
    // Required fields
    std::string ext_tx_id;

    explicit PaymentListOrdersByExternalTransactionIdRequest(std::string const& ext_tx_id)
        : ext_tx_id(ext_tx_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentGetOrderRequest — Retrieves a payment order by order number
// GET /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}
struct PaymentGetOrderRequest {
    // Required fields
    std::string payment_order_no;

    explicit PaymentGetOrderRequest(std::string const& payment_order_no)
        : payment_order_no(payment_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentChargeRequest — Charges a payment order directly without the payment flow
// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}
struct PaymentChargeRequest {
    // Required fields
    std::string payment_order_no;
    models::PaymentOrderChargeRequest body;

    explicit PaymentChargeRequest(std::string const& payment_order_no, models::PaymentOrderChargeRequest const& body)
        : payment_order_no(payment_order_no), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentMockNotificationRequest — Simulates a payment notification for a sandbox order
// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/simulate-notification
struct PaymentMockNotificationRequest {
    // Required fields
    std::string payment_order_no;
    models::PaymentOrderNotifySimulation body;

    explicit PaymentMockNotificationRequest(std::string const& payment_order_no, models::PaymentOrderNotifySimulation const& body)
        : payment_order_no(payment_order_no), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentGetStatusRequest — Retrieves the charge status of a payment order
// GET /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status
struct PaymentGetStatusRequest {
    // Required fields
    std::string payment_order_no;

    explicit PaymentGetStatusRequest(std::string const& payment_order_no)
        : payment_order_no(payment_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentCreateRequest — Creates a payment order for a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/payment/orders
struct PaymentCreateRequest {
    // Required fields
    std::string user_id;
    models::PaymentOrderCreate body;

    explicit PaymentCreateRequest(std::string const& user_id, models::PaymentOrderCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentRefundOrderRequest — Refunds a payment order
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/payment/orders/{paymentOrderNo}/refund
struct PaymentRefundOrderRequest {
    // Required fields
    std::string payment_order_no;
    std::string user_id;
    models::PaymentOrderRefund body;

    explicit PaymentRefundOrderRequest(std::string const& payment_order_no, std::string const& user_id, models::PaymentOrderRefund const& body)
        : payment_order_no(payment_order_no), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentResource handles admin-scoped payment operations.
class PaymentResource {
public:
    explicit PaymentResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PaymentResource(PaymentResource const&) = delete;
    PaymentResource(PaymentResource&&) = default;
    auto operator=(PaymentResource const&) -> PaymentResource& = delete;
    auto operator=(PaymentResource&&) -> PaymentResource& = default;
    ~PaymentResource() = default;

    /// list_notifications — Queries payment notifications
    ///
    /// Queries payment notifications in the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    /// - `externalId`: External order ID to filter by.
    /// - `limit`: Number of results to return
    /// - `notificationSource`: Payment notification source filter.
    /// - `notificationType`: Payment notification type filter.
    /// - `offset`: Number of results to skip for pagination
    /// - `paymentOrderNo`: Payment order number to filter by.
    /// - `startDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    /// - `status`: Notification status filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/notifications
    [[nodiscard]] auto list_notifications(
        PaymentListNotificationsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentNotificationPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentNotificationPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/notifications");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.external_id.has_value())
                builder = builder.with_query_param("externalId", req.external_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.notification_source.has_value())
                builder = builder.with_query_param("notificationSource", req.notification_source.value());
            if (req.notification_type.has_value())
                builder = builder.with_query_param("notificationType", req.notification_type.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.payment_order_no.has_value())
                builder = builder.with_query_param("paymentOrderNo", req.payment_order_no.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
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
                return nlohmann::json::parse(resp.body).get<models::PaymentNotificationPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_orders — Queries payment orders
    ///
    /// Queries payment orders in the namespace. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `channel`: Payment channel filter.
    /// - `extTxId`: External transaction ID to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Payment order status filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/orders
    [[nodiscard]] auto list_orders(
        PaymentListOrdersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.channel.has_value())
                builder = builder.with_query_param("channel", req.channel.value());
            if (req.ext_tx_id.has_value())
                builder = builder.with_query_param("extTxId", req.ext_tx_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_orders_by_external_transaction_id — Lists payment order numbers by external transaction ID
    ///
    /// [Not supported yet in AGS Shared Cloud] List external order No by external transaction id. Other detail info: Returns: payment orders
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `extTxId`: External transaction ID to query payment orders by.
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/orders/byExtTxId
    [[nodiscard]] auto list_orders_by_external_transaction_id(
        PaymentListOrdersByExternalTransactionIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/byExtTxId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("extTxId", req.ext_tx_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<std::string>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_order — Retrieves a payment order by order number
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment order by paymentOrderNo. Other detail info: Returns: payment order instance
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to retrieve.
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}
    [[nodiscard]] auto get_order(
        PaymentGetOrderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// charge — Charges a payment order directly without the payment flow
    ///
    /// Charges an unpaid payment order directly, bypassing the payment flow. For test use only; forbidden in live environments.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to charge.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}
    [[nodiscard]] auto charge(
        PaymentChargeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// mock_notification — Simulates a payment notification for a sandbox order
    ///
    /// Simulates a payment notification on a sandbox payment order for testing purposes. Forbidden in live environments.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to simulate the notification for.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/simulate-notification
    [[nodiscard]] auto mock_notification(
        PaymentMockNotificationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NotificationProcessResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NotificationProcessResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/simulate-notification");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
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
                return nlohmann::json::parse(resp.body).get<models::NotificationProcessResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_status — Retrieves the charge status of a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment order charge status. Other detail info: Returns: payment order charge status
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to check.
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status
    [[nodiscard]] auto get_status(
        PaymentGetStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderChargeStatus, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderChargeStatus, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderChargeStatus>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a payment order for a user
    ///
    /// [Not supported yet in AGS Shared Cloud][SERVICE COMMUNICATION ONLY] Creates a payment order from the justice service. Returns the payment station URL. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PAYMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/payment/orders
    [[nodiscard]] auto create(
        PaymentCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/payment/orders");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// refund_order — Refunds a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud][SERVICE COMMUNICATION ONLY] Refunds a payment order by paymentOrderNo from the justice service.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PAYMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to refund.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/payment/orders/{paymentOrderNo}/refund
    [[nodiscard]] auto refund_order(
        PaymentRefundOrderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/payment/orders/{paymentOrderNo}/refund");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderInfo>();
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

#endif // !ACCELBYTE_PLATFORM_PAYMENT_RESOURCE_H_