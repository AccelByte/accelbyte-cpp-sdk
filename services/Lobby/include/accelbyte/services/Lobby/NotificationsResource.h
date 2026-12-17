// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_NOTIFICATIONS_RESOURCE_H_
#define ACCELBYTE_LOBBY_NOTIFICATIONS_RESOURCE_H_

#include "models/LobbyModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::lobby {

// NotificationsListMyRequest — Lists notifications for the current user
// GET /notification/namespaces/{namespace}/me
struct NotificationsListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> end_time;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<int64_t> start_time;
};

// NotificationsListMyOfflineRequest — Lists offline notifications for the current user
// GET /notification/namespaces/{namespace}/notification/offline/me
struct NotificationsListMyOfflineRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsListTopicsRequest — Lists notification topics in the namespace
// GET /notification/namespaces/{namespace}/topics
struct NotificationsListTopicsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// NotificationsCreateTopicRequest — Creates a new notification topic
// POST /notification/namespaces/{namespace}/topics
struct NotificationsCreateTopicRequest {
    // Required fields
    models::ModelCreateTopicRequest body;

    explicit NotificationsCreateTopicRequest(models::ModelCreateTopicRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsGetTopicRequest — Retrieves information about a notification topic
// GET /notification/namespaces/{namespace}/topics/{topic}
struct NotificationsGetTopicRequest {
    // Required fields
    std::string topic;

    explicit NotificationsGetTopicRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsUpdateTopicRequest — Updates information for a notification topic
// PUT /notification/namespaces/{namespace}/topics/{topic}
struct NotificationsUpdateTopicRequest {
    // Required fields
    std::string topic;
    models::ModelUpdateTopicRequest body;

    explicit NotificationsUpdateTopicRequest(std::string const& topic, models::ModelUpdateTopicRequest const& body)
        : topic(topic), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsDeleteTopicRequest — Deletes a notification topic
// DELETE /notification/namespaces/{namespace}/topics/{topic}
struct NotificationsDeleteTopicRequest {
    // Required fields
    std::string topic;

    explicit NotificationsDeleteTopicRequest(std::string const& topic)
        : topic(topic) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendRequest — Sends a freeform notification to a user
// POST /notification/namespaces/{namespace}/users/{userId}/freeform
struct NotificationsSendRequest {
    // Required fields
    std::string user_id;
    models::ModelFreeFormNotificationRequest body;

    explicit NotificationsSendRequest(std::string const& user_id, models::ModelFreeFormNotificationRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendTemplatedRequest — Sends a templated notification to a user
// POST /notification/namespaces/{namespace}/users/{userId}/templated
struct NotificationsSendTemplatedRequest {
    // Required fields
    std::string user_id;
    models::ModelNotificationWithTemplateRequest body;

    explicit NotificationsSendTemplatedRequest(std::string const& user_id, models::ModelNotificationWithTemplateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsResource handles public-scoped notifications operations.
class NotificationsResource {
public:
    explicit NotificationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NotificationsResource(NotificationsResource const&) = delete;
    NotificationsResource(NotificationsResource&&) = default;
    auto operator=(NotificationsResource const&) -> NotificationsResource& = delete;
    auto operator=(NotificationsResource&&) -> NotificationsResource& = default;
    ~NotificationsResource() = default;

    /// list_my — Lists notifications for the current user
    ///
    /// Lists notifications in the current user's namespace. Use the `startTime` and `endTime` query parameters to filter by time range; both accept the `sequenceID` value (epoch timestamp) from a previous notification result. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endTime`: Filter data until a certain end time (sequenceID) value in the notification
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startTime`: Filter data starting from a certain start time (sequenceID) value in the notification
    ///
    /// GET /notification/namespaces/{namespace}/me
    [[nodiscard]] auto list_my(
        NotificationsListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelNotificationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelNotificationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/me");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", std::to_string(req.end_time.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", std::to_string(req.start_time.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelNotificationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_offline — Lists offline notifications for the current user
    ///
    /// Get list of user's offline notifications in a namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /notification/namespaces/{namespace}/notification/offline/me
    [[nodiscard]] auto list_my_offline(
        NotificationsListMyOfflineRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelNotificationsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelNotificationsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/notification/offline/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelNotificationsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_topics — Lists notification topics in the namespace
    ///
    /// Get topic by namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /notification/namespaces/{namespace}/topics
    [[nodiscard]] auto list_topics(
        NotificationsListTopicsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelTopicByNamespacesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelTopicByNamespacesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/topics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelTopicByNamespacesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_topic — Creates a new notification topic
    ///
    /// Creates a new notification topic. Topic names must consist of uppercase letters and underscores only (e.g., `TOPIC_TEST`). Creating a duplicate topic name is not allowed.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /notification/namespaces/{namespace}/topics
    [[nodiscard]] auto create_topic(
        NotificationsCreateTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/topics");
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

    /// get_topic — Retrieves information about a notification topic
    ///
    /// Get topic information by topic name.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic name
    ///
    /// GET /notification/namespaces/{namespace}/topics/{topic}
    [[nodiscard]] auto get_topic(
        NotificationsGetTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelNotificationTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelNotificationTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/topics/{topic}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelNotificationTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_topic — Updates information for a notification topic
    ///
    /// Updates information for the specified notification topic. Topic names must consist of uppercase letters and underscores only.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic name
    ///
    /// PUT /notification/namespaces/{namespace}/topics/{topic}
    [[nodiscard]] auto update_topic(
        NotificationsUpdateTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/topics/{topic}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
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

    /// delete_topic — Deletes a notification topic
    ///
    /// Deletes the specified notification topic. Topic names must consist of uppercase letters and underscores only.
    ///
    /// Required permission: NAMESPACE:{namespace}:TOPIC [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topic`: Topic name
    ///
    /// DELETE /notification/namespaces/{namespace}/topics/{topic}
    [[nodiscard]] auto delete_topic(
        NotificationsDeleteTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/topics/{topic}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topic", req.topic);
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

    /// send — Sends a freeform notification to a user
    ///
    /// Sends notification to a user.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /notification/namespaces/{namespace}/users/{userId}/freeform
    [[nodiscard]] auto send(
        NotificationsSendRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/users/{userId}/freeform");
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

    /// send_templated — Sends a templated notification to a user
    ///
    /// Sends a notification to a user using a predefined template. Specify the template slug and language in the request. Use the context map to provide values for each template variable. Publish the template before use.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /notification/namespaces/{namespace}/users/{userId}/templated
    [[nodiscard]] auto send_templated(
        NotificationsSendTemplatedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/users/{userId}/templated");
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// NotificationsBulkSendRequest — Sends a freeform notification to a list of users
// POST /lobby/v1/admin/notification/namespaces/{namespace}/bulkUsers/freeform/notify
struct NotificationsBulkSendRequest {
    // Required fields
    models::ModelBulkUsersFreeFormNotificationRequest body;

    explicit NotificationsBulkSendRequest(models::ModelBulkUsersFreeFormNotificationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendActiveRequest — Sends a freeform notification to all connected users
// POST /lobby/v1/admin/notification/namespaces/{namespace}/freeform/notify
struct NotificationsSendActiveRequest {
    // Required fields
    models::ModelFreeFormNotificationRequestV1 body;

    explicit NotificationsSendActiveRequest(models::ModelFreeFormNotificationRequestV1 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsListTemplatesRequest — Lists all notification templates in the namespace
// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates
struct NotificationsListTemplatesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsCreateTemplateRequest — Creates a new notification template
// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates
struct NotificationsCreateTemplateRequest {
    // Required fields
    models::ModelCreateTemplateRequest body;

    explicit NotificationsCreateTemplateRequest(models::ModelCreateTemplateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendActiveTemplatedRequest — Sends a templated notification to all connected users
// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates/notify
struct NotificationsSendActiveTemplatedRequest {
    // Required fields
    models::ModelNotificationWithTemplateRequestV1 body;

    explicit NotificationsSendActiveTemplatedRequest(models::ModelNotificationWithTemplateRequestV1 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsListTemplateLocalizationsRequest — Lists all localisations for a notification template
// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}
struct NotificationsListTemplateLocalizationsRequest {
    // Required fields
    std::string template_slug;

    explicit NotificationsListTemplateLocalizationsRequest(std::string const& template_slug)
        : template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// NotificationsDeleteTemplateRequest — Deletes a notification template and all its localisations
// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}
struct NotificationsDeleteTemplateRequest {
    // Required fields
    std::string template_slug;

    explicit NotificationsDeleteTemplateRequest(std::string const& template_slug)
        : template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsGetTemplateLocalizationRequest — Retrieves a notification template localisation
// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
struct NotificationsGetTemplateLocalizationRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;

    explicit NotificationsGetTemplateLocalizationRequest(std::string const& template_language, std::string const& template_slug)
        : template_language(template_language), template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsUpdateTemplateLocalizationRequest — Updates a notification template localisation
// PUT /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
struct NotificationsUpdateTemplateLocalizationRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;
    models::ModelUpdateTemplateRequest body;

    explicit NotificationsUpdateTemplateLocalizationRequest(std::string const& template_language, std::string const& template_slug, models::ModelUpdateTemplateRequest const& body)
        : template_language(template_language), template_slug(template_slug), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsDeleteTemplateLocalizationRequest — Deletes a notification template localisation
// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
struct NotificationsDeleteTemplateLocalizationRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;

    explicit NotificationsDeleteTemplateLocalizationRequest(std::string const& template_language, std::string const& template_slug)
        : template_language(template_language), template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsPublishTemplateLocalizationRequest — Publishes a notification template localisation draft
// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish
struct NotificationsPublishTemplateLocalizationRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;

    explicit NotificationsPublishTemplateLocalizationRequest(std::string const& template_language, std::string const& template_slug)
        : template_language(template_language), template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsListTopicsRequest — Lists notification topics in the namespace
// GET /lobby/v1/admin/notification/namespaces/{namespace}/topics
struct NotificationsListTopicsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// NotificationsCreateTopicRequest — Creates a new notification topic
// POST /lobby/v1/admin/notification/namespaces/{namespace}/topics
struct NotificationsCreateTopicRequest {
    // Required fields
    models::ModelCreateTopicRequestV1 body;

    explicit NotificationsCreateTopicRequest(models::ModelCreateTopicRequestV1 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsGetTopicRequest — Retrieves information about a notification topic
// GET /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
struct NotificationsGetTopicRequest {
    // Required fields
    std::string topic_name;

    explicit NotificationsGetTopicRequest(std::string const& topic_name)
        : topic_name(topic_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsUpdateTopicRequest — Updates information for a notification topic
// PUT /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
struct NotificationsUpdateTopicRequest {
    // Required fields
    std::string topic_name;
    models::ModelUpdateTopicRequest body;

    explicit NotificationsUpdateTopicRequest(std::string const& topic_name, models::ModelUpdateTopicRequest const& body)
        : topic_name(topic_name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsDeleteTopicRequest — Deletes a notification topic
// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
struct NotificationsDeleteTopicRequest {
    // Required fields
    std::string topic_name;

    explicit NotificationsDeleteTopicRequest(std::string const& topic_name)
        : topic_name(topic_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendRequest — Sends a freeform notification to a specific user
// POST /lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/freeform/notify
struct NotificationsSendRequest {
    // Required fields
    std::string user_id;
    models::ModelFreeFormNotificationRequestV1 body;

    explicit NotificationsSendRequest(std::string const& user_id, models::ModelFreeFormNotificationRequestV1 const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendTemplatedRequest — Sends a templated notification to a specific user
// POST /lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/templates/notify
struct NotificationsSendTemplatedRequest {
    // Required fields
    std::string user_id;
    models::ModelNotificationWithTemplateRequestV1 body;

    explicit NotificationsSendTemplatedRequest(std::string const& user_id, models::ModelNotificationWithTemplateRequestV1 const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendConnectedRequest — Sends a freeform notification to a user
// POST /notification/namespaces/{namespace}/freeform
struct NotificationsSendConnectedRequest {
    // Required fields
    models::ModelFreeFormNotificationRequest body;

    explicit NotificationsSendConnectedRequest(models::ModelFreeFormNotificationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsSendConnectedTemplatedRequest — Sends a templated notification to a user
// POST /notification/namespaces/{namespace}/templated
struct NotificationsSendConnectedTemplatedRequest {
    // Required fields
    models::ModelNotificationWithTemplateRequest body;

    explicit NotificationsSendConnectedTemplatedRequest(models::ModelNotificationWithTemplateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsUpdateLocalizedTemplateRequest — Updates a notification template draft
// PUT /notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
struct NotificationsUpdateLocalizedTemplateRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;
    models::ModelUpdateTemplateRequest body;

    explicit NotificationsUpdateLocalizedTemplateRequest(std::string const& template_language, std::string const& template_slug, models::ModelUpdateTemplateRequest const& body)
        : template_language(template_language), template_slug(template_slug), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsPublishTemplateRequest — Publishes a notification template draft
// POST /notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish
struct NotificationsPublishTemplateRequest {
    // Required fields
    std::string template_language;
    std::string template_slug;

    explicit NotificationsPublishTemplateRequest(std::string const& template_language, std::string const& template_slug)
        : template_language(template_language), template_slug(template_slug) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NotificationsResource handles admin-scoped notifications operations.
class NotificationsResource {
public:
    explicit NotificationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NotificationsResource(NotificationsResource const&) = delete;
    NotificationsResource(NotificationsResource&&) = default;
    auto operator=(NotificationsResource const&) -> NotificationsResource& = delete;
    auto operator=(NotificationsResource&&) -> NotificationsResource& = default;
    ~NotificationsResource() = default;

    /// bulk_send — Sends a freeform notification to a list of users
    ///
    /// Sends a freeform notification to a list of users in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/bulkUsers/freeform/notify
    [[nodiscard]] auto bulk_send(
        NotificationsBulkSendRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/bulkUsers/freeform/notify");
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

    /// send_active — Sends a freeform notification to all connected users
    ///
    /// Sends a freeform notification to all currently connected users in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/freeform/notify
    [[nodiscard]] auto send_active(
        NotificationsSendActiveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/freeform/notify");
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

    /// list_templates — Lists all notification templates in the namespace
    ///
    /// Lists all notification templates in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates
    [[nodiscard]] auto list_templates(
        NotificationsListTemplatesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelNotificationTemplateResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelNotificationTemplateResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelNotificationTemplateResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_template — Creates a new notification template
    ///
    /// Creates a new notification template. Use `{{key}}` placeholders in the template body for values to substitute when sending. A slug and language uniquely identify each template; creating a duplicate slug/language combination is not allowed.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates
    [[nodiscard]] auto create_template(
        NotificationsCreateTemplateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates");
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

    /// send_active_templated — Sends a templated notification to all connected users
    ///
    /// Sends a notification to all connected users using a predefined template. Specify the template slug and language in the request. Use the context map to provide values for each template variable defined in the template. Publish the template before use.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates/notify
    [[nodiscard]] auto send_active_templated(
        NotificationsSendActiveTemplatedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/notify");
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

    /// list_template_localizations — Lists all localisations for a notification template
    ///
    /// Lists all language localisations for the specified notification template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateSlug`: Identifier of the notification template to retrieve localisations for.
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}
    [[nodiscard]] auto list_template_localizations(
        NotificationsListTemplateLocalizationsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetAllNotificationTemplateSlugResp, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetAllNotificationTemplateSlugResp, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateSlug", req.template_slug);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetAllNotificationTemplateSlugResp>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_template — Deletes a notification template and all its localisations
    ///
    /// Deletes the specified notification template and all associated language localisations.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateSlug`: Identifier of the notification template to delete.
    ///
    /// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}
    [[nodiscard]] auto delete_template(
        NotificationsDeleteTemplateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateSlug", req.template_slug);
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

    /// get_template_localization — Retrieves a notification template localisation
    ///
    /// Retrieves the specified language localisation for a notification template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Template language, follows IETF BCP 47 standard
    /// - `templateSlug`: Template slug. Accepts only alphabetical characters and hyphens.
    ///
    /// GET /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
    [[nodiscard]] auto get_template_localization(
        NotificationsGetTemplateLocalizationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLocalization, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLocalization, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelLocalization>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_template_localization — Updates a notification template localisation
    ///
    /// Updates the specified language localisation for a notification template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Template language, follows IETF BCP 47 standard
    /// - `templateSlug`: Template slug. Accepts only alphabetical characters and hyphens.
    ///
    /// PUT /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
    [[nodiscard]] auto update_template_localization(
        NotificationsUpdateTemplateLocalizationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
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

    /// delete_template_localization — Deletes a notification template localisation
    ///
    /// Deletes the specified language localisation from a notification template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Template language, follows IETF BCP 47 standard
    /// - `templateSlug`: Template slug. Accepts only alphabetical characters and hyphens.
    ///
    /// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
    [[nodiscard]] auto delete_template_localization(
        NotificationsDeleteTemplateLocalizationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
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

    /// publish_template_localization — Publishes a notification template localisation draft
    ///
    /// Publishes the notification template localisation draft. An empty draft will fail to publish.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Template language, follows IETF BCP 47 standard
    /// - `templateSlug`: Template slug. Accepts only alphabetical characters and hyphens.
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish
    [[nodiscard]] auto publish_template_localization(
        NotificationsPublishTemplateLocalizationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// list_topics — Lists notification topics in the namespace
    ///
    /// Lists notification topics in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /lobby/v1/admin/notification/namespaces/{namespace}/topics
    [[nodiscard]] auto list_topics(
        NotificationsListTopicsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetAllNotificationTopicsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetAllNotificationTopicsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/topics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetAllNotificationTopicsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_topic — Creates a new notification topic
    ///
    /// Creates a new notification topic. Topic names must consist of uppercase letters and underscores only (e.g., `TOPIC_TEST`). Creating a duplicate topic name is not allowed.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/topics
    [[nodiscard]] auto create_topic(
        NotificationsCreateTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/topics");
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

    /// get_topic — Retrieves information about a notification topic
    ///
    /// Retrieves information about the specified notification topic.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topicName`: Name of the notification topic to retrieve.
    ///
    /// GET /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
    [[nodiscard]] auto get_topic(
        NotificationsGetTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelNotificationTopicResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelNotificationTopicResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topicName", req.topic_name);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelNotificationTopicResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_topic — Updates information for a notification topic
    ///
    /// Updates information for the specified notification topic. Topic names must consist of uppercase letters and underscores only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Name of the notification topic to update.
    /// - `topicName`: Name of the topic to update. Must consist of uppercase letters and underscores only.
    ///
    /// PUT /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
    [[nodiscard]] auto update_topic(
        NotificationsUpdateTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topicName", req.topic_name);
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

    /// delete_topic — Deletes a notification topic
    ///
    /// Deletes the specified notification topic. Topic names must consist of uppercase letters and underscores only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topicName`: Name of the notification topic to delete.
    ///
    /// DELETE /lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}
    [[nodiscard]] auto delete_topic(
        NotificationsDeleteTopicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/topics/{topicName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("topicName", req.topic_name);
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

    /// send — Sends a freeform notification to a specific user
    ///
    /// Sends a freeform notification to the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/freeform/notify
    [[nodiscard]] auto send(
        NotificationsSendRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/freeform/notify");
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

    /// send_templated — Sends a templated notification to a specific user
    ///
    /// Sends a notification to the specified user using a predefined template. Specify the template slug and language in the request. Use the context map to provide values for each template variable. Publish the template before use.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/templates/notify
    [[nodiscard]] auto send_templated(
        NotificationsSendTemplatedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/notification/namespaces/{namespace}/users/{userId}/templates/notify");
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

    /// send_connected — Sends a freeform notification to a user
    ///
    /// Sends notification to all connected users in a namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /notification/namespaces/{namespace}/freeform
    [[nodiscard]] auto send_connected(
        NotificationsSendConnectedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/freeform");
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

    /// send_connected_templated — Sends a templated notification to a user
    ///
    /// Sends a notification to a user using a predefined template. Specify the template slug and language in the request. Use the context map to provide values for each template variable. Publish the template before use.
    ///
    /// Required permission: NAMESPACE:{namespace}:NOTIFICATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /notification/namespaces/{namespace}/templated
    [[nodiscard]] auto send_connected_templated(
        NotificationsSendConnectedTemplatedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/templated");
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

    /// update_localized_template — Updates a notification template draft
    ///
    /// Modifies the draft for the specified notification template localisation.
    ///
    /// Required permission: NAMESPACE:{namespace}:TEMPLATE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Language of the draft to update.
    /// - `templateSlug`: Identifier of the notification template.
    ///
    /// PUT /notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}
    [[nodiscard]] auto update_localized_template(
        NotificationsUpdateLocalizedTemplateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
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

    /// publish_template — Publishes a notification template draft
    ///
    /// Publishes the notification template localisation draft. An empty draft will fail to publish.
    ///
    /// Required permission: NAMESPACE:{namespace}:TEMPLATE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `templateLanguage`: Language of the draft to publish.
    /// - `templateSlug`: Identifier of the notification template.
    ///
    /// POST /notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish
    [[nodiscard]] auto publish_template(
        NotificationsPublishTemplateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/notification/namespaces/{namespace}/templates/{templateSlug}/languages/{templateLanguage}/publish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("templateLanguage", req.template_language);
            builder = builder.with_path_param("templateSlug", req.template_slug);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_NOTIFICATIONS_RESOURCE_H_