// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_UTILITY_RESOURCE_H_
#define ACCELBYTE_LEGAL_UTILITY_RESOURCE_H_

#include "models/LegalModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::legal {

// UtilityCheckReadinessRequest — Checks whether legal data is ready
// GET /agreement/public/readiness
struct UtilityCheckReadinessRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UtilityResource handles public-scoped utility operations.
class UtilityResource {
public:
    explicit UtilityResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UtilityResource(UtilityResource const&) = delete;
    UtilityResource(UtilityResource&&) = default;
    auto operator=(UtilityResource const&) -> UtilityResource& = delete;
    auto operator=(UtilityResource&&) -> UtilityResource& = default;
    ~UtilityResource() = default;

    /// check_readiness — Checks whether legal data is ready
    ///
    /// Readiness status defined as at least one legal base policy is present and having an active base policy.
    ///
    /// Required permission: NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// GET /agreement/public/readiness
    [[nodiscard]] auto check_readiness(
        UtilityCheckReadinessRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LegalReadinessStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LegalReadinessStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/readiness");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::LegalReadinessStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_UTILITY_RESOURCE_H_