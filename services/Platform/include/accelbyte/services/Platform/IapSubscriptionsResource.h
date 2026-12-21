// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_SUBSCRIPTIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_SUBSCRIPTIONS_RESOURCE_H_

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

// IapSubscriptionsListPlatformRequest — Retrieves a user's IAP subscriptions for a platform
// GET /platform/public/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}
struct IapSubscriptionsListPlatformRequest {
    // Required fields
    std::string platform;
    std::string user_id;

    explicit IapSubscriptionsListPlatformRequest(std::string const& platform, std::string const& user_id)
        : platform(platform), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> group_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> product_id;
};

// IapSubscriptionsResource handles public-scoped iap-subscriptions operations.
class IapSubscriptionsResource {
public:
    explicit IapSubscriptionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapSubscriptionsResource(IapSubscriptionsResource const&) = delete;
    IapSubscriptionsResource(IapSubscriptionsResource&&) = default;
    auto operator=(IapSubscriptionsResource const&) -> IapSubscriptionsResource& = delete;
    auto operator=(IapSubscriptionsResource&&) -> IapSubscriptionsResource& = default;
    ~IapSubscriptionsResource() = default;

    /// list_platform — Retrieves a user's IAP subscriptions for a platform
    ///
    /// Retrieves IAP subscriptions for a user on a specific platform, sorted by updatedAt by default. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: IAP platform to query subscriptions for.
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: Filters to only return active subscriptions.
    /// - `groupId`: If platform is Google, please pass google subscription product id. if platform is Apple, please pass apple subscription group id
    /// - `limit`: Number of results to return.
    /// - `offset`: Number of results to skip for pagination
    /// - `productId`: If platform is Google, please pass google subscription plan id. if platform is Apple, please pass apple subscription product id
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}
    [[nodiscard]] auto list_platform(
        IapSubscriptionsListPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.group_id.has_value())
                builder = builder.with_query_param("groupId", req.group_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.product_id.has_value())
                builder = builder.with_query_param("productId", req.product_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ThirdPartyUserSubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapSubscriptionsListOculusGroupsRequest — Lists all Meta Quest subscription groups
// GET /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group
struct IapSubscriptionsListOculusGroupsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsCreateOculusGroupRequest — Creates a Meta Quest subscription group
// POST /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group
struct IapSubscriptionsCreateOculusGroupRequest {
    // Required fields
    models::ThirdPartySubscriptionGroupCreate body;

    explicit IapSubscriptionsCreateOculusGroupRequest(models::ThirdPartySubscriptionGroupCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsDeleteOculusGroupRequest — Deletes a Meta Quest subscription group
// DELETE /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}
struct IapSubscriptionsDeleteOculusGroupRequest {
    // Required fields
    std::string sku;

    explicit IapSubscriptionsDeleteOculusGroupRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsListOculusTiersRequest — Lists all tiers for a Meta Quest subscription group
// GET /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}/tiers
struct IapSubscriptionsListOculusTiersRequest {
    // Required fields
    std::string sku;

    explicit IapSubscriptionsListOculusTiersRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsCreateOculusTierRequest — Creates a Meta Quest subscription tier
// POST /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier
struct IapSubscriptionsCreateOculusTierRequest {
    // Required fields
    models::ThirdPartySubscriptionTierCreate body;

    explicit IapSubscriptionsCreateOculusTierRequest(models::ThirdPartySubscriptionTierCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsDeleteOculusTierRequest — Deletes a Meta Quest subscription tier
// DELETE /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier/{sku}
struct IapSubscriptionsDeleteOculusTierRequest {
    // Required fields
    std::string sku;

    explicit IapSubscriptionsDeleteOculusTierRequest(std::string const& sku)
        : sku(sku) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsListAllRequest — Queries IAP subscriptions
// GET /platform/admin/namespaces/{namespace}/iap/subscriptions
struct IapSubscriptionsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> group_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> platform;
    std::optional<std::string> product_id;
    std::optional<std::string> user_id;
};

// IapSubscriptionsListRequest — Queries user subscriptions
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions
struct IapSubscriptionsListRequest {
    // Required fields
    std::string user_id;

    explicit IapSubscriptionsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> group_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> platform;
    std::optional<std::string> product_id;
};

// IapSubscriptionsCheckOwnershipByGroupIdRequest — Retrieves user subscription ownership by subscription group ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byGroupId
struct IapSubscriptionsCheckOwnershipByGroupIdRequest {
    // Required fields
    std::string platform;
    std::string user_id;
    std::string group_id;

    explicit IapSubscriptionsCheckOwnershipByGroupIdRequest(std::string const& platform, std::string const& user_id, std::string const& group_id)
        : platform(platform), user_id(user_id), group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsCheckOwnershipByProductIdRequest — Retrieves user subscription ownership by subscription product ID
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byProductId
struct IapSubscriptionsCheckOwnershipByProductIdRequest {
    // Required fields
    std::string platform;
    std::string user_id;
    std::string product_id;

    explicit IapSubscriptionsCheckOwnershipByProductIdRequest(std::string const& platform, std::string const& user_id, std::string const& product_id)
        : platform(platform), user_id(user_id), product_id(product_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsListStransactionsRequest — Queries subscription transactions for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions
struct IapSubscriptionsListStransactionsRequest {
    // Required fields
    std::string user_id;

    explicit IapSubscriptionsListStransactionsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> group_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> platform;
    std::optional<std::string> product_id;
};

// IapSubscriptionsGetTransactionRequest — Retrieves details of a user subscription transaction
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}
struct IapSubscriptionsGetTransactionRequest {
    // Required fields
    std::string id;
    std::string user_id;

    explicit IapSubscriptionsGetTransactionRequest(std::string const& id, std::string const& user_id)
        : id(id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsGetTransactionHistoryRequest — Retrieves subscription transaction update history
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/histories
struct IapSubscriptionsGetTransactionHistoryRequest {
    // Required fields
    std::string id;
    std::string user_id;

    explicit IapSubscriptionsGetTransactionHistoryRequest(std::string const& id, std::string const& user_id)
        : id(id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// IapSubscriptionsSyncTransactionRequest — Syncs a subscription transaction
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/sync
struct IapSubscriptionsSyncTransactionRequest {
    // Required fields
    std::string id;
    std::string user_id;

    explicit IapSubscriptionsSyncTransactionRequest(std::string const& id, std::string const& user_id)
        : id(id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsGetRequest — Retrieves user subscription details
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}
struct IapSubscriptionsGetRequest {
    // Required fields
    std::string id;
    std::string user_id;

    explicit IapSubscriptionsGetRequest(std::string const& id, std::string const& user_id)
        : id(id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsSyncRequest — Syncs subscription status for a user
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}/sync
struct IapSubscriptionsSyncRequest {
    // Required fields
    std::string id;
    std::string user_id;

    explicit IapSubscriptionsSyncRequest(std::string const& id, std::string const& user_id)
        : id(id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapSubscriptionsResource handles admin-scoped iap-subscriptions operations.
class IapSubscriptionsResource {
public:
    explicit IapSubscriptionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapSubscriptionsResource(IapSubscriptionsResource const&) = delete;
    IapSubscriptionsResource(IapSubscriptionsResource&&) = default;
    auto operator=(IapSubscriptionsResource const&) -> IapSubscriptionsResource& = delete;
    auto operator=(IapSubscriptionsResource&&) -> IapSubscriptionsResource& = default;
    ~IapSubscriptionsResource() = default;

    /// list_oculus_groups — Lists all Meta Quest subscription groups
    ///
    /// List Meta Quest(Oculus) subscriptions group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group
    [[nodiscard]] auto list_oculus_groups(
        IapSubscriptionsListOculusGroupsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ThirdPartySubscriptionGroupInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ThirdPartySubscriptionGroupInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ThirdPartySubscriptionGroupInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_oculus_group — Creates a Meta Quest subscription group
    ///
    /// Create subscriptions group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group
    [[nodiscard]] auto create_oculus_group(
        IapSubscriptionsCreateOculusGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionGroupInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionGroupInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group");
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionGroupInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_oculus_group — Deletes a Meta Quest subscription group
    ///
    /// Deletes a Meta Quest subscription group. The group must not be in use.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sku`: SKU identifier of the subscription group to delete.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}
    [[nodiscard]] auto delete_oculus_group(
        IapSubscriptionsDeleteOculusGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sku", req.sku);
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

    /// list_oculus_tiers — Lists all tiers for a Meta Quest subscription group
    ///
    /// List All Tier of AGS Meta Quest(Oculus) subscriptions group
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sku`: SKU identifier of the subscription group whose tiers to list.
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}/tiers
    [[nodiscard]] auto list_oculus_tiers(
        IapSubscriptionsListOculusTiersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ThirdPartySubscriptionTierInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ThirdPartySubscriptionTierInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/group/{sku}/tiers");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sku", req.sku);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ThirdPartySubscriptionTierInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_oculus_tier — Creates a Meta Quest subscription tier
    ///
    /// Create Meta Quest(Oculus) subscriptions tier
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier
    [[nodiscard]] auto create_oculus_tier(
        IapSubscriptionsCreateOculusTierRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionTierInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionTierInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier");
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionTierInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_oculus_tier — Deletes a Meta Quest subscription tier
    ///
    /// Deletes a Meta Quest subscription tier by its SKU identifier.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sku`: SKU identifier of the subscription tier to delete.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier/{sku}
    [[nodiscard]] auto delete_oculus_tier(
        IapSubscriptionsDeleteOculusTierRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/oculus/subscription/tier/{sku}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sku", req.sku);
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

    /// list_all — Queries IAP subscriptions
    ///
    /// Lists IAP subscriptions, sorted by last update time. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filters results to active subscriptions only when true.
    /// - `groupId`: If platform is Google, please pass google subscription product id. if platform is Apple, please pass apple subscription group id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platform`: Platform to filter subscriptions by.
    /// - `productId`: If platform is Google, please pass google subscription plan id. if platform is Apple, please pass apple subscription product id
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/subscriptions
    [[nodiscard]] auto list_all(
        IapSubscriptionsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/subscriptions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.group_id.has_value())
                builder = builder.with_query_param("groupId", req.group_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            if (req.product_id.has_value())
                builder = builder.with_query_param("productId", req.product_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartyUserSubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries user subscriptions
    ///
    /// Queries user subscriptions, sorted by updatedAt by default. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: Filter to return only active subscriptions.
    /// - `groupId`: If platform is Google, please pass google subscription product id. if platform is Apple, please pass apple subscription group id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platform`: Filter by third-party IAP platform.
    /// - `productId`: If platform is Google, please pass google subscription plan id. if platform is Apple, please pass apple subscription product id
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions
    [[nodiscard]] auto list(
        IapSubscriptionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartyUserSubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.group_id.has_value())
                builder = builder.with_query_param("groupId", req.group_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            if (req.product_id.has_value())
                builder = builder.with_query_param("productId", req.product_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ThirdPartyUserSubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_group_id — Retrieves user subscription ownership by subscription group ID
    ///
    /// Get user third party subscription by subscription group id.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Third-party IAP platform identifier.
    /// - `userId`: AccelByte user ID
    /// - `groupId`: If platform is Google, please pass google subscription product id. if platform is Apple, please pass apple subscription group id
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byGroupId
    [[nodiscard]] auto check_ownership_by_group_id(
        IapSubscriptionsCheckOwnershipByGroupIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byGroupId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("groupId", req.group_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_ownership_by_product_id — Retrieves user subscription ownership by subscription product ID
    ///
    /// Get user third party subscription by subscription product id.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Third-party IAP platform identifier.
    /// - `userId`: AccelByte user ID
    /// - `productId`: If platform is Google, please pass google subscription plan id. if platform is Apple, please pass apple subscription product id
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byProductId
    [[nodiscard]] auto check_ownership_by_product_id(
        IapSubscriptionsCheckOwnershipByProductIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionOwnership, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionOwnership, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/platforms/{platform}/ownership/byProductId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platform", req.platform);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("productId", req.product_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionOwnership>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_stransactions — Queries subscription transactions for a user
    ///
    /// Queries subscription transactions for a user, sorted by startAt by default. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: Filter to return only active subscriptions.
    /// - `groupId`: If platform is Google, please pass google subscription product id. if platform is Apple, please pass apple subscription group id
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platform`: Filter by third-party IAP platform.
    /// - `productId`: If platform is Google, please pass google subscription plan id. if platform is Apple, please pass apple subscription product id
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions
    [[nodiscard]] auto list_stransactions(
        IapSubscriptionsListStransactionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionTransactionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionTransactionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.group_id.has_value())
                builder = builder.with_query_param("groupId", req.group_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            if (req.product_id.has_value())
                builder = builder.with_query_param("productId", req.product_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionTransactionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_transaction — Retrieves details of a user subscription transaction
    ///
    /// Returns the details of a third-party subscription transaction for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Subscription transaction identifier.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}
    [[nodiscard]] auto get_transaction(
        IapSubscriptionsGetTransactionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionTransactionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionTransactionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionTransactionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_transaction_history — Retrieves subscription transaction update history
    ///
    /// Retrieves the update history for a user subscription transaction. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP[READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Subscription transaction identifier.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/histories
    [[nodiscard]] auto get_transaction_history(
        IapSubscriptionsGetTransactionHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionTransactionHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionTransactionHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/histories");
            builder = builder.with_path_param("id", req.id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionTransactionHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_transaction — Syncs a subscription transaction
    ///
    /// Sync Subscription Status
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Subscription transaction identifier.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/sync
    [[nodiscard]] auto sync_transaction(
        IapSubscriptionsSyncTransactionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartySubscriptionTransactionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartySubscriptionTransactionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/transactions/{id}/sync");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartySubscriptionTransactionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves user subscription details
    ///
    /// Retrieves details for a user subscription.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `id`: Subscription identifier.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}
    [[nodiscard]] auto get(
        IapSubscriptionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartyUserSubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartyUserSubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartyUserSubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync — Syncs subscription status for a user
    ///
    /// Sync Subscription Status
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `id`: Subscription identifier.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}/sync
    [[nodiscard]] auto sync(
        IapSubscriptionsSyncRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ThirdPartyUserSubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ThirdPartyUserSubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/subscriptions/{id}/sync");
            builder = builder.with_path_param("id", req.id);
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
                return nlohmann::json::parse(resp.body).get<models::ThirdPartyUserSubscriptionInfo>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_SUBSCRIPTIONS_RESOURCE_H_