// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_COUNTRIES_RESOURCE_H_
#define ACCELBYTE_IAM_COUNTRIES_RESOURCE_H_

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

// CountriesListRequest — Retrieves the list of countries
// GET /iam/v3/public/namespaces/{namespace}/countries
struct CountriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// CountriesResource handles public-scoped countries operations.
class CountriesResource {
public:
    explicit CountriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CountriesResource(CountriesResource const&) = delete;
    CountriesResource(CountriesResource&&) = default;
    auto operator=(CountriesResource const&) -> CountriesResource& = delete;
    auto operator=(CountriesResource&&) -> CountriesResource& = default;
    ~CountriesResource() = default;

    /// list — Retrieves the list of countries
    ///
    /// Public get country list, will filter out countries in black list
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/countries
    [[nodiscard]] auto list(
        CountriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelCountryResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelCountryResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/countries");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelCountryResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// CountriesListRequest — Lists available countries
// GET /iam/v3/admin/namespaces/{namespace}/countries
struct CountriesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> filter_blacklist;
};

// CountriesGetDenyListRequest — Retrieves the country blacklist
// GET /iam/v3/admin/namespaces/{namespace}/countries/blacklist
struct CountriesGetDenyListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// CountriesUpdateDenyListRequest — Updates the country blacklist
// POST /iam/v3/admin/namespaces/{namespace}/countries/blacklist
struct CountriesUpdateDenyListRequest {
    // Required fields
    models::ModelCountryBlacklistRequest body;

    explicit CountriesUpdateDenyListRequest(models::ModelCountryBlacklistRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// CountriesResource handles admin-scoped countries operations.
class CountriesResource {
public:
    explicit CountriesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    CountriesResource(CountriesResource const&) = delete;
    CountriesResource(CountriesResource&&) = default;
    auto operator=(CountriesResource const&) -> CountriesResource& = delete;
    auto operator=(CountriesResource&&) -> CountriesResource& = default;
    ~CountriesResource() = default;

    /// list — Lists available countries
    ///
    /// Admin get country list
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `filterBlacklist`: Filter black list
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/countries
    [[nodiscard]] auto list(
        CountriesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelCountryResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelCountryResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/countries");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.filter_blacklist.has_value())
                builder = builder.with_query_param("filterBlacklist", req.filter_blacklist.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelCountryResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_deny_list — Retrieves the country blacklist
    ///
    /// Admin get country blacklist
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/countries/blacklist
    [[nodiscard]] auto get_deny_list(
        CountriesGetDenyListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCountryBlacklistResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCountryBlacklistResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/countries/blacklist");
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
                return nlohmann::json::parse(resp.body).get<models::ModelCountryBlacklistResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_deny_list — Updates the country blacklist
    ///
    /// Admin update country blacklist
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/countries/blacklist
    [[nodiscard]] auto update_deny_list(
        CountriesUpdateDenyListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/countries/blacklist");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_COUNTRIES_RESOURCE_H_