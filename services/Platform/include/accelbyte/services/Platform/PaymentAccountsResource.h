// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PAYMENT_ACCOUNTS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PAYMENT_ACCOUNTS_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// PaymentAccountsListRequest — Retrieves a user's saved payment accounts
// GET /platform/public/namespaces/{namespace}/users/{userId}/payment/accounts
struct PaymentAccountsListRequest {
    // Required fields
    std::string user_id;

    explicit PaymentAccountsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentAccountsDeleteRequest — Deletes a saved payment account
// DELETE /platform/public/namespaces/{namespace}/users/{userId}/payment/accounts/{type}/{id}
struct PaymentAccountsDeleteRequest {
    // Required fields
    std::string id;
    std::string type;
    std::string user_id;

    explicit PaymentAccountsDeleteRequest(std::string const& id, std::string const& type, std::string const& user_id)
        : id(id), type(type), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PaymentAccountsResource handles public-scoped payment-accounts operations.
class PaymentAccountsResource {
public:
    explicit PaymentAccountsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PaymentAccountsResource(PaymentAccountsResource const&) = delete;
    PaymentAccountsResource(PaymentAccountsResource&&) = default;
    auto operator=(PaymentAccountsResource const&) -> PaymentAccountsResource& = delete;
    auto operator=(PaymentAccountsResource&&) -> PaymentAccountsResource& = default;
    ~PaymentAccountsResource() = default;

    /// list — Retrieves a user's saved payment accounts
    ///
    /// [Not supported yet in AGS Shared Cloud] Get payment accounts. Other detail info: Returns: Payment account list
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PAYMENT:ACCOUNT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/payment/accounts
    [[nodiscard]] auto list(
        PaymentAccountsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::PaymentAccount>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::PaymentAccount>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/payment/accounts");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::PaymentAccount>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a saved payment account
    ///
    /// [Not supported yet in AGS Shared Cloud] Deletes the specified saved payment account.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PAYMENT:ACCOUNT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `id`: Payment account id
    /// - `namespace`: Game namespace
    /// - `type`: Payment account type
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /platform/public/namespaces/{namespace}/users/{userId}/payment/accounts/{type}/{id}
    [[nodiscard]] auto delete_(
        PaymentAccountsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/payment/accounts/{type}/{id}");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("type", req.type);
            builder = builder.with_path_param("userId", req.user_id);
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

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_PAYMENT_ACCOUNTS_RESOURCE_H_