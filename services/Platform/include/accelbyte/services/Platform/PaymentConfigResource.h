// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PAYMENT_CONFIG_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PAYMENT_CONFIG_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

namespace admin {

// PaymentConfigGetDomainAllowListRequest — Retrieves the payment domain whitelist config for a namespace
// GET /platform/admin/namespaces/{namespace}/payment/config/domains
struct PaymentConfigGetDomainAllowListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateDomainAllowListRequest — Updates the payment domain whitelist config for a namespace
// PUT /platform/admin/namespaces/{namespace}/payment/config/domains
struct PaymentConfigUpdateDomainAllowListRequest {
    // Required fields
    models::PaymentDomainWhitelistConfigEdit body;

    explicit PaymentConfigUpdateDomainAllowListRequest(models::PaymentDomainWhitelistConfigEdit const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigCheckAdyenRequest — Tests the Adyen payment provider configuration
// POST /platform/admin/payment/config/merchant/adyenconfig/test
struct PaymentConfigCheckAdyenRequest {
    // Required fields
    models::AdyenConfig body;

    explicit PaymentConfigCheckAdyenRequest(models::AdyenConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigCheckAlipayRequest — Tests the Alipay payment provider configuration
// POST /platform/admin/payment/config/merchant/alipayconfig/test
struct PaymentConfigCheckAlipayRequest {
    // Required fields
    models::AliPayConfig body;

    explicit PaymentConfigCheckAlipayRequest(models::AliPayConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigCheckCheckoutRequest — Tests the Checkout.com payment provider configuration
// POST /platform/admin/payment/config/merchant/checkoutconfig/test
struct PaymentConfigCheckCheckoutRequest {
    // Required fields
    models::CheckoutConfig body;

    explicit PaymentConfigCheckCheckoutRequest(models::CheckoutConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigGetMatchedMerchantRequest — Retrieves the matched payment merchant configuration for a region
// GET /platform/admin/payment/config/merchant/matched
struct PaymentConfigGetMatchedMerchantRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
};

// PaymentConfigCheckNeonpayRequest — Tests the Neon Pay payment provider configuration
// POST /platform/admin/payment/config/merchant/neonpayconfig/test
struct PaymentConfigCheckNeonpayRequest {
    // Required fields
    models::NeonPayConfig body;

    explicit PaymentConfigCheckNeonpayRequest(models::NeonPayConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigCheckPaypalRequest — Tests the PayPal payment provider configuration
// POST /platform/admin/payment/config/merchant/paypalconfig/test
struct PaymentConfigCheckPaypalRequest {
    // Required fields
    models::PayPalConfig body;

    explicit PaymentConfigCheckPaypalRequest(models::PayPalConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigCheckStripeRequest — Tests the Stripe payment provider configuration
// POST /platform/admin/payment/config/merchant/stripeconfig/test
struct PaymentConfigCheckStripeRequest {
    // Required fields
    models::StripeConfig body;

    explicit PaymentConfigCheckStripeRequest(models::StripeConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigCheckWxpayRequest — Tests the WxPay payment provider configuration
// POST /platform/admin/payment/config/merchant/wxpayconfig/test
struct PaymentConfigCheckWxpayRequest {
    // Required fields
    models::WxPayConfigRequest body;

    explicit PaymentConfigCheckWxpayRequest(models::WxPayConfigRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigCheckXsollaRequest — Tests the Xsolla payment provider configuration
// POST /platform/admin/payment/config/merchant/xsollaconfig/test
struct PaymentConfigCheckXsollaRequest {
    // Required fields
    models::XsollaConfig body;

    explicit PaymentConfigCheckXsollaRequest(models::XsollaConfig const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigGetMerchantRequest — Retrieves a payment merchant configuration
// GET /platform/admin/payment/config/merchant/{id}
struct PaymentConfigGetMerchantRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigGetMerchantRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateAdyenRequest — Updates the Adyen configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/adyenconfig
struct PaymentConfigUpdateAdyenRequest {
    // Required fields
    std::string id;
    models::AdyenConfig body;

    explicit PaymentConfigUpdateAdyenRequest(std::string const& id, models::AdyenConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckAdyenByIdRequest — Tests the Adyen configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/adyenconfig/test
struct PaymentConfigCheckAdyenByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckAdyenByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdateAlipayRequest — Updates the Alipay configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/alipayconfig
struct PaymentConfigUpdateAlipayRequest {
    // Required fields
    std::string id;
    models::AliPayConfig body;

    explicit PaymentConfigUpdateAlipayRequest(std::string const& id, models::AliPayConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckAlipayByIdRequest — Tests the Alipay configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/alipayconfig/test
struct PaymentConfigCheckAlipayByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckAlipayByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdateCheckoutRequest — Updates the Checkout.com configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/checkoutconfig
struct PaymentConfigUpdateCheckoutRequest {
    // Required fields
    std::string id;
    models::CheckoutConfig body;

    explicit PaymentConfigUpdateCheckoutRequest(std::string const& id, models::CheckoutConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckCheckoutByIdRequest — Tests the Checkout.com configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/checkoutconfig/test
struct PaymentConfigCheckCheckoutByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckCheckoutByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdateNeonpayRequest — Updates the Neon Pay configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/neonpayconfig
struct PaymentConfigUpdateNeonpayRequest {
    // Required fields
    std::string id;
    models::NeonPayConfig body;

    explicit PaymentConfigUpdateNeonpayRequest(std::string const& id, models::NeonPayConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckNeonpayByIdRequest — Tests the Neon Pay configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/neonpayconfig/test
struct PaymentConfigCheckNeonpayByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckNeonpayByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdatePaypalRequest — Updates the PayPal configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/paypalconfig
struct PaymentConfigUpdatePaypalRequest {
    // Required fields
    std::string id;
    models::PayPalConfig body;

    explicit PaymentConfigUpdatePaypalRequest(std::string const& id, models::PayPalConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckPaypalByIdRequest — Tests the PayPal configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/paypalconfig/test
struct PaymentConfigCheckPaypalByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckPaypalByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdateStripeRequest — Updates the Stripe configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/stripeconfig
struct PaymentConfigUpdateStripeRequest {
    // Required fields
    std::string id;
    models::StripeConfig body;

    explicit PaymentConfigUpdateStripeRequest(std::string const& id, models::StripeConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
    std::optional<bool> validate;
};

// PaymentConfigCheckStripeByIdRequest — Tests the Stripe configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/stripeconfig/test
struct PaymentConfigCheckStripeByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckStripeByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> sandbox;
};

// PaymentConfigUpdateWxpayRequest — Updates the WxPay configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/wxpayconfig
struct PaymentConfigUpdateWxpayRequest {
    // Required fields
    std::string id;
    models::WxPayConfigRequest body;

    explicit PaymentConfigUpdateWxpayRequest(std::string const& id, models::WxPayConfigRequest const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> validate;
};

// PaymentConfigUpdateWxpayCertificateRequest — Uploads the WxPay certificate file for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/wxpayconfig/cert
struct PaymentConfigUpdateWxpayCertificateRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigUpdateWxpayCertificateRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// PaymentConfigCheckWxpayByIdRequest — Tests the WxPay configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/wxpayconfig/test
struct PaymentConfigCheckWxpayByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckWxpayByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateXsollaRequest — Updates the Xsolla configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/xsollaconfig
struct PaymentConfigUpdateXsollaRequest {
    // Required fields
    std::string id;
    models::XsollaConfig body;

    explicit PaymentConfigUpdateXsollaRequest(std::string const& id, models::XsollaConfig const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> validate;
};

// PaymentConfigCheckXsollaByIdRequest — Tests the Xsolla configuration for a payment merchant
// GET /platform/admin/payment/config/merchant/{id}/xsollaconfig/test
struct PaymentConfigCheckXsollaByIdRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigCheckXsollaByIdRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateXsollaUiRequest — Updates the Xsolla UI configuration for a payment merchant
// PUT /platform/admin/payment/config/merchant/{id}/xsollauiconfig
struct PaymentConfigUpdateXsollaUiRequest {
    // Required fields
    std::string id;
    models::XsollaPaywallConfigRequest body;

    explicit PaymentConfigUpdateXsollaUiRequest(std::string const& id, models::XsollaPaywallConfigRequest const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigListProvidersRequest — Queries payment provider configurations
// GET /platform/admin/payment/config/provider
struct PaymentConfigListProvidersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> region;
};

// PaymentConfigCreateProviderRequest — Creates a payment provider configuration
// POST /platform/admin/payment/config/provider
struct PaymentConfigCreateProviderRequest {
    // Required fields
    models::PaymentProviderConfigEdit body;

    explicit PaymentConfigCreateProviderRequest(models::PaymentProviderConfigEdit const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigListAggregateProvidersRequest — Retrieves available aggregate payment providers
// GET /platform/admin/payment/config/provider/aggregate
struct PaymentConfigListAggregateProvidersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigGetMatchedProviderRequest — Retrieves the matched payment provider configuration for a namespace and region
// GET /platform/admin/payment/config/provider/matched
struct PaymentConfigGetMatchedProviderRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> region;
};

// PaymentConfigListSpecialProvidersRequest — Retrieves available special payment providers
// GET /platform/admin/payment/config/provider/special
struct PaymentConfigListSpecialProvidersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateProviderRequest — Updates a payment provider configuration
// PUT /platform/admin/payment/config/provider/{id}
struct PaymentConfigUpdateProviderRequest {
    // Required fields
    std::string id;
    models::PaymentProviderConfigEdit body;

    explicit PaymentConfigUpdateProviderRequest(std::string const& id, models::PaymentProviderConfigEdit const& body)
        : id(id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigDeleteProviderRequest — Deletes a payment provider configuration
// DELETE /platform/admin/payment/config/provider/{id}
struct PaymentConfigDeleteProviderRequest {
    // Required fields
    std::string id;

    explicit PaymentConfigDeleteProviderRequest(std::string const& id)
        : id(id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigGetTaxRequest — Retrieves the global payment tax configuration
// GET /platform/admin/payment/config/tax
struct PaymentConfigGetTaxRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigUpdateTaxRequest — Updates the global payment tax configuration
// PUT /platform/admin/payment/config/tax
struct PaymentConfigUpdateTaxRequest {
    // Required fields
    models::PaymentTaxConfigEdit body;

    explicit PaymentConfigUpdateTaxRequest(models::PaymentTaxConfigEdit const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentConfigResource handles admin-scoped payment-config operations.
class PaymentConfigResource {
public:
    explicit PaymentConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PaymentConfigResource(PaymentConfigResource const&) = delete;
    PaymentConfigResource(PaymentConfigResource&&) = default;
    auto operator=(PaymentConfigResource const&) -> PaymentConfigResource& = delete;
    auto operator=(PaymentConfigResource&&) -> PaymentConfigResource& = default;
    ~PaymentConfigResource() = default;

    /// get_domain_allow_list — Retrieves the payment domain whitelist config for a namespace
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment domain whitelist config by namespace. Other detail info: Returns: payment domain whitelist config info
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/payment/config/domains
    [[nodiscard]] auto get_domain_allow_list(
        PaymentConfigGetDomainAllowListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentDomainWhitelistConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentDomainWhitelistConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/config/domains");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentDomainWhitelistConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_domain_allow_list — Updates the payment domain whitelist config for a namespace
    ///
    /// [Not supported yet in AGS Shared Cloud] Updates the payment domain whitelist for a namespace. Domains must include the protocol (http/https), but validation checks only the host portion of the URL.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/payment/config/domains
    [[nodiscard]] auto update_domain_allow_list(
        PaymentConfigUpdateDomainAllowListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentDomainWhitelistConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentDomainWhitelistConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/payment/config/domains");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentDomainWhitelistConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_adyen — Tests the Adyen payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the Adyen configuration. Required fields: apiKey, merchantAccount. Optional fields: notificationHmacKey, notificationUsername, notificationPassword, liveEndpointUrlPrefix, allowedPaymentMethods, blockedPaymentMethods, settings.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the Adyen sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/adyenconfig/test
    [[nodiscard]] auto check_adyen(
        PaymentConfigCheckAdyenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/adyenconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_alipay — Tests the Alipay payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Test AliPay configuration.Reference: Alipay Document. Other detail info: Returns: test result
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the Alipay sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/alipayconfig/test
    [[nodiscard]] auto check_alipay(
        PaymentConfigCheckAlipayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/alipayconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_checkout — Tests the Checkout.com payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the Checkout.com configuration. Required fields: publicKey, secretKey.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the Checkout.com sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/checkoutconfig/test
    [[nodiscard]] auto check_checkout(
        PaymentConfigCheckCheckoutRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/checkoutconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_matched_merchant — Retrieves the matched payment merchant configuration for a region
    ///
    /// [Not supported yet in AGS Shared Cloud] Debug matched payment merchant config. Other detail info: Returns: payment merchant config info
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `region`: Region code to match the payment merchant configuration against.
    ///
    /// GET /platform/admin/payment/config/merchant/matched
    [[nodiscard]] auto get_matched_merchant(
        PaymentConfigGetMatchedMerchantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/matched");
            builder = builder.with_bearer_token();
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_neonpay — Tests the Neon Pay payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the Neon Pay configuration. Required fields: apiKey, webhookSecretKey.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the Neon Pay sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/neonpayconfig/test
    [[nodiscard]] auto check_neonpay(
        PaymentConfigCheckNeonpayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/neonpayconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_paypal — Tests the PayPal payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the PayPal configuration. Required fields: clientID, clientSecret. Optional fields: webHookId.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the PayPal sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/paypalconfig/test
    [[nodiscard]] auto check_paypal(
        PaymentConfigCheckPaypalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/paypalconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_stripe — Tests the Stripe payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the Stripe configuration. Required fields: secretKey, allowedPaymentMethodTypes. Optional fields: publishableKey, webhookSecret.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `sandbox`: When true, tests against the Stripe sandbox environment instead of production.
    ///
    /// POST /platform/admin/payment/config/merchant/stripeconfig/test
    [[nodiscard]] auto check_stripe(
        PaymentConfigCheckStripeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/stripeconfig/test");
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_wxpay — Tests the WxPay payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the WxPay payment provider configuration.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// POST /platform/admin/payment/config/merchant/wxpayconfig/test
    [[nodiscard]] auto check_wxpay(
        PaymentConfigCheckWxpayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/wxpayconfig/test");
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_xsolla — Tests the Xsolla payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the Xsolla payment configuration. Required fields: merchantId, projectId, apiKey. Optional: projectSecretKey.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// POST /platform/admin/payment/config/merchant/xsollaconfig/test
    [[nodiscard]] auto check_xsolla(
        PaymentConfigCheckXsollaRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/xsollaconfig/test");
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_merchant — Retrieves a payment merchant configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment merchant config by id. Other detail info: Returns: payment merchant config info
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}
    [[nodiscard]] auto get_merchant(
        PaymentConfigGetMerchantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_adyen — Updates the Adyen configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update adyen config. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the Adyen sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/adyenconfig
    [[nodiscard]] auto update_adyen(
        PaymentConfigUpdateAdyenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/adyenconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_adyen_by_id — Tests the Adyen configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test adyen configuration in payment merchant config. Other detail info: Returns: test adyen config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the Adyen sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/adyenconfig/test
    [[nodiscard]] auto check_adyen_by_id(
        PaymentConfigCheckAdyenByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/adyenconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_alipay — Updates the Alipay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update alipay configuration. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the Alipay sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/alipayconfig
    [[nodiscard]] auto update_alipay(
        PaymentConfigUpdateAlipayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/alipayconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_alipay_by_id — Tests the Alipay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test AliPay configuration in payment merchant config. Reference: Alipay Document. Other detail info: Returns: test alipay config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the Alipay sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/alipayconfig/test
    [[nodiscard]] auto check_alipay_by_id(
        PaymentConfigCheckAlipayByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/alipayconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_checkout — Updates the Checkout.com configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update checkout.com config. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the Checkout.com sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/checkoutconfig
    [[nodiscard]] auto update_checkout(
        PaymentConfigUpdateCheckoutRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/checkoutconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_checkout_by_id — Tests the Checkout.com configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test checkout.com configuration in payment merchant config. Other detail info: Returns: test result
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the Checkout.com sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/checkoutconfig/test
    [[nodiscard]] auto check_checkout_by_id(
        PaymentConfigCheckCheckoutByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/checkoutconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_neonpay — Updates the Neon Pay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update Neon Pay config. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the Neon Pay sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/neonpayconfig
    [[nodiscard]] auto update_neonpay(
        PaymentConfigUpdateNeonpayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/neonpayconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_neonpay_by_id — Tests the Neon Pay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test Neon Pay configuration in payment merchant config. Other detail info: Returns: test result
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the Neon Pay sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/neonpayconfig/test
    [[nodiscard]] auto check_neonpay_by_id(
        PaymentConfigCheckNeonpayByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/neonpayconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_paypal — Updates the PayPal configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update PayPal config. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the PayPal sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/paypalconfig
    [[nodiscard]] auto update_paypal(
        PaymentConfigUpdatePaypalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/paypalconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_paypal_by_id — Tests the PayPal configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test PayPal configuration in payment merchant config. Other detail info: Returns: test result
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the PayPal sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/paypalconfig/test
    [[nodiscard]] auto check_paypal_by_id(
        PaymentConfigCheckPaypalByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/paypalconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_stripe — Updates the Stripe configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update stripe config. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, targets the Stripe sandbox environment instead of production.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/stripeconfig
    [[nodiscard]] auto update_stripe(
        PaymentConfigUpdateStripeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/stripeconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.sandbox.has_value())
                builder = builder.with_query_param("sandbox", req.sandbox.value() ? "true" : "false");
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_stripe_by_id — Tests the Stripe configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test stripe configuration in payment merchant config. Other detail info: Returns: test adyen config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `sandbox`: When true, tests against the Stripe sandbox environment instead of production.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/stripeconfig/test
    [[nodiscard]] auto check_stripe_by_id(
        PaymentConfigCheckStripeByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/stripeconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_wxpay — Updates the WxPay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update wxpay configuration. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/wxpayconfig
    [[nodiscard]] auto update_wxpay(
        PaymentConfigUpdateWxpayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/wxpayconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_wxpay_certificate — Uploads the WxPay certificate file for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Upload wxpay cert file. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `file`: WxPay certificate file to upload.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/wxpayconfig/cert
    [[nodiscard]] auto update_wxpay_certificate(
        PaymentConfigUpdateWxpayCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/wxpayconfig/cert");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_wxpay_by_id — Tests the WxPay configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Tests the WxPay configuration for the specified payment merchant.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/wxpayconfig/test
    [[nodiscard]] auto check_wxpay_by_id(
        PaymentConfigCheckWxpayByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/wxpayconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_xsolla — Updates the Xsolla configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update xsolla configuration. Reference: Xsolla Document. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    /// - `validate`: When true, validates the configuration before saving.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/xsollaconfig
    [[nodiscard]] auto update_xsolla(
        PaymentConfigUpdateXsollaRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/xsollaconfig");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            if (req.validate.has_value())
                builder = builder.with_query_param("validate", req.validate.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_xsolla_by_id — Tests the Xsolla configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Test xsolla configuration in payment merchant config. Reference: Xsolla Document. Other detail info: Returns: test xsolla config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    ///
    /// GET /platform/admin/payment/config/merchant/{id}/xsollaconfig/test
    [[nodiscard]] auto check_xsolla_by_id(
        PaymentConfigCheckXsollaByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TestResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TestResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/xsollaconfig/test");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TestResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_xsolla_ui — Updates the Xsolla UI configuration for a payment merchant
    ///
    /// [Not supported yet in AGS Shared Cloud] Update xsolla UI configuration.Reference: Xsolla Document. Other detail info: Returns: updated payment merchant config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment merchant configuration identifier.
    ///
    /// PUT /platform/admin/payment/config/merchant/{id}/xsollauiconfig
    [[nodiscard]] auto update_xsolla_ui(
        PaymentConfigUpdateXsollaUiRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentMerchantConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/merchant/{id}/xsollauiconfig");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::PaymentMerchantConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_providers — Queries payment provider configurations
    ///
    /// [Not supported yet in AGS Shared Cloud] Queries payment provider configurations. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `limit`: Number of results to return
    /// - `namespace`: Game namespace
    /// - `offset`: Number of results to skip for pagination
    /// - `region`: Region code to filter configurations by.
    ///
    /// GET /platform/admin/payment/config/provider
    [[nodiscard]] auto list_providers(
        PaymentConfigListProvidersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentProviderConfigPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentProviderConfigPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider");
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentProviderConfigPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_provider — Creates a payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Creates a payment provider configuration for a namespace and region. Provider priority order: exact namespace+region match, then namespace-only match, then region-only match, then wildcard match.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [CREATE]
    ///
    /// POST /platform/admin/payment/config/provider
    [[nodiscard]] auto create_provider(
        PaymentConfigCreateProviderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentProviderConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_aggregate_providers — Retrieves available aggregate payment providers
    ///
    /// [Not supported yet in AGS Shared Cloud] Retrieves available aggregate payment providers such as XSOLLA and ADYEN.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// GET /platform/admin/payment/config/provider/aggregate
    [[nodiscard]] auto list_aggregate_providers(
        PaymentConfigListAggregateProvidersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider/aggregate");
            builder = builder.with_bearer_token();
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

    /// get_matched_provider — Retrieves the matched payment provider configuration for a namespace and region
    ///
    /// [Not supported yet in AGS Shared Cloud] Debug matched payment provider config. Other detail info: Returns: payment provider config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `region`: Region code to match the payment provider configuration against.
    ///
    /// GET /platform/admin/payment/config/provider/matched
    [[nodiscard]] auto get_matched_provider(
        PaymentConfigGetMatchedProviderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider/matched");
            builder = builder.with_bearer_token();
            if (req.region.has_value())
                builder = builder.with_query_param("region", req.region.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentProviderConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_special_providers — Retrieves available special payment providers
    ///
    /// [Not supported yet in AGS Shared Cloud] Get special payment providers, such as ALIPAY, WXPAY. Other detail info: Returns: payment provider list
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// GET /platform/admin/payment/config/provider/special
    [[nodiscard]] auto list_special_providers(
        PaymentConfigListSpecialProvidersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider/special");
            builder = builder.with_bearer_token();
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

    /// update_provider — Updates a payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Updates a payment provider configuration.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment provider configuration identifier.
    ///
    /// PUT /platform/admin/payment/config/provider/{id}
    [[nodiscard]] auto update_provider(
        PaymentConfigUpdateProviderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentProviderConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::PaymentProviderConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_provider — Deletes a payment provider configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Delete payment provider config. Other detail info: Returns: payment provider config
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment provider configuration identifier.
    ///
    /// DELETE /platform/admin/payment/config/provider/{id}
    [[nodiscard]] auto delete_provider(
        PaymentConfigDeleteProviderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/provider/{id}");
            builder = builder.with_path_param("id", req.id);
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

    /// get_tax — Retrieves the global payment tax configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment global tax config. Other detail info: Returns: payment provider list
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [READ]
    ///
    /// GET /platform/admin/payment/config/tax
    [[nodiscard]] auto get_tax(
        PaymentConfigGetTaxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentTaxConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentTaxConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/tax");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PaymentTaxConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_tax — Updates the global payment tax configuration
    ///
    /// [Not supported yet in AGS Shared Cloud] Updates the payment tax configuration for the namespace.
    ///
    /// Required permission: ADMIN:PAYMENT:CONFIG [UPDATE]
    ///
    /// PUT /platform/admin/payment/config/tax
    [[nodiscard]] auto update_tax(
        PaymentConfigUpdateTaxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PaymentTaxConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PaymentTaxConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/payment/config/tax");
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
                return nlohmann::json::parse(resp.body).get<models::PaymentTaxConfigInfo>();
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

#endif // !ACCELBYTE_PLATFORM_PAYMENT_CONFIG_RESOURCE_H_