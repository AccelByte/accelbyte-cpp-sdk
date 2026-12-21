// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_OAUTH2_RESOURCE_H_
#define ACCELBYTE_IAM_OAUTH2_RESOURCE_H_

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

// Oauth2GetAuthorizationServerMetadataByNamespaceRequest — OAuth Authorization Server Metadata
// GET /iam/.well-known/oauth-authorization-server/{namespace}
struct Oauth2GetAuthorizationServerMetadataByNamespaceRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2AuthenticateRequest — Authenticates a user account
// POST /iam/v3/authenticate
struct Oauth2AuthenticateRequest {
    // Required fields
    std::string password;
    std::string request_id;
    std::string user_name;

    explicit Oauth2AuthenticateRequest(std::string const& password, std::string const& request_id, std::string const& user_name)
        : password(password), request_id(request_id), user_name(user_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
    std::optional<bool> extend_exp;
    std::optional<std::string> redirect_uri;
};

// Oauth2AuthenticateWithLinkV3Request — Authenticates a user and links a platform account
// POST /iam/v3/authenticateWithLink
struct Oauth2AuthenticateWithLinkV3Request {
    // Required fields
    std::string client_id;
    std::string linking_token;
    std::string password;
    std::string username;

    explicit Oauth2AuthenticateWithLinkV3Request(std::string const& client_id, std::string const& linking_token, std::string const& password, std::string const& username)
        : client_id(client_id), linking_token(linking_token), password(password), username(username) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> extend_exp;
};

// Oauth2AuthenticateWithLinkForwardRequest — Authenticates a user and links a platform account with a redirect response
// POST /iam/v3/authenticateWithLink/forward
struct Oauth2AuthenticateWithLinkForwardRequest {
    // Required fields
    std::string client_id;
    std::string linking_token;
    std::string password;
    std::string username;

    explicit Oauth2AuthenticateWithLinkForwardRequest(std::string const& client_id, std::string const& linking_token, std::string const& password, std::string const& username)
        : client_id(client_id), linking_token(linking_token), password(password), username(username) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> extend_exp;
};

// Oauth2GenerateTokenForHeadlessAccountV3Request — Creates a headless account and returns a token
// POST /iam/v3/headless/token
struct Oauth2GenerateTokenForHeadlessAccountV3Request {
    // Required fields
    std::string linking_token;

    explicit Oauth2GenerateTokenForHeadlessAccountV3Request(std::string const& linking_token)
        : linking_token(linking_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
    std::optional<bool> extend_exp;
};

// Oauth2RequestOneTimeLinkingCodeRequest — Generates a one-time account linking code
// POST /iam/v3/link/code/request
struct Oauth2RequestOneTimeLinkingCodeRequest {
    // Required fields
    std::string platform_id;

    explicit Oauth2RequestOneTimeLinkingCodeRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> redirect_uri;
    std::optional<std::string> state;
};

// Oauth2ValidateOneTimeLinkingCodeRequest — Validates a one-time account linking code
// POST /iam/v3/link/code/validate
struct Oauth2ValidateOneTimeLinkingCodeRequest {
    // Required fields
    std::string one_time_link_code;

    explicit Oauth2ValidateOneTimeLinkingCodeRequest(std::string const& one_time_link_code)
        : one_time_link_code(one_time_link_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2ExchangeTokenWithLinkingCodeRequest — Issues a user token for a one-time linking code
// POST /iam/v3/link/token/exchange
struct Oauth2ExchangeTokenWithLinkingCodeRequest {
    // Required fields
    std::string client_id;
    std::string one_time_link_code;

    explicit Oauth2ExchangeTokenWithLinkingCodeRequest(std::string const& client_id, std::string const& one_time_link_code)
        : client_id(client_id), one_time_link_code(one_time_link_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
    std::optional<bool> is_transient;
};

// Oauth2GetCountryLocationRequest — Retrieves the country based on request location
// GET /iam/v3/location/country
struct Oauth2GetCountryLocationRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2LogoutRequest — Logs out the current user
// POST /iam/v3/logout
struct Oauth2LogoutRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2RequestTokenExchangeCodeRequest — Requests a code for cross-namespace token exchange
// POST /iam/v3/namespace/{namespace}/token/request
struct Oauth2RequestTokenExchangeCodeRequest {
    // Required fields
    std::string client_id;

    explicit Oauth2RequestTokenExchangeCodeRequest(std::string const& client_id)
        : client_id(client_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code_challenge;
    std::optional<std::string> code_challenge_method;
};

// Oauth2AuthorizeRequest — Starts the OAuth 2.0 authorization flow
// GET /iam/v3/oauth/authorize
struct Oauth2AuthorizeRequest {
    // Required fields
    std::string client_id;
    std::string response_type;

    explicit Oauth2AuthorizeRequest(std::string const& client_id, std::string const& response_type)
        : client_id(client_id), response_type(response_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> blocked_platform_id;
    std::optional<std::string> code_challenge;
    std::optional<std::string> code_challenge_method;
    std::optional<bool> create_headless;
    std::optional<std::string> issuer_namespace;
    std::optional<bool> login_web_based;
    std::optional<std::string> nonce;
    std::optional<std::string> one_time_link_code;
    std::optional<std::string> redirect_uri;
    std::optional<std::string> scope;
    std::optional<std::string> state;
    std::optional<std::string> target_auth_page;
    std::optional<bool> use_redirect_uri_as_login_url_when_locked;
};

// Oauth2GetConsentDetailsRequest — OAuth2 consent details API
// GET /iam/v3/oauth/consent
struct Oauth2GetConsentDetailsRequest {
    // Required fields
    std::string request_id;

    explicit Oauth2GetConsentDetailsRequest(std::string const& request_id)
        : request_id(request_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2SubmitConsentRequest — OAuth2 consent decision API
// POST /iam/v3/oauth/consent
struct Oauth2SubmitConsentRequest {
    // Required fields
    std::string decision;
    std::string request_id;

    explicit Oauth2SubmitConsentRequest(std::string const& decision, std::string const& request_id)
        : decision(decision), request_id(request_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2CheckTokenRequest — Returns information about an access token
// POST /iam/v3/oauth/introspect
struct Oauth2CheckTokenRequest {
    // Required fields
    std::string token;

    explicit Oauth2CheckTokenRequest(std::string const& token)
        : token(token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2GetJwksRequest — Retrieves the JSON Web Key Set for JWT verification
// GET /iam/v3/oauth/jwks
struct Oauth2GetJwksRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2SendMfaCodeRequest — Sends a two-factor authentication code
// POST /iam/v3/oauth/mfa/code
struct Oauth2SendMfaCodeRequest {
    // Required fields
    std::string client_id;
    std::string factor;
    std::string mfa_token;

    explicit Oauth2SendMfaCodeRequest(std::string const& client_id, std::string const& factor, std::string const& mfa_token)
        : client_id(client_id), factor(factor), mfa_token(mfa_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2ChangeMfaMethodRequest — Updates the active 2FA method
// POST /iam/v3/oauth/mfa/factor/change
struct Oauth2ChangeMfaMethodRequest {
    // Required fields
    std::string factor;
    std::string mfa_token;

    explicit Oauth2ChangeMfaMethodRequest(std::string const& factor, std::string const& mfa_token)
        : factor(factor), mfa_token(mfa_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2VerifyMfaCodeV3Request — Verifies a 2FA code
// POST /iam/v3/oauth/mfa/verify
struct Oauth2VerifyMfaCodeV3Request {
    // Required fields
    std::string code;
    std::string factor;
    std::string mfa_token;
    bool remember_device;

    explicit Oauth2VerifyMfaCodeV3Request(std::string const& code, std::string const& factor, std::string const& mfa_token, bool const& remember_device)
        : code(code), factor(factor), mfa_token(mfa_token), remember_device(remember_device) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2VerifyMfaCodeForwardRequest — Verifies a 2FA code with redirect on result
// POST /iam/v3/oauth/mfa/verify/forward
struct Oauth2VerifyMfaCodeForwardRequest {
    // Required fields
    std::string client_id;
    std::string code;
    std::string factor;
    std::string mfa_token;

    explicit Oauth2VerifyMfaCodeForwardRequest(std::string const& client_id, std::string const& code, std::string const& factor, std::string const& mfa_token)
        : client_id(client_id), code(code), factor(factor), mfa_token(mfa_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> default_factor;
    std::optional<std::string> factors;
    std::optional<bool> remember_device;
};

// Oauth2RegisterDynamicClientByNamespaceRequest — [Dynamic client register] Register Client
// POST /iam/v3/oauth/namespace/{namespace}/register
struct Oauth2RegisterDynamicClientByNamespaceRequest {
    // Required fields
    models::OauthmodelClientRegistrationRequest body;

    explicit Oauth2RegisterDynamicClientByNamespaceRequest(models::OauthmodelClientRegistrationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2GetPlatformTokenRequest — Retrieves a third-party platform token for a user
// GET /iam/v3/oauth/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken
struct Oauth2GetPlatformTokenRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;

    explicit Oauth2GetPlatformTokenRequest(std::string const& platform_id, std::string const& user_id)
        : platform_id(platform_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2AuthorizePlatformRequest — Generates a URL to request an auth code from a third-party platform
// GET /iam/v3/oauth/platforms/{platformId}/authorize
struct Oauth2AuthorizePlatformRequest {
    // Required fields
    std::string platform_id;
    std::string request_id;

    explicit Oauth2AuthorizePlatformRequest(std::string const& platform_id, std::string const& request_id)
        : platform_id(platform_id), request_id(request_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
    std::optional<std::string> redirect_uri;
};

// Oauth2GrantByPlatformV3Request — Grants an access token using a third-party platform token
// POST /iam/v3/oauth/platforms/{platformId}/token
struct Oauth2GrantByPlatformV3Request {
    // Required fields
    std::string platform_id;

    explicit Oauth2GrantByPlatformV3Request(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
    std::optional<std::string> app_id;
    std::optional<std::string> client_id;
    std::optional<std::string> code_verifier;
    std::optional<bool> create_headless;
    std::optional<std::string> device_id;
    std::optional<std::string> mac_address;
    std::optional<std::string> platform_token;
    std::optional<std::string> redirect_uri;
    std::optional<double> service_label;
    std::optional<bool> skip_set_cookie;
};

// Oauth2ListRevocationsRequest — Retrieves the token and user revocation list
// GET /iam/v3/oauth/revocationlist
struct Oauth2ListRevocationsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2RevokeTokenRequest — Revokes an access or refresh token
// POST /iam/v3/oauth/revoke
struct Oauth2RevokeTokenRequest {
    // Required fields
    std::string token;

    explicit Oauth2RevokeTokenRequest(std::string const& token)
        : token(token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2LoginSimultaneousV3Request — Authenticates on two platforms simultaneously
// POST /iam/v3/oauth/simultaneousLogin
struct Oauth2LoginSimultaneousV3Request {
    // Required fields
    std::string native_platform;
    std::string native_platform_ticket;

    explicit Oauth2LoginSimultaneousV3Request(std::string const& native_platform, std::string const& native_platform_ticket)
        : native_platform(native_platform), native_platform_ticket(native_platform_ticket) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
    std::optional<std::string> simultaneous_platform;
    std::optional<std::string> simultaneous_ticket;
};

// Oauth2GrantTokenV3Request — Generates an OAuth2 access token
// POST /iam/v3/oauth/token
struct Oauth2GrantTokenV3Request {
    // Required fields
    std::string grant_type;

    explicit Oauth2GrantTokenV3Request(std::string const& grant_type)
        : grant_type(grant_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
    std::optional<std::string> client_id;
    std::optional<std::string> client_secret;
    std::optional<std::string> code;
    std::optional<std::string> code_verifier;
    std::optional<std::string> extend_namespace;
    std::optional<bool> extend_exp;
    std::optional<std::string> password;
    std::optional<std::string> redirect_uri;
    std::optional<std::string> refresh_token;
    std::optional<std::string> scope;
    std::optional<std::string> username;
};

// Oauth2VerifyTokenRequest — Verifies an OAuth2 token
// POST /iam/v3/oauth/verify
struct Oauth2VerifyTokenRequest {
    // Required fields
    std::string token;

    explicit Oauth2VerifyTokenRequest(std::string const& token)
        : token(token) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2AuthenticatePlatformRequest — Authenticates a user via a third-party platform
// GET /iam/v3/platforms/{platformId}/authenticate
struct Oauth2AuthenticatePlatformRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit Oauth2AuthenticatePlatformRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<std::string> error;
    std::optional<std::string> openid_assoc_handle;
    std::optional<std::string> openid_claimed_id;
    std::optional<std::string> openid_identity;
    std::optional<std::string> openid_mode;
    std::optional<std::string> openid_ns;
    std::optional<std::string> openid_op_endpoint;
    std::optional<std::string> openid_response_nonce;
    std::optional<std::string> openid_return_to;
    std::optional<std::string> openid_sig;
    std::optional<std::string> openid_signed;
};

// Oauth2VerifyPlatformTokenRequest — Verifies a third-party platform token
// POST /iam/v3/platforms/{platformId}/token/verify
struct Oauth2VerifyPlatformTokenRequest {
    // Required fields
    std::string platform_id;
    std::string platform_token;

    explicit Oauth2VerifyPlatformTokenRequest(std::string const& platform_id, std::string const& platform_token)
        : platform_id(platform_id), platform_token(platform_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
};

// Oauth2ExchangeTokenV3Request — Generates a target token by exchanging a code
// POST /iam/v3/token/exchange
struct Oauth2ExchangeTokenV3Request {
    // Required fields
    std::string code;

    explicit Oauth2ExchangeTokenV3Request(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
};

// Oauth2HandleWebUpgradeForwardRequest — Handles the forward redirect for account upgrade
// POST /iam/v3/upgrade/forward
struct Oauth2HandleWebUpgradeForwardRequest {
    // Required fields
    std::string upgrade_success_token;

    explicit Oauth2HandleWebUpgradeForwardRequest(std::string const& upgrade_success_token)
        : upgrade_success_token(upgrade_success_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
};

// Oauth2AuthenticateWithLinkRequest — Authenticates a user and links a platform account
// POST /iam/v4/oauth/authenticateWithLink
struct Oauth2AuthenticateWithLinkRequest {
    // Required fields
    std::string client_id;
    std::string linking_token;
    std::string password;
    std::string username;

    explicit Oauth2AuthenticateWithLinkRequest(std::string const& client_id, std::string const& linking_token, std::string const& password, std::string const& username)
        : client_id(client_id), linking_token(linking_token), password(password), username(username) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> extend_exp;
};

// Oauth2AuthenticateWithLinkResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2AuthenticateWithLinkResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2GenerateTokenForHeadlessAccountRequest — Creates a headless account after platform authentication and returns a token
// POST /iam/v4/oauth/headless/token
struct Oauth2GenerateTokenForHeadlessAccountRequest {
    // Required fields
    std::string linking_token;

    explicit Oauth2GenerateTokenForHeadlessAccountRequest(std::string const& linking_token)
        : linking_token(linking_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
    std::optional<bool> extend_exp;
};

// Oauth2GenerateTokenForHeadlessAccountResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2GenerateTokenForHeadlessAccountResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2VerifyMfaCodeRequest — Verifies a 2FA code during login
// POST /iam/v4/oauth/mfa/verify
struct Oauth2VerifyMfaCodeRequest {
    // Required fields
    std::string code;
    std::string factor;
    std::string mfa_token;
    bool remember_device;

    explicit Oauth2VerifyMfaCodeRequest(std::string const& code, std::string const& factor, std::string const& mfa_token, bool const& remember_device)
        : code(code), factor(factor), mfa_token(mfa_token), remember_device(remember_device) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// Oauth2VerifyMfaCodeResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2VerifyMfaCodeResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2GrantByPlatformRequest — Generates an OAuth2 access token using a third-party platform credential
// POST /iam/v4/oauth/platforms/{platformId}/token
struct Oauth2GrantByPlatformRequest {
    // Required fields
    std::string platform_id;

    explicit Oauth2GrantByPlatformRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code_challenge;
    std::optional<std::string> code_challenge_method;
    std::optional<std::string> additional_data;
    std::optional<std::string> app_id;
    std::optional<std::string> client_id;
    std::optional<std::string> code_verifier;
    std::optional<bool> create_headless;
    std::optional<std::string> device_id;
    std::optional<std::string> mac_address;
    std::optional<std::string> platform_token;
    std::optional<std::string> redirect_uri;
    std::optional<double> service_label;
    std::optional<bool> skip_set_cookie;
};

// Oauth2GrantByPlatformResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2GrantByPlatformResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2LoginSimultaneousRequest — Authenticates using simultaneous platform credentials
// POST /iam/v4/oauth/simultaneousLogin
struct Oauth2LoginSimultaneousRequest {
    // Required fields
    std::string native_platform;
    std::string native_platform_ticket;

    explicit Oauth2LoginSimultaneousRequest(std::string const& native_platform, std::string const& native_platform_ticket)
        : native_platform(native_platform), native_platform_ticket(native_platform_ticket) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code_challenge;
    std::optional<std::string> code_challenge_method;
    std::optional<std::string> app_id;
    std::optional<std::string> simultaneous_platform;
    std::optional<std::string> simultaneous_ticket;
};

// Oauth2LoginSimultaneousResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2LoginSimultaneousResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2GrantTokenRequest — Generates an OAuth2 access token
// POST /iam/v4/oauth/token
struct Oauth2GrantTokenRequest {
    // Required fields
    std::string grant_type;

    explicit Oauth2GrantTokenRequest(std::string const& grant_type)
        : grant_type(grant_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code_challenge;
    std::optional<std::string> code_challenge_method;
    std::optional<std::string> additional_data;
    std::optional<std::string> client_id;
    std::optional<std::string> client_secret;
    std::optional<std::string> code;
    std::optional<std::string> code_verifier;
    std::optional<std::string> extend_namespace;
    std::optional<bool> extend_exp;
    std::optional<std::string> login_queue_ticket;
    std::optional<std::string> password;
    std::optional<std::string> redirect_uri;
    std::optional<std::string> refresh_token;
    std::optional<std::string> scope;
    std::optional<std::string> username;
};

// Oauth2GrantTokenResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2GrantTokenResult {
    std::optional<models::OauthmodelTokenWithDeviceCookieResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2ExchangeTokenRequest — Generates a target token by exchanging a one-time code
// POST /iam/v4/oauth/token/exchange
struct Oauth2ExchangeTokenRequest {
    // Required fields
    std::string code;

    explicit Oauth2ExchangeTokenRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_data;
};

// Oauth2ExchangeTokenResult — exactly one member is set: ok on a 200, accepted (the login-queue ticket) on a 202.
struct Oauth2ExchangeTokenResult {
    std::optional<models::OauthmodelTokenResponse> ok;
    std::optional<models::OauthmodelLoginQueueTicketResponse> accepted;
};

// Oauth2Resource handles public-scoped oauth2 operations.
class Oauth2Resource {
public:
    explicit Oauth2Resource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    Oauth2Resource(Oauth2Resource const&) = delete;
    Oauth2Resource(Oauth2Resource&&) = default;
    auto operator=(Oauth2Resource const&) -> Oauth2Resource& = delete;
    auto operator=(Oauth2Resource&&) -> Oauth2Resource& = default;
    ~Oauth2Resource() = default;

    /// get_authorization_server_metadata_by_namespace — OAuth Authorization Server Metadata
    ///
    /// Implements RFC 8414((https://datatracker.ietf.org/doc/html/rfc8414)), providing a standardized mechanism for OAuth 2.0 clients to discover authorization server metadata. Clients can retrieve detailed information about server capabilities, supported grant types, cryptographic algorithms, and API locations without manual configuration.
    /// ### Key Features:
    /// 	Dynamic Discovery: Clients automatically discover server capabilities
    /// 	Standard Compliance: Implements RFC 8414 OAuth 2.0 Authorization Server Metadata
    /// 	Security Information: Provides details about supported security features
    /// 	API Discovery: Returns URLs for all OAuth APIs (authorization, token, revocation, etc.)
    /// ### Request:
    /// 	Method: GET
    /// 	Path: &#39;/.well-known/oauth-authorization-server/{namespace}&#39;
    /// 	Headers: Accept: application/json
    /// ### Response:
    /// Returns a JSON object containing comprehensive metadata about the OAuth authorization server configuration.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// GET /iam/.well-known/oauth-authorization-server/{namespace}
    [[nodiscard]] auto get_authorization_server_metadata_by_namespace(
        Oauth2GetAuthorizationServerMetadataByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthcommonASMetadataResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthcommonASMetadataResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/.well-known/oauth-authorization-server/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::OauthcommonASMetadataResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// authenticate — Authenticates a user account
    ///
    /// Authenticates a user account by validating email or username and password.
    /// Deactivated or login-banned users cannot log in.
    /// Specify Redirect URI and Client ID as a pair; the service uses them to redirect to the specified URI only when the `requestId` expires.
    ///
    /// ## Device Cookie Validation
    ///
    /// Device Cookie protects the user account from brute force login attacks, [more detail from OWASP](https://owasp.org/www-community/Slow_Down_Online_Guessing_Attacks_with_Device_Cookies).
    /// Reads device cookie from cookie **auth-trust-id**. When no device cookie is present, generates a new one and sets it as a cookie on successful authentication.
    ///
    /// Request fields:
    ///
    /// - `client_id`: OAuth client ID of the application.
    /// - `extend_exp`: Whether to extend the refresh token lifetime.
    /// - `redirect_uri`: URI to redirect to after successful authentication.
    /// - `password`: Account password
    /// - `request_id`: OAuth authorization request ID from the login flow.
    /// - `user_name`: Account username
    ///
    /// POST /iam/v3/authenticate
    [[nodiscard]] auto authenticate(
        Oauth2AuthenticateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/authenticate");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirect_uri", req.redirect_uri.value());
            builder = builder.with_form_param("password", req.password);
            builder = builder.with_form_param("request_id", req.request_id);
            builder = builder.with_form_param("user_name", req.user_name);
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

    /// authenticate_with_link_v3 — Authenticates a user and links a platform account
    ///
    /// Authenticates a user account and links a platform account.
    /// It validates user's email / username and password.
    /// When 2FA is enabled, invoke `/mfa/verify` using the **mfa_token** from this operation's response.
    ///
    /// ## Device Cookie Validation
    ///
    /// Device Cookie protects the user account from brute force login attacks, [more detail from OWASP](https://owasp.org/www-community/Slow_Down_Online_Guessing_Attacks_with_Device_Cookies).
    /// Reads device cookie from cookie **auth-trust-id**. When no device cookie exists, the service generates a new one and sets it as a cookie on successful authentication.
    ///
    /// Request fields:
    ///
    /// - `extend_exp`: Whether to extend the refresh token lifetime.
    /// - `client_id`: OAuth client ID of the application.
    /// - `linkingToken`: Platform linking Token
    /// - `password`: Account password
    /// - `username`: Account username
    ///
    /// POST /iam/v3/authenticateWithLink
    [[nodiscard]] [[deprecated("Deprecated: use authenticate_with_link() instead. This is API v3, an older version kept for compatibility.")]] auto authenticate_with_link_v3(
        Oauth2AuthenticateWithLinkV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/authenticateWithLink");
            builder = builder.with_bearer_token();
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            builder = builder.with_form_param("client_id", req.client_id);
            builder = builder.with_form_param("linkingToken", req.linking_token);
            builder = builder.with_form_param("password", req.password);
            builder = builder.with_form_param("username", req.username);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// authenticate_with_link_forward — Authenticates a user and links a platform account with a redirect response
    ///
    /// Authenticates a user account and links a platform account, returning a forward redirect response.
    /// It validates user's email / username and password.
    /// When 2FA is enabled, invoke `/mfa/verify` using the **mfa_token** from this operation's response.
    ///
    /// ## Device Cookie Validation
    ///
    /// Device Cookie protects the user account from brute force login attacks, [more detail from OWASP](https://owasp.org/www-community/Slow_Down_Online_Guessing_Attacks_with_Device_Cookies).
    /// Reads device cookie from cookie **auth-trust-id**. When no device cookie exists, the service generates a new one and sets it as a cookie on successful authentication.
    ///
    /// Request fields:
    ///
    /// - `extend_exp`: Whether to extend the refresh token lifetime.
    /// - `client_id`: OAuth client ID of the application.
    /// - `linkingToken`: Platform linking Token
    /// - `password`: Account password
    /// - `username`: Account username
    ///
    /// POST /iam/v3/authenticateWithLink/forward
    [[nodiscard]] auto authenticate_with_link_forward(
        Oauth2AuthenticateWithLinkForwardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/authenticateWithLink/forward");
            builder = builder.with_bearer_token();
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            builder = builder.with_form_param("client_id", req.client_id);
            builder = builder.with_form_param("linkingToken", req.linking_token);
            builder = builder.with_form_param("password", req.password);
            builder = builder.with_form_param("username", req.username);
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

    /// generate_token_for_headless_account_v3 — Creates a headless account and returns a token
    ///
    /// Creates a headless account after third-party platform authentication, and returns a token.
    /// The `linkingToken` comes from "/platforms/{platformId}/token" when the third-party platform account is not yet linked to a Justice account.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Supplemental metadata sent with the login success event.
    /// - `extend_exp`: Whether to extend the refresh token lifetime.
    /// - `linkingToken`: Platform linking Token
    ///
    /// POST /iam/v3/headless/token
    [[nodiscard]] [[deprecated("Deprecated: use generate_token_for_headless_account() instead. This is API v3, an older version kept for compatibility.")]] auto generate_token_for_headless_account_v3(
        Oauth2GenerateTokenForHeadlessAccountV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/headless/token");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            builder = builder.with_form_param("linkingToken", req.linking_token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// request_one_time_linking_code — Generates a one-time account linking code
    ///
    /// Generates an 8-character one-time code for a headless account to link or upgrade to a full account.
    /// Should specify the target platform id and current user should already linked to this platform.
    /// Current user should be a headless account.
    /// ## Supported platforms:
    /// - **steam**
    /// - **steamopenid**
    /// - **facebook**
    /// - **google**
    /// - **googleplaygames**
    /// - **oculus**
    /// - **twitch**
    /// - **discord**
    /// - **android**
    /// - **ios**
    /// - **apple**
    /// - **device**
    /// - **justice**
    /// - **epicgames**
    /// - **ps4**
    /// - **ps5**
    /// - **nintendo**
    /// - **awscognito**
    /// - **live**
    /// - **xblweb**
    /// - **netflix**
    /// - **snapchat**
    ///
    /// Request fields:
    ///
    /// - `redirectUri`: URI to redirect to after the linking flow completes.
    /// - `state`: Opaque value to maintain state between the request and the callback.
    /// - `platformId`: Third-party platform identifier
    ///
    /// POST /iam/v3/link/code/request
    [[nodiscard]] auto request_one_time_linking_code(
        Oauth2RequestOneTimeLinkingCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelOneTimeLinkingCodeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelOneTimeLinkingCodeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/link/code/request");
            builder = builder.with_bearer_token();
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirectUri", req.redirect_uri.value());
            if (req.state.has_value())
                builder = builder.with_form_param("state", req.state.value());
            builder = builder.with_form_param("platformId", req.platform_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelOneTimeLinkingCodeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_one_time_linking_code — Validates a one-time account linking code
    ///
    /// Validates a one-time account linking code.
    ///
    /// Request fields:
    ///
    /// - `oneTimeLinkCode`: One time linking code
    ///
    /// POST /iam/v3/link/code/validate
    [[nodiscard]] auto validate_one_time_linking_code(
        Oauth2ValidateOneTimeLinkingCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelOneTimeLinkingCodeValidationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelOneTimeLinkingCodeValidationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/link/code/validate");
            builder = builder.with_form_param("oneTimeLinkCode", req.one_time_link_code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelOneTimeLinkingCodeValidationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// exchange_token_with_linking_code — Issues a user token for a one-time linking code
    ///
    /// Generates a user token by exchanging a one-time account linking code.
    /// It requires a code generated by `/iam/v3/link/code/request` or `/iam/v3/public/users/me/link/forward`.
    ///
    /// Supports creating a transient token using the **isTransient** parameter:
    /// **isTransient=true** generates a transient token with a short lifetime and no refresh token.
    /// **isTransient=false** consumes the one-time code and generates the access token with a refresh token.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Supplemental metadata sent with the login success event.
    /// - `isTransient`: Will produce transient token
    /// - `client_id`: OAuth client ID of the application.
    /// - `oneTimeLinkCode`: One time linking code
    ///
    /// POST /iam/v3/link/token/exchange
    [[nodiscard]] auto exchange_token_with_linking_code(
        Oauth2ExchangeTokenWithLinkingCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/link/token/exchange");
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.is_transient.has_value())
                builder = builder.with_form_param("isTransient", req.is_transient.value() ? "true" : "false");
            builder = builder.with_form_param("client_id", req.client_id);
            builder = builder.with_form_param("oneTimeLinkCode", req.one_time_link_code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_country_location — Retrieves the country based on request location
    ///
    /// Retrieves the country location based on the request IP address.
    ///
    /// GET /iam/v3/location/country
    [[nodiscard]] auto get_country_location(
        Oauth2GetCountryLocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelCountryLocationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelCountryLocationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/location/country");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelCountryLocationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// logout — Logs out the current user
    ///
    /// Removes the **access_token** and **refresh_token** from cookies.
    ///
    /// POST /iam/v3/logout
    [[nodiscard]] auto logout(
        Oauth2LogoutRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/logout");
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

    /// request_token_exchange_code — Requests a code for cross-namespace token exchange
    ///
    /// Requests a code to exchange for a new token in a different namespace.
    /// The target new token's `clientId` must differ from the current one.
    /// Set the path namespace to the target namespace.
    /// Client ID should match the target namespace.
    ///
    /// The code in the response can be exchanged at `/iam/v3/token/exchange`.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code_challenge`: Value generated by transforming code verifier using code challenge method.
    /// - `code_challenge_method`: Method used to transform the code verifier into the code challenge. Valid values: plain, S256.
    /// - `client_id`: Client ID for target namespace
    ///
    /// POST /iam/v3/namespace/{namespace}/token/request
    [[nodiscard]] auto request_token_exchange_code(
        Oauth2RequestTokenExchangeCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTargetTokenCodeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTargetTokenCodeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/namespace/{namespace}/token/request");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.code_challenge.has_value())
                builder = builder.with_query_param("code_challenge", req.code_challenge.value());
            if (req.code_challenge_method.has_value())
                builder = builder.with_query_param("code_challenge_method", req.code_challenge_method.value());
            builder = builder.with_form_param("client_id", req.client_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTargetTokenCodeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// authorize — Starts the OAuth 2.0 authorization flow
    ///
    /// Initializes the OAuth 2.0 authorization code flow.
    /// Stores the authorization request and redirects to the login page with the authorization request ID.
    /// The user authenticates on the login page; on success, the authorization server redirects them back to the requesting client with an authorization code on success.
    ///
    /// Only the authorization code flow is supported; the implicit flow is not supported.
    /// - **Authorize success**:
    /// redirects to login page with the following information: ?request_id={authorization_request_id}
    /// - **Authorize failure**:
    /// redirects to the given redirect URI with the following information:
    /// ?error={error_code}&error_description={error description}
    ///
    /// For public clients, fill **code_challenge** to prevent authorization code interception attacks.
    /// See the RFC for Proof Key for Code Exchange (PKCE): https://datatracker.ietf.org/doc/html/rfc7636
    ///
    /// Error codes based on the specification:
    /// - invalid_request: The request is missing a required parameter,
    /// includes an invalid parameter value, includes a parameter more than once, or is otherwise malformed.
    /// - server_error:
    /// The authorization server encountered an unexpected condition that prevented it from fulfilling the request.
    /// - unauthorized_client: The client is not authorized to request a token using this method.
    /// - access_denied: The resource owner or authorization server denied the request.
    /// - invalid_scope: The requested scope is invalid, unknown, or malformed.
    /// - unsupported_response_type: The authorization server does not support obtaining a token using this method.
    /// - temporarily_unavailable: The authorization server is currently unable to handle the request
    /// due to a temporary overloading or maintenance of the server.
    /// See the RFC for more information about the authorization code flow: https://tools.ietf.org/html/rfc6749#section-4.1
    ///
    /// Request fields:
    ///
    /// - `blockedPlatformId`: Platform ID to block from the login page, such as the platform used to generate a one-time link.
    /// - `code_challenge`: Value generated by transforming code verifier using code challenge method. Mandatory for public client.
    /// - `code_challenge_method`: Method used to transform the code verifier into the code challenge. Valid values: plain, S256.
    /// - `createHeadless`: If create new headless account when login by new third platform user
    /// - `issuerNamespace`: Opt-in to the per-namespace issuer. Must equal the client's namespace. When set, the RFC 9207 'iss' parameter on the authorization response and the 'iss' claim of every token in the grant chain carry the namespaced issuer ({baseUri}/{namespace}) instead of the base URI. Embedded in the authorization_endpoint advertised by the namespaced OAuth AS metadata; not intended to be set manually.
    /// - `loginWebBased`: If need use new login web based OAuth flow
    /// - `nonce`: The nonce parameter complies with the OIDC standard documentation: https://openid.net/specs/openid-connect-core-1_0.html#AuthRequest
    /// - `oneTimeLinkCode`: One-time link code for a headless account to link. Obtained from /iam/v3/link/code/request.
    /// - `redirect_uri`: URI to redirect to after authentication. Required when the client has more than one registered redirect URI.
    /// - `scope`: Requested access scopes, separated by whitespace.
    /// - `state`: Random value for preventing cross-site request forgery used by client.
    /// - `target_auth_page`: Custom query to tell authorization web which page to present to user
    /// - `useRedirectUriAsLoginUrlWhenLocked`: Use Redirect URI as the Login URL after resetting password when got locked
    /// - `client_id`: Registered client ID
    /// - `response_type`: Supported response type : 'code'
    ///
    /// GET /iam/v3/oauth/authorize
    [[nodiscard]] auto authorize(
        Oauth2AuthorizeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/authorize");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            builder = builder.with_query_param("client_id", req.client_id);
            builder = builder.with_query_param("response_type", req.response_type);
            if (req.blocked_platform_id.has_value())
                builder = builder.with_query_param("blockedPlatformId", req.blocked_platform_id.value());
            if (req.code_challenge.has_value())
                builder = builder.with_query_param("code_challenge", req.code_challenge.value());
            if (req.code_challenge_method.has_value())
                builder = builder.with_query_param("code_challenge_method", req.code_challenge_method.value());
            if (req.create_headless.has_value())
                builder = builder.with_query_param("createHeadless", req.create_headless.value() ? "true" : "false");
            if (req.issuer_namespace.has_value())
                builder = builder.with_query_param("issuerNamespace", req.issuer_namespace.value());
            if (req.login_web_based.has_value())
                builder = builder.with_query_param("loginWebBased", req.login_web_based.value() ? "true" : "false");
            if (req.nonce.has_value())
                builder = builder.with_query_param("nonce", req.nonce.value());
            if (req.one_time_link_code.has_value())
                builder = builder.with_query_param("oneTimeLinkCode", req.one_time_link_code.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_query_param("redirect_uri", req.redirect_uri.value());
            if (req.scope.has_value())
                builder = builder.with_query_param("scope", req.scope.value());
            if (req.state.has_value())
                builder = builder.with_query_param("state", req.state.value());
            if (req.target_auth_page.has_value())
                builder = builder.with_query_param("target_auth_page", req.target_auth_page.value());
            if (req.use_redirect_uri_as_login_url_when_locked.has_value())
                builder = builder.with_query_param("useRedirectUriAsLoginUrlWhenLocked", req.use_redirect_uri_as_login_url_when_locked.value() ? "true" : "false");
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

    /// get_consent_details — OAuth2 consent details API
    ///
    /// Returns the details the consent page renders for an authorization awaiting user consent:
    /// the client&#39;s hostname (primary identity), display name (untrusted), and requested scopes.
    /// The request_id is the one issued by the authorize endpoint; the authorization must have been
    /// parked for consent by a completed login.
    ///
    /// Request fields:
    ///
    /// - `request_id`: Authorization request id awaiting consent
    ///
    /// GET /iam/v3/oauth/consent
    [[nodiscard]] auto get_consent_details(
        Oauth2GetConsentDetailsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelConsentDetailsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelConsentDetailsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/consent");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("request_id", req.request_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelConsentDetailsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// submit_consent — OAuth2 consent decision API
    ///
    /// Records the user&#39;s approve/deny decision for an authorization awaiting consent.
    /// On accept: the grant is persisted for future authorizations (per user and client, covering the
    /// requested scopes) and the flow resumes — the response redirects to the client&#39;s redirect_uri
    /// carrying the authorization code. On deny: the response redirects to the client&#39;s redirect_uri
    /// with error=access_denied (RFC 6749 section 4.1.2.1).
    ///
    /// Request fields:
    ///
    /// - `decision`: accept or deny
    /// - `request_id`: Authorization request id awaiting consent
    ///
    /// POST /iam/v3/oauth/consent
    [[nodiscard]] auto submit_consent(
        Oauth2SubmitConsentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/consent");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("decision", req.decision);
            builder = builder.with_form_param("request_id", req.request_id);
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

    /// check_token — Returns information about an access token
    ///
    /// Returns information about an access token for validation by resource servers.
    ///
    /// Request fields:
    ///
    /// - `token`: Access Token / Refresh Token
    ///
    /// POST /iam/v3/oauth/introspect
    [[nodiscard]] auto check_token(
        Oauth2CheckTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenIntrospectResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenIntrospectResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/introspect");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            builder = builder.with_form_param("token", req.token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenIntrospectResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_jwks — Retrieves the JSON Web Key Set for JWT verification
    ///
    /// Serves the public key set for verifying JWT access tokens.
    /// When a client application wants to verify a JWT token, it needs to get the 'kid' value found in the JWT token header and use it
    /// to look up the corresponding public key from a set returned by this operation. The client application can then use that public key to verify the JWT.
    /// A client application might cache the keys so it doesn't need to make a request each time it verifies a JWT token. When the cache does not contain a key with the matching 'kid', the application should refresh the keys by calling this operation again.
    /// See the RFC for more information about JWK (JSON Web Key): https://tools.ietf.org/html/rfc7517
    ///
    /// GET /iam/v3/oauth/jwks
    [[nodiscard]] auto get_jwks(
        Oauth2GetJwksRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthcommonJWKSet, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthcommonJWKSet, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/jwks");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthcommonJWKSet>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_mfa_code — Sends a two-factor authentication code
    ///
    /// Sends a two-factor authentication code to the user.
    ///
    /// Request fields:
    ///
    /// - `clientId`: OAuth client ID
    /// - `factor`: 2FA method to use for sending the code. Valid values: authenticator, backupCode, email.
    /// - `mfaToken`: MFA token from the authentication step.
    ///
    /// POST /iam/v3/oauth/mfa/code
    [[nodiscard]] auto send_mfa_code(
        Oauth2SendMfaCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/mfa/code");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("clientId", req.client_id);
            builder = builder.with_form_param("factor", req.factor);
            builder = builder.with_form_param("mfaToken", req.mfa_token);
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

    /// change_mfa_method — Updates the active 2FA method
    ///
    /// Changes the active 2FA method for the user. Only enabled methods are valid.
    /// Supported methods:
    /// - authenticator
    /// - `backupCode`
    /// - email
    ///
    /// Request fields:
    ///
    /// - `factor`: 2FA method to set as active. Valid values: authenticator, backupCode, email.
    /// - `mfaToken`: MFA token from the authentication step.
    ///
    /// POST /iam/v3/oauth/mfa/factor/change
    [[nodiscard]] auto change_mfa_method(
        Oauth2ChangeMfaMethodRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/mfa/factor/change");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("factor", req.factor);
            builder = builder.with_form_param("mfaToken", req.mfa_token);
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

    /// verify_mfa_code_v3 — Verifies a 2FA code
    ///
    /// Verifies a 2FA code.
    /// ## 2FA remember device
    /// To remember device for 2FA, should provide cookie: device_token or header: Device-Token
    ///
    /// Request fields:
    ///
    /// - `code`: 2FA verification code.
    /// - `factor`: 2FA method used to generate the code. Valid values: authenticator, backupCode, email.
    /// - `mfaToken`: MFA token from the authentication step.
    /// - `rememberDevice`: Whether to remember this device for future 2FA logins.
    ///
    /// POST /iam/v3/oauth/mfa/verify
    [[nodiscard]] [[deprecated("Deprecated: use verify_mfa_code() instead. This is API v3, an older version kept for compatibility.")]] auto verify_mfa_code_v3(
        Oauth2VerifyMfaCodeV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/mfa/verify");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
            builder = builder.with_form_param("factor", req.factor);
            builder = builder.with_form_param("mfaToken", req.mfa_token);
            builder = builder.with_form_param("rememberDevice", req.remember_device ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// verify_mfa_code_forward — Verifies a 2FA code with redirect on result
    ///
    /// Forward version of /mfa/verify that redirects on error or forwards on success.
    /// If there is any error, redirects to the login page with error details. If successful, forwards to the auth redirect URL.
    /// Verifies a 2FA code.
    /// ## 2FA remember device
    /// To remember device for 2FA, provide cookie: device_token or header: Device-Token
    ///
    /// Request fields:
    ///
    /// - `defaultFactor`: Default 2FA method for the user.
    /// - `factors`: Enabled 2FA methods available to the user.
    /// - `rememberDevice`: Whether to remember this device for future 2FA logins.
    /// - `clientId`: OAuth client ID
    /// - `code`: 2FA verification code.
    /// - `factor`: 2FA method used to generate the code. Valid values: authenticator, backupCode, email.
    /// - `mfaToken`: MFA token from the authentication step.
    ///
    /// POST /iam/v3/oauth/mfa/verify/forward
    [[nodiscard]] auto verify_mfa_code_forward(
        Oauth2VerifyMfaCodeForwardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/mfa/verify/forward");
            builder = builder.with_bearer_token();
            if (req.default_factor.has_value())
                builder = builder.with_form_param("defaultFactor", req.default_factor.value());
            if (req.factors.has_value())
                builder = builder.with_form_param("factors", req.factors.value());
            if (req.remember_device.has_value())
                builder = builder.with_form_param("rememberDevice", req.remember_device.value() ? "true" : "false");
            builder = builder.with_form_param("clientId", req.client_id);
            builder = builder.with_form_param("code", req.code);
            builder = builder.with_form_param("factor", req.factor);
            builder = builder.with_form_param("mfaToken", req.mfa_token);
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

    /// register_dynamic_client_by_namespace — [Dynamic client register] Register Client
    ///
    /// Implements OAuth 2.0 Dynamic Client Registration Management Protocol as defined in RFC 7591.
    ///
    /// Enables public users to register with an authorization server, obtaining an OAuth client dynamically without manual intervention.
    ///
    ///  Standards Compliance: This API fully conforms to RFC 7591 specifications for OAuth 2.0 Dynamic Client Registration.
    ///
    /// ⚠️ Security Notice: Protected by IP-based rate limiting to prevent abuse while maintaining RFC 7591 compliance.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// POST /iam/v3/oauth/namespace/{namespace}/register
    [[nodiscard]] auto register_dynamic_client_by_namespace(
        Oauth2RegisterDynamicClientByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelClientRegisterResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelClientRegisterResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/namespace/{namespace}/register");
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
                return nlohmann::json::parse(resp.body).get<models::OauthmodelClientRegisterResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_platform_token — Retrieves a third-party platform token for a user
    ///
    /// Retrieves the third-party platform token for a user authenticated via that platform.
    /// If the user has not linked the requested platform in the game namespace, retrieves the token from the publisher namespace instead.
    /// Passing a platform group name or any of its members returns the same access token, usable across all platform members.
    ///
    /// The third-party platforms and platform groups covered:
    /// - (psn) ps4web
    /// - (psn) ps4
    /// - (psn) ps5
    /// - epicgames
    /// - twitch
    /// - awscognito
    /// - amazon
    /// - `eaorigin`
    /// - snapchat
    /// - twitch
    /// - live
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter must match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/oauth/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken
    [[nodiscard]] auto get_platform_token(
        Oauth2GetPlatformTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenThirdPartyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenThirdPartyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenThirdPartyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// authorize_platform — Generates a URL to request an auth code from a third-party platform
    ///
    /// Generates a URL to request an authorization code from a third-party platform.
    /// ## Supported platforms:
    /// - **`steamopenid`** Redirects to the Steam login page, then redirects back to the platform authentication callback after successfully authenticating the Steam user.
    /// - **xblweb** Redirects to the Xbox login page, then redirects back to the platform authentication callback after successfully authenticating the Xbox user.
    /// - **ps4web** Redirects to the PSN login page, then redirects back to the platform authentication callback after successfully authenticating the PSN user.
    /// - **epicgames** Redirects to the Epic Games OAuth login page, then redirects to the platform authentication callback after successfully authenticating the Epic Games credential.
    /// - **twitch** Redirects to the Twitch login page, then redirects back to the platform authentication callback after successfully authenticating the Twitch user.
    /// - **azure** Redirects to the Azure login page, then redirects back to the platform authentication (SAML) callback after successfully authenticating the Azure user.
    /// - **facebook** Redirects to the Facebook login page, then redirects back to the platform authentication callback after successfully authenticating the Facebook user.
    /// - **google** Redirects to the Google login page, then redirects back to the platform authentication callback after successfully authenticating the Google user.
    /// - **snapchat** Redirects to the Snapchat login page, then redirects back to the platform authentication callback after successfully authenticating the Snapchat user.
    /// - **discord** Redirects to the Discord login page, then redirects back to the platform authentication callback after successfully authenticating the Discord user.
    /// - **amazon** Redirects to the Amazon login page, then redirects back to the platform authentication callback after successfully authenticating the Amazon user.
    /// - **oculusweb** Redirects to the Oculus login page, then redirects to the Login Website after successfully authenticating the Oculus user.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `client_id`: OAuth client ID of the application.
    /// - `redirect_uri`: URI to redirect to after authorization.
    /// - `request_id`: Authorization request ID returned by the OAuth authorization flow.
    ///
    /// GET /iam/v3/oauth/platforms/{platformId}/authorize
    [[nodiscard]] auto authorize_platform(
        Oauth2AuthorizePlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/platforms/{platformId}/authorize");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("request_id", req.request_id);
            if (req.client_id.has_value())
                builder = builder.with_query_param("client_id", req.client_id.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_query_param("redirect_uri", req.redirect_uri.value());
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

    /// grant_by_platform_v3 — Grants an access token using a third-party platform token
    ///
    /// Grants an access token using a third-party platform token, such as Steam or Justice. Automatically creates an account if none exists for the given platform.
    /// All requests require an Authorization header with Basic access authentication
    /// constructed from the client ID and client secret. For publisher-game namespace schema : Specify only either platform_token or device_id. Request a device token grant with the `device_id` parameter against the game namespace. Request a third-party platform token grant with the `platform_token` parameter against the publisher namespace.
    /// ## 2FA remember device
    /// To remember device for 2FA, should provide cookie: device_token or header: Device-Token
    /// ## Supported platforms:
    /// - **steam**: The platform_token's value is the binary ticket returned by Steam.
    /// If this ticket was generated by Steam `GetAuthTicketForWebApi` with version >= 1.57, then platform token should use this style: `{identity}:{ticket}`, the `{identity}` was the parameter to call `GetAuthTicketForWebApi` when the ticket was created. Note: Do not contain `:` in this `{identity}`.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The platform_token's value is URL generated by Steam on web authentication
    /// - **facebook**: The platform_token's value is the authorization code returned by Facebook OAuth
    /// - **google**: The platform_token's value is the authorization code or idToken returned by Google OAuth
    /// - **googleplaygames**: The platform_token's value is the authorization code or idToken returned by Google play games OAuth
    /// - **oculus**: The platform_token's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The platform_token's value is the authorization code returned by Twitch OAuth.
    /// - **discord**: The platform_token's value is the authorization code returned by Discord OAuth
    /// - **android**: The device_id is the Android's device ID
    /// - **ios**: The device_id is the iOS's device ID.
    /// - **apple**: The platform_token's value is the authorization code or idToken returned by Apple OAuth.(We will use this code to generate APP token)
    /// - **device**: Every device that does'nt run Android and iOS is categorized as a device. The device_id is the device's ID.
    /// - **justice**: The platform_token's value is the designated user's access token.
    /// - **epicgames**: The platform_token's value is an access-token or authorization code obtained from Epicgames EOS Account Service.
    /// - **ps4**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **ps5**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **nintendo**: The platform_token's value is the id_token returned by Nintendo OAuth.
    /// - **awscognito**: The platform_token's value is the aws cognito access token or id token (JWT).
    /// - **live**: The platform_token's value is xbox XSTS token
    /// - **xblweb**: The platform_token's value is code returned by xbox after login
    /// - **netflix**: The platform_token's value is GAT (Gamer Access Token) returned by Netflix backend
    /// - **snapchat**: The platform_token's value is the authorization code returned by Snapchat OAuth.
    /// - **for specific generic oauth (OIDC)**: The platform_token's value should be the same type as created OIDC auth type whether it is auth code, idToken or bearerToken.
    ///
    /// ## Account Group
    /// Several platforms are grouped under account groups. The accounts on these platforms have the same platform user id.
    /// Login using one of these platform will returns the same IAM user.
    /// Following is the current registered account grouping:
    /// - Steam group(steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group(psn)
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox)
    /// - live
    /// - xblweb
    /// - Oculus group(oculusgroup)
    /// - oculus
    /// - oculusweb
    ///
    /// ## Access Token Content
    /// Following is the access token's content:
    /// - **namespace**. The namespace from which the service generated the token.
    /// - **display_name**. The display name of the sub. It is empty if the token is generated from the client credential
    /// - **roles**. The sub's roles. It is empty if the token is generated from the client credential
    /// - **namespace_roles**. The sub's roles scoped to namespace. Improvement from roles, which make the role scoped to specific namespace instead of global to publisher namespace
    /// - **permissions**. The sub or aud' permissions
    /// - **bans**. The sub's list of bans. It is used by the IAM client for validating the token.
    /// - **jflgs**. It stands for Justice Flags. It is a special flag used for storing additional status information regarding the sub. It is implemented as a bit mask. Following explains what each bit represents:
    /// - 1: Email Address Verified
    /// - 2: Phone Number Verified
    /// - 4: Anonymous
    /// - 8: Suspicious Login
    /// - **aud**. The aud is the client ID.
    /// - **iat**. The time the token issues at. It is in Epoch time format
    /// - **exp**. The time the token expires. It is in Epoch time format
    /// - **sub**. The UserID. The sub is omitted if the token is generated from client credential
    ///
    /// ## Bans
    /// The JWT contains user's active bans with its expiry date. List of ban types can be obtained from /bans.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `additionalData`: Metadata passed to the login success event.
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `client_id`: Client ID, only accept UUID version 4 without hyphen
    /// - `code_verifier`: RFC 7636 PKCE code verifier. Required when the platform authorization code was requested with a code_challenge, as the Discord Social SDK does by default on Android and Meta Quest. Must be 43 to 128 unreserved characters.
    /// - `createHeadless`: If directly create new account when not linked yet
    /// - `device_id`: Device/hardware identifier
    /// - `macAddress`: Mac address of device
    /// - `platform_token`: Token from platform auth
    /// - `redirect_uri`: The same redirect URI the client used when it requested the platform authorization code. Only read together with code_verifier, and required by platforms that verify the redirect URI at token exchange. Defaults to the redirect URI configured on the platform client when omitted.
    /// - `serviceLabel`: PSN service label used to verify the app ID on PS5 and PS4.
    /// - `skipSetCookie`: If need skip set cookie. Default is false
    ///
    /// POST /iam/v3/oauth/platforms/{platformId}/token
    [[nodiscard]] [[deprecated("Deprecated: use grant_by_platform() instead. This is API v3, an older version kept for compatibility.")]] auto grant_by_platform_v3(
        Oauth2GrantByPlatformV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/platforms/{platformId}/token");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("code_verifier", req.code_verifier.value());
            if (req.create_headless.has_value())
                builder = builder.with_form_param("createHeadless", req.create_headless.value() ? "true" : "false");
            if (req.device_id.has_value())
                builder = builder.with_form_param("device_id", req.device_id.value());
            if (req.mac_address.has_value())
                builder = builder.with_form_param("macAddress", req.mac_address.value());
            if (req.platform_token.has_value())
                builder = builder.with_form_param("platform_token", req.platform_token.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirect_uri", req.redirect_uri.value());
            if (req.service_label.has_value())
                builder = builder.with_form_param("serviceLabel", std::to_string(req.service_label.value()));
            if (req.skip_set_cookie.has_value())
                builder = builder.with_form_param("skipSetCookie", req.skip_set_cookie.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_revocations — Retrieves the token and user revocation list
    ///
    /// Returns a list of revoked users and revoked tokens, with revoked tokens in Bloom filter format.
    ///
    /// GET /iam/v3/oauth/revocationlist
    [[nodiscard]] auto list_revocations(
        Oauth2ListRevocationsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthapiRevocationList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthapiRevocationList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/revocationlist");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthapiRevocationList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_token — Revokes an access or refresh token
    ///
    /// Revokes a token, invalidating further use of the access or refresh token.
    ///
    /// Request fields:
    ///
    /// - `token`: Access token / Refresh token
    ///
    /// POST /iam/v3/oauth/revoke
    [[nodiscard]] auto revoke_token(
        Oauth2RevokeTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/revoke");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            builder = builder.with_form_param("token", req.token);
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

    /// login_simultaneous_v3 — Authenticates on two platforms simultaneously
    ///
    /// # ALPHA: Avoid using this operation for now. Contact AccelByte support for inquiries.
    ///
    /// Simultaneous login flow.
    ///
    /// The primary goals of this project are to entitle players to authenticate on a native PC platform(Steam/Epic) and the PlayStation platform,
    /// link their accounts, and provide support for platform sync with a valid third-party platform access token.
    ///
    /// ## Given a valid native ticket and empty simultaneous ticket, these cases fail
    /// - Native ticket's account is not linked AGS account yet
    /// - Native ticket's account is linked AGS account, but AGS account is not linked simultaneous platform yet
    /// - Native ticket's account is linked AGS account, AGS account is linked simultaneous platform but there is no available simultaneous token.(only if this platform is expected to store the platform token)
    ///
    /// ## Given a valid native ticket and empty simultaneous ticket, this case succeeds
    /// - Native ticket's account already linked AGS account, this AGS account already linked simultaneous platform. There is valid simultaneous token.(this is required only when this simultaneous is expected to cache platform token)
    ///
    /// ## Given a valid native ticket token and valid simultaneous ticket, these cases fail
    /// #### Native ticket's account is already linked with AGS account
    /// - Native linked AGS account is linked this simultaneous platform but is different with simultaneous ticket's account
    /// - Native linked AGS account is not linked with simultaneous but has a linking history with simultaneous platform and it is different with simultaneous ticket's account
    /// #### Native ticket's account is not linked with AGS account and Simultaneous ticket's account is already linked wth AGS account
    /// - Simultaneous linked AGS account is linked this native platform but is different with native ticket's account
    /// - Simultaneous linked AGS account is not linked with native but has a linking history with native platform and it is different with native ticket's account
    ///
    /// ## Given a valid native ticket and valid simultaneous ticket, these cases succeed
    /// - Native ticket's account & Simultaneous ticket's account are both not linked to AGS account yet
    /// - Native ticket's account & Simultaneous ticket's account are already linked to same AGS account
    ///
    /// Request fields:
    ///
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `simultaneousPlatform`: Platform to authenticate on simultaneously (e.g., psn).
    /// - `simultaneousTicket`: Simultaneous ticket, can be authCode,authTicket,authToken
    /// - `nativePlatform`: Native PC platform ID (e.g., steam, epicgames).
    /// - `nativePlatformTicket`: Authentication ticket from the native platform.
    ///
    /// POST /iam/v3/oauth/simultaneousLogin
    [[nodiscard]] [[deprecated("Deprecated: use login_simultaneous() instead. This is API v3, an older version kept for compatibility.")]] auto login_simultaneous_v3(
        Oauth2LoginSimultaneousV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/simultaneousLogin");
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.simultaneous_platform.has_value())
                builder = builder.with_form_param("simultaneousPlatform", req.simultaneous_platform.value());
            if (req.simultaneous_ticket.has_value())
                builder = builder.with_form_param("simultaneousTicket", req.simultaneous_ticket.value());
            builder = builder.with_form_param("nativePlatform", req.native_platform);
            builder = builder.with_form_param("nativePlatformTicket", req.native_platform_ticket);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_token_v3 — Generates an OAuth2 access token
    ///
    /// Generates access tokens using one of these OAuth 2.0 grant types:
    /// 1. Grant Type == `authorization_code`:
    /// It generates the user token by given the authorization
    /// code generated by the `/iam/v3/authenticate` operation. It should also pass
    /// in the `redirect_uri`, which should be the same as generating the
    /// authorization code request.
    /// 2. Grant Type == `password`:
    /// The grant type to use for authenticating a user, whether it's by email / username and password combination
    /// or through platform.
    /// 3. Grant Type == `refresh_token`:
    /// Used to get a new access token for a valid refresh token.
    /// 4. Grant Type == `client_credentials`:
    /// It generates a token by checking the client credentials provided through Authorization header.
    /// 5. Grant Type == `urn:ietf:params:oauth:grant-type:extend_client_credentials`:
    /// It generates a token by checking the client credentials provided through Authorization header.
    /// It only allows publisher/studio namespace client.
    /// In generated token:
    /// 1. There wil be no roles, namespace_roles & permission.
    /// 2. The scope defaults to 'extend'.
    /// 3. There will have a new field 'extend_namespace', the value comes from the `extendNamespace` field in the request.
    ///
    /// ## Access Token Content
    /// Following is the access token's content:
    /// - **namespace**. It is the namespace the token was generated from.
    /// - **display_name**. The display name of the sub. It is empty if the token is generated from the client credential
    /// - **roles**. The sub's roles. It is empty if the token is generated from the client credential
    /// - **namespace_roles**. The sub's roles scoped to namespace. Improvement from roles, which make the role scoped to specific namespace instead of global to publisher namespace
    /// - **permissions**. The sub or aud' permissions
    /// - **bans**. The sub's list of bans. It is used by the IAM client for validating the token.
    /// - **jflgs**. It stands for Justice Flags. It is a special flag used for storing additional status information regarding the sub. It is implemented as a bit mask. Following explains what each bit represents:
    /// - 1: Email Address Verified
    /// - 2: Phone Number Verified
    /// - 4: Anonymous
    /// - 8: Suspicious Login
    /// - **aud**. The aud is the targeted resource server.
    /// - **iat**. The time the token issues at. It is in Epoch time format
    /// - **exp**. The time the token expires. It is in Epoch time format
    /// - **client_id**. The UserID. The sub is omitted if the token is generated from client credential
    /// - **scope**. The scope of the access request, expressed as a list of space-delimited, case-sensitive strings
    ///
    /// ## Bans
    /// The JWT contains user's active bans with its expiry date. List of ban types can be obtained from /bans.
    /// ## Device Cookie Validation
    /// _**For grant type "password" only**_
    /// Device Cookie is used to protect the user account from brute force login attack, more detail from OWASP.
    /// The operation reads the device cookie from the **Auth-Trust-Id** header. If not found, a new cookie is generated and returned as **auth_trust_id** in the response on successful login.
    /// ## Track Login History
    /// The operation tracks login history to detect suspicious login activity. Provide **Device-Id** (alphanumeric) in the request header; if absent, it defaults to "unknown".
    /// Align with General Data Protection Regulation in Europe, user login history will be kept within 28 days by default"
    /// ## 2FA remember device
    /// To remember device for 2FA, should provide cookie: device_token or header: Device-Token
    /// ## Response note
    /// If it is a user token request and user hasn't accepted required legal policy, the field `is_comply` will be false in response and responsed token will have no permission.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Metadata passed to the login success event.
    /// - `client_id`: Client Id (used with grant type 'authorization_code')
    /// - `client_secret`: Confidential Client Secret (used with grant type 'authorization_code' when using confidential client with client_secret_post authentication method, i.e. not using HTTP Basic authentication)
    /// - `code`: The authorization code received from the authorization server (used with grant type 'authorization_code')
    /// - `code_verifier`: Code verifier received from the authorization server
    /// - `extendNamespace`: Extend namespace, Used on grant type 'urn:ietf:params:oauth:grant-type:extend_client_credentials'.
    /// - `extend_exp`: Whether to extend the refresh token lifetime. Only available for grant type 'password'.
    /// - `password`: Password (used with grant type 'password')
    /// - `redirect_uri`: Redirect URI (used with grant type 'authorization_code')
    /// - `refresh_token`: Refresh Token (used with grant type 'refresh_token'). This field is optional if the request header provides the "refresh_token" cookie
    /// - `scope`: Access token scopes to request. Separate values with whitespace. Used with grant types `password` and `client_credentials`.
    /// - `username`: User Name (used with grant type 'password')
    /// - `grant_type`: OAuth 2.0 grant type. Supported values: authorization_code, password, refresh_token, client_credentials.
    ///
    /// POST /iam/v3/oauth/token
    [[nodiscard]] [[deprecated("Deprecated: use grant_token() instead. This is API v3, an older version kept for compatibility.")]] auto grant_token_v3(
        Oauth2GrantTokenV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenWithDeviceCookieResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenWithDeviceCookieResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/token");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            if (req.client_secret.has_value())
                builder = builder.with_form_param("client_secret", req.client_secret.value());
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("code_verifier", req.code_verifier.value());
            if (req.extend_namespace.has_value())
                builder = builder.with_form_param("extendNamespace", req.extend_namespace.value());
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            if (req.password.has_value())
                builder = builder.with_form_param("password", req.password.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirect_uri", req.redirect_uri.value());
            if (req.refresh_token.has_value())
                builder = builder.with_form_param("refresh_token", req.refresh_token.value());
            if (req.scope.has_value())
                builder = builder.with_form_param("scope", req.scope.value());
            if (req.username.has_value())
                builder = builder.with_form_param("username", req.username.value());
            builder = builder.with_form_param("grant_type", req.grant_type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenWithDeviceCookieResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// verify_token — Verifies an OAuth2 token
    ///
    /// Verifies a token and returns its claims if valid.
    ///
    /// Request fields:
    ///
    /// - `token`: Access or refresh token to verify.
    ///
    /// POST /iam/v3/oauth/verify
    [[nodiscard]] auto verify_token(
        Oauth2VerifyTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/verify");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            builder = builder.with_form_param("token", req.token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// authenticate_platform — Authenticates a user via a third-party platform
    ///
    /// Authenticates a user via a third-party platform. Deactivated or login-banned users cannot log in.
    /// If already linked with justice account or match SSO condition, will redirect to client's redirect URL with code. then invoke '/iam/v3/oauth/token' with grant_type=authorization_code
    /// If already not linked with justice account and not match SSO condition, will redirect to client's account linking page
    /// ## Supported platforms:
    /// - **steamopenid**Steam login page redirects to this operation after login success
    /// as defined in the openID request parameter `openid.return_to` when request login to steam
    /// https://openid.net/specs/openid-authentication-2_0.html#anchor27
    /// - **ps4web**PS4 login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// https://ps4.siedev.net/resources/documents/WebAPI/1/Auth_WebAPI-Reference/0002.html#0GetAccessTokenUsingAuthorizationCode
    /// - **xblweb**XBL login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// - **epicgames**Epicgames login page redirects to this operation after login success
    /// or an error occurred. If error, it redirects to the login page.
    /// - **twitch**Twitch login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// - **facebook**Facebook login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// - **google**Google login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// - **snapchat**Snapchat login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    /// - **discord**Discord login page redirects to this operation after login success
    /// as defined in the authorization request parameter `redirect_uri`
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `code`: The authorization code from 3rd party OAuth server
    /// - `error`: The error message from 3rd party OAuth server
    /// - `openid.assoc_handle`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.claimed_id`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.identity`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.mode`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.ns`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.op_endpoint`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.response_nonce`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.return_to`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.sig`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `openid.signed`: [steamopenid] Steam OpenID response parameters https://openid.net/specs/openid-authentication-2_0.html#positive_assertions
    /// - `state`: State value containing the authorization request ID, used to match this callback to the original authorization request.
    ///
    /// GET /iam/v3/platforms/{platformId}/authenticate
    [[nodiscard]] auto authenticate_platform(
        Oauth2AuthenticatePlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/platforms/{platformId}/authenticate");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("state", req.state);
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
            if (req.error.has_value())
                builder = builder.with_query_param("error", req.error.value());
            if (req.openid_assoc_handle.has_value())
                builder = builder.with_query_param("openid.assoc_handle", req.openid_assoc_handle.value());
            if (req.openid_claimed_id.has_value())
                builder = builder.with_query_param("openid.claimed_id", req.openid_claimed_id.value());
            if (req.openid_identity.has_value())
                builder = builder.with_query_param("openid.identity", req.openid_identity.value());
            if (req.openid_mode.has_value())
                builder = builder.with_query_param("openid.mode", req.openid_mode.value());
            if (req.openid_ns.has_value())
                builder = builder.with_query_param("openid.ns", req.openid_ns.value());
            if (req.openid_op_endpoint.has_value())
                builder = builder.with_query_param("openid.op_endpoint", req.openid_op_endpoint.value());
            if (req.openid_response_nonce.has_value())
                builder = builder.with_query_param("openid.response_nonce", req.openid_response_nonce.value());
            if (req.openid_return_to.has_value())
                builder = builder.with_query_param("openid.return_to", req.openid_return_to.value());
            if (req.openid_sig.has_value())
                builder = builder.with_query_param("openid.sig", req.openid_sig.value());
            if (req.openid_signed.has_value())
                builder = builder.with_query_param("openid.signed", req.openid_signed.value());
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

    /// verify_platform_token — Verifies a third-party platform token
    ///
    /// Verifies the third-party platform token. For some platforms, also refreshes the token stored in IAM. Does not generate any event or AccelByte access/refresh token.
    /// Game clients can use this to refresh a third-party token when a platform token not found error occurs (for example, a 404 from IAP/DLC).
    ///
    /// ## Platforms will refresh stored token:
    /// - **twitch**: The `platform_token`'s value is the authorization code returned by Twitch OAuth.
    /// - **epicgames**: The `platform_token`'s value is an access-token or authorization code obtained from Epicgames EOS Account Service.
    /// - **ps4**: The `platform_token`'s value is the authorization code returned by Sony OAuth.
    /// - **ps5**: The `platform_token`'s value is the authorization code returned by Sony OAuth.
    /// - **amazon**: The `platform_token`'s value is authorization code.
    /// - **awscognito**: The `platform_token`'s value is the aws cognito access token or id token (JWT).
    /// - **live**: The `platform_token`'s value is xbox XSTS token
    /// - **snapchat**: The `platform_token`'s value is the authorization code returned by Snapchat OAuth.
    /// - **for specific generic oauth (OIDC)**: The `platform_token`'s value should be the same type as created OIDC auth type whether auth code, idToken, or bearerToken.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `platform_token`: The token obtained from the third-party platform. Accepted format varies by platform; see the operation description for details.
    ///
    /// POST /iam/v3/platforms/{platformId}/token/verify
    [[nodiscard]] auto verify_platform_token(
        Oauth2VerifyPlatformTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelPlatformTokenRefreshResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelPlatformTokenRefreshResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/platforms/{platformId}/token/verify");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            builder = builder.with_form_param("platform_token", req.platform_token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelPlatformTokenRefreshResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// exchange_token_v3 — Generates a target token by exchanging a code
    ///
    /// Generates a target token by exchanging a code from a previous token request. Requires a basic header with ClientID and Secret matching the ClientID used in `/iam/v3/namespace/{namespace}/token/request`. Generate the code using `/iam/v3/namespace/{namespace}/token/request`.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Info passed to the login success event.
    /// - `code`: Code from request target token response
    ///
    /// POST /iam/v3/token/exchange
    [[nodiscard]] [[deprecated("Deprecated: use exchange_token() instead. This is API v3, an older version kept for compatibility.")]] auto exchange_token_v3(
        Oauth2ExchangeTokenV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/token/exchange");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            builder = builder.with_form_param("code", req.code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// handle_web_upgrade_forward — Handles the forward redirect for account upgrade
    ///
    /// In login website based flow, after account upgraded, we need this API to handle the forward
    ///
    /// Request fields:
    ///
    /// - `client_id`: OAuth client ID for the upgrade flow.
    /// - `upgrade_success_token`: Token returned on successful account upgrade.
    ///
    /// POST /iam/v3/upgrade/forward
    [[nodiscard]] auto handle_web_upgrade_forward(
        Oauth2HandleWebUpgradeForwardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/upgrade/forward");
            builder = builder.with_bearer_token();
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            builder = builder.with_form_param("upgrade_success_token", req.upgrade_success_token);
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

    /// authenticate_with_link — Authenticates a user and links a platform account
    ///
    /// Authenticates a user account and links a platform account. Validates the user's email or username and password.
    ///
    /// If the user has 2FA enabled, verify the returned `mfa_token` using the MFA verify operation.
    ///
    /// ## Device Cookie Validation
    ///
    /// Device Cookie protects the user account from brute force login attacks, [more detail from OWASP](https://owasp.org/www-community/Slow_Down_Online_Guessing_Attacks_with_Device_Cookies).
    /// Reads the device cookie from cookie **auth-trust-id**. If no device cookie exists, generates a new one and sets it into the cookie on successful authentication.
    ///
    /// Request fields:
    ///
    /// - `extend_exp`: Whether to extend the refresh token's lifetime.
    /// - `client_id`: OAuth client ID.
    /// - `linkingToken`: Platform linking Token
    /// - `password`: Account password
    /// - `username`: Account username
    ///
    /// POST /iam/v4/oauth/authenticateWithLink
    [[nodiscard]] auto authenticate_with_link(
        Oauth2AuthenticateWithLinkRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2AuthenticateWithLinkResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2AuthenticateWithLinkResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/authenticateWithLink");
            builder = builder.with_bearer_token();
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            builder = builder.with_form_param("client_id", req.client_id);
            builder = builder.with_form_param("linkingToken", req.linking_token);
            builder = builder.with_form_param("password", req.password);
            builder = builder.with_form_param("username", req.username);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2AuthenticateWithLinkResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_token_for_headless_account — Creates a headless account after platform authentication and returns a token
    ///
    /// Creates a headless account after authenticating with a third-party platform, and returns an access token. The `linkingToken` comes from the platform token operation when the platform account has no linked AccelByte account.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Supplemental information passed to the login success event.
    /// - `extend_exp`: Whether to extend the refresh token's lifetime.
    /// - `linkingToken`: Platform linking Token
    ///
    /// POST /iam/v4/oauth/headless/token
    [[nodiscard]] auto generate_token_for_headless_account(
        Oauth2GenerateTokenForHeadlessAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2GenerateTokenForHeadlessAccountResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2GenerateTokenForHeadlessAccountResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/headless/token");
            builder = builder.with_bearer_token();
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            builder = builder.with_form_param("linkingToken", req.linking_token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2GenerateTokenForHeadlessAccountResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// verify_mfa_code — Verifies a 2FA code during login
    ///
    /// Verifies the 2FA code during the login flow.
    ///
    /// ## 2FA remember device
    /// To persist device trust for 2FA, provide cookie: device_token or header: Device-Token.
    ///
    /// Request fields:
    ///
    /// - `code`: The 2FA verification code.
    /// - `factor`: The 2FA method used.
    /// - `mfaToken`: The MFA token received from the login operation.
    /// - `rememberDevice`: Whether to remember this device and skip 2FA on future logins.
    ///
    /// POST /iam/v4/oauth/mfa/verify
    [[nodiscard]] auto verify_mfa_code(
        Oauth2VerifyMfaCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2VerifyMfaCodeResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2VerifyMfaCodeResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/mfa/verify");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
            builder = builder.with_form_param("factor", req.factor);
            builder = builder.with_form_param("mfaToken", req.mfa_token);
            builder = builder.with_form_param("rememberDevice", req.remember_device ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2VerifyMfaCodeResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_by_platform — Generates an OAuth2 access token using a third-party platform credential
    ///
    /// Performs a token grant using a third-party platform credential, e.g. Steam, Justice. Automatically creates an account if the platform has no existing account.
    ///
    /// Requires Basic access authentication using client ID and client secret in the Authorization header. For publisher-game namespace schema: specify either platform_token or device_id. Device token grants use the device_id parameter against the game namespace. Other third-party platform token grants use platform_token against the publisher namespace.
    ///
    /// ## 2FA remember device
    /// To remember device for 2FA, provide cookie: device_token or header: Device-Token
    /// ## Supported platforms:
    /// - **steam**: The platform_token's value is the binary ticket returned by Steam.
    /// If this ticket was generated by Steam GetAuthTicketForWebApi with version >= 1.57, then platform token should use this style: `{identity}:{ticket}`, the `{identity}` was the parameter to call GetAuthTicketForWebApi when the ticket was created. Note: Do not contain `:` in this `{identity}`.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The platform_token's value is URL generated by Steam on web authentication
    /// - **facebook**: The platform_token's value is the authorization code returned by Facebook OAuth
    /// - **google**: The platform_token's value is the authorization code or `idToken` returned by Google OAuth
    /// - **googleplaygames**: The platform_token's value is the authorization code or `idToken` returned by Google play games OAuth
    /// - **oculus**: The platform_token's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The platform_token's value is the authorization code returned by Twitch OAuth.
    /// - **discord**: The platform_token's value is the authorization code returned by Discord OAuth
    /// - **android**: The device_id is the Android's device ID
    /// - **ios**: The device_id is the iOS's device ID.
    /// - **apple**: The platform_token's value is the authorization code or `idToken` returned by Apple OAuth.(We will use this code to generate APP token)
    /// - **device**: Every device that does'nt run Android and iOS is categorized as a device. The device_id is the device's ID.
    /// - **justice**: The platform_token's value is the designated user's access token.
    /// - **epicgames**: The platform_token's value is an access-token or authorization code obtained from Epicgames EOS Account Service.
    /// - **ps4**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **ps5**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **nintendo**: The platform_token's value is the id_token returned by Nintendo OAuth.
    /// - **awscognito**: The platform_token's value is the aws cognito access token or id token (JWT).
    /// - **live**: The platform_token's value is xbox XSTS token
    /// - **xblweb**: The platform_token's value is code returned by xbox after login
    /// - **netflix**: The platform_token's value is GAT (Gamer Access Token) returned by Netflix backend
    /// - **snapchat**: The platform_token's value is the authorization code returned by Snapchat OAuth.
    /// - **for specific generic oauth (OIDC)**: The platform_token's value should be the same type as created OIDC auth type whether it is auth code, `idToken`, or `bearerToken`.
    ///
    /// ## Account Group
    /// Platforms are grouped into account groups. The accounts on these platforms have the same platform user id.
    /// Login using one of these platform will returns the same IAM user.
    /// Following is the current registered account grouping:
    /// - Steam group(steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group(psn)
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox)
    /// - live
    /// - xblweb
    /// - Oculus group(oculusgroup)
    /// - oculus
    /// - oculusweb
    ///
    /// ## Access Token Content
    /// Following is the access token's content:
    /// - **namespace**. It is the namespace the token was generated from.
    /// - **display_name**. The display name of the sub. It is empty if the token is generated from the client credential
    /// - **roles**. The sub's roles. It is empty if the token is generated from the client credential
    /// - **namespace_roles**. The sub's roles scoped to namespace. Improvement from roles, which make the role scoped to specific namespace instead of global to publisher namespace
    /// - **permissions**. The sub or aud' permissions
    /// - **bans**. The sub's list of bans. The IAM client uses it to validate the token.
    /// - **jflgs**. It stands for Justice Flags. It is a special flag used for storing additional status information regarding the sub. It is implemented as a bit mask. Following explains what each bit represents:
    /// - 1: Email Address Verified
    /// - 2: Phone Number Verified
    /// - 4: Anonymous
    /// - 8: Suspicious Login
    /// - **aud**. The aud is the client ID.
    /// - **iat**. The time the token issues at. It is in Epoch time format
    /// - **exp**. The time the token expires. It is in Epoch time format
    /// - **sub**. The UserID. The sub is omitted if the token is generated from client credential
    ///
    /// ## Bans
    /// The JWT contains user's active bans with its expiry date. List of ban types can be obtained from /bans.
    ///
    /// Request fields:
    ///
    /// - `platformId`: Third-party platform identifier
    /// - `code_challenge`: Value generated by transforming code verifier using code challenge method.
    /// - `code_challenge_method`: The method used to transform the code verifier into a code challenge.
    /// - `additionalData`: Supplemental information passed to the login success event.
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `client_id`: Client ID, only accept UUID version 4 without hyphen
    /// - `code_verifier`: RFC 7636 PKCE code verifier. Required when the platform authorization code was requested with a code_challenge, as the Discord Social SDK does by default on Android and Meta Quest. Must be 43 to 128 unreserved characters.
    /// - `createHeadless`: If directly create new account when not linked yet
    /// - `device_id`: Device/hardware identifier
    /// - `macAddress`: Mac address of device
    /// - `platform_token`: Token from platform auth
    /// - `redirect_uri`: The same redirect URI the client used when it requested the platform authorization code. Only read together with code_verifier, and required by platforms that verify the redirect URI at token exchange. Defaults to the redirect URI configured on the platform client when omitted.
    /// - `serviceLabel`: Service label used to verify the PSN app when AppId applies to ps5 or ps4.
    /// - `skipSetCookie`: If need skip set cookie. Default is false
    ///
    /// POST /iam/v4/oauth/platforms/{platformId}/token
    [[nodiscard]] auto grant_by_platform(
        Oauth2GrantByPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2GrantByPlatformResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2GrantByPlatformResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/platforms/{platformId}/token");
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.code_challenge.has_value())
                builder = builder.with_query_param("code_challenge", req.code_challenge.value());
            if (req.code_challenge_method.has_value())
                builder = builder.with_query_param("code_challenge_method", req.code_challenge_method.value());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("code_verifier", req.code_verifier.value());
            if (req.create_headless.has_value())
                builder = builder.with_form_param("createHeadless", req.create_headless.value() ? "true" : "false");
            if (req.device_id.has_value())
                builder = builder.with_form_param("device_id", req.device_id.value());
            if (req.mac_address.has_value())
                builder = builder.with_form_param("macAddress", req.mac_address.value());
            if (req.platform_token.has_value())
                builder = builder.with_form_param("platform_token", req.platform_token.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirect_uri", req.redirect_uri.value());
            if (req.service_label.has_value())
                builder = builder.with_form_param("serviceLabel", std::to_string(req.service_label.value()));
            if (req.skip_set_cookie.has_value())
                builder = builder.with_form_param("skipSetCookie", req.skip_set_cookie.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2GrantByPlatformResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// login_simultaneous — Authenticates using simultaneous platform credentials
    ///
    /// **This operation is in ALPHA. Do not use it in production; contact AccelByte support for inquiries.**
    ///
    /// Simultaneous login flow.
    ///
    /// The primary goals of this project are to entitle players to authenticate on a native PC platform (Steam/Epic) and the PlayStation platform,
    /// link their accounts, and provide support for platform sync with a valid 3rd platform access token.
    ///
    /// ## Given a valid native ticket and empty simultaneous ticket, these cases will fail
    /// - Native ticket's account is not linked to an AGS account yet
    /// - Native ticket's account is linked to an AGS account, but the AGS account is not linked to the simultaneous platform yet
    /// - Native ticket's account is linked to an AGS account, the AGS account is linked to the simultaneous platform, but there is no available simultaneous token (only when this platform is configured to store the platform token)
    ///
    /// ## Given a valid native ticket and empty simultaneous ticket, this case will succeed
    /// - Native ticket's account is already linked to an AGS account, this AGS account is already linked to the simultaneous platform, and there is a valid simultaneous token (required only when this platform is configured to cache the platform token)
    ///
    /// ## Given a valid native ticket token and valid simultaneous ticket, these cases will fail
    /// #### Native ticket's account is already linked with AGS account
    /// - Native linked AGS account is linked to this simultaneous platform but is different from the simultaneous ticket's account
    /// - Native linked AGS account is not linked with simultaneous but has a linking history with the simultaneous platform and it is different from the simultaneous ticket's account
    /// #### Native ticket's account is not linked with AGS account and Simultaneous ticket's account is already linked with AGS account
    /// - Simultaneous linked AGS account is linked to this native platform but is different from the native ticket's account
    /// - Simultaneous linked AGS account is not linked with native but has a linking history with the native platform and it is different from the native ticket's account
    ///
    /// ## Given a valid native ticket and valid simultaneous ticket, these cases will succeed
    /// - Native ticket's account & Simultaneous ticket's account are both not linked to an AGS account yet
    /// - Native ticket's account & Simultaneous ticket's account are already linked to the same AGS account
    ///
    /// Request fields:
    ///
    /// - `code_challenge`: Value generated by transforming code verifier using code challenge method.
    /// - `code_challenge_method`: The method used to transform the code verifier into a code challenge.
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `simultaneousPlatform`: Identifier of the simultaneous platform.
    /// - `simultaneousTicket`: Simultaneous ticket, can be authCode,authTicket,authToken
    /// - `nativePlatform`: Identifier of the native PC platform.
    /// - `nativePlatformTicket`: Authentication ticket from the native PC platform.
    ///
    /// POST /iam/v4/oauth/simultaneousLogin
    [[nodiscard]] auto login_simultaneous(
        Oauth2LoginSimultaneousRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2LoginSimultaneousResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2LoginSimultaneousResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/simultaneousLogin");
            builder = builder.with_bearer_token();
            if (req.code_challenge.has_value())
                builder = builder.with_query_param("code_challenge", req.code_challenge.value());
            if (req.code_challenge_method.has_value())
                builder = builder.with_query_param("code_challenge_method", req.code_challenge_method.value());
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.simultaneous_platform.has_value())
                builder = builder.with_form_param("simultaneousPlatform", req.simultaneous_platform.value());
            if (req.simultaneous_ticket.has_value())
                builder = builder.with_form_param("simultaneousTicket", req.simultaneous_ticket.value());
            builder = builder.with_form_param("nativePlatform", req.native_platform);
            builder = builder.with_form_param("nativePlatformTicket", req.native_platform_ticket);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2LoginSimultaneousResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_token — Generates an OAuth2 access token
    ///
    /// Supports grant type:
    /// 1. Grant Type == `authorization_code`:
    /// It generates the user token by given the authorization
    /// code generated by the authentication flow. It should also pass
    /// in the redirect_uri, which should be the same as generating the
    /// authorization code request.
    /// 2. Grant Type == `password`:
    /// The grant type to use for authenticating a user, whether it's by email / username and password combination
    /// or through platform.
    /// 3. Grant Type == `refresh_token`:
    /// Used to get a new access token for a valid refresh token.
    /// 4. Grant Type == `client_credentials`:
    /// It generates a token by checking the client credentials provided through Authorization header.
    /// 5. Grant Type == `urn:ietf:params:oauth:grant-type:extend_client_credentials`:
    /// It generates a token by checking the client credentials provided through Authorization header.
    /// It only allows publisher/studio namespace client.
    /// In generated token:
    /// 1. There will be no roles, namespace_roles & permission.
    /// 2. The scope defaults to 'extend'.
    /// 3. There will have a new field 'extend_namespace', the value is from the token request.
    /// 6. Grant Type == `urn:ietf:params:oauth:grant-type:login_queue_ticket`:
    /// It generates a token by validating the login queue ticket against login queue service.
    ///
    /// ## Access Token Content
    /// Following is the access token's content:
    /// - **namespace**. It is the namespace the token was generated from.
    /// - **display_name**. The display name of the sub. It is empty if the token is generated from the client credential
    /// - **roles**. The sub's roles. It is empty if the token is generated from the client credential
    /// - **namespace_roles**. The sub's roles scoped to namespace. Improvement from roles, which make the role scoped to specific namespace instead of global to publisher namespace
    /// - **permissions**. The sub or aud' permissions
    /// - **bans**. The sub's list of bans. It is used by the IAM client for validating the token.
    /// - **jflgs**. It stands for Justice Flags. It is a special flag used for storing additional status information regarding the sub. It is implemented as a bit mask. Following explains what each bit represents:
    /// - 1: Email Address Verified
    /// - 2: Phone Number Verified
    /// - 4: Anonymous
    /// - 8: Suspicious Login
    /// - **aud**. The aud is the targeted resource server.
    /// - **iat**. The time the token issues at. It is in Epoch time format
    /// - **exp**. The time the token expires. It is in Epoch time format
    /// - **client_id**. The UserID. The sub is omitted if the token is generated from client credential
    /// - **scope**. The scope of the access request, expressed as a list of space-delimited, case-sensitive strings
    ///
    /// ## Bans
    /// The JWT contains user's active bans with its expiry date. List of ban types can be obtained from /bans.
    /// ## Device Cookie Validation
    /// _**For grant type "password" only**_
    /// Device Cookie protects the user account from brute force login attacks, more detail from OWASP.
    /// Reads the device cookie from request header **Auth-Trust-Id**. If no device cookie exists, it generates a new one and sets it into response body **auth_trust_id** when login succeeds.
    /// ## Track Login History
    /// Tracks login history to detect suspicious login activity, please provide **Device-Id** (alphanumeric) in request header parameter otherwise it will set to "unknown".
    /// Align with General Data Protection Regulation in Europe, user login history is retained for up to 28 days by default"
    /// ## 2FA remember device
    /// To remember device for 2FA, should provide cookie: device_token or header: Device-Token
    /// ## Response note
    /// If it is a user token request and user hasn't accepted required legal policy, the field `is_comply` will be false in response and returned token will have no permission.
    ///
    /// Request fields:
    ///
    /// - `code_challenge`: Value generated by transforming code verifier using code challenge method.
    /// - `code_challenge_method`: The method used to transform the code verifier into a code challenge.
    /// - `additionalData`: Supplemental information passed to the login success event.
    /// - `client_id`: Client Id (used with grant type 'authorization_code')
    /// - `client_secret`: Confidential Client Secret (used with grant type 'authorization_code' when using confidential client with client_secret_post authentication method, i.e. not using HTTP Basic authentication)
    /// - `code`: The authorization code received from the authorization server (used with grant type 'authorization_code')
    /// - `code_verifier`: Code verifier received from the authorization server
    /// - `extendNamespace`: Extend namespace, Used on grant type 'urn:ietf:params:oauth:grant-type:extend_client_credentials'.
    /// - `extend_exp`: Whether to extend the refresh token's lifetime. Only applies to the password grant type.
    /// - `login_queue_ticket`: Login queue ticket(used with grant type `urn:ietf:params:oauth:grant-type:login_queue_ticket`)
    /// - `password`: Password (used with grant type 'password')
    /// - `redirect_uri`: Redirect URI (used with grant type 'authorization_code')
    /// - `refresh_token`: Refresh Token (used with grant type 'refresh_token'). This field is optional if the request header provides the "refresh_token" cookie
    /// - `scope`: Scope of the access token when using the `password` or `client_credentials` grant type. Values are space-delimited.
    /// - `username`: User Name (used with grant type 'password')
    /// - `grant_type`: The OAuth2 grant type.
    ///
    /// POST /iam/v4/oauth/token
    [[nodiscard]] auto grant_token(
        Oauth2GrantTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2GrantTokenResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2GrantTokenResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/token");
            builder = builder.with_basic_auth(sdk_->get_config()->get_client_id(), sdk_->get_config()->get_client_secret());
            if (req.code_challenge.has_value())
                builder = builder.with_query_param("code_challenge", req.code_challenge.value());
            if (req.code_challenge_method.has_value())
                builder = builder.with_query_param("code_challenge_method", req.code_challenge_method.value());
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            if (req.client_id.has_value())
                builder = builder.with_form_param("client_id", req.client_id.value());
            if (req.client_secret.has_value())
                builder = builder.with_form_param("client_secret", req.client_secret.value());
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("code_verifier", req.code_verifier.value());
            if (req.extend_namespace.has_value())
                builder = builder.with_form_param("extendNamespace", req.extend_namespace.value());
            if (req.extend_exp.has_value())
                builder = builder.with_form_param("extend_exp", req.extend_exp.value() ? "true" : "false");
            if (req.login_queue_ticket.has_value())
                builder = builder.with_form_param("login_queue_ticket", req.login_queue_ticket.value());
            if (req.password.has_value())
                builder = builder.with_form_param("password", req.password.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirect_uri", req.redirect_uri.value());
            if (req.refresh_token.has_value())
                builder = builder.with_form_param("refresh_token", req.refresh_token.value());
            if (req.scope.has_value())
                builder = builder.with_form_param("scope", req.scope.value());
            if (req.username.has_value())
                builder = builder.with_form_param("username", req.username.value());
            builder = builder.with_form_param("grant_type", req.grant_type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2GrantTokenResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenWithDeviceCookieResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// exchange_token — Generates a target token by exchanging a one-time code
    ///
    /// Generates a target token by exchanging a one-time code. Requires Basic access authentication using a client ID and secret that matches the one used to request the code.
    ///
    /// Request fields:
    ///
    /// - `additionalData`: Supplemental information passed to the login success event.
    /// - `code`: Code from request target token response
    ///
    /// POST /iam/v4/oauth/token/exchange
    [[nodiscard]] auto exchange_token(
        Oauth2ExchangeTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<Oauth2ExchangeTokenResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<Oauth2ExchangeTokenResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/oauth/token/exchange");
            builder = builder.with_bearer_token();
            if (req.additional_data.has_value())
                builder = builder.with_form_param("additionalData", req.additional_data.value());
            builder = builder.with_form_param("code", req.code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            Oauth2ExchangeTokenResult out;
            try {
                auto body = nlohmann::json::parse(resp.body);
                if (resp.status_code == 202) {
                    out.accepted = body.get<models::OauthmodelLoginQueueTicketResponse>();
                    return out;
                }
                out.ok = body.get<models::OauthmodelTokenResponse>();
                return out;
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// Oauth2GetPlatformTokenRequest — Retrieves a third-party platform token for a user
// GET /iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken
struct Oauth2GetPlatformTokenRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;

    explicit Oauth2GetPlatformTokenRequest(std::string const& platform_id, std::string const& user_id)
        : platform_id(platform_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> platform_user_id;
};

// Oauth2RevokeUserRequest — Revokes user's tokens
// POST /iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/revoke
struct Oauth2RevokeUserRequest {
    // Required fields
    std::string user_id;

    explicit Oauth2RevokeUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_game_namespace;
};

// Oauth2Resource handles admin-scoped oauth2 operations.
class Oauth2Resource {
public:
    explicit Oauth2Resource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    Oauth2Resource(Oauth2Resource const&) = delete;
    Oauth2Resource(Oauth2Resource&&) = default;
    auto operator=(Oauth2Resource const&) -> Oauth2Resource& = delete;
    auto operator=(Oauth2Resource&&) -> Oauth2Resource& = default;
    ~Oauth2Resource() = default;

    /// get_platform_token — Retrieves a third-party platform token for a user
    ///
    /// Retrieves the third-party platform token for a user authenticated via that platform.
    /// When the user has not linked the requested platform in the game namespace, the service retrieves the token from the publisher namespace.
    /// Passing a platform group name or its member returns the same access token, usable across all platform members.
    /// When `platformUserId` is included, the service uses the platform user ID to retrieve the token.
    ///
    /// Notes:
    /// The third-party platform and platform group covered for this operation:
    /// - (psn) ps4web
    /// - (psn) ps4
    /// - (psn) ps5
    /// - epicgames
    /// - twitch
    /// - awscognito
    /// - amazon
    /// - eaorigin
    /// - snapchat
    /// - twitch
    /// - live
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    /// - `platformUserId`: User identifier on the third-party platform
    ///
    /// GET /iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken
    [[nodiscard]] auto get_platform_token(
        Oauth2GetPlatformTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OauthmodelTokenThirdPartyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OauthmodelTokenThirdPartyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/platformToken");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.platform_user_id.has_value())
                builder = builder.with_query_param("platformUserId", req.platform_user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OauthmodelTokenThirdPartyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_user — Revokes user's tokens
    ///
    /// Revokes all access tokens and refresh tokens for a user, issued before the revocation time.
    /// Use this to invalidate all tokens generated before a specific point in time.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `includeGameNamespace`: This queryParameter only works when utilizing userID and namespace publisher. If true, the system will revoke all game account under the publisher account.
    ///
    /// POST /iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/revoke
    [[nodiscard]] auto revoke_user(
        Oauth2RevokeUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/oauth/admin/namespaces/{namespace}/users/{userId}/revoke");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.include_game_namespace.has_value())
                builder = builder.with_query_param("includeGameNamespace", req.include_game_namespace.value() ? "true" : "false");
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

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_OAUTH2_RESOURCE_H_