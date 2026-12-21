// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_CONFIG_RESOURCE_H_
#define ACCELBYTE_IAM_CONFIG_RESOURCE_H_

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

// ConfigGetPublicRequest — Retrieves public system configuration values
// GET /iam/v3/config/public
struct ConfigGetPublicRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetRequest — Retrieves a namespace configuration value
// GET /iam/v3/public/namespaces/{namespace}/config/{configKey}
struct ConfigGetRequest {
    // Required fields
    std::string config_key;

    explicit ConfigGetRequest(std::string const& config_key)
        : config_key(config_key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles public-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// get_public — Retrieves public system configuration values
    ///
    /// Retrieves publicly accessible system configuration values.
    ///
    /// GET /iam/v3/config/public
    [[nodiscard]] auto get_public(
        ConfigGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInternalConfigResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInternalConfigResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/config/public");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelInternalConfigResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a namespace configuration value
    ///
    /// Returns the value for the specified configuration key. The namespace must be a publisher or studio namespace.
    ///
    /// **Supported config keys:**
    ///  * uniqueDisplayNameEnabled
    ///  * usernameDisabled
    ///  * mandatoryEmailVerificationEnabled
    ///  * verificationCodeType
    ///
    /// If the key is verificationCodeType, the value format is '{collection}:{N}'; example: 'ABCDEFGHI:6', 'ABCDEFGHI1234:8', '01234567894:7'
    ///
    /// Request fields:
    ///
    /// - `configKey`: The configuration key to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/config/{configKey}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelConfigValueResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelConfigValueResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/config/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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
                return nlohmann::json::parse(resp.body).get<models::ModelConfigValueResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ConfigGetRequest — Retrieves a configuration value by key
// GET /iam/v3/admin/namespaces/{namespace}/config/{configKey}
struct ConfigGetRequest {
    // Required fields
    std::string config_key;

    explicit ConfigGetRequest(std::string const& config_key)
        : config_key(config_key) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigResource handles admin-scoped config operations.
class ConfigResource {
public:
    explicit ConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ConfigResource(ConfigResource const&) = delete;
    ConfigResource(ConfigResource&&) = default;
    auto operator=(ConfigResource const&) -> ConfigResource& = delete;
    auto operator=(ConfigResource&&) -> ConfigResource& = default;
    ~ConfigResource() = default;

    /// get — Retrieves a configuration value by key
    ///
    /// Returns the value of a configuration key. The namespace must be a publisher or studio namespace.
    ///
    /// **Supported config keys:**
    ///  * uniqueDisplayNameEnabled
    ///  * usernameDisabled
    ///  * mandatoryEmailVerificationEnabled
    ///
    /// Request fields:
    ///
    /// - `configKey`: Configuration key to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/config/{configKey}
    [[nodiscard]] auto get(
        ConfigGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelConfigValueResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelConfigValueResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/config/{configKey}");
            builder = builder.with_path_param("configKey", req.config_key);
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
                return nlohmann::json::parse(resp.body).get<models::ModelConfigValueResponse>();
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

#endif // !ACCELBYTE_IAM_CONFIG_RESOURCE_H_