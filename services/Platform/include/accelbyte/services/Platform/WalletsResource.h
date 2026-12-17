// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_WALLETS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_WALLETS_RESOURCE_H_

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

// WalletsGetMyByCurrencyRequest — Retrieves the current user's wallet for a currency
// GET /platform/public/namespaces/{namespace}/users/me/wallets/{currencyCode}
struct WalletsGetMyByCurrencyRequest {
    // Required fields
    std::string currency_code;

    explicit WalletsGetMyByCurrencyRequest(std::string const& currency_code)
        : currency_code(currency_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsGetRequest — Retrieves a wallet by currency code
// GET /platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}
struct WalletsGetRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;

    explicit WalletsGetRequest(std::string const& currency_code, std::string const& user_id)
        : currency_code(currency_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsListTransactionsRequest — Lists wallet transactions for a currency code
// GET /platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/transactions
struct WalletsListTransactionsRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;

    explicit WalletsListTransactionsRequest(std::string const& currency_code, std::string const& user_id)
        : currency_code(currency_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> balance_source;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// WalletsResource handles public-scoped wallets operations.
class WalletsResource {
public:
    explicit WalletsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    WalletsResource(WalletsResource const&) = delete;
    WalletsResource(WalletsResource&&) = default;
    auto operator=(WalletsResource const&) -> WalletsResource& = delete;
    auto operator=(WalletsResource&&) -> WalletsResource& = default;
    ~WalletsResource() = default;

    /// get_my_by_currency — Retrieves the current user's wallet for a currency
    ///
    /// Retrieves the current user's wallet for the specified currency. The namespace can be the publisher namespace to retrieve the wallet in a publisher context.
    ///
    /// Required permission: NAMESPACE:{namespace}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/wallets/{currencyCode}
    [[nodiscard]] auto get_my_by_currency(
        WalletsGetMyByCurrencyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWallet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWallet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/wallets/{currencyCode}");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformWallet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a wallet by currency code
    ///
    /// Get a wallet by currency code. Other detail info: Returns: wallet info
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}
    [[nodiscard]] auto get(
        WalletsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWallet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWallet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformWallet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_transactions — Lists wallet transactions for a currency code
    ///
    /// Lists wallet transactions for a currency code, ordered by creation time descending. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `balanceSource`: balanceSource
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/transactions
    [[nodiscard]] auto list_transactions(
        WalletsListTransactionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletTransactionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletTransactionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/transactions");
            builder = builder.with_path_param("currencyCode", req.currency_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.balance_source.has_value())
                builder = builder.with_query_param("balanceSource", req.balance_source.value());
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
                return nlohmann::json::parse(resp.body).get<models::WalletTransactionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// WalletsGetPlatformConfigRequest — Retrieves the platform wallet config list
// GET /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config
struct WalletsGetPlatformConfigRequest {
    // Required fields
    std::string platform;

    explicit WalletsGetPlatformConfigRequest(std::string const& platform)
        : platform(platform) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsUpdatePlatformConfigRequest — Updates the platform wallet config
// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config
struct WalletsUpdatePlatformConfigRequest {
    // Required fields
    std::string platform;
    models::PlatformWalletConfigUpdate body;

    explicit WalletsUpdatePlatformConfigRequest(std::string const& platform, models::PlatformWalletConfigUpdate const& body)
        : platform(platform), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsResetPlatformConfigRequest — Resets the platform wallet config to defaults
// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config/reset
struct WalletsResetPlatformConfigRequest {
    // Required fields
    std::string platform;

    explicit WalletsResetPlatformConfigRequest(std::string const& platform)
        : platform(platform) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsGetCurrencySummaryRequest — Retrieves currency wallet summary for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/summary
struct WalletsGetCurrencySummaryRequest {
    // Required fields
    std::string user_id;

    explicit WalletsGetCurrencySummaryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsDebitCurrencyRequest — Debits a user wallet by currency code
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/debit
struct WalletsDebitCurrencyRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;
    models::DebitByCurrencyCodeRequest body;

    explicit WalletsDebitCurrencyRequest(std::string const& currency_code, std::string const& user_id, models::DebitByCurrencyCodeRequest const& body)
        : currency_code(currency_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsListTransactionsByCurrencyRequest — Lists currency transactions for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/transactions
struct WalletsListTransactionsByCurrencyRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;

    explicit WalletsListTransactionsByCurrencyRequest(std::string const& currency_code, std::string const& user_id)
        : currency_code(currency_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// WalletsGetBalanceRequest — Checks if a user has sufficient wallet balance
// POST /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/balanceCheck
struct WalletsGetBalanceRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;
    models::DebitByWalletPlatformRequest request;

    explicit WalletsGetBalanceRequest(std::string const& currency_code, std::string const& user_id, models::DebitByWalletPlatformRequest const& request)
        : currency_code(currency_code), user_id(user_id), request(request) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsCreditRequest — Credits a user wallet by currency code and balance origin
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/credit
struct WalletsCreditRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;
    models::CreditRequest body;

    explicit WalletsCreditRequest(std::string const& currency_code, std::string const& user_id, models::CreditRequest const& body)
        : currency_code(currency_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsDebitPlatformRequest — Debits a user wallet by currency code and client platform
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/debitByWalletPlatform
struct WalletsDebitPlatformRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;
    models::DebitByWalletPlatformRequest request;

    explicit WalletsDebitPlatformRequest(std::string const& currency_code, std::string const& user_id, models::DebitByWalletPlatformRequest const& request)
        : currency_code(currency_code), user_id(user_id), request(request) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsPayRequest — Pays with a user wallet by currency code and client platform
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/payment
struct WalletsPayRequest {
    // Required fields
    std::string currency_code;
    std::string user_id;
    models::PaymentRequest body;

    explicit WalletsPayRequest(std::string const& currency_code, std::string const& user_id, models::PaymentRequest const& body)
        : currency_code(currency_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsGetConfigRequest — Retrieves the wallet configuration for a namespace
// GET /platform/admin/namespaces/{namespace}/wallet/config
struct WalletsGetConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsUpdateConfigRequest — Updates the wallet configuration for a namespace
// PUT /platform/admin/namespaces/{namespace}/wallet/config
struct WalletsUpdateConfigRequest {
    // Required fields
    models::WalletConfigUpdate body;

    explicit WalletsUpdateConfigRequest(models::WalletConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsBulkCreditRequest — Credits multiple users' wallets in bulk
// POST /platform/admin/namespaces/{namespace}/wallets/credit
struct WalletsBulkCreditRequest {
    // Required fields
    std::vector<models::BulkCreditRequest> body;

    explicit WalletsBulkCreditRequest(std::vector<models::BulkCreditRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsBulkDebitRequest — Debits multiple users' wallets in bulk
// POST /platform/admin/namespaces/{namespace}/wallets/debit
struct WalletsBulkDebitRequest {
    // Required fields
    std::vector<models::BulkDebitRequest> body;

    explicit WalletsBulkDebitRequest(std::vector<models::BulkDebitRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WalletsResource handles admin-scoped wallets operations.
class WalletsResource {
public:
    explicit WalletsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    WalletsResource(WalletsResource const&) = delete;
    WalletsResource(WalletsResource&&) = default;
    auto operator=(WalletsResource const&) -> WalletsResource& = delete;
    auto operator=(WalletsResource&&) -> WalletsResource& = default;
    ~WalletsResource() = default;

    /// get_platform_config — Retrieves the platform wallet config list
    ///
    /// Get platform wallet config list. Other detail info: Returns: wallet info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform identifier.
    ///
    /// GET /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config
    [[nodiscard]] auto get_platform_config(
        WalletsGetPlatformConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PlatformWalletConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_platform_config — Updates the platform wallet config
    ///
    /// Update platform wallet config. Other detail info: Returns: platform wallet config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform identifier to update the config for.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config
    [[nodiscard]] auto update_platform_config(
        WalletsUpdatePlatformConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformWalletConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_platform_config — Resets the platform wallet config to defaults
    ///
    /// Reset platform wallet config to default config. Other detail info: Returns: platform wallet config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform identifier to reset the config for.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config/reset
    [[nodiscard]] auto reset_platform_config(
        WalletsResetPlatformConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWalletConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/{platform}/wallet/config/reset");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformWalletConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_currency_summary — Retrieves currency wallet summary for a user
    ///
    /// Get user currency wallet summary. Other detail info: (READ) Returns: currency wallet summary
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/summary
    [[nodiscard]] auto get_currency_summary(
        WalletsGetCurrencySummaryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CurrencyWallet>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CurrencyWallet>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/summary");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::CurrencyWallet>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// debit_currency — Debits a user wallet by currency code
    ///
    /// Debit a user wallet by currency code, default is debit system wallet.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to debit.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/debit
    [[nodiscard]] auto debit_currency(
        WalletsDebitCurrencyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/debit");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::WalletInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_transactions_by_currency — Lists currency transactions for a user
    ///
    /// Lists currency transactions for a user, ordered by creation time descending. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code to filter transactions by.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/transactions
    [[nodiscard]] auto list_transactions_by_currency(
        WalletsListTransactionsByCurrencyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletTransactionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletTransactionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/currencies/{currencyCode}/transactions");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::WalletTransactionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_balance — Checks if a user has sufficient wallet balance
    ///
    /// Checks if the user has enough balance based on the provided criteria. Other detail info: Returns: boolean value indicating if the user has enough balance
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to check.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/balanceCheck
    [[nodiscard]] auto get_balance(
        WalletsGetBalanceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CheckBalanceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CheckBalanceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/balanceCheck");
            builder = builder.with_path_param("currencyCode", req.currency_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.request).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::CheckBalanceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// credit — Credits a user wallet by currency code and balance origin
    ///
    /// Credit a user wallet by currency code and balance origin, if wallet not exists, it will create a new wallet. Other detail info: (UPDATE)
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to credit.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/credit
    [[nodiscard]] auto credit(
        WalletsCreditRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/credit");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::WalletInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// debit_platform — Debits a user wallet by currency code and client platform
    ///
    /// Debits a user's wallet by currency code and client platform. Metadata key names cannot start with '$' or contain '.'.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to debit.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/debitByWalletPlatform
    [[nodiscard]] auto debit_platform(
        WalletsDebitPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWallet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWallet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/debitByWalletPlatform");
            builder = builder.with_path_param("currencyCode", req.currency_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.request).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::PlatformWallet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// pay — Pays with a user wallet by currency code and client platform
    ///
    /// Pay with user wallet by currency code and client platform.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code of the wallet to charge.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/payment
    [[nodiscard]] auto pay(
        WalletsPayRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformWallet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformWallet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/wallets/{currencyCode}/payment");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformWallet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_config — Retrieves the wallet configuration for a namespace
    ///
    /// Get wallet config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/wallet/config
    [[nodiscard]] auto get_config(
        WalletsGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/wallet/config");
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
                return nlohmann::json::parse(resp.body).get<models::WalletConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the wallet configuration for a namespace
    ///
    /// Update wallet config of a namespace
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/wallet/config
    [[nodiscard]] auto update_config(
        WalletsUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::WalletConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::WalletConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/wallet/config");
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
                return nlohmann::json::parse(resp.body).get<models::WalletConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_credit — Credits multiple users' wallets in bulk
    ///
    /// Credit different users' wallets. Other detail info: Returns: bulk credit result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/wallets/credit
    [[nodiscard]] auto bulk_credit(
        WalletsBulkCreditRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkCreditResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkCreditResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/wallets/credit");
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
                return nlohmann::json::parse(resp.body).get<models::BulkCreditResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_debit — Debits multiple users' wallets in bulk
    ///
    /// Debit different users' wallets. Other detail info: Returns: bulk credit result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:WALLET [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/wallets/debit
    [[nodiscard]] auto bulk_debit(
        WalletsBulkDebitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkDebitResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkDebitResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/wallets/debit");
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
                return nlohmann::json::parse(resp.body).get<models::BulkDebitResult>();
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

#endif // !ACCELBYTE_PLATFORM_WALLETS_RESOURCE_H_