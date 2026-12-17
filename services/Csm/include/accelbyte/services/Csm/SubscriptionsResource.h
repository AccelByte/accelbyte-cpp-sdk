// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_SUBSCRIPTIONS_RESOURCE_H_
#define ACCELBYTE_CSM_SUBSCRIPTIONS_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// SubscriptionsListSubscribersRequest — Get list of app notification subscribers (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
struct SubscriptionsListSubscribersRequest {
    // Required fields
    std::string app;
    std::string notification_type;

    explicit SubscriptionsListSubscribersRequest(std::string const& app, std::string const& notification_type)
        : app(app), notification_type(notification_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsUpdateRequest — Bulk update of users subscribed to an app's notifications (v5)
// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
struct SubscriptionsUpdateRequest {
    // Required fields
    std::string app;
    models::ApimodelBulkSubscribeV5Request body;

    explicit SubscriptionsUpdateRequest(std::string const& app, models::ApimodelBulkSubscribeV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsAddRequest — Subscribe user(s) to an app notification (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
struct SubscriptionsAddRequest {
    // Required fields
    std::string app;
    models::ApimodelSubscribeNotificationV5Request body;

    explicit SubscriptionsAddRequest(std::string const& app, models::ApimodelSubscribeNotificationV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsDeleteRequest — Remove a user from the notification subscription by user ID or email address (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
struct SubscriptionsDeleteRequest {
    // Required fields
    std::string app;

    explicit SubscriptionsDeleteRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> email_address;
    std::optional<std::string> user_id;
};

// SubscriptionsGetMyRequest — Get the caller's subscription status for the app (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
struct SubscriptionsGetMyRequest {
    // Required fields
    std::string app;

    explicit SubscriptionsGetMyRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsAddMyRequest — Subscribe the caller to an app notification (v5)
// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
struct SubscriptionsAddMyRequest {
    // Required fields
    std::string app;
    models::ApimodelSelfSubscribeNotificationV5Request body;

    explicit SubscriptionsAddMyRequest(std::string const& app, models::ApimodelSelfSubscribeNotificationV5Request const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// SubscriptionsRemoveMyRequest — Unsubscribe the caller from all notifications for the app (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
struct SubscriptionsRemoveMyRequest {
    // Required fields
    std::string app;

    explicit SubscriptionsRemoveMyRequest(std::string const& app)
        : app(app) {}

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

    /// list_subscribers — Get list of app notification subscribers (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SUBSCRIPTION [READ]&lt;/code&gt;
    ///
    /// Query param &#39;notificationType&#39; accepts: all, app-down, critical-vulnerability.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `notificationType`: Notification Type (all, app-down, critical-vulnerability)
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
    [[nodiscard]] auto list_subscribers(
        SubscriptionsListSubscribersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetNotificationSubscriberListV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetNotificationSubscriberListV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("notificationType", req.notification_type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetNotificationSubscriberListV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Bulk update of users subscribed to an app's notifications (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SUBSCRIPTION [UPDATE]&lt;/code&gt;
    ///
    /// Bulk update — each subscriber&#39;s notificationType map keys the change: true=subscribe, false=unsubscribe.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// PUT /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
    [[nodiscard]] auto update(
        SubscriptionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelBulkSaveNotificationSubscriptionV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelBulkSaveNotificationSubscriptionV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelBulkSaveNotificationSubscriptionV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add — Subscribe user(s) to an app notification (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SUBSCRIPTION [CREATE]&lt;/code&gt;
    ///
    /// Subscribe user(s) to an app notification. Each subscriber must
    /// provide exactly one of userId or emailAddress. Supported
    /// notificationType values: all, app-down, critical-vulnerability.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
    [[nodiscard]] auto add(
        SubscriptionsAddRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelSubscribeNotificationV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelSubscribeNotificationV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelSubscribeNotificationV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Remove a user from the notification subscription by user ID or email address (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SUBSCRIPTION [DELETE]&lt;/code&gt;
    ///
    /// Remove a user from the notification subscription using either user ID
    /// or email address. Only one of them should be provided.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `emailAddress`: Email Address
    /// - `userId`: User ID
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions
    [[nodiscard]] auto delete_(
        SubscriptionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.email_address.has_value())
                builder = builder.with_query_param("emailAddress", req.email_address.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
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

    /// get_my — Get the caller's subscription status for the app (v5)
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SELF:SUBSCRIPTION [READ]
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
    [[nodiscard]] auto get_my(
        SubscriptionsGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetNotificationSubscriberStatusV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetNotificationSubscriberStatusV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetNotificationSubscriberStatusV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// add_my — Subscribe the caller to an app notification (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SELF:SUBSCRIPTION [CREATE]&lt;/code&gt;
    ///
    /// Supported notificationType values: all, app-down, critical-vulnerability.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
    [[nodiscard]] auto add_my(
        SubscriptionsAddMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me");
            builder = builder.with_path_param("app", req.app);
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

    /// remove_my — Unsubscribe the caller from all notifications for the app (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:APP:ALERT:SELF:SUBSCRIPTION [DELETE]&lt;/code&gt;
    ///
    /// Removes all notification-type rows for the caller on this app.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me
    [[nodiscard]] auto remove_my(
        SubscriptionsRemoveMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/subscriptions/me");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_SUBSCRIPTIONS_RESOURCE_H_