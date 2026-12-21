// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CHAT_INBOX_RESOURCE_H_
#define ACCELBYTE_CHAT_INBOX_RESOURCE_H_

#include "models/ChatModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::chat {

namespace admin {

// InboxListCategoriesRequest — Retrieves inbox categories for a namespace
// GET /chat/v1/admin/inbox/namespaces/{namespace}/categories
struct InboxListCategoriesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxCreateCategoryRequest — Adds an inbox category
// POST /chat/v1/admin/inbox/namespaces/{namespace}/categories
struct InboxCreateCategoryRequest {
    // Required fields
    models::ModelsAddInboxCategoryRequest body;

    explicit InboxCreateCategoryRequest(models::ModelsAddInboxCategoryRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxDeleteCategoryRequest — Deletes an inbox category
// DELETE /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}
struct InboxDeleteCategoryRequest {
    // Required fields
    std::string category;

    explicit InboxDeleteCategoryRequest(std::string const& category)
        : category(category) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxUpdateCategoryRequest — Updates an inbox category
// PATCH /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}
struct InboxUpdateCategoryRequest {
    // Required fields
    std::string category;
    models::ModelsUpdateInboxCategoryRequest body;

    explicit InboxUpdateCategoryRequest(std::string const& category, models::ModelsUpdateInboxCategoryRequest const& body)
        : category(category), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxGetCategorySchemaRequest — Retrieves the schema for an inbox category
// GET /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}/schema.json
struct InboxGetCategorySchemaRequest {
    // Required fields
    std::string category;

    explicit InboxGetCategorySchemaRequest(std::string const& category)
        : category(category) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxListKafkaTopicsRequest — Lists Kafka topics for inbox notifications
// GET /chat/v1/admin/inbox/namespaces/{namespace}/list/topic/kafka
struct InboxListKafkaTopicsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxDeleteMessageRequest — Deletes an inbox message
// DELETE /chat/v1/admin/inbox/namespaces/{namespace}/message/{messageId}
struct InboxDeleteMessageRequest {
    // Required fields
    std::string message_id;

    explicit InboxDeleteMessageRequest(std::string const& message_id)
        : message_id(message_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force;
};

// InboxListMessagesRequest — Lists inbox messages for a namespace
// GET /chat/v1/admin/inbox/namespaces/{namespace}/messages
struct InboxListMessagesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<int64_t> end_created_at;
    std::optional<int64_t> limit;
    std::optional<std::vector<std::string>> message_id;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> scope;
    std::optional<int64_t> start_created_at;
    std::optional<std::string> status;
    std::optional<bool> transient;
};

// InboxCreateMessageRequest — Creates an inbox message
// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages
struct InboxCreateMessageRequest {
    // Required fields
    models::ModelsSaveInboxMessageRequest body;

    explicit InboxCreateMessageRequest(models::ModelsSaveInboxMessageRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxUnsendMessageRequest — Retracts an inbox message from specified recipients
// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/unsend
struct InboxUnsendMessageRequest {
    // Required fields
    std::string inbox;
    models::ModelsUnsendInboxMessageRequest body;

    explicit InboxUnsendMessageRequest(std::string const& inbox, models::ModelsUnsendInboxMessageRequest const& body)
        : inbox(inbox), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxListUsersRequest — Lists users who received an inbox message
// GET /chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/users
struct InboxListUsersRequest {
    // Required fields
    std::string inbox;

    explicit InboxListUsersRequest(std::string const& inbox)
        : inbox(inbox) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> status;
    std::optional<std::string> user_id;
};

// InboxUpdateMessageRequest — Updates an inbox message
// PATCH /chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}
struct InboxUpdateMessageRequest {
    // Required fields
    std::string message_id;
    models::ModelsUpdateInboxMessageRequest body;

    explicit InboxUpdateMessageRequest(std::string const& message_id, models::ModelsUpdateInboxMessageRequest const& body)
        : message_id(message_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxSendMessageRequest — Sends an inbox message to its recipients
// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}/send
struct InboxSendMessageRequest {
    // Required fields
    std::string message_id;
    models::ModelsSendInboxMessageRequest body;

    explicit InboxSendMessageRequest(std::string const& message_id, models::ModelsSendInboxMessageRequest const& body)
        : message_id(message_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InboxListStatsRequest — Retrieves inbox statistics for specified messages
// GET /chat/v1/admin/inbox/namespaces/{namespace}/stats
struct InboxListStatsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::vector<std::string>> message_id;
};

// InboxResource handles admin-scoped inbox operations.
class InboxResource {
public:
    explicit InboxResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InboxResource(InboxResource const&) = delete;
    InboxResource(InboxResource&&) = default;
    auto operator=(InboxResource const&) -> InboxResource& = delete;
    auto operator=(InboxResource&&) -> InboxResource& = default;
    ~InboxResource() = default;

    /// list_categories — Retrieves inbox categories for a namespace
    ///
    /// Returns all inbox message categories configured for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/categories
    [[nodiscard]] auto list_categories(
        InboxListCategoriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsGetInboxCategoriesResponseItem>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsGetInboxCategoriesResponseItem>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/categories");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsGetInboxCategoriesResponseItem>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_category — Adds an inbox category
    ///
    /// Add inbox category.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/inbox/namespaces/{namespace}/categories
    [[nodiscard]] auto create_category(
        InboxCreateCategoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsAddInboxCategoryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsAddInboxCategoryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/categories");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsAddInboxCategoryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_category — Deletes an inbox category
    ///
    /// Permanently removes the specified inbox category from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `category`: Name of the category to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}
    [[nodiscard]] auto delete_category(
        InboxDeleteCategoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}");
            builder = builder.with_path_param("category", req.category);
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

    /// update_category — Updates an inbox category
    ///
    /// Update inbox category
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `category`: Name of the category to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}
    [[nodiscard]] auto update_category(
        InboxUpdateCategoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}");
            builder = builder.with_path_param("category", req.category);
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

    /// get_category_schema — Retrieves the schema for an inbox category
    ///
    /// Get category schema.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `category`: Name of the category.
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}/schema.json
    [[nodiscard]] auto get_category_schema(
        InboxGetCategorySchemaRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsJSONSchemaType, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsJSONSchemaType, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/categories/{category}/schema.json");
            builder = builder.with_path_param("category", req.category);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsJSONSchemaType>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_kafka_topics — Lists Kafka topics for inbox notifications
    ///
    /// Get list kafka topic. example result chat,sessionNotification
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:CATEGORY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/list/topic/kafka
    [[nodiscard]] auto list_kafka_topics(
        InboxListKafkaTopicsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetListTopicKafkaResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetListTopicKafkaResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/list/topic/kafka");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetListTopicKafkaResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_message — Deletes an inbox message
    ///
    /// Delete inbox message
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [DELETE]
    ///
    /// Request fields:
    ///
    /// - `messageId`: Unique identifier of the inbox message.
    /// - `namespace`: Game namespace
    /// - `force`: Only for testing purposes, to force delete data
    ///
    /// DELETE /chat/v1/admin/inbox/namespaces/{namespace}/message/{messageId}
    [[nodiscard]] auto delete_message(
        InboxDeleteMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/message/{messageId}");
            builder = builder.with_path_param("messageId", req.message_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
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

    /// list_messages — Lists inbox messages for a namespace
    ///
    /// Lists inbox messages for a namespace. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: When true, returns only active messages.
    /// - `endCreatedAt`: Upper bound for the message creation timestamp (Unix epoch).
    /// - `limit`: Number of results to return
    /// - `messageId`: Filters results to the specified message IDs.
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Sort order for results. Valid values: createdAt:asc, createdAt:desc.
    /// - `scope`: Message scope
    /// - `startCreatedAt`: Lower bound for the message creation timestamp (Unix epoch).
    /// - `status`: Message status
    /// - `transient`: Transient message filter
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/messages
    [[nodiscard]] auto list_messages(
        InboxListMessagesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetInboxMessagesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetInboxMessagesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.end_created_at.has_value())
                builder = builder.with_query_param("endCreatedAt", std::to_string(req.end_created_at.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.message_id.has_value()) {
                std::string joined;
                for (auto const& v : req.message_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("messageId", joined);
            }
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.scope.has_value())
                builder = builder.with_query_param("scope", req.scope.value());
            if (req.start_created_at.has_value())
                builder = builder.with_query_param("startCreatedAt", std::to_string(req.start_created_at.value()));
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.transient.has_value())
                builder = builder.with_query_param("transient", req.transient.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetInboxMessagesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_message — Creates an inbox message
    ///
    /// Save inbox message
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages
    [[nodiscard]] auto create_message(
        InboxCreateMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsSaveInboxMessageResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsSaveInboxMessageResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsSaveInboxMessageResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unsend_message — Retracts an inbox message from specified recipients
    ///
    /// Unsend inbox message
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `inbox`: Message
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/unsend
    [[nodiscard]] auto unsend_message(
        InboxUnsendMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUnsendInboxMessageResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUnsendInboxMessageResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/unsend");
            builder = builder.with_path_param("inbox", req.inbox);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUnsendInboxMessageResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_users — Lists users who received an inbox message
    ///
    /// Lists users who received an inbox message. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [READ]
    ///
    /// Request fields:
    ///
    /// - `inbox`: Message id
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Message status
    /// - `userId`: AccelByte user ID
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/users
    [[nodiscard]] auto list_users(
        InboxListUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetInboxUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetInboxUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages/{inbox}/users");
            builder = builder.with_path_param("inbox", req.inbox);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetInboxUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_message — Updates an inbox message
    ///
    /// Update inbox message
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `messageId`: Unique identifier of the inbox message.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}
    [[nodiscard]] auto update_message(
        InboxUpdateMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}");
            builder = builder.with_path_param("messageId", req.message_id);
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

    /// send_message — Sends an inbox message to its recipients
    ///
    /// Send inbox message
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `messageId`: Unique identifier of the inbox message to send.
    /// - `namespace`: Game namespace
    ///
    /// POST /chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}/send
    [[nodiscard]] auto send_message(
        InboxSendMessageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsSendInboxMessageResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsSendInboxMessageResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/messages/{messageId}/send");
            builder = builder.with_path_param("messageId", req.message_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsSendInboxMessageResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_stats — Retrieves inbox statistics for specified messages
    ///
    /// Get inbox stats
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:CHAT:INBOX [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `messageId`: Filters stats to the specified message IDs.
    ///
    /// GET /chat/v1/admin/inbox/namespaces/{namespace}/stats
    [[nodiscard]] auto list_stats(
        InboxListStatsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetInboxStatsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetInboxStatsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/chat/v1/admin/inbox/namespaces/{namespace}/stats");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.message_id.has_value()) {
                std::string joined;
                for (auto const& v : req.message_id.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("messageId", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetInboxStatsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::chat

#endif // !ACCELBYTE_CHAT_INBOX_RESOURCE_H_