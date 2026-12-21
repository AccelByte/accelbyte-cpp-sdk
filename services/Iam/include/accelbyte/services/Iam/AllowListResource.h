// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_ALLOW_LIST_RESOURCE_H_
#define ACCELBYTE_IAM_ALLOW_LIST_RESOURCE_H_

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

// AllowListGetRequest — Retrieves the login allowlist configuration
// GET /iam/v3/admin/namespaces/{namespace}/loginAllowlist
struct AllowListGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AllowListUpdateRequest — Updates the login allowlist configuration
// PUT /iam/v3/admin/namespaces/{namespace}/loginAllowlist
struct AllowListUpdateRequest {
    // Required fields
    models::ModelLoginAllowlistRequest body;

    explicit AllowListUpdateRequest(models::ModelLoginAllowlistRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AllowListResource handles admin-scoped allow-list operations.
class AllowListResource {
public:
    explicit AllowListResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AllowListResource(AllowListResource const&) = delete;
    AllowListResource(AllowListResource&&) = default;
    auto operator=(AllowListResource const&) -> AllowListResource& = delete;
    auto operator=(AllowListResource&&) -> AllowListResource& = default;
    ~AllowListResource() = default;

    /// get — Retrieves the login allowlist configuration
    ///
    /// Returns the login allowlist configuration for the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOGINALLOWLIST [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/loginAllowlist
    [[nodiscard]] auto get(
        AllowListGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoginAllowlistResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoginAllowlistResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/loginAllowlist");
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
                return nlohmann::json::parse(resp.body).get<models::ModelLoginAllowlistResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the login allowlist configuration
    ///
    /// Updates the login allowlist configuration for the specified game namespace.
    /// roleIds: list of role IDs allowed to log in.
    /// Note: Only accepts game namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LOGINALLOWLIST [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/loginAllowlist
    [[nodiscard]] auto update(
        AllowListUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/loginAllowlist");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_ALLOW_LIST_RESOURCE_H_