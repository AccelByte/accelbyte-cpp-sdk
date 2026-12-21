// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_SSO_RESOURCE_H_
#define ACCELBYTE_IAM_SSO_RESOURCE_H_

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

// SsoAuthenticateWithSamlRequest — Authenticates a user via a SAML platform
// POST /iam/v3/sso/saml/platforms/{platformId}/authenticate
struct SsoAuthenticateWithSamlRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit SsoAuthenticateWithSamlRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<std::string> error;
};

// SsoLoginClientRequest — Starts an SSO login for a platform client.
// GET /iam/v3/sso/{platformId}
struct SsoLoginClientRequest {
    // Required fields
    std::string platform_id;

    explicit SsoLoginClientRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> payload;
};

// SsoLogoutClientRequest — Logs out from an SSO platform session
// POST /iam/v3/sso/{platformId}/logout
struct SsoLogoutClientRequest {
    // Required fields
    std::string platform_id;

    explicit SsoLogoutClientRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SsoResource handles public-scoped sso operations.
class SsoResource {
public:
    explicit SsoResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SsoResource(SsoResource const&) = delete;
    SsoResource(SsoResource&&) = default;
    auto operator=(SsoResource const&) -> SsoResource& = delete;
    auto operator=(SsoResource&&) -> SsoResource& = default;
    ~SsoResource() = default;

    /// authenticate_with_saml — Authenticates a user via a SAML platform
    ///
    /// Authenticates a user via a SAML platform. Deactivated or login-banned users cannot log in.
    /// ## Supported platforms:
    /// - **azure**
    /// 	Microsoft login page will redirect to this operation after login success
    /// as defined in the SAML authentication request.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `code`: The authorization code from 3rd party OAuth server
    /// - `error`: The error message from Identity Provider (IdP)
    /// - `state`: State value containing the authorization request ID, used to match this callback to the original authorization request.
    ///
    /// POST /iam/v3/sso/saml/platforms/{platformId}/authenticate
    [[nodiscard]] auto authenticate_with_saml(
        SsoAuthenticateWithSamlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/sso/saml/platforms/{platformId}/authenticate");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("state", req.state);
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
            if (req.error.has_value())
                builder = builder.with_query_param("error", req.error.value());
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

    /// login_client — Starts an SSO login for a platform client.
    ///
    /// Starts the SSO login flow for the specified platform.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `payload`: Key-value data received from the SSO client, URL-escaped.
    ///
    /// GET /iam/v3/sso/{platformId}
    [[nodiscard]] auto login_client(
        SsoLoginClientRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/sso/{platformId}");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.payload.has_value())
                builder = builder.with_query_param("payload", req.payload.value());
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

    /// logout_client — Logs out from an SSO platform session
    ///
    /// Logout user's session on platform that logged in using SSO.
    ///
    /// Supported platforms:
    /// - discourse
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    ///
    /// POST /iam/v3/sso/{platformId}/logout
    [[nodiscard]] auto logout_client(
        SsoLogoutClientRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/sso/{platformId}/logout");
            builder = builder.with_path_param("platformId", req.platform_id);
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

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_SSO_RESOURCE_H_