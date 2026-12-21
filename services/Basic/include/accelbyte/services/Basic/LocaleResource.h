// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_LOCALE_RESOURCE_H_
#define ACCELBYTE_BASIC_LOCALE_RESOURCE_H_

#include "models/BasicModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::basic {

// LocaleGetTimeRequest — Retrieves server time
// GET /basic/v1/public/misc/time
struct LocaleGetTimeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleListLanguagesRequest — Lists languages
// GET /basic/v1/public/namespaces/{namespace}/misc/languages
struct LocaleListLanguagesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleListTimeZonesRequest — Lists time zones
// GET /basic/v1/public/namespaces/{namespace}/misc/timezones
struct LocaleListTimeZonesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleResource handles public-scoped locale operations.
class LocaleResource {
public:
    explicit LocaleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LocaleResource(LocaleResource const&) = delete;
    LocaleResource(LocaleResource&&) = default;
    auto operator=(LocaleResource const&) -> LocaleResource& = delete;
    auto operator=(LocaleResource&&) -> LocaleResource& = default;
    ~LocaleResource() = default;

    /// get_time — Retrieves server time
    ///
    /// Returns the current server time as an ISO 8601 timestamp. Useful for clock synchronisation and validating time-sensitive operations.
    ///
    /// GET /basic/v1/public/misc/time
    [[nodiscard]] auto get_time(
        LocaleGetTimeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/misc/time");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RetrieveTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_languages — Lists languages
    ///
    /// Lists all supported languages available in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/misc/languages
    [[nodiscard]] auto list_languages(
        LocaleListLanguagesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/misc/languages");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// list_time_zones — Lists time zones
    ///
    /// Lists all supported time zones available in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/misc/timezones
    [[nodiscard]] auto list_time_zones(
        LocaleListTimeZonesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/misc/timezones");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// LocaleListCountryGroupsRequest — Lists country groups
// GET /basic/v1/admin/namespaces/{namespace}/misc/countrygroups
struct LocaleListCountryGroupsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> group_code;
};

// LocaleAddCountryGroupRequest — Adds a country group
// POST /basic/v1/admin/namespaces/{namespace}/misc/countrygroups
struct LocaleAddCountryGroupRequest {
    // Required fields
    models::AddCountryGroupRequest body;

    explicit LocaleAddCountryGroupRequest(models::AddCountryGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleUpdateCountryGroupRequest — Updates a country group
// PUT /basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}
struct LocaleUpdateCountryGroupRequest {
    // Required fields
    std::string country_group_code;
    models::UpdateCountryGroupRequest body;

    explicit LocaleUpdateCountryGroupRequest(std::string const& country_group_code, models::UpdateCountryGroupRequest const& body)
        : country_group_code(country_group_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleDeleteCountryGroupRequest — Deletes a country group
// DELETE /basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}
struct LocaleDeleteCountryGroupRequest {
    // Required fields
    std::string country_group_code;

    explicit LocaleDeleteCountryGroupRequest(std::string const& country_group_code)
        : country_group_code(country_group_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleListLanguagesRequest — Lists languages
// GET /basic/v1/admin/namespaces/{namespace}/misc/languages
struct LocaleListLanguagesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleListTimeZonesRequest — Lists time zones
// GET /basic/v1/admin/namespaces/{namespace}/misc/timezones
struct LocaleListTimeZonesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// LocaleResource handles admin-scoped locale operations.
class LocaleResource {
public:
    explicit LocaleResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LocaleResource(LocaleResource const&) = delete;
    LocaleResource(LocaleResource&&) = default;
    auto operator=(LocaleResource const&) -> LocaleResource& = delete;
    auto operator=(LocaleResource&&) -> LocaleResource& = default;
    ~LocaleResource() = default;

    /// list_country_groups — Lists country groups
    ///
    /// Lists country groups in the namespace. Returns all country groups if `groupCode` is not specified.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `groupCode`: GroupCode, only accept alphabet and whitespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/misc/countrygroups
    [[nodiscard]] auto list_country_groups(
        LocaleListCountryGroupsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveCountryGroupResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveCountryGroupResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/countrygroups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.group_code.has_value())
                builder = builder.with_query_param("groupCode", req.group_code.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveCountryGroupResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_country_group — Adds a country group
    ///
    /// Adds a new country group to the namespace. Country codes must follow ISO 3166-1 alpha-2.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /basic/v1/admin/namespaces/{namespace}/misc/countrygroups
    [[nodiscard]] auto add_country_group(
        LocaleAddCountryGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AddCountryGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AddCountryGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/countrygroups");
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
                return nlohmann::json::parse(resp.body).get<models::AddCountryGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_country_group — Updates a country group
    ///
    /// Updates a country group. The group identified by `countryGroupCode` must already exist. To update only `countryGroupName`, omit `countries` or pass an empty array. To update only `countries`, omit `countryGroupName` or pass a blank value.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `countryGroupCode`: GroupCode, only accept alphabet and whitespace
    /// - `namespace`: Game namespace
    ///
    /// PUT /basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}
    [[nodiscard]] auto update_country_group(
        LocaleUpdateCountryGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CountryGroupObject, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CountryGroupObject, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}");
            builder = builder.with_path_param("countryGroupCode", req.country_group_code);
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
                return nlohmann::json::parse(resp.body).get<models::CountryGroupObject>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_country_group — Deletes a country group
    ///
    /// Deletes a country group by its country group code. Typically used to remove test data.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:MISC [DELETE]
    ///
    /// Request fields:
    ///
    /// - `countryGroupCode`: GroupCode, only accept alphabet and whitespace
    /// - `namespace`: Game namespace
    ///
    /// DELETE /basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}
    [[nodiscard]] auto delete_country_group(
        LocaleDeleteCountryGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/countrygroups/{countryGroupCode}");
            builder = builder.with_path_param("countryGroupCode", req.country_group_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// list_languages — Lists languages
    ///
    /// Lists all supported languages available in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/misc/languages
    [[nodiscard]] auto list_languages(
        LocaleListLanguagesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/languages");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, std::string>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_time_zones — Lists time zones
    ///
    /// Lists all supported time zones available in the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/misc/timezones
    [[nodiscard]] auto list_time_zones(
        LocaleListTimeZonesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/misc/timezones");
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
                return nlohmann::json::parse(resp.body).get<std::vector<std::string>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::basic

#endif // !ACCELBYTE_BASIC_LOCALE_RESOURCE_H_