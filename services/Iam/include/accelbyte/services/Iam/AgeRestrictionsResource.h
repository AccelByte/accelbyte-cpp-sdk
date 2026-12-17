// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_AGE_RESTRICTIONS_RESOURCE_H_
#define ACCELBYTE_IAM_AGE_RESTRICTIONS_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

// AgeRestrictionsGetRequest — Retrieves age restriction settings for a country
// GET /iam/v3/public/namespaces/{namespace}/agerestrictions/countries/{countryCode}
struct AgeRestrictionsGetRequest {
    // Required fields
    std::string country_code;

    explicit AgeRestrictionsGetRequest(std::string const& country_code)
        : country_code(country_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgeRestrictionsResource handles public-scoped age-restrictions operations.
class AgeRestrictionsResource {
public:
    explicit AgeRestrictionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AgeRestrictionsResource(AgeRestrictionsResource const&) = delete;
    AgeRestrictionsResource(AgeRestrictionsResource&&) = default;
    auto operator=(AgeRestrictionsResource const&) -> AgeRestrictionsResource& = delete;
    auto operator=(AgeRestrictionsResource&&) -> AgeRestrictionsResource& = default;
    ~AgeRestrictionsResource() = default;

    /// get — Retrieves age restriction settings for a country
    ///
    /// Get age restriction by country code. It will always get by publisher namespace
    ///
    /// Request fields:
    ///
    /// - `countryCode`: ISO 3166-1 alpha-2 country code to look up age restrictions for.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/agerestrictions/countries/{countryCode}
    [[nodiscard]] auto get(
        AgeRestrictionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCountryV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCountryV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/agerestrictions/countries/{countryCode}");
            builder = builder.with_path_param("countryCode", req.country_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelCountryV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// AgeRestrictionsListRequest — Retrieves age restriction status for a namespace
// GET /iam/v3/admin/namespaces/{namespace}/agerestrictions
struct AgeRestrictionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AgeRestrictionsUpdateRequest — Updates age restriction configuration for a namespace
// PATCH /iam/v3/admin/namespaces/{namespace}/agerestrictions
struct AgeRestrictionsUpdateRequest {
    // Required fields
    models::ModelAgeRestrictionRequest body;

    explicit AgeRestrictionsUpdateRequest(models::ModelAgeRestrictionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgeRestrictionsListCountriesRequest — Lists country age restrictions for a namespace
// GET /iam/v3/admin/namespaces/{namespace}/agerestrictions/countries
struct AgeRestrictionsListCountriesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AgeRestrictionsUpdateCountryRequest — Updates age restriction for a specific country
// PATCH /iam/v3/admin/namespaces/{namespace}/agerestrictions/countries/{countryCode}
struct AgeRestrictionsUpdateCountryRequest {
    // Required fields
    std::string country_code;
    models::ModelCountryAgeRestrictionV3Request body;

    explicit AgeRestrictionsUpdateCountryRequest(std::string const& country_code, models::ModelCountryAgeRestrictionV3Request const& body)
        : country_code(country_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgeRestrictionsResource handles admin-scoped age-restrictions operations.
class AgeRestrictionsResource {
public:
    explicit AgeRestrictionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AgeRestrictionsResource(AgeRestrictionsResource const&) = delete;
    AgeRestrictionsResource(AgeRestrictionsResource&&) = default;
    auto operator=(AgeRestrictionsResource const&) -> AgeRestrictionsResource& = delete;
    auto operator=(AgeRestrictionsResource&&) -> AgeRestrictionsResource& = default;
    ~AgeRestrictionsResource() = default;

    /// list — Retrieves age restriction status for a namespace
    ///
    /// Returns the age restriction configuration for the specified namespace, including whether age restriction is active and the minimum age threshold.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AGERESTRICTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/agerestrictions
    [[nodiscard]] auto list(
        AgeRestrictionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelAgeRestrictionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelAgeRestrictionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/agerestrictions");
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
                return nlohmann::json::parse(resp.body).get<models::ModelAgeRestrictionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates age restriction configuration for a namespace
    ///
    /// Updates the age restriction configuration for the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AGERESTRICTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/agerestrictions
    [[nodiscard]] auto update(
        AgeRestrictionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelAgeRestrictionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelAgeRestrictionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/agerestrictions");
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
                return nlohmann::json::parse(resp.body).get<models::ModelAgeRestrictionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_countries — Lists country age restrictions for a namespace
    ///
    /// Returns the age restriction settings for each country in the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AGERESTRICTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/agerestrictions/countries
    [[nodiscard]] auto list_countries(
        AgeRestrictionsListCountriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelCountryV3Response>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelCountryV3Response>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/agerestrictions/countries");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelCountryV3Response>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_country — Updates age restriction for a specific country
    ///
    /// Updates the age restriction setting for a specific country in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AGERESTRICTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/agerestrictions/countries/{countryCode}
    [[nodiscard]] auto update_country(
        AgeRestrictionsUpdateCountryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCountryV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCountryV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/agerestrictions/countries/{countryCode}");
            builder = builder.with_path_param("countryCode", req.country_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelCountryV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_AGE_RESTRICTIONS_RESOURCE_H_