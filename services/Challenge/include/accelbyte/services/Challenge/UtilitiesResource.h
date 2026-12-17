// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHALLENGE_UTILITIES_RESOURCE_H_
#define ACCELBYTE_CHALLENGE_UTILITIES_RESOURCE_H_

#include "models/ChallengeModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::challenge {

namespace admin {

// UtilitiesListItemReferencesRequest — Retrieves challenge references for an ecommerce item
// GET /challenge/v1/admin/namespaces/{namespace}/challenges/item/references
struct UtilitiesListItemReferencesRequest {
    // Required fields
    std::string item_id;

    explicit UtilitiesListItemReferencesRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UtilitiesResource handles admin-scoped utilities operations.
class UtilitiesResource {
public:
    explicit UtilitiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UtilitiesResource(UtilitiesResource const&) = delete;
    UtilitiesResource(UtilitiesResource&&) = default;
    auto operator=(UtilitiesResource const&) -> UtilitiesResource& = delete;
    auto operator=(UtilitiesResource&&) -> UtilitiesResource& = default;
    ~UtilitiesResource() = default;

    /// list_item_references — Retrieves challenge references for an ecommerce item
    ///
    /// Retrieves challenges that reference a specific ecommerce item by its item ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHALLENGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `itemId`: The id of the ecommerce item
    ///
    /// GET /challenge/v1/admin/namespaces/{namespace}/challenges/item/references
    [[nodiscard]] auto list_item_references(
        UtilitiesListItemReferencesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelItemReferenceResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelItemReferenceResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/challenge/v1/admin/namespaces/{namespace}/challenges/item/references");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelItemReferenceResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::challenge

#endif // !ACCELBYTE_CHALLENGE_UTILITIES_RESOURCE_H_