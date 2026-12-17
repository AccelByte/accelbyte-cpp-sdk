// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_CURRENCIES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_CURRENCIES_RESOURCE_H_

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

// CurrenciesListRequest — Lists available currencies
// GET /platform/public/namespaces/{namespace}/currencies
struct CurrenciesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> currency_type;
};

// CurrenciesResource handles public-scoped currencies operations.
class CurrenciesResource {
public:
    explicit CurrenciesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CurrenciesResource(CurrenciesResource const&) = delete;
    CurrenciesResource(CurrenciesResource&&) = default;
    auto operator=(CurrenciesResource const&) -> CurrenciesResource& = delete;
    auto operator=(CurrenciesResource&&) -> CurrenciesResource& = default;
    ~CurrenciesResource() = default;

    /// list — Lists available currencies
    ///
    /// List currencies of a namespace. Other detail info: Returns: Currency List
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `currencyType`: Filters results by currency type (e.g., REAL or VIRTUAL).
    ///
    /// GET /platform/public/namespaces/{namespace}/currencies
    [[nodiscard]] auto list(
        CurrenciesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CurrencyInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CurrencyInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/currencies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.currency_type.has_value())
                builder = builder.with_query_param("currencyType", req.currency_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::CurrencyInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// CurrenciesListRequest — Lists currencies
// GET /platform/admin/namespaces/{namespace}/currencies
struct CurrenciesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> currency_type;
};

// CurrenciesCreateRequest — Creates a currency
// POST /platform/admin/namespaces/{namespace}/currencies
struct CurrenciesCreateRequest {
    // Required fields
    models::CurrencyCreate body;

    explicit CurrenciesCreateRequest(models::CurrencyCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CurrenciesUpdateRequest — Updates a currency
// PUT /platform/admin/namespaces/{namespace}/currencies/{currencyCode}
struct CurrenciesUpdateRequest {
    // Required fields
    std::string currency_code;
    models::CurrencyUpdate body;

    explicit CurrenciesUpdateRequest(std::string const& currency_code, models::CurrencyUpdate const& body)
        : currency_code(currency_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CurrenciesDeleteRequest — Deletes a currency
// DELETE /platform/admin/namespaces/{namespace}/currencies/{currencyCode}
struct CurrenciesDeleteRequest {
    // Required fields
    std::string currency_code;

    explicit CurrenciesDeleteRequest(std::string const& currency_code)
        : currency_code(currency_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CurrenciesGetConfigRequest — Retrieves the configuration for a specific currency
// GET /platform/admin/namespaces/{namespace}/currencies/{currencyCode}/config
struct CurrenciesGetConfigRequest {
    // Required fields
    std::string currency_code;

    explicit CurrenciesGetConfigRequest(std::string const& currency_code)
        : currency_code(currency_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CurrenciesGetSummaryRequest — Retrieves a summary of a specific currency
// GET /platform/admin/namespaces/{namespace}/currencies/{currencyCode}/summary
struct CurrenciesGetSummaryRequest {
    // Required fields
    std::string currency_code;

    explicit CurrenciesGetSummaryRequest(std::string const& currency_code)
        : currency_code(currency_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CurrenciesResource handles admin-scoped currencies operations.
class CurrenciesResource {
public:
    explicit CurrenciesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CurrenciesResource(CurrenciesResource const&) = delete;
    CurrenciesResource(CurrenciesResource&&) = default;
    auto operator=(CurrenciesResource const&) -> CurrenciesResource& = delete;
    auto operator=(CurrenciesResource&&) -> CurrenciesResource& = default;
    ~CurrenciesResource() = default;

    /// list — Lists currencies
    ///
    /// List currencies of a namespace. Other detail info: Returns: Currency List
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `currencyType`: Currency type to filter by. Valid values: REAL (real money), VIRTUAL (in-game currency).
    ///
    /// GET /platform/admin/namespaces/{namespace}/currencies
    [[nodiscard]] auto list(
        CurrenciesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CurrencyInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CurrencyInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.currency_type.has_value())
                builder = builder.with_query_param("currencyType", req.currency_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::CurrencyInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a currency
    ///
    /// Create a currency. Other detail info: Returns: created currency
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/currencies
    [[nodiscard]] auto create(
        CurrenciesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CurrencyInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CurrencyInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies");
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
                return nlohmann::json::parse(resp.body).get<models::CurrencyInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a currency
    ///
    /// Update a currency by currency code. Other detail info: Returns: updated currency
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code identifying the currency to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/currencies/{currencyCode}
    [[nodiscard]] auto update(
        CurrenciesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CurrencyInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CurrencyInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies/{currencyCode}");
            builder = builder.with_path_param("currencyCode", req.currency_code);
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
                return nlohmann::json::parse(resp.body).get<models::CurrencyInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a currency
    ///
    /// Deletes a currency by its currency code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code identifying the currency to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/currencies/{currencyCode}
    [[nodiscard]] auto delete_(
        CurrenciesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CurrencyInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CurrencyInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies/{currencyCode}");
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
                return nlohmann::json::parse(resp.body).get<models::CurrencyInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_config — Retrieves the configuration for a specific currency
    ///
    /// [SERVICE COMMUNICATION ONLY] Get currency config by code. Other detail info: Returns: simplified Currency
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code identifying the currency whose configuration to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/currencies/{currencyCode}/config
    [[nodiscard]] auto get_config(
        CurrenciesGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CurrencyConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CurrencyConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies/{currencyCode}/config");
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
                return nlohmann::json::parse(resp.body).get<models::CurrencyConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_summary — Retrieves a summary of a specific currency
    ///
    /// Get currency summary by code. Other detail info: Returns: simplified Currency
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CURRENCY [READ]
    ///
    /// Request fields:
    ///
    /// - `currencyCode`: Currency code identifying the currency to summarise.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/currencies/{currencyCode}/summary
    [[nodiscard]] auto get_summary(
        CurrenciesGetSummaryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CurrencySummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CurrencySummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/currencies/{currencyCode}/summary");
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
                return nlohmann::json::parse(resp.body).get<models::CurrencySummary>();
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

#endif // !ACCELBYTE_PLATFORM_CURRENCIES_RESOURCE_H_