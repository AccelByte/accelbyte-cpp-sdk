// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_POLICIES_RESOURCE_H_
#define ACCELBYTE_LEGAL_POLICIES_RESOURCE_H_

#include "models/LegalModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::legal {

// PoliciesListCountriesRequest — Retrieves countries that have active legal policies
// GET /agreement/public/policies/countries/list
struct PoliciesListCountriesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PoliciesListAllRequest — Retrieves the latest active policies for a country
// GET /agreement/public/policies/countries/{countryCode}
struct PoliciesListAllRequest {
    // Required fields
    std::string country_code;

    explicit PoliciesListAllRequest(std::string const& country_code)
        : country_code(country_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> default_on_empty;
    std::optional<std::string> policy_type;
    std::optional<std::string> tags;
    std::optional<bool> visible_only;
};

// PoliciesListMyCountryRequest — Retrieves the latest active policies for a namespace and country
// GET /agreement/public/policies/namespaces/{namespace}
struct PoliciesListMyCountryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> always_include_default;
    std::optional<bool> default_on_empty;
    std::optional<std::string> policy_type;
    std::optional<std::string> tags;
    std::optional<bool> visible_only;
};

// PoliciesListV1Request — Retrieves the latest active policies for a namespace and country
// GET /agreement/public/policies/namespaces/{namespace}/countries/{countryCode}
struct PoliciesListV1Request {
    // Required fields
    std::string country_code;

    explicit PoliciesListV1Request(std::string const& country_code)
        : country_code(country_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> always_include_default;
    std::optional<bool> default_on_empty;
    std::optional<std::string> policy_type;
    std::optional<std::string> tags;
    std::optional<bool> visible_only;
};

// PoliciesListRequest — Retrieves the latest active policies for a namespace and country (v2)
// GET /agreement/v2/public/policies/namespaces/{namespace}/countries/{countryCode}
struct PoliciesListRequest {
    // Required fields
    std::string country_code;
    std::string client_id;

    explicit PoliciesListRequest(std::string const& country_code, std::string const& client_id)
        : country_code(country_code), client_id(client_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PoliciesResource handles public-scoped policies operations.
class PoliciesResource {
public:
    explicit PoliciesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PoliciesResource(PoliciesResource const&) = delete;
    PoliciesResource(PoliciesResource&&) = default;
    auto operator=(PoliciesResource const&) -> PoliciesResource& = delete;
    auto operator=(PoliciesResource&&) -> PoliciesResource& = default;
    ~PoliciesResource() = default;

    /// list_countries — Retrieves countries that have active legal policies
    ///
    /// Retrieve List of Countries that have Active and Visible Legal Policies.
    ///
    /// GET /agreement/public/policies/countries/list
    [[nodiscard]] auto list_countries(
        PoliciesListCountriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<std::string>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<std::string>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/policies/countries/list");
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

    /// list_all — Retrieves the latest active policies for a country
    ///
    /// Retrieves the active latest policies for a country. Filter results by policy type or tags; set defaultOnEmpty to true to fall back to the default country-specific policy when the requested country has no active policies.
    ///
    /// Request fields:
    ///
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `defaultOnEmpty`: If true, returns the default country-specific policy when no active policies exist for the requested country.
    /// - `policyType`: Filters results by policy type. Omit to return all policy types.
    /// - `tags`: Comma-separated list of tags to filter policies by.
    /// - `visibleOnly`: If true, returns only policies visible to end users.
    ///
    /// GET /agreement/public/policies/countries/{countryCode}
    [[nodiscard]] auto list_all(
        PoliciesListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/policies/countries/{countryCode}");
            builder = builder.with_path_param("countryCode", req.country_code);
            if (req.default_on_empty.has_value())
                builder = builder.with_query_param("defaultOnEmpty", req.default_on_empty.value() ? "true" : "false");
            if (req.policy_type.has_value())
                builder = builder.with_query_param("policyType", req.policy_type.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            if (req.visible_only.has_value())
                builder = builder.with_query_param("visibleOnly", req.visible_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePolicyPublicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_country — Retrieves the latest active policies for a namespace and country
    ///
    /// Retrieves active latest policies for the namespace, using the country from the user token. Filter by policy type or tags; set defaultOnEmpty to true to fall back to the default country-specific policy. Set alwaysIncludeDefault to true to always include default policies alongside country-specific ones.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `alwaysIncludeDefault`: If true, always includes default policies alongside country-specific ones in the response.
    /// - `defaultOnEmpty`: If true, returns the default country-specific policy when no active policies exist for the user's country.
    /// - `policyType`: Filters results by policy type. Omit to return all policy types.
    /// - `tags`: Comma-separated list of tags to filter policies by.
    /// - `visibleOnly`: If true, returns only policies visible to end users.
    ///
    /// GET /agreement/public/policies/namespaces/{namespace}
    [[nodiscard]] auto list_my_country(
        PoliciesListMyCountryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/policies/namespaces/{namespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.always_include_default.has_value())
                builder = builder.with_query_param("alwaysIncludeDefault", req.always_include_default.value() ? "true" : "false");
            if (req.default_on_empty.has_value())
                builder = builder.with_query_param("defaultOnEmpty", req.default_on_empty.value() ? "true" : "false");
            if (req.policy_type.has_value())
                builder = builder.with_query_param("policyType", req.policy_type.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            if (req.visible_only.has_value())
                builder = builder.with_query_param("visibleOnly", req.visible_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePolicyPublicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_v1 — Retrieves the latest active policies for a namespace and country
    ///
    /// Retrieves active latest policies for the specified namespace and country. Filter by policy type or tags; set defaultOnEmpty to true to fall back to the default country-specific policy. Set alwaysIncludeDefault to true to always include default policies alongside country-specific ones.
    ///
    /// Request fields:
    ///
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `namespace`: Game namespace
    /// - `alwaysIncludeDefault`: If true, always includes default policies alongside country-specific ones in the response.
    /// - `defaultOnEmpty`: If true, returns the default country-specific policy when no active policies exist for the requested country.
    /// - `policyType`: Filters results by policy type. Omit to return all policy types.
    /// - `tags`: Comma-separated list of tags to filter policies by.
    /// - `visibleOnly`: If true, returns only policies visible to end users.
    ///
    /// GET /agreement/public/policies/namespaces/{namespace}/countries/{countryCode}
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        PoliciesListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePolicyPublicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/policies/namespaces/{namespace}/countries/{countryCode}");
            builder = builder.with_path_param("countryCode", req.country_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            if (req.always_include_default.has_value())
                builder = builder.with_query_param("alwaysIncludeDefault", req.always_include_default.value() ? "true" : "false");
            if (req.default_on_empty.has_value())
                builder = builder.with_query_param("defaultOnEmpty", req.default_on_empty.value() ? "true" : "false");
            if (req.policy_type.has_value())
                builder = builder.with_query_param("policyType", req.policy_type.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            if (req.visible_only.has_value())
                builder = builder.with_query_param("visibleOnly", req.visible_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePolicyPublicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves the latest active policies for a namespace and country (v2)
    ///
    /// Lists all active policies for the registration page, including both optional and mandatory documents, filtered by namespace, country, and client. The service resolves results per-client and includes country-specific and default policies based on the configuration.
    ///
    /// Request fields:
    ///
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `namespace`: Game namespace
    /// - `clientId`: OAuth client ID
    ///
    /// GET /agreement/v2/public/policies/namespaces/{namespace}/countries/{countryCode}
    [[nodiscard]] auto list(
        PoliciesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveSimplePolicyPublicResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveSimplePolicyPublicResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/v2/public/policies/namespaces/{namespace}/countries/{countryCode}");
            builder = builder.with_path_param("countryCode", req.country_code);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("clientId", req.client_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveSimplePolicyPublicResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// PoliciesDeleteRequest — Deletes a country-specific policy
// DELETE /agreement/admin/namespaces/{namespace}/policies/{policyId}
struct PoliciesDeleteRequest {
    // Required fields
    std::string policy_id;

    explicit PoliciesDeleteRequest(std::string const& policy_id)
        : policy_id(policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PoliciesUpdateRequest — Updates a country-specific policy
// PATCH /agreement/admin/namespaces/{namespace}/policies/{policyId}
struct PoliciesUpdateRequest {
    // Required fields
    std::string policy_id;
    models::UpdatePolicyRequest body;

    explicit PoliciesUpdateRequest(std::string const& policy_id, models::UpdatePolicyRequest const& body)
        : policy_id(policy_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PoliciesSetDefaultRequest — Sets a policy as the default
// PATCH /agreement/admin/namespaces/{namespace}/policies/{policyId}/default
struct PoliciesSetDefaultRequest {
    // Required fields
    std::string policy_id;

    explicit PoliciesSetDefaultRequest(std::string const& policy_id)
        : policy_id(policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PoliciesResource handles admin-scoped policies operations.
class PoliciesResource {
public:
    explicit PoliciesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PoliciesResource(PoliciesResource const&) = delete;
    PoliciesResource(PoliciesResource&&) = default;
    auto operator=(PoliciesResource const&) -> PoliciesResource& = delete;
    auto operator=(PoliciesResource&&) -> PoliciesResource& = default;
    ~PoliciesResource() = default;

    /// delete — Deletes a country-specific policy
    ///
    /// Deletes a policy. Deletion succeeds only if the policy is not the default and no user has accepted any version under it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyId`: ID of the policy to delete.
    ///
    /// DELETE /agreement/admin/namespaces/{namespace}/policies/{policyId}
    [[nodiscard]] auto delete_(
        PoliciesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/{policyId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyId", req.policy_id);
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

    /// update — Updates a country-specific policy
    ///
    /// Update country-specific and country-group policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyId`: ID of the policy to update.
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/policies/{policyId}
    [[nodiscard]] auto update(
        PoliciesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/{policyId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyId", req.policy_id);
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

    /// set_default — Sets a policy as the default
    ///
    /// Update a policy to be the default.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyId`: ID of the policy to set as default.
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/policies/{policyId}/default
    [[nodiscard]] auto set_default(
        PoliciesSetDefaultRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/{policyId}/default");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyId", req.policy_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_POLICIES_RESOURCE_H_