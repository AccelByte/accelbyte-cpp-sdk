// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_STUDIO_SSO_DOMAINS_RESOURCE_H_
#define ACCELBYTE_IAM_STUDIO_SSO_DOMAINS_RESOURCE_H_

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

// StudioSsoDomainsListRequest — Lists studio SSO settings
// GET /iam/v3/admin/namespaces/{namespace}/sso/domains
struct StudioSsoDomainsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioSsoDomainsCreateRequest — Creates a studio SSO setting
// POST /iam/v3/admin/namespaces/{namespace}/sso/domains
struct StudioSsoDomainsCreateRequest {
    // Required fields
    models::ModelStudioSSODomainCreateRequest body;

    explicit StudioSsoDomainsCreateRequest(models::ModelStudioSSODomainCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioSsoDomainsDeleteRequest — Deletes a studio SSO setting
// DELETE /iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}
struct StudioSsoDomainsDeleteRequest {
    // Required fields
    std::string domain;
    std::string platform_id;

    explicit StudioSsoDomainsDeleteRequest(std::string const& domain, std::string const& platform_id)
        : domain(domain), platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioSsoDomainsUpdateRequest — Updates a studio SSO setting
// PATCH /iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}
struct StudioSsoDomainsUpdateRequest {
    // Required fields
    std::string domain;
    std::string platform_id;
    models::ModelStudioSSODomainUpdateRequest body;

    explicit StudioSsoDomainsUpdateRequest(std::string const& domain, std::string const& platform_id, models::ModelStudioSSODomainUpdateRequest const& body)
        : domain(domain), platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StudioSsoDomainsResource handles admin-scoped studio-sso-domains operations.
class StudioSsoDomainsResource {
public:
    explicit StudioSsoDomainsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StudioSsoDomainsResource(StudioSsoDomainsResource const&) = delete;
    StudioSsoDomainsResource(StudioSsoDomainsResource&&) = default;
    auto operator=(StudioSsoDomainsResource const&) -> StudioSsoDomainsResource& = delete;
    auto operator=(StudioSsoDomainsResource&&) -> StudioSsoDomainsResource& = default;
    ~StudioSsoDomainsResource() = default;

    /// list — Lists studio SSO settings
    ///
    /// Lists the SSO settings of the studio&#39;s verified domains. Only available in multi-tenant mode, for a Studio Admin of the studio, a Super Admin or an AccelByte View Only admin.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/sso/domains
    [[nodiscard]] auto list(
        StudioSsoDomainsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioSSODomainsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioSSODomainsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/sso/domains");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioSSODomainsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a studio SSO setting
    ///
    /// Sets up Admin Portal SSO for a verified domain of the studio and a platform. A person who signs in with that platform and an account on the domain joins the studio with the default role. Only available in multi-tenant mode, for a Studio Admin of the studio or a Super Admin.
    ///
    /// The default role is Studio Admin, Game Admin, View Only or none. Its namespaces are the studio namespace, {studio}- or game namespaces of the studio, and the caller must be allowed to assign the role in each of them.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/sso/domains
    [[nodiscard]] auto create(
        StudioSsoDomainsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioSSODomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioSSODomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/sso/domains");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioSSODomainResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a studio SSO setting
    ///
    /// Turns off SSO for the domain and platform. People who already joined the studio keep their accounts and roles.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [DELETE]
    ///
    /// Request fields:
    ///
    /// - `domain`: Domain, e.g. example.com. An internationalized domain is in punycode form.
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `platformId`: Platform ID of the SSO setting.
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}
    [[nodiscard]] auto delete_(
        StudioSsoDomainsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}");
            builder = builder.with_path_param("domain", req.domain);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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

    /// update — Updates a studio SSO setting
    ///
    /// Changes the default role of an SSO setting. The role rules are the same as when creating the setting. People who already joined the studio keep their roles.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DOMAIN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `domain`: Domain, e.g. example.com. An internationalized domain is in punycode form.
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `platformId`: Platform ID of the SSO setting.
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}
    [[nodiscard]] auto update(
        StudioSsoDomainsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonStudioSSODomainResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonStudioSSODomainResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/sso/domains/{domain}/platforms/{platformId}");
            builder = builder.with_path_param("domain", req.domain);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonStudioSSODomainResponse>();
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

#endif // !ACCELBYTE_IAM_STUDIO_SSO_DOMAINS_RESOURCE_H_