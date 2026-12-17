// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_STUDIO_DOMAINS_RESOURCE_H_
#define ACCELBYTE_IAM_STUDIO_DOMAINS_RESOURCE_H_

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

namespace admin {

// StudioDomainsListRequest — Lists studio domains
// GET /iam/v3/admin/namespaces/{namespace}/domains
struct StudioDomainsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> domain;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> status;
    std::optional<std::string> studio_namespace;
};

// StudioDomainsCreateRequest — Adds a studio domain
// POST /iam/v3/admin/namespaces/{namespace}/domains
struct StudioDomainsCreateRequest {
    // Required fields
    models::ModelStudioDomainCreateRequest body;

    explicit StudioDomainsCreateRequest(models::ModelStudioDomainCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioDomainsDeleteRequest — Deletes a studio domain
// DELETE /iam/v3/admin/namespaces/{namespace}/domains/{domain}
struct StudioDomainsDeleteRequest {
    // Required fields
    std::string domain;

    explicit StudioDomainsDeleteRequest(std::string const& domain)
        : domain(domain) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioDomainsVerifyRequest — Verifies a studio domain
// POST /iam/v3/admin/namespaces/{namespace}/domains/{domain}/verify
struct StudioDomainsVerifyRequest {
    // Required fields
    std::string domain;

    explicit StudioDomainsVerifyRequest(std::string const& domain)
        : domain(domain) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioDomainsResource handles admin-scoped studio-domains operations.
class StudioDomainsResource {
public:
    explicit StudioDomainsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StudioDomainsResource(StudioDomainsResource const&) = delete;
    StudioDomainsResource(StudioDomainsResource&&) = default;
    auto operator=(StudioDomainsResource const&) -> StudioDomainsResource& = delete;
    auto operator=(StudioDomainsResource&&) -> StudioDomainsResource& = default;
    ~StudioDomainsResource() = default;

    /// list — Lists studio domains
    ///
    /// Lists the domains of the studio with their SSO settings. The code and TXT record are only returned while a domain is pending and its code has not expired.
    ///
    /// On the publisher namespace, the domains of all studios are returned, never with the codes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `domain`: Part of the domain to filter by.
    /// - `limit`: Number of results to return.
    /// - `offset`: Number of results to skip.
    /// - `status`: Status to filter by.
    /// - `studioNamespace`: Studio namespace to filter by. Publisher namespace only.
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/domains
    [[nodiscard]] auto list(
        StudioDomainsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioDomainsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioDomainsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/domains");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.domain.has_value())
                builder = builder.with_query_param("domain", req.domain.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.studio_namespace.has_value())
                builder = builder.with_query_param("studioNamespace", req.studio_namespace.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioDomainsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Adds a studio domain
    ///
    /// Claims a domain for the studio and returns the DNS TXT record that proves the studio owns it. Only available in multi-tenant mode.
    ///
    /// Adding a domain the studio already claims returns the pending claim, or a new code when the old one expired. A domain verified by any studio cannot be added.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/domains
    [[nodiscard]] auto create(
        StudioDomainsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioDomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioDomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/domains");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioDomainResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a studio domain
    ///
    /// Cancels a pending domain or releases a verified one. The SSO settings of the domain are deleted with it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [DELETE]
    ///
    /// Request fields:
    ///
    /// - `domain`: Domain, e.g. example.com. An internationalized domain is in punycode form.
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/domains/{domain}
    [[nodiscard]] auto delete_(
        StudioDomainsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/domains/{domain}");
            builder = builder.with_path_param("domain", req.domain);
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

    /// verify — Verifies a studio domain
    ///
    /// Looks up the DNS TXT record of a pending domain now, instead of waiting for the periodic check. A studio can verify a domain once every 30 seconds.
    ///
    /// When the record is not found yet, the domain stays pending and the response says so; DNS propagation can take up to 72 hours. An expired domain must be added again.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `domain`: Domain, e.g. example.com. An internationalized domain is in punycode form.
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/domains/{domain}/verify
    [[nodiscard]] auto verify(
        StudioDomainsVerifyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioDomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioDomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/domains/{domain}/verify");
            builder = builder.with_path_param("domain", req.domain);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioDomainResponse>();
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

#endif // !ACCELBYTE_IAM_STUDIO_DOMAINS_RESOURCE_H_