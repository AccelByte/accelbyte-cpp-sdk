// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_HISTORY_CONFIG_RESOURCE_H_
#define ACCELBYTE_SESSION_HISTORY_CONFIG_RESOURCE_H_

#include "models/SessionHistoryModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session_history {

namespace admin {

// ConfigGetEnvRequest — Get Runtime Environment Variable Configuration
// GET /sessionhistory/v1/admin/config/env
struct ConfigGetEnvRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateEnvRequest — Patch Update Runtime Environment Variable Configuration
// PATCH /sessionhistory/v1/admin/config/env
struct ConfigUpdateEnvRequest {
    // Required fields
    models::EnvconfigConfiguration body;

    explicit ConfigUpdateEnvRequest(models::EnvconfigConfiguration const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigGetLogRequest — Get Log Configuration
// GET /sessionhistory/v1/admin/config/log
struct ConfigGetLogRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ConfigUpdateLogRequest — Patch Update Log Configuration
// PATCH /sessionhistory/v1/admin/config/log
struct ConfigUpdateLogRequest {
    // Required fields
    models::LogconfigConfiguration body;

    explicit ConfigUpdateLogRequest(models::LogconfigConfiguration const& body)
        : body(body) {}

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

    /// get_env — Get Runtime Environment Variable Configuration
    ///
    /// Get Runtime Environment Configuration.&lt;br&gt;
    ///
    /// Required permission: ADMIN:CONFIG:ENV [READ]
    ///
    /// GET /sessionhistory/v1/admin/config/env
    [[nodiscard]] auto get_env(
        ConfigGetEnvRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EnvconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EnvconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/config/env");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EnvconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_env — Patch Update Runtime Environment Variable Configuration
    ///
    /// Update Runtime Environment Variable Configuration.&lt;br&gt;
    ///
    /// Required permission: ADMIN:CONFIG:ENV [UPDATE]
    ///
    /// PATCH /sessionhistory/v1/admin/config/env
    [[nodiscard]] auto update_env(
        ConfigUpdateEnvRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EnvconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EnvconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/config/env");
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
                return nlohmann::json::parse(resp.body).get<models::EnvconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_log — Get Log Configuration
    ///
    /// Get Log Configuration.&lt;br&gt;
    ///
    /// Required permission: ADMIN:CONFIG:LOG [READ]
    ///
    /// GET /sessionhistory/v1/admin/config/log
    [[nodiscard]] auto get_log(
        ConfigGetLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/config/log");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::LogconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_log — Patch Update Log Configuration
    ///
    /// Update Log Configuration.&lt;br&gt;
    ///
    /// Required permission: ADMIN:CONFIG:LOG [UPDATE]
    ///
    /// PATCH /sessionhistory/v1/admin/config/log
    [[nodiscard]] auto update_log(
        ConfigUpdateLogRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LogconfigConfiguration, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/sessionhistory/v1/admin/config/log");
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
                return nlohmann::json::parse(resp.body).get<models::LogconfigConfiguration>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session_history

#endif // !ACCELBYTE_SESSION_HISTORY_CONFIG_RESOURCE_H_