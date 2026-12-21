// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_WATCHDOGS_RESOURCE_H_
#define ACCELBYTE_AMS_WATCHDOGS_RESOURCE_H_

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

// WatchdogsConnectLocalRequest — Connects a local watchdog
// GET /ams/v1/namespaces/{namespace}/local/{watchdogID}/connect
struct WatchdogsConnectLocalRequest {
    // Required fields
    std::string watchdog_id;

    explicit WatchdogsConnectLocalRequest(std::string const& watchdog_id)
        : watchdog_id(watchdog_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WatchdogsConnectRequest — Connects a watchdog
// GET /ams/v1/namespaces/{namespace}/watchdogs/{watchdogID}/connect
struct WatchdogsConnectRequest {
    // Required fields
    std::string watchdog_id;

    explicit WatchdogsConnectRequest(std::string const& watchdog_id)
        : watchdog_id(watchdog_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// WatchdogsResource handles public-scoped watchdogs operations.
class WatchdogsResource {
public:
    explicit WatchdogsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    WatchdogsResource(WatchdogsResource const&) = delete;
    WatchdogsResource(WatchdogsResource&&) = default;
    auto operator=(WatchdogsResource const&) -> WatchdogsResource& = delete;
    auto operator=(WatchdogsResource&&) -> WatchdogsResource& = default;
    ~WatchdogsResource() = default;

    /// connect_local — Connects a local watchdog
    ///
    /// Supports local dedicated server development scenarios.
    ///
    /// Required permission: NAMESPACE:{namespace}:AMS:LOCALDS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `watchdogID`: Identifier for the local watchdog to connect.
    ///
    /// GET /ams/v1/namespaces/{namespace}/local/{watchdogID}/connect
    [[nodiscard]] auto connect_local(
        WatchdogsConnectLocalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/namespaces/{namespace}/local/{watchdogID}/connect");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("watchdogID", req.watchdog_id);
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

    /// connect — Connects a watchdog
    ///
    /// Connects the specified watchdog.
    ///
    /// Required permission: NAMESPACE:{namespace}:ARMADA:WATCHDOG [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `watchdogID`: Identifier for the watchdog to connect.
    ///
    /// GET /ams/v1/namespaces/{namespace}/watchdogs/{watchdogID}/connect
    [[nodiscard]] auto connect(
        WatchdogsConnectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/namespaces/{namespace}/watchdogs/{watchdogID}/connect");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("watchdogID", req.watchdog_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_WATCHDOGS_RESOURCE_H_