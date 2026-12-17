// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PAYMENTS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PAYMENTS_RESOURCE_H_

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

// PaymentsCreatePlatformOrderRequest — Creates a payment order from a non-Justice service
// POST /platform/admin/namespaces/{namespace}/payment/orders
struct PaymentsCreatePlatformOrderRequest {
    // Required fields
    models::ExternalPaymentOrderCreate body;

    explicit PaymentsCreatePlatformOrderRequest(models::ExternalPaymentOrderCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentsRefundPlatformOrderRequest — Refunds a payment order from a non-Justice service
// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/refund
struct PaymentsRefundPlatformOrderRequest {
    // Required fields
    std::string payment_order_no;
    models::PaymentOrderRefund body;

    explicit PaymentsRefundPlatformOrderRequest(std::string const& payment_order_no, models::PaymentOrderRefund const& body)
        : payment_order_no(payment_order_no), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentsSyncPlatformOrdersRequest — Syncs payment orders within a time range
// GET /platform/admin/payment/orders
struct PaymentsSyncPlatformOrdersRequest {
    // Required fields
    std::string end;
    std::string start;

    explicit PaymentsSyncPlatformOrdersRequest(std::string const& end, std::string const& start)
        : end(end), start(start) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> next_evaluated_key;
};

// PaymentsResource handles admin-scoped payments operations.
class PaymentsResource {
public:
    explicit PaymentsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PaymentsResource(PaymentsResource const&) = delete;
    PaymentsResource(PaymentsResource&&) = default;
    auto operator=(PaymentsResource const&) -> PaymentsResource& = delete;
    auto operator=(PaymentsResource&&) -> PaymentsResource& = default;
    ~PaymentsResource() = default;

    /// create_platform_order — Creates a payment order from a non-Justice service
    ///
    /// Creates a payment order from a non-Justice service such as a dedicated server. Returns the payment station URL. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/payment/orders
    [[nodiscard]] auto create_platform_order(
        PaymentsCreatePlatformOrderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderCreateResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderCreateResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderCreateResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// refund_platform_order — Refunds a payment order from a non-Justice service
    ///
    /// Refunds a payment order from a non-Justice service such as a dedicated server. REFUNDED status means the order is already refunded (wallet payments); REFUNDING status means a webhook notification fires once the refund completes (real currency). For internal service use only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PAYMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to refund.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/refund
    [[nodiscard]] auto refund_platform_order(
        PaymentsRefundPlatformOrderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderRefundResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderRefundResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/orders/{paymentOrderNo}/refund");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderRefundResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_platform_orders — Syncs payment orders within a time range
    ///
    /// [Not supported yet in AGS Shared Cloud] Sync payment orders. If response contains nextEvaluatedKey, please use it as query param in the next call to fetch the next batch, a batch has 1000 elements or less. Other detail info: Returns: sync payment orders
    ///
    /// Required permission: ADMIN:PAYMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `nextEvaluatedKey`: Pagination cursor from the previous response for fetching the next page.
    /// - `end`: Exclude ISODateTimeFormat no millis like yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `start`: Include ISODateTimeFormat no millis like yyyy-MM-dd'T'HH:mm:ssZZ
    ///
    /// GET /platform/admin/payment/orders
    [[nodiscard]] auto sync_platform_orders(
        PaymentsSyncPlatformOrdersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderSyncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderSyncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/orders");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderSyncResult>();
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

#endif // !ACCELBYTE_PLATFORM_PAYMENTS_RESOURCE_H_