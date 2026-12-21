// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_ACCOUNT_RESOURCE_H_
#define ACCELBYTE_AMS_ACCOUNT_RESOURCE_H_

#include "models/AmsModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ams {

// AccountGetRequest — Retrieves the account associated with the namespace
// GET /ams/v1/namespaces/{namespace}/account
struct AccountGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AccountResource handles public-scoped account operations.
class AccountResource {
public:
    explicit AccountResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AccountResource(AccountResource const&) = delete;
    AccountResource(AccountResource&&) = default;
    auto operator=(AccountResource const&) -> AccountResource& = delete;
    auto operator=(AccountResource&&) -> AccountResource& = default;
    ~AccountResource() = default;

    /// get — Retrieves the account associated with the namespace
    ///
    /// Retrieves the AMS account associated with the namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:AMS:ACCOUNT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/namespaces/{namespace}/account
    [[nodiscard]] auto get(
        AccountGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAccountResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAccountResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/namespaces/{namespace}/account");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAccountResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// AccountGetRequest — Retrieves the account associated with the namespace
// GET /ams/v1/admin/namespaces/{namespace}/account
struct AccountGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AccountCreateRequest — Creates a new AMS account
// POST /ams/v1/admin/namespaces/{namespace}/account
struct AccountCreateRequest {
    // Required fields
    models::ApiAccountCreateRequest body;

    explicit AccountCreateRequest(models::ApiAccountCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AccountGetLinkTokenRequest — Retrieves an account link token
// GET /ams/v1/admin/namespaces/{namespace}/account/link
struct AccountGetLinkTokenRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AccountLinkRequest — Links an account to a namespace
// POST /ams/v1/admin/namespaces/{namespace}/account/link
struct AccountLinkRequest {
    // Required fields
    models::ApiAccountLinkRequest body;

    explicit AccountLinkRequest(models::ApiAccountLinkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AccountResource handles admin-scoped account operations.
class AccountResource {
public:
    explicit AccountResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AccountResource(AccountResource const&) = delete;
    AccountResource(AccountResource&&) = default;
    auto operator=(AccountResource const&) -> AccountResource& = delete;
    auto operator=(AccountResource&&) -> AccountResource& = default;
    ~AccountResource() = default;

    /// get — Retrieves the account associated with the namespace
    ///
    /// Retrieves the AMS account associated with the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:ACCOUNT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/account
    [[nodiscard]] auto get(
        AccountGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAccountResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAccountResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/account");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAccountResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new AMS account
    ///
    /// Creates an AMS account for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:ACCOUNT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ams/v1/admin/namespaces/{namespace}/account
    [[nodiscard]] auto create(
        AccountCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAccountCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAccountCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/account");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAccountCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_link_token — Retrieves an account link token
    ///
    /// Returns a link token that lets you connect another namespace to the account associated with the provided namespace. This operation fails if the specified namespace is not linked to an account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:ACCOUNT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/account/link
    [[nodiscard]] auto get_link_token(
        AccountGetLinkTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAccountLinkTokenResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAccountLinkTokenResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/account/link");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAccountLinkTokenResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// link — Links an account to a namespace
    ///
    /// Links an existing AMS account to the namespace by using a valid account link token. The request fails if the namespace is already linked to an account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ARMADA:ACCOUNT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ams/v1/admin/namespaces/{namespace}/account/link
    [[nodiscard]] auto link(
        AccountLinkRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiAccountLinkResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiAccountLinkResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/account/link");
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
                return nlohmann::json::parse(resp.body).get<models::ApiAccountLinkResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_ACCOUNT_RESOURCE_H_