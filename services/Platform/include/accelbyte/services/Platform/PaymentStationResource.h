// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PAYMENT_STATION_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PAYMENT_STATION_RESOURCE_H_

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

// PaymentStationGetUrlRequest — Retrieves a payment URL for a payment order
// POST /platform/public/namespaces/{namespace}/payment/link
struct PaymentStationGetUrlRequest {
    // Required fields
    models::PaymentUrlCreate body;

    explicit PaymentStationGetUrlRequest(models::PaymentUrlCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentStationGetMethodsRequest — Retrieves available payment methods for a payment order
// GET /platform/public/namespaces/{namespace}/payment/methods
struct PaymentStationGetMethodsRequest {
    // Required fields
    std::string payment_order_no;

    explicit PaymentStationGetMethodsRequest(std::string const& payment_order_no)
        : payment_order_no(payment_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentStationGetUnpaidRequest — Retrieves payment order information
// GET /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/info
struct PaymentStationGetUnpaidRequest {
    // Required fields
    std::string payment_order_no;

    explicit PaymentStationGetUnpaidRequest(std::string const& payment_order_no)
        : payment_order_no(payment_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentStationPayRequest — Submits payment for a payment order
// POST /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/pay
struct PaymentStationPayRequest {
    // Required fields
    std::string payment_order_no;
    models::PaymentToken body;

    explicit PaymentStationPayRequest(std::string const& payment_order_no, models::PaymentToken const& body)
        : payment_order_no(payment_order_no), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> payment_provider;
    std::optional<std::string> zip_code;
};

// PaymentStationCheckPaidRequest — Checks the paid status of a payment order
// GET /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status
struct PaymentStationCheckPaidRequest {
    // Required fields
    std::string payment_order_no;

    explicit PaymentStationCheckPaidRequest(std::string const& payment_order_no)
        : payment_order_no(payment_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentStationGetPublicConfigRequest — Retrieves the public configuration for a payment provider
// GET /platform/public/namespaces/{namespace}/payment/publicconfig
struct PaymentStationGetPublicConfigRequest {
    // Required fields
    std::string payment_provider;
    std::string region;

    explicit PaymentStationGetPublicConfigRequest(std::string const& payment_provider, std::string const& region)
        : payment_provider(payment_provider), region(region) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentStationGetQrCodeRequest — Retrieves a QR code for a payment
// GET /platform/public/namespaces/{namespace}/payment/qrcode
struct PaymentStationGetQrCodeRequest {
    // Required fields
    std::string code;

    explicit PaymentStationGetQrCodeRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentStationNormalizedReturnUrlRequest — Normalizes a payment provider return URL after payment
// GET /platform/public/namespaces/{namespace}/payment/returnurl
struct PaymentStationNormalizedReturnUrlRequest {
    // Required fields
    std::string order_no;
    std::string payment_order_no;
    std::string payment_provider;
    std::string return_url;

    explicit PaymentStationNormalizedReturnUrlRequest(std::string const& order_no, std::string const& payment_order_no, std::string const& payment_provider, std::string const& return_url)
        : order_no(order_no), payment_order_no(payment_order_no), payment_provider(payment_provider), return_url(return_url) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> payer_id;
    std::optional<std::string> foreinginvoice;
    std::optional<std::string> invoice_id;
    std::optional<std::string> payload;
    std::optional<std::string> redirect_result;
    std::optional<std::string> result_code;
    std::optional<std::string> session_id;
    std::optional<std::string> status;
    std::optional<std::string> token;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// PaymentStationGetTaxRequest — Retrieves the tax calculation result for a payment order
// GET /platform/public/namespaces/{namespace}/payment/tax
struct PaymentStationGetTaxRequest {
    // Required fields
    std::string payment_order_no;
    std::string payment_provider;

    explicit PaymentStationGetTaxRequest(std::string const& payment_order_no, std::string const& payment_provider)
        : payment_order_no(payment_order_no), payment_provider(payment_provider) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> zip_code;
};

// PaymentStationResource handles public-scoped payment-station operations.
class PaymentStationResource {
public:
    explicit PaymentStationResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PaymentStationResource(PaymentStationResource const&) = delete;
    PaymentStationResource(PaymentStationResource&&) = default;
    auto operator=(PaymentStationResource const&) -> PaymentStationResource& = delete;
    auto operator=(PaymentStationResource&&) -> PaymentStationResource& = default;
    ~PaymentStationResource() = default;

    /// get_url — Retrieves a payment URL for a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Retrieves a payment URL for a payment order. For Neon Pay, the neonPayConfig field sets separate success and cancel URLs; if absent, returnUrl applies to both.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/public/namespaces/{namespace}/payment/link
    [[nodiscard]] auto get_url(
        PaymentStationGetUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentUrl, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentUrl, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/link");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentUrl>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_methods — Retrieves available payment methods for a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment methods. Other detail info: Returns: Payment method list
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to retrieve methods for.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/methods
    [[nodiscard]] auto get_methods(
        PaymentStationGetMethodsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PaymentMethod>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PaymentMethod>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/methods");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("paymentOrderNo", req.payment_order_no);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::PaymentMethod>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_unpaid — Retrieves payment order information
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment order info. Other detail info: Returns: Payment order details
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/info
    [[nodiscard]] auto get_unpaid(
        PaymentStationGetUnpaidRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderDetails, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderDetails, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/info");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderDetails>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// pay — Submits payment for a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Do payment(For now, this only support checkout.com). Other detail info: Returns: Payment process result
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number to pay.
    /// - `paymentProvider`: Payment provider to use for the transaction.
    /// - `zipCode`: Billing ZIP code, used for tax calculation.
    ///
    /// POST /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/pay
    [[nodiscard]] auto pay(
        PaymentStationPayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentProcessResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentProcessResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/pay");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
            if (req.payment_provider.has_value())
                builder = builder.with_query_param("paymentProvider", req.payment_provider.value());
            if (req.zip_code.has_value())
                builder = builder.with_query_param("zipCode", req.zip_code.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentProcessResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_paid — Checks the paid status of a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Check payment order paid status. Other detail info: Returns: Payment order paid result
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `paymentOrderNo`: Payment order number.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status
    [[nodiscard]] auto check_paid(
        PaymentStationCheckPaidRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentOrderPaidResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentOrderPaidResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/orders/{paymentOrderNo}/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("paymentOrderNo", req.payment_order_no);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentOrderPaidResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_public_config — Retrieves the public configuration for a payment provider
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment provider public config, at current only Strip provide public config. Other detail info: Returns: Public config
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sandbox`: When true, returns the sandbox environment configuration.
    /// - `paymentProvider`: Payment provider to retrieve the public configuration for.
    /// - `region`: Region code for retrieving region-specific public configuration.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/publicconfig
    [[nodiscard]] auto get_public_config(
        PaymentStationGetPublicConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/publicconfig");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("paymentProvider", req.payment_provider);
            builder = builder.with_query_param("region", req.region);
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_qr_code — Retrieves a QR code for a payment
    ///
    /// [Not supported yet in AGS Shared Cloud] Get qrcode. Other detail info: Returns: QRCode image stream
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: QR code value from the payment provider.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/qrcode
    [[nodiscard]] auto get_qr_code(
        PaymentStationGetQrCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/qrcode");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("code", req.code);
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

    /// normalized_return_url — Normalizes a payment provider return URL after payment
    ///
    /// [Not supported yet in AGS Shared Cloud] Normalizes the return URL after a payment provider redirect. Payment status values: DONE (payment completed), CANCELLED (cancelled before completion), PENDING (awaiting completion). Redirects to the configured return URL with payment result parameters appended.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `PayerID`: PayPal payer id
    /// - `foreinginvoice`: Alipay foreign invoice reference.
    /// - `invoice_id`: Alipay invoice identifier.
    /// - `payload`: Adyen redirect session data for checkout sdk
    /// - `redirectResult`: Adyen redirect session data for drop in
    /// - `resultCode`: Adyen redirect resultCode from checkout sdk
    /// - `sessionId`: Adyen redirect session Id for drop in
    /// - `status`: Paypal and xsolla will return this
    /// - `token`: PayPal token
    /// - `type`: Payment result type from the payment provider.
    /// - `user_id`: User identifier from the payment provider.
    /// - `orderNo`: Platform order no
    /// - `paymentOrderNo`: Platform payment order no
    /// - `paymentProvider`: Platform payment provider
    /// - `returnUrl`: URL to redirect to after payment processing.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/returnurl
    [[nodiscard]] auto normalized_return_url(
        PaymentStationNormalizedReturnUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/returnurl");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("orderNo", req.order_no);
            builder = builder.with_query_param("paymentOrderNo", req.payment_order_no);
            builder = builder.with_query_param("paymentProvider", req.payment_provider);
            builder = builder.with_query_param("returnUrl", req.return_url);
            if (req.payer_id.has_value())
                builder = builder.with_query_param("PayerID", req.payer_id.value());
            if (req.foreinginvoice.has_value())
                builder = builder.with_query_param("foreinginvoice", req.foreinginvoice.value());
            if (req.invoice_id.has_value())
                builder = builder.with_query_param("invoice_id", req.invoice_id.value());
            if (req.payload.has_value())
                builder = builder.with_query_param("payload", req.payload.value());
            if (req.redirect_result.has_value())
                builder = builder.with_query_param("redirectResult", req.redirect_result.value());
            if (req.result_code.has_value())
                builder = builder.with_query_param("resultCode", req.result_code.value());
            if (req.session_id.has_value())
                builder = builder.with_query_param("sessionId", req.session_id.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.token.has_value())
                builder = builder.with_query_param("token", req.token.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("user_id", req.user_id.value());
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

    /// get_tax — Retrieves the tax calculation result for a payment order
    ///
    /// [Not supported yet in AGS Shared Cloud] Check and get a payment order's should pay tax. Other detail info: Returns: tax result
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `zipCode`: Billing ZIP code for tax calculation.
    /// - `paymentOrderNo`: Payment order number to calculate tax for.
    /// - `paymentProvider`: Payment provider to use for tax calculation.
    ///
    /// GET /platform/public/namespaces/{namespace}/payment/tax
    [[nodiscard]] auto get_tax(
        PaymentStationGetTaxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TaxResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TaxResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/payment/tax");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("paymentOrderNo", req.payment_order_no);
            builder = builder.with_query_param("paymentProvider", req.payment_provider);
            if (req.zip_code.has_value())
                builder = builder.with_query_param("zipCode", req.zip_code.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TaxResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_PAYMENT_STATION_RESOURCE_H_