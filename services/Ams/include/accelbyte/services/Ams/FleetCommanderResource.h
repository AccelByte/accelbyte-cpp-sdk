// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_FLEET_COMMANDER_RESOURCE_H_
#define ACCELBYTE_AMS_FLEET_COMMANDER_RESOURCE_H_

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

// FleetCommanderCheckAuthRequest — Checks if fleet commander can auth with AMS
// GET /ams/auth
struct FleetCommanderCheckAuthRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetCommanderGetVersionRequest — Retrieves version info
// GET /ams/version
struct FleetCommanderGetVersionRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// FleetCommanderResource handles public-scoped fleet-commander operations.
class FleetCommanderResource {
public:
    explicit FleetCommanderResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FleetCommanderResource(FleetCommanderResource const&) = delete;
    FleetCommanderResource(FleetCommanderResource&&) = default;
    auto operator=(FleetCommanderResource const&) -> FleetCommanderResource& = delete;
    auto operator=(FleetCommanderResource&&) -> FleetCommanderResource& = default;
    ~FleetCommanderResource() = default;

    /// check_auth — Checks if fleet commander can auth with AMS
    ///
    /// Checks whether Fleet Commander can communicate with AMS using the current IAM credentials.
    ///
    /// GET /ams/auth
    [[nodiscard]] auto check_auth(
        FleetCommanderCheckAuthRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/auth");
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

    /// get_version — Retrieves version info
    ///
    /// Returns version information for the AMS service.
    ///
    /// GET /ams/version
    [[nodiscard]] auto get_version(
        FleetCommanderGetVersionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/version");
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

#endif // !ACCELBYTE_AMS_FLEET_COMMANDER_RESOURCE_H_