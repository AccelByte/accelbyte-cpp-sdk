// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_ELIGIBILITIES_RESOURCE_H_
#define ACCELBYTE_LEGAL_ELIGIBILITIES_RESOURCE_H_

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

// EligibilitiesListRequest — Checks the current user's legal eligibility
// GET /agreement/public/eligibilities/namespaces/{namespace}
struct EligibilitiesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// EligibilitiesGetRequest — Checks legal eligibility for a specific user
// GET /agreement/public/eligibilities/namespaces/{namespace}/countries/{countryCode}/clients/{clientId}/users/{userId}
struct EligibilitiesGetRequest {
    // Required fields
    std::string client_id;
    std::string country_code;
    std::string user_id;

    explicit EligibilitiesGetRequest(std::string const& client_id, std::string const& country_code, std::string const& user_id)
        : client_id(client_id), country_code(country_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EligibilitiesResource handles public-scoped eligibilities operations.
class EligibilitiesResource {
public:
    explicit EligibilitiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EligibilitiesResource(EligibilitiesResource const&) = delete;
    EligibilitiesResource(EligibilitiesResource&&) = default;
    auto operator=(EligibilitiesResource const&) -> EligibilitiesResource& = delete;
    auto operator=(EligibilitiesResource&&) -> EligibilitiesResource& = default;
    ~EligibilitiesResource() = default;

    /// list — Checks the current user's legal eligibility
    ///
    /// Retrieves active policies and their compliance status for the current user. Supports cross-namespace checking: if the user has already accepted a policy in another namespace, that acceptance counts as eligible.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/public/eligibilities/namespaces/{namespace}
    [[nodiscard]] auto list(
        EligibilitiesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveUserEligibilitiesResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveUserEligibilitiesResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/eligibilities/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveUserEligibilitiesResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Checks legal eligibility for a specific user
    ///
    /// Retrieves active policies and their compliance status for a specific user. Supports cross-namespace checking between the game namespace and publisher namespace: if the user has accepted a policy in the publisher namespace, it also counts as eligible in non-publisher namespaces.
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `countryCode`: ISO 3166-1 alpha-2 country code.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /agreement/public/eligibilities/namespaces/{namespace}/countries/{countryCode}/clients/{clientId}/users/{userId}
    [[nodiscard]] auto get(
        EligibilitiesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveUserEligibilitiesIndirectResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveUserEligibilitiesIndirectResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/eligibilities/namespaces/{namespace}/countries/{countryCode}/clients/{clientId}/users/{userId}");
            builder = builder.with_path_param("clientId", req.client_id);
            builder = builder.with_path_param("countryCode", req.country_code);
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
                return nlohmann::json::parse(resp.body).get<models::RetrieveUserEligibilitiesIndirectResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// EligibilitiesGetOnBehalfRequest — Checks a user's legal eligibility against active policies
// GET /agreement/admin/namespaces/{namespace}/users/{userId}/eligibilities
struct EligibilitiesGetOnBehalfRequest {
    // Required fields
    std::string user_id;
    std::string client_id;
    std::string country_code;

    explicit EligibilitiesGetOnBehalfRequest(std::string const& user_id, std::string const& client_id, std::string const& country_code)
        : user_id(user_id), client_id(client_id), country_code(country_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> publisher_user_id;
};

// EligibilitiesResource handles admin-scoped eligibilities operations.
class EligibilitiesResource {
public:
    explicit EligibilitiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EligibilitiesResource(EligibilitiesResource const&) = delete;
    EligibilitiesResource(EligibilitiesResource&&) = default;
    auto operator=(EligibilitiesResource const&) -> EligibilitiesResource& = delete;
    auto operator=(EligibilitiesResource&&) -> EligibilitiesResource& = default;
    ~EligibilitiesResource() = default;

    /// get_on_behalf — Checks a user's legal eligibility against active policies
    ///
    /// Retrieves active policies and their conformance status for a user. The service supports cross-namespace checking between the game namespace and publisher namespace: if an active policy also exists in the publisher namespace, the service checks conformance there.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `publisherUserId`: AccelByte user ID of the publisher account, used for publisher legal scenarios.
    /// - `clientId`: OAuth client ID
    /// - `countryCode`: ISO 3166-1 alpha-2 country code to scope the eligibility check.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/users/{userId}/eligibilities
    [[nodiscard]] auto get_on_behalf(
        EligibilitiesGetOnBehalfRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveUserEligibilitiesIndirectResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveUserEligibilitiesIndirectResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/users/{userId}/eligibilities");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("clientId", req.client_id);
            builder = builder.with_query_param("countryCode", req.country_code);
            if (req.publisher_user_id.has_value())
                builder = builder.with_query_param("publisherUserId", req.publisher_user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RetrieveUserEligibilitiesIndirectResponse>();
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

#endif // !ACCELBYTE_LEGAL_ELIGIBILITIES_RESOURCE_H_