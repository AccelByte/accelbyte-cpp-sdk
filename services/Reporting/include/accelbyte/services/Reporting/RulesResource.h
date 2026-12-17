// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_RULES_RESOURCE_H_
#define ACCELBYTE_REPORTING_RULES_RESOURCE_H_

#include "models/ReportingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::reporting {

namespace admin {

// RulesCreateRequest — Creates an auto moderation rule
// POST /reporting/v1/admin/namespaces/{namespace}/rule
struct RulesCreateRequest {
    // Required fields
    models::RestapiModerationRuleRequest body;

    explicit RulesCreateRequest(models::RestapiModerationRuleRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RulesUpdateRequest — Updates an auto moderation rule
// PUT /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}
struct RulesUpdateRequest {
    // Required fields
    std::string rule_id;
    models::RestapiModerationRuleRequest body;

    explicit RulesUpdateRequest(std::string const& rule_id, models::RestapiModerationRuleRequest const& body)
        : rule_id(rule_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RulesDeleteRequest — Deletes an auto moderation rule
// DELETE /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}
struct RulesDeleteRequest {
    // Required fields
    std::string rule_id;

    explicit RulesDeleteRequest(std::string const& rule_id)
        : rule_id(rule_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RulesUpdateStatusRequest — Enables or disables an auto moderation rule
// PUT /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}/status
struct RulesUpdateStatusRequest {
    // Required fields
    std::string rule_id;
    models::RestapiModerationRuleActiveRequest body;

    explicit RulesUpdateStatusRequest(std::string const& rule_id, models::RestapiModerationRuleActiveRequest const& body)
        : rule_id(rule_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RulesListRequest — Lists auto moderation rules for a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/rules
struct RulesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
    std::optional<std::string> extension_category;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RulesGetRequest — Retrieves an auto moderation rule
// GET /reporting/v1/admin/namespaces/{namespace}/rules/{ruleId}
struct RulesGetRequest {
    // Required fields
    std::string rule_id;

    explicit RulesGetRequest(std::string const& rule_id)
        : rule_id(rule_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RulesResource handles admin-scoped rules operations.
class RulesResource {
public:
    explicit RulesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RulesResource(RulesResource const&) = delete;
    RulesResource(RulesResource&&) = default;
    auto operator=(RulesResource const&) -> RulesResource& = delete;
    auto operator=(RulesResource&&) -> RulesResource& = default;
    ~RulesResource() = default;

    /// create — Creates an auto moderation rule
    ///
    /// Creates an auto moderation rule for the namespace. Supported categories: UGC, USER, CHAT, EXTENSION. Supported actions: `hideContent` (hides the content), banAccount (bans the user account), deleteChat (deletes the chat). The action field (deprecated) — use the actions field instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/rule
    [[nodiscard]] auto create(
        RulesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rule");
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

    /// update — Updates an auto moderation rule
    ///
    /// Updates an auto moderation rule for the namespace. Supported categories: UGC, USER, CHAT, EXTENSION. Supported actions: `hideContent` (hides the content), banAccount (bans the user account), deleteChat (deletes the chat). The action field (deprecated) — use the actions field instead.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleId`: Auto moderation rule ID.
    ///
    /// PUT /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}
    [[nodiscard]] auto update(
        RulesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiModerationRuleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiModerationRuleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleId", req.rule_id);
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
                return nlohmann::json::parse(resp.body).get<models::RestapiModerationRuleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an auto moderation rule
    ///
    /// Deletes the auto moderation rule with the specified ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleId`: Auto moderation rule ID.
    ///
    /// DELETE /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}
    [[nodiscard]] auto delete_(
        RulesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleId", req.rule_id);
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

    /// update_status — Enables or disables an auto moderation rule
    ///
    /// Enables or disables the auto moderation rule with the specified ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleId`: Auto moderation rule ID.
    ///
    /// PUT /reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}/status
    [[nodiscard]] auto update_status(
        RulesUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rule/{ruleId}/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleId", req.rule_id);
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

    /// list — Lists auto moderation rules for a namespace
    ///
    /// Lists auto moderation rules for a namespace with offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `category`: Filter rules by category
    /// - `extensionCategory`: Filter rules by extension category
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/rules
    [[nodiscard]] auto list(
        RulesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiModerationRulesList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiModerationRulesList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rules");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            if (req.extension_category.has_value())
                builder = builder.with_query_param("extensionCategory", req.extension_category.value());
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
                return nlohmann::json::parse(resp.body).get<models::RestapiModerationRulesList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves an auto moderation rule
    ///
    /// Retrieves the auto moderation rule with the specified ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:RULE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleId`: Auto moderation rule ID.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/rules/{ruleId}
    [[nodiscard]] auto get(
        RulesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiModerationRuleResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiModerationRuleResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/rules/{ruleId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleId", req.rule_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiModerationRuleResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::reporting

#endif // !ACCELBYTE_REPORTING_RULES_RESOURCE_H_