// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_USER_MFA_RESOURCE_H_
#define ACCELBYTE_IAM_USER_MFA_RESOURCE_H_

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

// UserMfaDisableMyAuthenticatorRequest — Disables 2FA authenticator for the current user
// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/disable
struct UserMfaDisableMyAuthenticatorRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyAuthenticatorRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaEnableMyAuthenticatorRequest — Enables 2FA authenticator for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/enable
struct UserMfaEnableMyAuthenticatorRequest {
    // Required fields
    std::string code;

    explicit UserMfaEnableMyAuthenticatorRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaGenerateMyAuthenticatorKeyRequest — Generates a secret key for a 3rd-party authenticator app
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/key
struct UserMfaGenerateMyAuthenticatorKeyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaDisableMyBackupCodesRequest — Disables 2FA backup codes for the current user
// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCode/disable
struct UserMfaDisableMyBackupCodesRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyBackupCodesRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaListMyBackupCodesRequest — Retrieves existing backup codes and sends them to the registered email
// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes
struct UserMfaListMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaGenerateMyBackupCodesRequest — Generates new backup codes for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes
struct UserMfaGenerateMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaEnableMyBackupCodesRequest — Enables 2FA backup codes for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes/enable
struct UserMfaEnableMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaVerifyMyChallengeRequest — Verifies a user MFA code and issues an MFA token
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/challenge/verify
struct UserMfaVerifyMyChallengeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<std::string> factor;
};

// UserMfaSendMyMfaEmailRequest — Sends a one-time code to the registered email for MFA
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/code
struct UserMfaSendMyMfaEmailRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<std::string> language_tag;
};

// UserMfaDisableMyEmailRequest — Disables 2FA email for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/disable
struct UserMfaDisableMyEmailRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyEmailRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaEnableMyEmailRequest — Enables 2FA email for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/enable
struct UserMfaEnableMyEmailRequest {
    // Required fields
    std::string code;

    explicit UserMfaEnableMyEmailRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaListMyEnabledRequest — Lists 2FA factors enabled for the current user
// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/factor
struct UserMfaListMyEnabledRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaSetMyDefaultRequest — Sets the default 2FA factor for the current user
// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/factor
struct UserMfaSetMyDefaultRequest {
    // Required fields
    std::string factor;

    explicit UserMfaSetMyDefaultRequest(std::string const& factor)
        : factor(factor) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaGetMyStatusRequest — Retrieves the current user's 2FA status
// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/status
struct UserMfaGetMyStatusRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaResource handles public-scoped user-mfa operations.
class UserMfaResource {
public:
    explicit UserMfaResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserMfaResource(UserMfaResource const&) = delete;
    UserMfaResource(UserMfaResource&&) = default;
    auto operator=(UserMfaResource const&) -> UserMfaResource& = delete;
    auto operator=(UserMfaResource&&) -> UserMfaResource& = default;
    ~UserMfaResource() = default;

    /// disable_my_authenticator — Disables 2FA authenticator for the current user
    ///
    /// Disables the 2FA authenticator for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/disable
    [[nodiscard]] auto disable_my_authenticator(
        UserMfaDisableMyAuthenticatorRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/disable");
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

    /// enable_my_authenticator — Enables 2FA authenticator for the current user
    ///
    /// Enables the 2FA authenticator for the current user.
    ///
    /// Prerequisites:
    /// - Generate a secret key or QR code URI using the authenticator key operation
    /// - Scan the QR code or enter the secret key in an authenticator app
    /// - Enter the code shown in the authenticator app
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: The time-based one-time password (TOTP) from the authenticator app.
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/enable
    [[nodiscard]] auto enable_my_authenticator(
        UserMfaEnableMyAuthenticatorRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/enable");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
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

    /// generate_my_authenticator_key — Generates a secret key for a 3rd-party authenticator app
    ///
    /// Generates a secret key for a 3rd-party authenticator app. A QR code URI is also returned so that clients can generate a QR code image.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/key
    [[nodiscard]] auto generate_my_authenticator_key(
        UserMfaGenerateMyAuthenticatorKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelAuthenticatorKeyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelAuthenticatorKeyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/authenticator/key");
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
                return nlohmann::json::parse(resp.body).get<models::ModelAuthenticatorKeyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// disable_my_backup_codes — Disables 2FA backup codes for the current user
    ///
    /// Disables 2FA backup codes for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCode/disable
    [[nodiscard]] auto disable_my_backup_codes(
        UserMfaDisableMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCode/disable");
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

    /// list_my_backup_codes — Retrieves existing backup codes and sends them to the registered email
    ///
    /// Retrieves existing 8-digit backup codes for the current user. Each code is a one-time code and expires after use. The service sends the codes to the linked email address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `languageTag`: Language tag for email notification
    ///
    /// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes
    [[nodiscard]] auto list_my_backup_codes(
        UserMfaListMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// generate_my_backup_codes — Generates new backup codes for the current user
    ///
    /// Generates 8-digit backup codes for the current user. Each code is a one-time code and expires after use. The service sends the codes to the linked email address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `languageTag`: Language tag for email notification
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes
    [[nodiscard]] auto generate_my_backup_codes(
        UserMfaGenerateMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// enable_my_backup_codes — Enables 2FA backup codes for the current user
    ///
    /// Enables 2FA backup codes for the current user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `languageTag`: Language tag for email notification
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes/enable
    [[nodiscard]] auto enable_my_backup_codes(
        UserMfaEnableMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/backupCodes/enable");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// verify_my_challenge — Verifies a user MFA code and issues an MFA token
    ///
    /// Verifies the user's MFA code and generates an MFA token for the action.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: MFA code
    /// - `factor`: MFA factor
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/challenge/verify
    [[nodiscard]] auto verify_my_challenge(
        UserMfaVerifyMyChallengeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserMFATokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserMFATokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/challenge/verify");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            if (req.factor.has_value())
                builder = builder.with_form_param("factor", req.factor.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserMFATokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_my_mfa_email — Sends a one-time code to the registered email for MFA
    ///
    /// Sends a one-time code to the registered email address. Supported actions:
    /// - ChangePassword
    /// - DisableMFAEmail
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `action`: Sensitive Action
    /// - `languageTag`: BCP 47 language tag used to localize the email content.
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/code
    [[nodiscard]] auto send_my_mfa_email(
        UserMfaSendMyMfaEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/email/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_form_param("action", req.action.value());
            if (req.language_tag.has_value())
                builder = builder.with_form_param("languageTag", req.language_tag.value());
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

    /// disable_my_email — Disables 2FA email for the current user
    ///
    /// Disables 2FA email for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/disable
    [[nodiscard]] auto disable_my_email(
        UserMfaDisableMyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/email/disable");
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

    /// enable_my_email — Enables 2FA email for the current user
    ///
    /// Enables 2FA email for the current user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `code`: The one-time code sent to the registered email address.
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/email/enable
    [[nodiscard]] auto enable_my_email(
        UserMfaEnableMyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/email/enable");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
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

    /// list_my_enabled — Lists 2FA factors enabled for the current user
    ///
    /// Returns the 2FA factors currently enabled for the current user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/factor
    [[nodiscard]] auto list_my_enabled(
        UserMfaListMyEnabledRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelEnabledFactorsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelEnabledFactorsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/factor");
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
                return nlohmann::json::parse(resp.body).get<models::ModelEnabledFactorsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_my_default — Sets the default 2FA factor for the current user
    ///
    /// Sets the specified 2FA factor as the default for the current user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `factor`: The 2FA method to set as default.
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/mfa/factor
    [[nodiscard]] auto set_my_default(
        UserMfaSetMyDefaultRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/factor");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("factor", req.factor);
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

    /// get_my_status — Retrieves the current user's 2FA status
    ///
    /// Returns the 2FA status of the current user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/public/namespaces/{namespace}/users/me/mfa/status
    [[nodiscard]] auto get_my_status(
        UserMfaGetMyStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/status");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserMFAStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserMfaDisableRequest — Disables 2FA for a user
// DELETE /iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/disable
struct UserMfaDisableRequest {
    // Required fields
    std::string user_id;
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableRequest(std::string const& user_id, models::ModelDisableMFARequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaDisableMyAuthenticatorRequest — Disables 2FA authenticator for the current user
// DELETE /iam/v4/admin/users/me/mfa/authenticator/disable
struct UserMfaDisableMyAuthenticatorRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyAuthenticatorRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaEnableMyAuthenticatorRequest — Enables 2FA authenticator for the current user
// POST /iam/v4/admin/users/me/mfa/authenticator/enable
struct UserMfaEnableMyAuthenticatorRequest {
    // Required fields
    std::string code;

    explicit UserMfaEnableMyAuthenticatorRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaGenerateMyAuthenticatorKeyRequest — Generates a secret key for a 3rd-party authenticator app
// POST /iam/v4/admin/users/me/mfa/authenticator/key
struct UserMfaGenerateMyAuthenticatorKeyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaDisableMyBackupCodesRequest — Disables 2FA backup codes for the current user
// DELETE /iam/v4/admin/users/me/mfa/backupCode/disable
struct UserMfaDisableMyBackupCodesRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyBackupCodesRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaListMyBackupCodesRequest — Retrieves backup codes and sends them to the registered email
// GET /iam/v4/admin/users/me/mfa/backupCodes
struct UserMfaListMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaGenerateMyBackupCodesRequest — Generates backup codes for the current user
// POST /iam/v4/admin/users/me/mfa/backupCodes
struct UserMfaGenerateMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaEnableMyBackupCodesRequest — Enables 2FA backup codes for the current user
// POST /iam/v4/admin/users/me/mfa/backupCodes/enable
struct UserMfaEnableMyBackupCodesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> language_tag;
};

// UserMfaVerifyMyChallengeRequest — Verifies a user MFA code and issues an MFA token
// POST /iam/v4/admin/users/me/mfa/challenge/verify
struct UserMfaVerifyMyChallengeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
    std::optional<std::string> factor;
};

// UserMfaSendMyMfaEmailRequest — Sends a one-time code to the registered email for MFA
// POST /iam/v4/admin/users/me/mfa/email/code
struct UserMfaSendMyMfaEmailRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> action;
    std::optional<std::string> language_tag;
};

// UserMfaDisableMyEmailRequest — Disables 2FA email for the current user
// POST /iam/v4/admin/users/me/mfa/email/disable
struct UserMfaDisableMyEmailRequest {
    // Required fields
    models::ModelDisableMFARequest body;

    explicit UserMfaDisableMyEmailRequest(models::ModelDisableMFARequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaEnableMyEmailRequest — Enables 2FA email for the current user
// POST /iam/v4/admin/users/me/mfa/email/enable
struct UserMfaEnableMyEmailRequest {
    // Required fields
    std::string code;

    explicit UserMfaEnableMyEmailRequest(std::string const& code)
        : code(code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaListMyEnabledRequest — Lists 2FA factors enabled for the current user
// GET /iam/v4/admin/users/me/mfa/factor
struct UserMfaListMyEnabledRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaSetDefaultRequest — Sets the default 2FA factor for the current user
// POST /iam/v4/admin/users/me/mfa/factor
struct UserMfaSetDefaultRequest {
    // Required fields
    std::string factor;

    explicit UserMfaSetDefaultRequest(std::string const& factor)
        : factor(factor) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaGetMyStatusRequest — Retrieves the current admin user's 2FA status
// GET /iam/v4/admin/users/me/mfa/status
struct UserMfaGetMyStatusRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UserMfaResource handles admin-scoped user-mfa operations.
class UserMfaResource {
public:
    explicit UserMfaResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserMfaResource(UserMfaResource const&) = delete;
    UserMfaResource(UserMfaResource&&) = default;
    auto operator=(UserMfaResource const&) -> UserMfaResource& = delete;
    auto operator=(UserMfaResource&&) -> UserMfaResource& = default;
    ~UserMfaResource() = default;

    /// disable — Disables 2FA for a user
    ///
    /// Disables 2FA for a user. When no factor is given, the operation disables all 2FA methods.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/disable
    [[nodiscard]] auto disable(
        UserMfaDisableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/disable");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// disable_my_authenticator — Disables 2FA authenticator for the current user
    ///
    /// Disables the 2FA authenticator for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// DELETE /iam/v4/admin/users/me/mfa/authenticator/disable
    [[nodiscard]] auto disable_my_authenticator(
        UserMfaDisableMyAuthenticatorRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/authenticator/disable");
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

    /// enable_my_authenticator — Enables 2FA authenticator for the current user
    ///
    /// Enables the 2FA authenticator for the current user.
    ///
    /// Prerequisites:
    /// - Generate a secret key or QR code URI using the authenticator key operation
    /// - Scan the QR code or enter the secret key in an authenticator app
    /// - Enter the code shown in the authenticator app
    ///
    /// Request fields:
    ///
    /// - `code`: The time-based one-time password (TOTP) from the authenticator app.
    ///
    /// POST /iam/v4/admin/users/me/mfa/authenticator/enable
    [[nodiscard]] auto enable_my_authenticator(
        UserMfaEnableMyAuthenticatorRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/authenticator/enable");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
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

    /// generate_my_authenticator_key — Generates a secret key for a 3rd-party authenticator app
    ///
    /// Generates a secret key for a 3rd-party authenticator app. A QR code URI is also returned so that clients can generate a QR code image.
    ///
    /// POST /iam/v4/admin/users/me/mfa/authenticator/key
    [[nodiscard]] auto generate_my_authenticator_key(
        UserMfaGenerateMyAuthenticatorKeyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelAuthenticatorKeyResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelAuthenticatorKeyResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/authenticator/key");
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
                return nlohmann::json::parse(resp.body).get<models::ModelAuthenticatorKeyResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// disable_my_backup_codes — Disables 2FA backup codes for the current user
    ///
    /// Disables 2FA backup codes for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// DELETE /iam/v4/admin/users/me/mfa/backupCode/disable
    [[nodiscard]] auto disable_my_backup_codes(
        UserMfaDisableMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/backupCode/disable");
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

    /// list_my_backup_codes — Retrieves backup codes and sends them to the registered email
    ///
    /// Retrieves 8-digit backup codes for the current user. Each code is a one-time code and expires after use.
    ///
    /// Request fields:
    ///
    /// - `languageTag`: Language tag for email notification
    ///
    /// GET /iam/v4/admin/users/me/mfa/backupCodes
    [[nodiscard]] auto list_my_backup_codes(
        UserMfaListMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/backupCodes");
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// generate_my_backup_codes — Generates backup codes for the current user
    ///
    /// Generates 8-digit backup codes for the current user. Each code is a one-time code and expires after use.
    ///
    /// Request fields:
    ///
    /// - `languageTag`: Language tag for email notification
    ///
    /// POST /iam/v4/admin/users/me/mfa/backupCodes
    [[nodiscard]] auto generate_my_backup_codes(
        UserMfaGenerateMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/backupCodes");
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// enable_my_backup_codes — Enables 2FA backup codes for the current user
    ///
    /// Enables 2FA backup codes for the current user.
    ///
    /// Request fields:
    ///
    /// - `languageTag`: Language tag for email notification
    ///
    /// POST /iam/v4/admin/users/me/mfa/backupCodes/enable
    [[nodiscard]] auto enable_my_backup_codes(
        UserMfaEnableMyBackupCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/backupCodes/enable");
            builder = builder.with_bearer_token();
            if (req.language_tag.has_value())
                builder = builder.with_query_param("languageTag", req.language_tag.value());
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

    /// verify_my_challenge — Verifies a user MFA code and issues an MFA token
    ///
    /// Verifies the user's MFA code and generates an MFA token.
    ///
    /// Request fields:
    ///
    /// - `code`: MFA code
    /// - `factor`: MFA factor
    ///
    /// POST /iam/v4/admin/users/me/mfa/challenge/verify
    [[nodiscard]] auto verify_my_challenge(
        UserMfaVerifyMyChallengeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserMFATokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserMFATokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/challenge/verify");
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            if (req.factor.has_value())
                builder = builder.with_form_param("factor", req.factor.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserMFATokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_my_mfa_email — Sends a one-time code to the registered email for MFA
    ///
    /// Sends a one-time code to the registered email address. Supported actions:
    /// - ChangePassword
    /// - DisableMFAEmail
    ///
    /// Request fields:
    ///
    /// - `action`: Sensitive Action
    /// - `languageTag`: BCP 47 language tag used to localize the email content.
    ///
    /// POST /iam/v4/admin/users/me/mfa/email/code
    [[nodiscard]] auto send_my_mfa_email(
        UserMfaSendMyMfaEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/email/code");
            builder = builder.with_bearer_token();
            if (req.action.has_value())
                builder = builder.with_form_param("action", req.action.value());
            if (req.language_tag.has_value())
                builder = builder.with_form_param("languageTag", req.language_tag.value());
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

    /// disable_my_email — Disables 2FA email for the current user
    ///
    /// Disables 2FA email for the current user.
    ///
    /// **Note**: `mfaToken` is required when all of the following are true:
    /// - The **SENSITIVE_MFA_AUTH_ENABLED** environment variable is enabled
    /// - **Two-Factor Authentication** is enabled in the client
    /// - The user has already enabled MFA
    ///
    /// POST /iam/v4/admin/users/me/mfa/email/disable
    [[nodiscard]] auto disable_my_email(
        UserMfaDisableMyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/email/disable");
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

    /// enable_my_email — Enables 2FA email for the current user
    ///
    /// Enables 2FA email for the current user.
    ///
    /// Request fields:
    ///
    /// - `code`: The one-time code sent to the registered email address.
    ///
    /// POST /iam/v4/admin/users/me/mfa/email/enable
    [[nodiscard]] auto enable_my_email(
        UserMfaEnableMyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/email/enable");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("code", req.code);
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

    /// list_my_enabled — Lists 2FA factors enabled for the current user
    ///
    /// Returns the 2FA factors currently enabled for the current user.
    ///
    /// GET /iam/v4/admin/users/me/mfa/factor
    [[nodiscard]] auto list_my_enabled(
        UserMfaListMyEnabledRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelEnabledFactorsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelEnabledFactorsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/factor");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelEnabledFactorsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_default — Sets the default 2FA factor for the current user
    ///
    /// Sets the specified 2FA factor as the default for the current user.
    ///
    /// Request fields:
    ///
    /// - `factor`: Method
    ///
    /// POST /iam/v4/admin/users/me/mfa/factor
    [[nodiscard]] auto set_default(
        UserMfaSetDefaultRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/factor");
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("factor", req.factor);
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

    /// get_my_status — Retrieves the current admin user's 2FA status
    ///
    /// Returns the 2FA status of the current user.
    ///
    /// GET /iam/v4/admin/users/me/mfa/status
    [[nodiscard]] auto get_my_status(
        UserMfaGetMyStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me/mfa/status");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserMFAStatusResponse>();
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

#endif // !ACCELBYTE_IAM_USER_MFA_RESOURCE_H_