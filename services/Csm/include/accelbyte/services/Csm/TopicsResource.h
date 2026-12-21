// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_TOPICS_RESOURCE_H_
#define ACCELBYTE_CSM_TOPICS_RESOURCE_H_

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

// TopicsSubscribeRequest — Subscribes the app to the specified async messaging topics
// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/subscriptions
struct TopicsSubscribeRequest {
    // Required fields
    std::string app;
    models::ApimodelCreateSubscriptionRequest body;

    explicit TopicsSubscribeRequest(std::string const& app, models::ApimodelCreateSubscriptionRequest const& body)
        : app(app), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsUnsubscribeRequest — Unsubscribes the app from an async messaging topic
// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/{topicName}/subscriptions
struct TopicsUnsubscribeRequest {
    // Required fields
    std::string app;
    std::string topic_name;

    explicit TopicsUnsubscribeRequest(std::string const& app, std::string const& topic_name)
        : app(app), topic_name(topic_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsListRequest — Lists async messaging topics
// GET /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics
struct TopicsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> fuzzy_topic_name;
    std::optional<std::string> is_subscribed_by_app_name;
    std::optional<std::string> is_unsubscribed_by_app_name;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// TopicsCreateRequest — Creates an async messaging topic
// POST /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics
struct TopicsCreateRequest {
    // Required fields
    models::ApimodelCreateTopicRequest body;

    explicit TopicsCreateRequest(models::ApimodelCreateTopicRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsDeleteRequest — Deletes an async messaging topic
// DELETE /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics/{topicName}
struct TopicsDeleteRequest {
    // Required fields
    std::string topic_name;

    explicit TopicsDeleteRequest(std::string const& topic_name)
        : topic_name(topic_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TopicsResource handles admin-scoped topics operations.
class TopicsResource {
public:
    explicit TopicsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TopicsResource(TopicsResource const&) = delete;
    TopicsResource(TopicsResource&&) = default;
    auto operator=(TopicsResource const&) -> TopicsResource& = delete;
    auto operator=(TopicsResource&&) -> TopicsResource& = default;
    ~TopicsResource() = default;

    /// subscribe — Subscribes the app to the specified async messaging topics
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:ASYNCMESSAGING:SUBSCRIPTIONS [CREATE]`
    ///
    /// Subscribe App queue to given Topic name list inside a game namespace.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/subscriptions
    [[nodiscard]] auto subscribe(
        TopicsSubscribeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelCreateSubscriptionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelCreateSubscriptionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/subscriptions");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelCreateSubscriptionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unsubscribe — Unsubscribes the app from an async messaging topic
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:ASYNCMESSAGING:SUBSCRIPTIONS [DELETE]`
    ///
    /// Unsubscribe App queue from a topic by Topic Name.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `topicName`: Name of the topic to unsubscribe from.
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/{topicName}/subscriptions
    [[nodiscard]] auto unsubscribe(
        TopicsUnsubscribeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelTopicSubscription, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelTopicSubscription, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/apps/{app}/asyncmessaging/topics/{topicName}/subscriptions");
            builder = builder.with_path_param("app", req.app);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelTopicSubscription>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists async messaging topics
    ///
    /// Lists all async messaging topics in the game namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:ASYNCMESSAGING:TOPICS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `fuzzyTopicName`: Fuzzy search for topic name
    /// - `isSubscribedByAppName`: Filter to get only topics subscribed by given app name
    /// - `isUnsubscribedByAppName`: Filter to get only topics unsubscribed by given app name
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics
    [[nodiscard]] auto list(
        TopicsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListTopicsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListTopicsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.fuzzy_topic_name.has_value())
                builder = builder.with_query_param("fuzzyTopicName", req.fuzzy_topic_name.value());
            if (req.is_subscribed_by_app_name.has_value())
                builder = builder.with_query_param("isSubscribedByAppName", req.is_subscribed_by_app_name.value());
            if (req.is_unsubscribed_by_app_name.has_value())
                builder = builder.with_query_param("isUnsubscribedByAppName", req.is_unsubscribed_by_app_name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelListTopicsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an async messaging topic
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:ASYNCMESSAGING:TOPICS [CREATE]`
    ///
    /// Create New Async Messaging Topic, the topic name is unique inside a game namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics
    [[nodiscard]] auto create(
        TopicsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an async messaging topic
    ///
    /// Required permission : `ADMIN:NAMESPACE:{namespace}:EXTEND:ASYNCMESSAGING:TOPICS [DELETE]`
    ///
    /// Delete Async Messaging Topic inside a game namespace given its topic name.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `topicName`: Name of the topic to delete.
    ///
    /// DELETE /csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics/{topicName}
    [[nodiscard]] auto delete_(
        TopicsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelTopicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelTopicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v2/admin/namespaces/{namespace}/asyncmessaging/topics/{topicName}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelTopicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_TOPICS_RESOURCE_H_