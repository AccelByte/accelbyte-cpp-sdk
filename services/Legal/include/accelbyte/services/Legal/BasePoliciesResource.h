// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_BASE_POLICIES_RESOURCE_H_
#define ACCELBYTE_LEGAL_BASE_POLICIES_RESOURCE_H_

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

namespace admin {

// BasePoliciesListRequest — Retrieves base legal policies in a namespace
// GET /agreement/admin/namespaces/{namespace}/base-policies
struct BasePoliciesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<bool> visible_only;
};

// BasePoliciesCreateRequest — Creates a base legal policy
// POST /agreement/admin/namespaces/{namespace}/base-policies
struct BasePoliciesCreateRequest {
    // Required fields
    models::CreateBasePolicyRequest body;

    explicit BasePoliciesCreateRequest(models::CreateBasePolicyRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesGetRequest — Retrieves a base legal policy
// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
struct BasePoliciesGetRequest {
    // Required fields
    std::string base_policy_id;

    explicit BasePoliciesGetRequest(std::string const& base_policy_id)
        : base_policy_id(base_policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesDeleteRequest — Deletes a base legal policy
// DELETE /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
struct BasePoliciesDeleteRequest {
    // Required fields
    std::string base_policy_id;

    explicit BasePoliciesDeleteRequest(std::string const& base_policy_id)
        : base_policy_id(base_policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesUpdateRequest — Updates a base legal policy
// PATCH /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
struct BasePoliciesUpdateRequest {
    // Required fields
    std::string base_policy_id;
    models::UpdateBasePolicyRequest body;

    explicit BasePoliciesUpdateRequest(std::string const& base_policy_id, models::UpdateBasePolicyRequest const& body)
        : base_policy_id(base_policy_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesGetChildRequest — Retrieves a base legal policy for a specific country
// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/countries/{countryCode}
struct BasePoliciesGetChildRequest {
    // Required fields
    std::string base_policy_id;
    std::string country_code;

    explicit BasePoliciesGetChildRequest(std::string const& base_policy_id, std::string const& country_code)
        : base_policy_id(base_policy_id), country_code(country_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesListChildrenRequest — Retrieves all policies under a base legal policy
// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies
struct BasePoliciesListChildrenRequest {
    // Required fields
    std::string base_policy_id;

    explicit BasePoliciesListChildrenRequest(std::string const& base_policy_id)
        : base_policy_id(base_policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesCreateChildRequest — Creates a policy under a base legal policy
// POST /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies
struct BasePoliciesCreateChildRequest {
    // Required fields
    std::string base_policy_id;
    models::CreatePolicyRequest body;

    explicit BasePoliciesCreateChildRequest(std::string const& base_policy_id, models::CreatePolicyRequest const& body)
        : base_policy_id(base_policy_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BasePoliciesListTypesRequest — Retrieves all supported policy types
// GET /agreement/admin/namespaces/{namespace}/policy-types
struct BasePoliciesListTypesRequest {
    // Required fields
    int32_t limit;

    explicit BasePoliciesListTypesRequest(int32_t const& limit)
        : limit(limit) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> offset;
};

// BasePoliciesResource handles admin-scoped base-policies operations.
class BasePoliciesResource {
public:
    explicit BasePoliciesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BasePoliciesResource(BasePoliciesResource const&) = delete;
    BasePoliciesResource(BasePoliciesResource&&) = default;
    auto operator=(BasePoliciesResource const&) -> BasePoliciesResource& = delete;
    auto operator=(BasePoliciesResource&&) -> BasePoliciesResource& = default;
    ~BasePoliciesResource() = default;

    /// list — Retrieves base legal policies in a namespace
    ///
    /// Retrieve base policies in the namespace. Set `limit = -1` to retrieve all records
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `visibleOnly`: Whether to return only visible policies. Defaults to false.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/base-policies
    [[nodiscard]] auto list(
        BasePoliciesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveBasePolicyResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveBasePolicyResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveBasePolicyResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a base legal policy
    ///
    /// Creates a legal policy. Note: the `countryType` field only accepts COUNTRY or COUNTRY_GROUP. COUNTRY_GROUP `countryType` requires the caller to supply `countryGroupName` and `affectedCountries` fields. Policies with COUNTRY_GROUP type cover many countries and apply the same policy to each.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /agreement/admin/namespaces/{namespace}/base-policies
    [[nodiscard]] auto create(
        BasePoliciesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CreateBasePolicyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CreateBasePolicyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies");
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
                return nlohmann::json::parse(resp.body).get<models::CreateBasePolicyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a base legal policy
    ///
    /// Retrieve a base policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
    [[nodiscard]] auto get(
        BasePoliciesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveBasePolicyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveBasePolicyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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
                return nlohmann::json::parse(resp.body).get<models::RetrieveBasePolicyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a base legal policy
    ///
    /// Deletes a base legal policy. Deletion succeeds only if the policy has no published versions and no user has accepted any version.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `namespace`: Game namespace
    ///
    /// DELETE /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
    [[nodiscard]] auto delete_(
        BasePoliciesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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

    /// update — Updates a base legal policy
    ///
    /// Updates an existing base policy. Note: the `countryType` field only accepts COUNTRY or COUNTRY_GROUP. COUNTRY_GROUP `countryType` requires the caller to supply `countryGroupName` and `affectedCountries` fields. Policies with COUNTRY_GROUP type cover many countries and apply the same policy to each.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `namespace`: Game namespace
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}
    [[nodiscard]] auto update(
        BasePoliciesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UpdateBasePolicyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UpdateBasePolicyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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
                return nlohmann::json::parse(resp.body).get<models::UpdateBasePolicyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_child — Retrieves a base legal policy for a specific country
    ///
    /// Retrieve a Base Legal Policy based on a Particular Country.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/countries/{countryCode}
    [[nodiscard]] auto get_child(
        BasePoliciesGetChildRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrievePolicyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrievePolicyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/countries/{countryCode}");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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
                return nlohmann::json::parse(resp.body).get<models::RetrievePolicyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_children — Retrieves all policies under a base legal policy
    ///
    /// Retrieve all policies from Base Legal Policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies
    [[nodiscard]] auto list_children(
        BasePoliciesListChildrenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePoliciesFromBasePolicyResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePoliciesFromBasePolicyResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePoliciesFromBasePolicyResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_child — Creates a policy under a base legal policy
    ///
    /// Creates a policy under a base legal policy. Note: the `countryType` field only accepts COUNTRY or COUNTRY_GROUP. COUNTRY_GROUP policy requires the caller to supply `countryGroupName` and `countries` fields. Policies with COUNTRY_GROUP type cover many countries and apply the same policy to each.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `basePolicyId`: BasePolicy Id
    /// - `namespace`: Game namespace
    ///
    /// POST /agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies
    [[nodiscard]] auto create_child(
        BasePoliciesCreateChildRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CreatePolicyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CreatePolicyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/base-policies/{basePolicyId}/policies");
            builder = builder.with_path_param("basePolicyId", req.base_policy_id);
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
                return nlohmann::json::parse(resp.body).get<models::CreatePolicyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_types — Retrieves all supported policy types
    ///
    /// Retrieves all supported policy types. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `offset`: Number of results to skip for pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /agreement/admin/namespaces/{namespace}/policy-types
    [[nodiscard]] auto list_types(
        BasePoliciesListTypesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePolicyTypeResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePolicyTypeResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policy-types");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("limit", std::to_string(req.limit));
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePolicyTypeResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_BASE_POLICIES_RESOURCE_H_