// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_SUBSCRIPTIONS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_SUBSCRIPTIONS_RESOURCE_H_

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

// SubscriptionsListRequest — Lists a user's subscriptions
// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions
struct SubscriptionsListRequest {
    // Required fields
    std::string user_id;

    explicit SubscriptionsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> charge_status;
    std::optional<std::string> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sku;
    std::optional<std::string> status;
    std::optional<std::string> subscribed_by;
};

// SubscriptionsCreateRequest — Creates a subscription for a user
// POST /platform/public/namespaces/{namespace}/users/{userId}/subscriptions
struct SubscriptionsCreateRequest {
    // Required fields
    std::string user_id;
    models::SubscribeRequest body;

    explicit SubscriptionsCreateRequest(std::string const& user_id, models::SubscribeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsCheckSubscribableItemRequest — Checks whether a user can subscribe to an item
// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId
struct SubscriptionsCheckSubscribableItemRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit SubscriptionsCheckSubscribableItemRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsGetRequest — Retrieves a user subscription by ID
// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
struct SubscriptionsGetRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsGetRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsUpdateBillingAccountRequest — Requests a billing account change for a subscription
// PUT /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/billingAccount
struct SubscriptionsUpdateBillingAccountRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsUpdateBillingAccountRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsCancelRequest — Cancels a subscription
// PUT /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel
struct SubscriptionsCancelRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;
    models::CancelRequest body;

    explicit SubscriptionsCancelRequest(std::string const& subscription_id, std::string const& user_id, models::CancelRequest const& body)
        : subscription_id(subscription_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsGetBillingHistoryRequest — Retrieves billing history for a subscription
// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history
struct SubscriptionsGetBillingHistoryRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsGetBillingHistoryRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> exclude_free;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// SubscriptionsResource handles public-scoped subscriptions operations.
class SubscriptionsResource {
public:
    explicit SubscriptionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SubscriptionsResource(SubscriptionsResource const&) = delete;
    SubscriptionsResource(SubscriptionsResource&&) = default;
    auto operator=(SubscriptionsResource const&) -> SubscriptionsResource& = delete;
    auto operator=(SubscriptionsResource&&) -> SubscriptionsResource& = default;
    ~SubscriptionsResource() = default;

    /// list — Lists a user's subscriptions
    ///
    /// Query user subscriptions. Other detail info: Returns: paginated subscription
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `chargeStatus`: Charge status to filter subscriptions by.
    /// - `itemId`: Item ID to filter subscriptions by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sku`: Item SKU to filter subscriptions by.
    /// - `status`: Subscription status to filter by.
    /// - `subscribedBy`: Indicates who initiated the subscription (USER or PLATFORM).
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions
    [[nodiscard]] auto list(
        SubscriptionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.charge_status.has_value())
                builder = builder.with_query_param("chargeStatus", req.charge_status.value());
            if (req.item_id.has_value())
                builder = builder.with_query_param("itemId", req.item_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sku.has_value())
                builder = builder.with_query_param("sku", req.sku.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.subscribed_by.has_value())
                builder = builder.with_query_param("subscribedBy", req.subscribed_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a subscription for a user
    ///
    /// Creates a subscription for a user. Supports both real and virtual payment. Use the checkout link returned in the response to complete the payment flow.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/public/namespaces/{namespace}/users/{userId}/subscriptions
    [[nodiscard]] auto create(
        SubscriptionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// check_subscribable_item — Checks whether a user can subscribe to an item
    ///
    /// Check user subscription subscribable by itemId, ACTIVE USER subscription can't do subscribe again. Other detail info: Returns: subscribable info
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `itemId`: Item ID to check subscription eligibility for.
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId
    [[nodiscard]] auto check_subscribable_item(
        SubscriptionsCheckSubscribableItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Subscribable, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Subscribable, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::Subscribable>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user subscription by ID
    ///
    /// Get user subscription. Other detail info: Returns: subscription
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription ID.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
    [[nodiscard]] auto get(
        SubscriptionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_billing_account — Requests a billing account change for a subscription
    ///
    /// Initiates a billing account change for a subscription and returns a payment station URL. The change takes effect when the system receives the first successful payment notification. Only active subscriptions support this operation.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription ID.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/billingAccount
    [[nodiscard]] auto update_billing_account(
        SubscriptionsUpdateBillingAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/billingAccount");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel — Cancels a subscription
    ///
    /// Cancels a subscription. Only ACTIVE subscriptions support cancellation. For billing safety, cancel at least one day before the current period ends. Set immediateCancel to true to cancel immediately without waiting for the period to end.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription ID.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel
    [[nodiscard]] auto cancel(
        SubscriptionsCancelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_billing_history — Retrieves billing history for a subscription
    ///
    /// Get user subscription billing histories. Other detail info: Returns: paginated subscription history
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription ID.
    /// - `userId`: AccelByte user ID
    /// - `excludeFree`: Whether to exclude free billing records from the history.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history
    [[nodiscard]] auto get_billing_history(
        SubscriptionsGetBillingHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BillingHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BillingHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.exclude_free.has_value())
                builder = builder.with_query_param("excludeFree", req.exclude_free.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::BillingHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// SubscriptionsListAllRequest — Queries subscriptions
// GET /platform/admin/namespaces/{namespace}/subscriptions
struct SubscriptionsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> charge_status;
    std::optional<std::string> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sku;
    std::optional<std::string> status;
    std::optional<std::string> subscribed_by;
    std::optional<std::string> user_id;
};

// SubscriptionsChargeRecurringRequest — Triggers a recurring charge for a subscription
// PUT /platform/admin/namespaces/{namespace}/subscriptions/{subscriptionId}/recurring
struct SubscriptionsChargeRecurringRequest {
    // Required fields
    std::string subscription_id;

    explicit SubscriptionsChargeRecurringRequest(std::string const& subscription_id)
        : subscription_id(subscription_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsListRequest — Queries subscriptions for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions
struct SubscriptionsListRequest {
    // Required fields
    std::string user_id;

    explicit SubscriptionsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> charge_status;
    std::optional<std::string> item_id;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sku;
    std::optional<std::string> status;
    std::optional<std::string> subscribed_by;
};

// SubscriptionsListActivitiesRequest — Retrieves subscription activity for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/activities
struct SubscriptionsListActivitiesRequest {
    // Required fields
    std::string user_id;

    explicit SubscriptionsListActivitiesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> exclude_system;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> subscription_id;
};

// SubscriptionsCreateRequest — Subscribes a user for free via a platform
// POST /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/platformSubscribe
struct SubscriptionsCreateRequest {
    // Required fields
    std::string user_id;
    models::PlatformSubscribeRequest body;

    explicit SubscriptionsCreateRequest(std::string const& user_id, models::PlatformSubscribeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsCheckSubscribableItemRequest — Checks if a user can subscribe to an item
// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId
struct SubscriptionsCheckSubscribableItemRequest {
    // Required fields
    std::string user_id;
    std::string item_id;

    explicit SubscriptionsCheckSubscribableItemRequest(std::string const& user_id, std::string const& item_id)
        : user_id(user_id), item_id(item_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsGetRequest — Retrieves a user subscription
// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
struct SubscriptionsGetRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsGetRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsDeleteRequest — Deletes a user subscription
// DELETE /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
struct SubscriptionsDeleteRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsDeleteRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsCancelRequest — Cancels a user subscription
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel
struct SubscriptionsCancelRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;
    models::CancelRequest body;

    explicit SubscriptionsCancelRequest(std::string const& subscription_id, std::string const& user_id, models::CancelRequest const& body)
        : subscription_id(subscription_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force;
};

// SubscriptionsGrantDaysRequest — Grants additional days to a subscription
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/grant
struct SubscriptionsGrantDaysRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;
    models::GrantSubscriptionDaysRequest body;

    explicit SubscriptionsGrantDaysRequest(std::string const& subscription_id, std::string const& user_id, models::GrantSubscriptionDaysRequest const& body)
        : subscription_id(subscription_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsGetBillingHistoryRequest — Retrieves subscription billing history for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history
struct SubscriptionsGetBillingHistoryRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;

    explicit SubscriptionsGetBillingHistoryRequest(std::string const& subscription_id, std::string const& user_id)
        : subscription_id(subscription_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> exclude_free;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// SubscriptionsProcessNotificationRequest — Processes a subscription payment notification webhook
// POST /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/notifications
struct SubscriptionsProcessNotificationRequest {
    // Required fields
    std::string subscription_id;
    std::string user_id;
    models::TradeNotification body;

    explicit SubscriptionsProcessNotificationRequest(std::string const& subscription_id, std::string const& user_id, models::TradeNotification const& body)
        : subscription_id(subscription_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsResource handles admin-scoped subscriptions operations.
class SubscriptionsResource {
public:
    explicit SubscriptionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    SubscriptionsResource(SubscriptionsResource const&) = delete;
    SubscriptionsResource(SubscriptionsResource&&) = default;
    auto operator=(SubscriptionsResource const&) -> SubscriptionsResource& = delete;
    auto operator=(SubscriptionsResource&&) -> SubscriptionsResource& = default;
    ~SubscriptionsResource() = default;

    /// list_all — Queries subscriptions
    ///
    /// Query subscriptions. Other detail info: Returns: paginated subscriptions
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `chargeStatus`: Subscription charge status filter.
    /// - `itemId`: Item identifier filter.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sku`: Item SKU filter.
    /// - `status`: Subscription status filter.
    /// - `subscribedBy`: Filter by who initiated the subscription.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/subscriptions
    [[nodiscard]] auto list_all(
        SubscriptionsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/subscriptions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.charge_status.has_value())
                builder = builder.with_query_param("chargeStatus", req.charge_status.value());
            if (req.item_id.has_value())
                builder = builder.with_query_param("itemId", req.item_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sku.has_value())
                builder = builder.with_query_param("sku", req.sku.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.subscribed_by.has_value())
                builder = builder.with_query_param("subscribedBy", req.subscribed_by.value());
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// charge_recurring — Triggers a recurring charge for a subscription
    ///
    /// [TEST FACILITY ONLY] Forbidden in live environment. Recurring charge subscription, it will trigger recurring charge if the USER subscription status is ACTIVE, nextBillingDate is before now and no fail recurring charge within X(default 12) hours. Other detail info: Returns: recurring charge result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to charge.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/subscriptions/{subscriptionId}/recurring
    [[nodiscard]] auto charge_recurring(
        SubscriptionsChargeRecurringRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RecurringChargeResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RecurringChargeResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/subscriptions/{subscriptionId}/recurring");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::RecurringChargeResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries subscriptions for a user
    ///
    /// Query user subscriptions. Other detail info: Returns: paginated subscription
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `chargeStatus`: Filter by subscription charge status.
    /// - `itemId`: Filter by item identifier.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sku`: Filter by SKU.
    /// - `status`: Filter by subscription status.
    /// - `subscribedBy`: Filters results by the subscription initiation method.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions
    [[nodiscard]] auto list(
        SubscriptionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.charge_status.has_value())
                builder = builder.with_query_param("chargeStatus", req.charge_status.value());
            if (req.item_id.has_value())
                builder = builder.with_query_param("itemId", req.item_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sku.has_value())
                builder = builder.with_query_param("sku", req.sku.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.subscribed_by.has_value())
                builder = builder.with_query_param("subscribedBy", req.subscribed_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SubscriptionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_activities — Retrieves subscription activity for a user
    ///
    /// Get user subscription activity. Other detail info: Returns: paginated subscription activity
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `excludeSystem`: Exclude system-generated activities from results.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `subscriptionId`: Filter by subscription identifier.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/activities
    [[nodiscard]] auto list_activities(
        SubscriptionsListActivitiesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionActivityPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionActivityPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/activities");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.exclude_system.has_value())
                builder = builder.with_query_param("excludeSystem", req.exclude_system.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.subscription_id.has_value())
                builder = builder.with_query_param("subscriptionId", req.subscription_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SubscriptionActivityPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Subscribes a user for free via a platform
    ///
    /// Free subscribe by platform, can used by other justice service to redeem/reward the subscription. Other detail info: Returns: result subscription
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/platformSubscribe
    [[nodiscard]] auto create(
        SubscriptionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/platformSubscribe");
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_subscribable_item — Checks if a user can subscribe to an item
    ///
    /// Check user subscription subscribable by itemId, ACTIVE USER subscription can't do subscribe again. Other detail info: Returns: subscribable info
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `itemId`: Item identifier to check subscribability for.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId
    [[nodiscard]] auto check_subscribable_item(
        SubscriptionsCheckSubscribableItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::Subscribable, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::Subscribable, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/subscribable/byItemId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::Subscribable>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user subscription
    ///
    /// Get user subscription. Other detail info: Returns: subscription
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to retrieve.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
    [[nodiscard]] auto get(
        SubscriptionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a user subscription
    ///
    /// &lt;b&gt;[TEST FACILITY ONLY] Forbidden in live environment. &lt;/b&gt; Delete user subscription.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}
    [[nodiscard]] auto delete_(
        SubscriptionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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

    /// cancel — Cancels a user subscription
    ///
    /// Cancels an active subscription. Cancel at least one day before the billing period ends to avoid charges. When immediate is true, the subscription ends immediately; otherwise it continues until the end of the billing cycle. When force is true, the service ignores recurring charging errors.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to cancel.
    /// - `userId`: AccelByte user ID
    /// - `force`: If true, ignores errors during recurring charging.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel
    [[nodiscard]] auto cancel(
        SubscriptionsCancelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/cancel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// grant_days — Grants additional days to a subscription
    ///
    /// Grant days to a subscription, if grantDays is positive, it will add free days and push the next billing date by the amount of day. if the grantDays is negative or zero, it only apply to active/cancelled subscription, remove days will decrease current period end, and move the next billing date closer. Other detail info: Returns: updated subscription
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to grant days to.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/grant
    [[nodiscard]] auto grant_days(
        SubscriptionsGrantDaysRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SubscriptionInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/grant");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
                return nlohmann::json::parse(resp.body).get<models::SubscriptionInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_billing_history — Retrieves subscription billing history for a user
    ///
    /// Get user subscription billing histories. Other detail info: Returns: paginated subscription billing history
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier to retrieve billing history for.
    /// - `userId`: AccelByte user ID
    /// - `excludeFree`: Exclude free billing records from results.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history
    [[nodiscard]] auto get_billing_history(
        SubscriptionsGetBillingHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::BillingHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::BillingHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.exclude_free.has_value())
                builder = builder.with_query_param("excludeFree", req.exclude_free.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::BillingHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// process_notification — Processes a subscription payment notification webhook
    ///
    /// [SERVICE COMMUNICATION ONLY] Receives subscription payment notification webhooks from the justice payment service. Intended for internal service communication only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:SUBSCRIPTION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `subscriptionId`: Subscription identifier associated with the notification.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/notifications
    [[nodiscard]] auto process_notification(
        SubscriptionsProcessNotificationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/subscriptions/{subscriptionId}/notifications");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("subscriptionId", req.subscription_id);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_SUBSCRIPTIONS_RESOURCE_H_