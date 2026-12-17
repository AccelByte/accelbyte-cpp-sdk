// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_ENTITLEMENTS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_ENTITLEMENTS_RESOURCE_H_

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

// EntitlementsCheckMyOwnershipAnyRequest — Exists any my active entitlement
// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/any
struct EntitlementsCheckMyOwnershipAnyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> app_ids;
    std::optional<std::vector<std::string>> item_ids;
    std::optional<std::vector<std::string>> skus;
};

// EntitlementsCheckMyOwnershipByAppIdRequest — Checks ownership of a specific app entitlement
// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byAppId
struct EntitlementsCheckMyOwnershipByAppIdRequest {
    // Required fields
    std::string app_id;

    explicit EntitlementsCheckMyOwnershipByAppIdRequest(std::string const& app_id)
        : app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckMyOwnershipByItemIdRequest — Checks ownership of a specific item entitlement
// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byItemId
struct EntitlementsCheckMyOwnershipByItemIdRequest {
    // Required fields
    std::string item_id;

    explicit EntitlementsCheckMyOwnershipByItemIdRequest(std::string const& item_id)
        : item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
};

// EntitlementsCheckMyOwnershipBySkuRequest — Checks ownership of a specific SKU entitlement
// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/bySku
struct EntitlementsCheckMyOwnershipBySkuRequest {
    // Required fields
    std::string sku;

    explicit EntitlementsCheckMyOwnershipBySkuRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
};

// EntitlementsGetMyOwnershipTokenRequest — Gets an entitlement ownership token
// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownershipToken
struct EntitlementsGetMyOwnershipTokenRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> app_ids;
    std::optional<std::vector<std::string>> item_ids;
    std::optional<std::vector<std::string>> skus;
};

// EntitlementsListRequest — Queries entitlements for a user
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements
struct EntitlementsListRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_type;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> entitlement_name;
    std::optional<std::vector<std::string>> features;
    std::optional<std::vector<std::string>> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// EntitlementsGetAppRequest — Retrieves a user's app entitlement by app ID
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppId
struct EntitlementsGetAppRequest {
    // Required fields
    std::string user_id;
    std::string app_id;

    explicit EntitlementsGetAppRequest(std::string const& user_id, std::string const& app_id)
        : user_id(user_id), app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsListByAppTypeRequest — Queries a user's app entitlements by application type
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppType
struct EntitlementsListByAppTypeRequest {
    // Required fields
    std::string user_id;
    std::string app_type;

    explicit EntitlementsListByAppTypeRequest(std::string const& user_id, std::string const& app_type)
        : user_id(user_id), app_type(app_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// EntitlementsBulkGetRequest — Retrieves user entitlements by their identifiers
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byIds
struct EntitlementsBulkGetRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsBulkGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> available_platform_only;
    std::optional<std::vector<std::string>> ids;
};

// EntitlementsGetHistoryRequest — Retrieves entitlement history for a user
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/history
struct EntitlementsGetHistoryRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsGetHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_date;
    std::optional<std::string> entitlement_clazz;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> start_date;
};

// EntitlementsCheckOwnershipAnyRequest — Exists any user active entitlement
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/any
struct EntitlementsCheckOwnershipAnyRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsCheckOwnershipAnyRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> app_ids;
    std::optional<std::vector<std::string>> item_ids;
    std::optional<std::vector<std::string>> skus;
};

// EntitlementsCheckOwnershipByAppIdRequest — Checks a user's ownership of a specific app entitlement
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId
struct EntitlementsCheckOwnershipByAppIdRequest {
    // Required fields
    std::string user_id;
    std::string app_id;

    explicit EntitlementsCheckOwnershipByAppIdRequest(std::string const& user_id, std::string const& app_id)
        : user_id(user_id), app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckOwnershipByItemIdRequest — Checks a user's entitlement ownership for a specific item
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId
struct EntitlementsCheckOwnershipByItemIdRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit EntitlementsCheckOwnershipByItemIdRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
};

// EntitlementsCheckOwnershipByItemIdsRequest — Checks a user's entitlement ownership for multiple items
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds
struct EntitlementsCheckOwnershipByItemIdsRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsCheckOwnershipByItemIdsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> ids;
};

// EntitlementsCheckOwnershipBySkuRequest — Checks a user's entitlement ownership for a specific SKU
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku
struct EntitlementsCheckOwnershipBySkuRequest {
    // Required fields
    std::string user_id;
    std::string sku;

    explicit EntitlementsCheckOwnershipBySkuRequest(std::string const& user_id, std::string const& sku)
        : user_id(user_id), sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
};

// EntitlementsGetRequest — Retrieves a user entitlement by ID
// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
struct EntitlementsGetRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;

    explicit EntitlementsGetRequest(std::string const& entitlement_id, std::string const& user_id)
        : entitlement_id(entitlement_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsConsumeRequest — Consumes a user entitlement
// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement
struct EntitlementsConsumeRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::PublicEntitlementDecrement body;

    explicit EntitlementsConsumeRequest(std::string const& entitlement_id, std::string const& user_id, models::PublicEntitlementDecrement const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsSellRequest — Sells a user entitlement
// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell
struct EntitlementsSellRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::EntitlementSoldRequest body;

    explicit EntitlementsSellRequest(std::string const& entitlement_id, std::string const& user_id, models::EntitlementSoldRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsSplitRequest — Splits a user entitlement into two
// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/split
struct EntitlementsSplitRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::EntitlementSplitRequest body;

    explicit EntitlementsSplitRequest(std::string const& entitlement_id, std::string const& user_id, models::EntitlementSplitRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsTransferRequest — Transfers use count from one entitlement to another
// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/transfer
struct EntitlementsTransferRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::EntitlementTransferRequest body;

    explicit EntitlementsTransferRequest(std::string const& entitlement_id, std::string const& user_id, models::EntitlementTransferRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsResource handles public-scoped entitlements operations.
class EntitlementsResource {
public:
    explicit EntitlementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EntitlementsResource(EntitlementsResource const&) = delete;
    EntitlementsResource(EntitlementsResource&&) = default;
    auto operator=(EntitlementsResource const&) -> EntitlementsResource& = delete;
    auto operator=(EntitlementsResource&&) -> EntitlementsResource& = default;
    ~EntitlementsResource() = default;

    /// check_my_ownership_any — Exists any my active entitlement
    ///
    /// Checks whether the current user has any active entitlement for the specified item IDs, SKUs, or app IDs.
    ///
    /// Required permission: NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `appIds`: Comma-separated list of app IDs to check ownership for.
    /// - `itemIds`: Comma-separated list of item IDs to check ownership for.
    /// - `skus`: Comma-separated list of SKUs to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/any
    [[nodiscard]] auto check_my_ownership_any(
        EntitlementsCheckMyOwnershipAnyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/entitlements/ownership/any");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.app_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.app_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("appIds", joined);
            }
            if (req.item_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.item_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.skus.has_value()) {
                std::string joined;
                for (auto const& v : req.skus.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("skus", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_my_ownership_by_app_id — Checks ownership of a specific app entitlement
    ///
    /// Checks the current user's entitlement ownership for a specific app. The namespace can be the publisher namespace to check ownership in a publisher context.
    ///
    /// Required permission: NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `appId`: Application ID to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byAppId
    [[nodiscard]] auto check_my_ownership_by_app_id(
        EntitlementsCheckMyOwnershipByAppIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_my_ownership_by_item_id — Checks ownership of a specific item entitlement
    ///
    /// Checks the current user's entitlement ownership for a specific item. The namespace can be the publisher namespace to check ownership in a publisher context.
    ///
    /// Required permission: NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `entitlementClazz`: Entitlement class to filter by (e.g., APP, GAME, DLC, ENTITLEMENT).
    /// - `itemId`: Item ID to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byItemId
    [[nodiscard]] auto check_my_ownership_by_item_id(
        EntitlementsCheckMyOwnershipByItemIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/entitlements/ownership/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_my_ownership_by_sku — Checks ownership of a specific SKU entitlement
    ///
    /// Checks the current user's entitlement ownership for a specific SKU. The namespace can be the publisher namespace to check ownership in a publisher context.
    ///
    /// Required permission: NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `entitlementClazz`: Entitlement class to filter by (e.g., APP, GAME, DLC, ENTITLEMENT).
    /// - `sku`: SKU to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownership/bySku
    [[nodiscard]] auto check_my_ownership_by_sku(
        EntitlementsCheckMyOwnershipBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/entitlements/ownership/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my_ownership_token — Gets an entitlement ownership token
    ///
    /// Generates a signed JWT ownership token for the specified item IDs, SKUs, and app IDs. Verify the token using the JWKS operation at /platform/jwks.
    ///
    /// Required permission: NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `appIds`: Comma-separated list of app IDs to include in the ownership token.
    /// - `itemIds`: Comma-separated list of item IDs to include in the ownership token.
    /// - `skus`: Comma-separated list of SKUs to include in the ownership token.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/me/entitlements/ownershipToken
    [[nodiscard]] auto get_my_ownership_token(
        EntitlementsGetMyOwnershipTokenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::OwnershipToken, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::OwnershipToken, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/me/entitlements/ownershipToken");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.app_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.app_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("appIds", joined);
            }
            if (req.item_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.item_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.skus.has_value()) {
                std::string joined;
                for (auto const& v : req.skus.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("skus", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::OwnershipToken>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries entitlements for a user
    ///
    /// Queries entitlements for a user, with optional filtering by app type, entitlement class, name, features, or item. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appType`: Filters entitlements by application type.
    /// - `entitlementClazz`: Filters entitlements by class (e.g., APP, GAME, DLC, ENTITLEMENT).
    /// - `entitlementName`: Filters entitlements by name.
    /// - `features`: Filters entitlements by feature tags.
    /// - `itemId`: Filters entitlements by item ID.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements
    [[nodiscard]] auto list(
        EntitlementsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.entitlement_name.has_value())
                builder = builder.with_query_param("entitlementName", req.entitlement_name.value());
            if (req.features.has_value()) {
                std::string joined;
                for (auto const& v : req.features.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("features", joined);
            }
            if (req.item_id.has_value()) {
                std::string joined;
                for (auto const& v : req.item_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemId", joined);
            }
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_app — Retrieves a user's app entitlement by app ID
    ///
    /// Get user app entitlement by appId.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appId`: Application ID to look up the entitlement for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppId
    [[nodiscard]] auto get_app(
        EntitlementsGetAppRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppEntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppEntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AppEntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_app_type — Queries a user's app entitlements by application type
    ///
    /// Query app entitlements by appType. Other detail info: Returns: app entitlement pagination
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `appType`: Application type to filter entitlements by (e.g., GAME, DLC, SOFTWARE).
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppType
    [[nodiscard]] auto list_by_app_type(
        EntitlementsListByAppTypeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppEntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppEntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/byAppType");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appType", req.app_type);
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AppEntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves user entitlements by their identifiers
    ///
    /// Get user entitlements by ids.. Other detail info: Returns: entitlement list
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `availablePlatformOnly`: When true, returns only entitlements available on the current platform.
    /// - `ids`: Comma-separated list of entitlement IDs to retrieve.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/byIds
    [[nodiscard]] auto bulk_get(
        EntitlementsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.available_platform_only.has_value())
                builder = builder.with_query_param("availablePlatformOnly", req.available_platform_only.value() ? "true" : "false");
            if (req.ids.has_value()) {
                std::string joined;
                for (auto const& v : req.ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("ids", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves entitlement history for a user
    ///
    /// Retrieves the entitlement history for a user. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `endDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    /// - `entitlementClazz`: Filters history by entitlement class (e.g., APP, GAME, DLC, ENTITLEMENT).
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startDate`: Allowed format: \d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/history
    [[nodiscard]] auto get_history(
        EntitlementsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserEntitlementHistoryPagingSlicedResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserEntitlementHistoryPagingSlicedResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserEntitlementHistoryPagingSlicedResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_any — Exists any user active entitlement
    ///
    /// Checks whether a user has any active entitlement for the specified item IDs, SKUs, or app IDs.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appIds`: Comma-separated list of app IDs to check ownership for.
    /// - `itemIds`: Comma-separated list of item IDs to check ownership for.
    /// - `skus`: Comma-separated list of SKUs to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/any
    [[nodiscard]] auto check_ownership_any(
        EntitlementsCheckOwnershipAnyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/any");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.app_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.app_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("appIds", joined);
            }
            if (req.item_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.item_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.skus.has_value()) {
                std::string joined;
                for (auto const& v : req.skus.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("skus", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_app_id — Checks a user's ownership of a specific app entitlement
    ///
    /// Get user app entitlement ownership by appId.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appId`: Application ID to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId
    [[nodiscard]] auto check_ownership_by_app_id(
        EntitlementsCheckOwnershipByAppIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_item_id — Checks a user's entitlement ownership for a specific item
    ///
    /// Get user entitlement ownership by itemId.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `entitlementClazz`: Entitlement class to filter by.
    /// - `itemId`: Item ID to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId
    [[nodiscard]] auto check_ownership_by_item_id(
        EntitlementsCheckOwnershipByItemIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_item_ids — Checks a user's entitlement ownership for multiple items
    ///
    /// Get user entitlement ownership by itemIds.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `ids`: Comma-separated list of item IDs to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds
    [[nodiscard]] auto check_ownership_by_item_ids(
        EntitlementsCheckOwnershipByItemIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementOwnership>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementOwnership>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.ids.has_value()) {
                std::string joined;
                for (auto const& v : req.ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("ids", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementOwnership>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_sku — Checks a user's entitlement ownership for a specific SKU
    ///
    /// Get user entitlement ownership by sku.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `entitlementClazz`: Entitlement class to filter by.
    /// - `sku`: Item SKU to check ownership for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku
    [[nodiscard]] auto check_ownership_by_sku(
        EntitlementsCheckOwnershipBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user entitlement by ID
    ///
    /// Get user entitlement. Other detail info: Returns: entitlement
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement ID.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
    [[nodiscard]] auto get(
        EntitlementsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// consume — Consumes a user entitlement
    ///
    /// Decrements the use count of a user entitlement. If the use count reaches 0, the entitlement status changes to CONSUMED. For OPTIONBOX entitlements, include the item ID in the request options.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement ID.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement
    [[nodiscard]] auto consume(
        EntitlementsConsumeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementDecrementResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementDecrementResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementDecrementResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sell — Sells a user entitlement
    ///
    /// Marks a user entitlement as sold. For consumable entitlements with a use count of 0, the status changes to CONSUMED. For durable entitlements, the status changes to SOLD.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement ID.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell
    [[nodiscard]] auto sell(
        EntitlementsSellRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementSoldResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementSoldResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementSoldResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// split — Splits a user entitlement into two
    ///
    /// Splits a specified use count from an entitlement and creates a new entitlement with the split use count. Returns the updated entitlement.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement ID.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/split
    [[nodiscard]] auto split(
        EntitlementsSplitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementSplitResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementSplitResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/split");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementSplitResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// transfer — Transfers use count from one entitlement to another
    ///
    /// Transfers a specified use count from one entitlement to another. Returns the updated entitlement.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Source entitlement ID.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/transfer
    [[nodiscard]] auto transfer(
        EntitlementsTransferRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementTransferResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementTransferResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/transfer");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementTransferResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// EntitlementsListAllRequest — Queries entitlements across the namespace
// GET /platform/admin/namespaces/{namespace}/entitlements
struct EntitlementsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> app_type;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> entitlement_name;
    std::optional<std::vector<std::string>> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> origin;
    std::optional<std::string> user_id;
};

// EntitlementsListAllByItemIdsRequest — Queries entitlements filtered by item identifiers
// GET /platform/admin/namespaces/{namespace}/entitlements/byItemIds
struct EntitlementsListAllByItemIdsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::vector<std::string>> item_ids;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// EntitlementsEnableOriginRequest — Enables the entitlement origin tracking feature
// PUT /platform/admin/namespaces/{namespace}/entitlements/config/entitlementOrigin/enable
struct EntitlementsEnableOriginRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetConfigInfoRequest — Retrieves entitlement configuration information
// GET /platform/admin/namespaces/{namespace}/entitlements/config/info
struct EntitlementsGetConfigInfoRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> without_cache;
};

// EntitlementsBulkGrantRequest — Grants entitlements to multiple users in bulk
// POST /platform/admin/namespaces/{namespace}/entitlements/grant
struct EntitlementsBulkGrantRequest {
    // Required fields
    models::BulkEntitlementGrantRequest body;

    explicit EntitlementsBulkGrantRequest(models::BulkEntitlementGrantRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsBulkRevokeRequest — Revokes entitlements in bulk by their identifiers
// POST /platform/admin/namespaces/{namespace}/entitlements/revoke
struct EntitlementsBulkRevokeRequest {
    // Required fields
    std::vector<std::string> body;

    explicit EntitlementsBulkRevokeRequest(std::vector<std::string> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetByIdRequest — Retrieves an entitlement by its identifier
// GET /platform/admin/namespaces/{namespace}/entitlements/{entitlementId}
struct EntitlementsGetByIdRequest {
    // Required fields
    std::string entitlement_id;

    explicit EntitlementsGetByIdRequest(std::string const& entitlement_id)
        : entitlement_id(entitlement_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckPlaystationOwnershipRequest — Checks PSN entitlement ownership by entitlement label
// POST /platform/admin/namespaces/{namespace}/platforms/psn/entitlements/{entitlementLabel}/ownership
struct EntitlementsCheckPlaystationOwnershipRequest {
    // Required fields
    std::string entitlement_label;
    models::PsnEntitlementOwnershipRequest body;

    explicit EntitlementsCheckPlaystationOwnershipRequest(std::string const& entitlement_label, models::PsnEntitlementOwnershipRequest const& body)
        : entitlement_label(entitlement_label), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckXboxOwnershipRequest — Checks Xbox entitlement ownership by product SKU
// POST /platform/admin/namespaces/{namespace}/platforms/xbl/entitlements/{productSku}/ownership
struct EntitlementsCheckXboxOwnershipRequest {
    // Required fields
    std::string product_sku;
    models::XblEntitlementOwnershipRequest body;

    explicit EntitlementsCheckXboxOwnershipRequest(std::string const& product_sku, models::XblEntitlementOwnershipRequest const& body)
        : product_sku(product_sku), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetConfigRequest — Retrieves the platform entitlement config list
// GET /platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config
struct EntitlementsGetConfigRequest {
    // Required fields
    std::string platform;

    explicit EntitlementsGetConfigRequest(std::string const& platform)
        : platform(platform) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsUpdateConfigRequest — Updates the platform entitlement config
// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config
struct EntitlementsUpdateConfigRequest {
    // Required fields
    std::string platform;
    models::EntitlementPlatformConfigUpdate body;

    explicit EntitlementsUpdateConfigRequest(std::string const& platform, models::EntitlementPlatformConfigUpdate const& body)
        : platform(platform), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsListRequest — Queries user entitlements
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements
struct EntitlementsListRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> app_type;
    std::optional<std::string> collection_id;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> entitlement_name;
    std::optional<std::vector<std::string>> features;
    std::optional<bool> fuzzy_match_name;
    std::optional<bool> ignore_active_date;
    std::optional<std::vector<std::string>> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> origin;
};

// EntitlementsGrantRequest — Grants entitlements to a user
// POST /platform/admin/namespaces/{namespace}/users/{userId}/entitlements
struct EntitlementsGrantRequest {
    // Required fields
    std::string user_id;
    std::vector<models::EntitlementGrant> body;

    explicit EntitlementsGrantRequest(std::string const& user_id, std::vector<models::EntitlementGrant> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetAppRequest — Retrieves user app entitlement by app ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppId
struct EntitlementsGetAppRequest {
    // Required fields
    std::string user_id;
    std::string app_id;

    explicit EntitlementsGetAppRequest(std::string const& user_id, std::string const& app_id)
        : user_id(user_id), app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
};

// EntitlementsListByAppTypeRequest — Queries app entitlements by app type
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppType
struct EntitlementsListByAppTypeRequest {
    // Required fields
    std::string user_id;
    std::string app_type;

    explicit EntitlementsListByAppTypeRequest(std::string const& user_id, std::string const& app_type)
        : user_id(user_id), app_type(app_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// EntitlementsBulkGetRequest — Retrieves user entitlements by IDs
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byIds
struct EntitlementsBulkGetRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsBulkGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> ids;
};

// EntitlementsGetItemRequest — Retrieves user entitlement by item ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemId
struct EntitlementsGetItemRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit EntitlementsGetItemRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> platform;
};

// EntitlementsListItemsRequest — Retrieves user entitlements by item IDs
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemIds
struct EntitlementsListItemsRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsListItemsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> ids;
    std::optional<std::string> platform;
};

// EntitlementsGetSkuRequest — Retrieves user entitlement by SKU
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/bySku
struct EntitlementsGetSkuRequest {
    // Required fields
    std::string user_id;
    std::string sku;

    explicit EntitlementsGetSkuRequest(std::string const& user_id, std::string const& sku)
        : user_id(user_id), sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> platform;
};

// EntitlementsCheckOwnershipAnyRequest — Exists any user active entitlement
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/any
struct EntitlementsCheckOwnershipAnyRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsCheckOwnershipAnyRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> app_ids;
    std::optional<std::vector<std::string>> item_ids;
    std::optional<std::string> platform;
    std::optional<std::vector<std::string>> skus;
};

// EntitlementsCheckOwnershipAnyItemRequest — Exists any user active entitlement
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/anyOf
struct EntitlementsCheckOwnershipAnyItemRequest {
    // Required fields
    std::string user_id;
    std::vector<std::string> item_ids;

    explicit EntitlementsCheckOwnershipAnyItemRequest(std::string const& user_id, std::vector<std::string> const& item_ids)
        : user_id(user_id), item_ids(item_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> platform;
};

// EntitlementsCheckOwnershipByAppIdRequest — Retrieves user app entitlement ownership by app ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId
struct EntitlementsCheckOwnershipByAppIdRequest {
    // Required fields
    std::string user_id;
    std::string app_id;

    explicit EntitlementsCheckOwnershipByAppIdRequest(std::string const& user_id, std::string const& app_id)
        : user_id(user_id), app_id(app_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckOwnershipByItemIdRequest — Retrieves user entitlement ownership by item ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId
struct EntitlementsCheckOwnershipByItemIdRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit EntitlementsCheckOwnershipByItemIdRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> platform;
};

// EntitlementsCheckOwnershipByItemIdsRequest — Retrieves user entitlement ownership by item IDs
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds
struct EntitlementsCheckOwnershipByItemIdsRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsCheckOwnershipByItemIdsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> ids;
    std::optional<std::string> platform;
};

// EntitlementsCheckOwnershipBySkuRequest — Retrieves user entitlement ownership by SKU
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku
struct EntitlementsCheckOwnershipBySkuRequest {
    // Required fields
    std::string user_id;
    std::string sku;

    explicit EntitlementsCheckOwnershipBySkuRequest(std::string const& user_id, std::string const& sku)
        : user_id(user_id), sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> entitlement_clazz;
    std::optional<std::string> platform;
};

// EntitlementsRevokeAllRequest — Revokes all entitlements for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke
struct EntitlementsRevokeAllRequest {
    // Required fields
    std::string user_id;

    explicit EntitlementsRevokeAllRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsRevokeByIdsRequest — Revokes user entitlements by IDs
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke/byIds
struct EntitlementsRevokeByIdsRequest {
    // Required fields
    std::string user_id;
    std::string entitlement_ids;

    explicit EntitlementsRevokeByIdsRequest(std::string const& user_id, std::string const& entitlement_ids)
        : user_id(user_id), entitlement_ids(entitlement_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetRequest — Retrieves a user entitlement
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
struct EntitlementsGetRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;

    explicit EntitlementsGetRequest(std::string const& entitlement_id, std::string const& user_id)
        : entitlement_id(entitlement_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsUpdateRequest — Updates a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
struct EntitlementsUpdateRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::EntitlementUpdate body;

    explicit EntitlementsUpdateRequest(std::string const& entitlement_id, std::string const& user_id, models::EntitlementUpdate const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsConsumeRequest — Consumes a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement
struct EntitlementsConsumeRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::AdminEntitlementDecrement body;

    explicit EntitlementsConsumeRequest(std::string const& entitlement_id, std::string const& user_id, models::AdminEntitlementDecrement const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsDisableRequest — Disables a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/disable
struct EntitlementsDisableRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;

    explicit EntitlementsDisableRequest(std::string const& entitlement_id, std::string const& user_id)
        : entitlement_id(entitlement_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsEnableRequest — Enables a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/enable
struct EntitlementsEnableRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;

    explicit EntitlementsEnableRequest(std::string const& entitlement_id, std::string const& user_id)
        : entitlement_id(entitlement_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsGetHistoryRequest — Retrieves user entitlement history
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/history
struct EntitlementsGetHistoryRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;

    explicit EntitlementsGetHistoryRequest(std::string const& entitlement_id, std::string const& user_id)
        : entitlement_id(entitlement_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsRevokeRequest — Revokes a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke
struct EntitlementsRevokeRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::EntitlementRevokeRequest body;

    explicit EntitlementsRevokeRequest(std::string const& entitlement_id, std::string const& user_id, models::EntitlementRevokeRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsRevokeByUseCountRequest — Revokes a specified use count of a user entitlement
// POST /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount
struct EntitlementsRevokeByUseCountRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::RevokeUseCountRequest body;

    explicit EntitlementsRevokeByUseCountRequest(std::string const& entitlement_id, std::string const& user_id, models::RevokeUseCountRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsCheckRevocationRequest — Checks if a user entitlement is eligible for use-count revocation
// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount/preCheck
struct EntitlementsCheckRevocationRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    int32_t quantity;

    explicit EntitlementsCheckRevocationRequest(std::string const& entitlement_id, std::string const& user_id, int32_t const& quantity)
        : entitlement_id(entitlement_id), user_id(user_id), quantity(quantity) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsSellRequest — Sells a user entitlement
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell
struct EntitlementsSellRequest {
    // Required fields
    std::string entitlement_id;
    std::string user_id;
    models::AdminEntitlementSoldRequest body;

    explicit EntitlementsSellRequest(std::string const& entitlement_id, std::string const& user_id, models::AdminEntitlementSoldRequest const& body)
        : entitlement_id(entitlement_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// EntitlementsResource handles admin-scoped entitlements operations.
class EntitlementsResource {
public:
    explicit EntitlementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    EntitlementsResource(EntitlementsResource const&) = delete;
    EntitlementsResource(EntitlementsResource&&) = default;
    auto operator=(EntitlementsResource const&) -> EntitlementsResource& = delete;
    auto operator=(EntitlementsResource&&) -> EntitlementsResource& = default;
    ~EntitlementsResource() = default;

    /// list_all — Queries entitlements across the namespace
    ///
    /// Lists entitlements across the namespace. Supports filtering by user, item, entitlement class, and origin. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active entitlements only when true.
    /// - `appType`: Application type to filter entitlements by.
    /// - `entitlementClazz`: Entitlement class to filter results by.
    /// - `entitlementName`: Entitlement name to filter results by.
    /// - `itemId`: Item identifier to filter entitlements by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `origin`: Platform origin to filter entitlements by.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/entitlements
    [[nodiscard]] auto list_all(
        EntitlementsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.entitlement_name.has_value())
                builder = builder.with_query_param("entitlementName", req.entitlement_name.value());
            if (req.item_id.has_value()) {
                std::string joined;
                for (auto const& v : req.item_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemId", joined);
            }
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.origin.has_value())
                builder = builder.with_query_param("origin", req.origin.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all_by_item_ids — Queries entitlements filtered by item identifiers
    ///
    /// Lists entitlements matching one or more item identifiers. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active entitlements only when true.
    /// - `itemIds`: Comma-separated list of item identifiers to filter by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/admin/namespaces/{namespace}/entitlements/byItemIds
    [[nodiscard]] auto list_all_by_item_ids(
        EntitlementsListAllByItemIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/byItemIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.item_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.item_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// enable_origin — Enables the entitlement origin tracking feature
    ///
    /// Enable Entitlement origin feature. Other detail info: Returns: entitlement info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT:CONFIG[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/entitlements/config/entitlementOrigin/enable
    [[nodiscard]] auto enable_origin(
        EntitlementsEnableOriginRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/config/entitlementOrigin/enable");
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_config_info — Retrieves entitlement configuration information
    ///
    /// Get entitlement config info. Other detail info: Returns: entitlement info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT:CONFIG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `withoutCache`: When true, bypasses the cache and fetches the latest configuration directly.
    ///
    /// GET /platform/admin/namespaces/{namespace}/entitlements/config/info
    [[nodiscard]] auto get_config_info(
        EntitlementsGetConfigInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/config/info");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.without_cache.has_value())
                builder = builder.with_query_param("withoutCache", req.without_cache.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_grant — Grants entitlements to multiple users in bulk
    ///
    /// Grants entitlements to multiple users in a single request. Any skipped grant counts as a failure. Supports APP, INGAMEITEM, CODE, SUBSCRIPTION, MEDIA, OPTIONBOX, and LOOTBOX item types.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/entitlements/grant
    [[nodiscard]] auto bulk_grant(
        EntitlementsBulkGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkEntitlementGrantResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkEntitlementGrantResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/grant");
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
                return nlohmann::json::parse(resp.body).get<models::BulkEntitlementGrantResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_revoke — Revokes entitlements in bulk by their identifiers
    ///
    /// Revokes entitlements in bulk by their identifiers. Skipped revocations count as failures.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/entitlements/revoke
    [[nodiscard]] auto bulk_revoke(
        EntitlementsBulkRevokeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkEntitlementRevokeResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkEntitlementRevokeResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/revoke");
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
                return nlohmann::json::parse(resp.body).get<models::BulkEntitlementRevokeResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_id — Retrieves an entitlement by its identifier
    ///
    /// Get entitlement. Other detail info: Returns: entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/entitlements/{entitlementId}
    [[nodiscard]] auto get_by_id(
        EntitlementsGetByIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/entitlements/{entitlementId}");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_playstation_ownership — Checks PSN entitlement ownership by entitlement label
    ///
    /// Get user psn entitlement ownership by entitlement label.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `entitlementLabel`: PSN entitlement label to check ownership for.
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/platforms/psn/entitlements/{entitlementLabel}/ownership
    [[nodiscard]] auto check_playstation_ownership(
        EntitlementsCheckPlaystationOwnershipRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/psn/entitlements/{entitlementLabel}/ownership");
            builder = builder.with_path_param("entitlementLabel", req.entitlement_label);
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
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_xbox_ownership — Checks Xbox entitlement ownership by product SKU
    ///
    /// Get Xbox entitlement ownership by product sku.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `productSku`: Xbox product SKU to check ownership for.
    ///
    /// POST /platform/admin/namespaces/{namespace}/platforms/xbl/entitlements/{productSku}/ownership
    [[nodiscard]] auto check_xbox_ownership(
        EntitlementsCheckXboxOwnershipRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PlatformOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PlatformOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/xbl/entitlements/{productSku}/ownership");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("productSku", req.product_sku);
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
                return nlohmann::json::parse(resp.body).get<models::PlatformOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_config — Retrieves the platform entitlement config list
    ///
    /// Get platform entitlement config list. Other detail info: Returns: entitlement info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT:CONFIG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform identifier (e.g., Steam, PlayStation, Xbox).
    ///
    /// GET /platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config
    [[nodiscard]] auto get_config(
        EntitlementsGetConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPlatformConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPlatformConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPlatformConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_config — Updates the platform entitlement config
    ///
    /// Update platform entitlement config. Other detail info: Returns: platform entitlement config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ENTITLEMENT:CONFIG[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Platform identifier to update the config for.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config
    [[nodiscard]] auto update_config(
        EntitlementsUpdateConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPlatformConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPlatformConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/platforms/{platform}/entitlement/config");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementPlatformConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries user entitlements
    ///
    /// Queries entitlements for a specific user. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: When true, returns only active entitlements.
    /// - `appType`: Application type filter.
    /// - `collectionId`: Collection identifier filter.
    /// - `entitlementClazz`: Entitlement class filter.
    /// - `entitlementName`: Entitlement name filter.
    /// - `features`: Feature tag filter.
    /// - `fuzzyMatchName`: When true, uses fuzzy matching for the entitlement name.
    /// - `ignoreActiveDate`: This param will work only with activeOnly=true. When fetching entitlement with active status, this param will ignore the startDate and endDate of an entitlement.
    /// - `itemId`: Item identifier filter.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `origin`: Entitlement origin filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements
    [[nodiscard]] auto list(
        EntitlementsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.app_type.has_value())
                builder = builder.with_query_param("appType", req.app_type.value());
            if (req.collection_id.has_value())
                builder = builder.with_query_param("collectionId", req.collection_id.value());
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.entitlement_name.has_value())
                builder = builder.with_query_param("entitlementName", req.entitlement_name.value());
            if (req.features.has_value()) {
                std::string joined;
                for (auto const& v : req.features.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("features", joined);
            }
            if (req.fuzzy_match_name.has_value())
                builder = builder.with_query_param("fuzzyMatchName", req.fuzzy_match_name.value() ? "true" : "false");
            if (req.ignore_active_date.has_value())
                builder = builder.with_query_param("ignoreActiveDate", req.ignore_active_date.value() ? "true" : "false");
            if (req.item_id.has_value()) {
                std::string joined;
                for (auto const& v : req.item_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemId", joined);
            }
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.origin.has_value())
                builder = builder.with_query_param("origin", req.origin.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant — Grants entitlements to a user
    ///
    /// Grants entitlements to a user for supported item types: APP, INGAMEITEM, CODE, SUBSCRIPTION, MEDIA, OPTIONBOX, and LOOTBOX. The operation skips unsupported item types. Use the fulfillment operation to grant other item types such as COINS.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/entitlements
    [[nodiscard]] auto grant(
        EntitlementsGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::StackableEntitlementInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::StackableEntitlementInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements");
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
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::StackableEntitlementInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_app — Retrieves user app entitlement by app ID
    ///
    /// Get user app entitlement by appId.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: When true, returns only active entitlements.
    /// - `appId`: Application identifier filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppId
    [[nodiscard]] auto get_app(
        EntitlementsGetAppRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppEntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppEntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AppEntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_app_type — Queries app entitlements by app type
    ///
    /// Query app entitlements by appType. Other detail info: Returns: app entitlement pagination
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: When true, returns only active entitlements.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `appType`: Application type filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppType
    [[nodiscard]] auto list_by_app_type(
        EntitlementsListByAppTypeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AppEntitlementPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AppEntitlementPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byAppType");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appType", req.app_type);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AppEntitlementPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves user entitlements by IDs
    ///
    /// Get user entitlements by ids. This will return all entitlements regardless of its status Other detail info: Returns: entitlement list
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `ids`: Comma-separated list of entitlement identifiers.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byIds
    [[nodiscard]] auto bulk_get(
        EntitlementsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.ids.has_value()) {
                std::string joined;
                for (auto const& v : req.ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("ids", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_item — Retrieves user entitlement by item ID
    ///
    /// Get user entitlement by itemId.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: When true, returns only active entitlements.
    /// - `entitlementClazz`: Entitlement class filter.
    /// - `platform`: Platform filter.
    /// - `itemId`: Item identifier filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemId
    [[nodiscard]] auto get_item(
        EntitlementsGetItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_items — Retrieves user entitlements by item IDs
    ///
    /// Get user entitlements by itemIds.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `ids`: Comma-separated list of item identifiers.
    /// - `platform`: Platform filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemIds
    [[nodiscard]] auto list_items(
        EntitlementsListItemsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/byItemIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.ids.has_value()) {
                std::string joined;
                for (auto const& v : req.ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("ids", joined);
            }
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_sku — Retrieves user entitlement by SKU
    ///
    /// Get user entitlement by sku.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: When true, returns only active entitlements.
    /// - `entitlementClazz`: Entitlement class filter.
    /// - `platform`: Platform filter.
    /// - `sku`: Item SKU filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/bySku
    [[nodiscard]] auto get_sku(
        EntitlementsGetSkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_any — Exists any user active entitlement
    ///
    /// Exists any user active entitlement of specified itemIds, skus and appIds
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appIds`: Application identifier filter.
    /// - `itemIds`: Item identifier filter.
    /// - `platform`: Platform filter.
    /// - `skus`: Item SKU filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/any
    [[nodiscard]] auto check_ownership_any(
        EntitlementsCheckOwnershipAnyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/any");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.app_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.app_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("appIds", joined);
            }
            if (req.item_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.item_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            if (req.skus.has_value()) {
                std::string joined;
                for (auto const& v : req.skus.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("skus", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_any_item — Exists any user active entitlement
    ///
    /// Exists any user active entitlement of specified items.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `platform`: Platform filter.
    /// - `itemIds`: Item identifier filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/anyOf
    [[nodiscard]] auto check_ownership_any_item(
        EntitlementsCheckOwnershipAnyItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/anyOf");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            {
                std::string joined;
                for (auto const& v : req.item_ids) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("itemIds", joined);
            }
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_app_id — Retrieves user app entitlement ownership by app ID
    ///
    /// Get user app entitlement ownership by appId.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `appId`: Application identifier.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId
    [[nodiscard]] auto check_ownership_by_app_id(
        EntitlementsCheckOwnershipByAppIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Ownership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Ownership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byAppId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("appId", req.app_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::Ownership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_item_id — Retrieves user entitlement ownership by item ID
    ///
    /// Get user entitlement ownership by itemId.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `entitlementClazz`: Entitlement class filter.
    /// - `platform`: Platform filter.
    /// - `itemId`: Item identifier.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId
    [[nodiscard]] auto check_ownership_by_item_id(
        EntitlementsCheckOwnershipByItemIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("itemId", req.item_id);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_item_ids — Retrieves user entitlement ownership by item IDs
    ///
    /// Get user entitlement ownership by itemIds.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `ids`: Comma-separated list of item identifiers.
    /// - `platform`: Platform filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds
    [[nodiscard]] auto check_ownership_by_item_ids(
        EntitlementsCheckOwnershipByItemIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementOwnership>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementOwnership>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/byItemIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.ids.has_value()) {
                std::string joined;
                for (auto const& v : req.ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("ids", joined);
            }
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementOwnership>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_sku — Retrieves user entitlement ownership by SKU
    ///
    /// Get user entitlement ownership by sku.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `entitlementClazz`: Entitlement class filter.
    /// - `platform`: Platform filter.
    /// - `sku`: Item SKU filter.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku
    [[nodiscard]] auto check_ownership_by_sku(
        EntitlementsCheckOwnershipBySkuRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TimedOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TimedOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/ownership/bySku");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("sku", req.sku);
            if (req.entitlement_clazz.has_value())
                builder = builder.with_query_param("entitlementClazz", req.entitlement_clazz.value());
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TimedOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_all — Revokes all entitlements for a user
    ///
    /// Revoke all entitlements of a user (This API is for testing purpose only) Other detail info: Returns: revoked entitlements count
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke
    [[nodiscard]] auto revoke_all(
        EntitlementsRevokeAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkOperationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkOperationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::BulkOperationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_by_ids — Revokes user entitlements by IDs
    ///
    /// Revoke user's entitlements by ids. Other detail info: Returns: revoke entitlements count
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `entitlementIds`: Comma-separated list of entitlement identifiers to revoke.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke/byIds
    [[nodiscard]] auto revoke_by_ids(
        EntitlementsRevokeByIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BulkOperationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BulkOperationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/revoke/byIds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("entitlementIds", req.entitlement_ids);
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::BulkOperationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user entitlement
    ///
    /// Get user entitlement. Other detail info: Returns: entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to retrieve.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
    [[nodiscard]] auto get(
        EntitlementsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a user entitlement
    ///
    /// Updates a user entitlement. Setting the use count of a CONSUMABLE entitlement to 0 changes its status to CONSUMED.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}
    [[nodiscard]] auto update(
        EntitlementsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// consume — Consumes a user entitlement
    ///
    /// Consumes a user entitlement. If the use count reaches 0, the entitlement status changes to CONSUMED.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to consume.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement
    [[nodiscard]] auto consume(
        EntitlementsConsumeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementDecrementResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementDecrementResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/decrement");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementDecrementResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// disable — Disables a user entitlement
    ///
    /// Disable user entitlement if entitlement, only active entitlement can be disable, disabled entitlement can't consume. Like revoke, it will lose the entitlement ownership, except disabled entitlement can enable. Other detail info: Returns: disable entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to disable.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/disable
    [[nodiscard]] auto disable(
        EntitlementsDisableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/disable");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// enable — Enables a user entitlement
    ///
    /// Enable user entitlement. Other detail info: Returns: enable entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to enable.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/enable
    [[nodiscard]] auto enable(
        EntitlementsEnableRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/enable");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history — Retrieves user entitlement history
    ///
    /// Get user entitlement histories. Other detail info: Returns: list of entitlement history
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [READ]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to retrieve history for.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/history
    [[nodiscard]] auto get_history(
        EntitlementsGetHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::EntitlementHistoryInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::EntitlementHistoryInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/history");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::EntitlementHistoryInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke — Revokes a user entitlement
    ///
    /// Revoke user entitlement. Other detail info: Returns: revoke entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to revoke.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke
    [[nodiscard]] auto revoke(
        EntitlementsRevokeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_by_use_count — Revokes a specified use count of a user entitlement
    ///
    /// Revoke specified count of user entitlement. Other detail info: Returns: The revoked entitlement
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to revoke use count from.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount
    [[nodiscard]] auto revoke_by_use_count(
        EntitlementsRevokeByUseCountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementIfc, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementIfc, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementIfc>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_revocation — Checks if a user entitlement is eligible for use-count revocation
    ///
    /// Checks whether a specified use count of a user entitlement is eligible for revocation without performing it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to check revocability for.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `quantity`: Number of use counts to check for revocability.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount/preCheck
    [[nodiscard]] auto check_revocation(
        EntitlementsCheckRevocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementPrechekResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementPrechekResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/revoke/byUseCount/preCheck");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("quantity", std::to_string(req.quantity));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementPrechekResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sell — Sells a user entitlement
    ///
    /// Sells a user entitlement. For consumable entitlements with useCount 0, the status transitions to CONSUMED. For durable entitlements, the status transitions to SOLD.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:ENTITLEMENT[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `entitlementId`: Entitlement identifier to sell.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell
    [[nodiscard]] auto sell(
        EntitlementsSellRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::EntitlementSoldResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::EntitlementSoldResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/entitlements/{entitlementId}/sell");
            builder = builder.with_path_param("entitlementId", req.entitlement_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::EntitlementSoldResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_ENTITLEMENTS_RESOURCE_H_