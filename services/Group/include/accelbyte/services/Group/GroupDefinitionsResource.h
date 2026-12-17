// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_GROUP_DEFINITIONS_RESOURCE_H_
#define ACCELBYTE_GROUP_GROUP_DEFINITIONS_RESOURCE_H_

#include "models/GroupModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::group {

namespace admin {

// GroupDefinitionsListRequest — Lists group configurations
// GET /group/v1/admin/namespaces/{namespace}/configuration
struct GroupDefinitionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupDefinitionsCreateRequest — Creates a new group configuration
// POST /group/v1/admin/namespaces/{namespace}/configuration
struct GroupDefinitionsCreateRequest {
    // Required fields
    models::ModelsCreateGroupConfigurationRequest body;

    explicit GroupDefinitionsCreateRequest(models::ModelsCreateGroupConfigurationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsSetDefaultRequest — Initiates the default group service configuration for the namespace
// POST /group/v1/admin/namespaces/{namespace}/configuration/initiate
struct GroupDefinitionsSetDefaultRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsGetRequest — Retrieves a group configuration
// GET /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
struct GroupDefinitionsGetRequest {
    // Required fields
    std::string configuration_code;

    explicit GroupDefinitionsGetRequest(std::string const& configuration_code)
        : configuration_code(configuration_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsDeleteRequest — Deletes a group configuration
// DELETE /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
struct GroupDefinitionsDeleteRequest {
    // Required fields
    std::string configuration_code;

    explicit GroupDefinitionsDeleteRequest(std::string const& configuration_code)
        : configuration_code(configuration_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsUpdateRequest — Updates an existing group configuration
// PATCH /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
struct GroupDefinitionsUpdateRequest {
    // Required fields
    std::string configuration_code;
    models::ModelsUpdateGroupConfigurationRequest body;

    explicit GroupDefinitionsUpdateRequest(std::string const& configuration_code, models::ModelsUpdateGroupConfigurationRequest const& body)
        : configuration_code(configuration_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsUpdateGlobalRuleRequest — Updates a global rule in a group configuration
// PUT /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}
struct GroupDefinitionsUpdateGlobalRuleRequest {
    // Required fields
    std::string allowed_action;
    std::string configuration_code;
    models::ModelsUpdateGroupConfigurationGlobalRulesRequest body;

    explicit GroupDefinitionsUpdateGlobalRuleRequest(std::string const& allowed_action, std::string const& configuration_code, models::ModelsUpdateGroupConfigurationGlobalRulesRequest const& body)
        : allowed_action(allowed_action), configuration_code(configuration_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsDeleteGlobalRuleRequest — Deletes a global rule from a group configuration
// DELETE /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}
struct GroupDefinitionsDeleteGlobalRuleRequest {
    // Required fields
    std::string allowed_action;
    std::string configuration_code;

    explicit GroupDefinitionsDeleteGlobalRuleRequest(std::string const& allowed_action, std::string const& configuration_code)
        : allowed_action(allowed_action), configuration_code(configuration_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupDefinitionsResource handles admin-scoped group-definitions operations.
class GroupDefinitionsResource {
public:
    explicit GroupDefinitionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupDefinitionsResource(GroupDefinitionsResource const&) = delete;
    GroupDefinitionsResource(GroupDefinitionsResource&&) = default;
    auto operator=(GroupDefinitionsResource const&) -> GroupDefinitionsResource& = delete;
    auto operator=(GroupDefinitionsResource&&) -> GroupDefinitionsResource& = default;
    ~GroupDefinitionsResource() = default;

    /// list — Lists group configurations
    ///
    /// Retrieves the group service configuration for the namespace. This configuration defines the main rules of the service, and each namespace has its own configuration. Supports pagination via the limit and offset query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/configuration
    [[nodiscard]] auto list(
        GroupDefinitionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsListConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new group configuration
    ///
    /// Creates a new group service configuration for the namespace. Before creating the configuration, ensure that the member roles for admin and group member already exist.
    ///
    /// For each global rule, specify the rule detail with these fields:
    ///
    /// * **ruleAttribute**: attribute of the player to check
    /// * **ruleCriteria**: criteria for the value. Valid values: EQUAL, MINIMUM, MAXIMUM
    /// * **ruleValue**: value to check against
    ///
    /// Set allowedAction to any valid action in the Group Service. For this configuration, the only valid value is `createGroup`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/admin/namespaces/{namespace}/configuration
    [[nodiscard]] auto create(
        GroupDefinitionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_default — Initiates the default group service configuration for the namespace
    ///
    /// Initiates a default group service configuration for the namespace. Automatically creates default configuration and member roles with default permissions.
    ///
    /// Default permissions for the admin role include:
    /// - Permission to invite users to a group
    /// - Permission to accept or reject join requests
    /// - Permission to kick group members
    ///
    /// The default maximum member count is 50 with no global rules configured.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [CREATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/admin/namespaces/{namespace}/configuration/initiate
    [[nodiscard]] auto set_default(
        GroupDefinitionsSetDefaultRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/initiate");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a group configuration
    ///
    /// By its configuration code. This configuration defines the main rules of the service, and each namespace has its own configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `configurationCode`: Group Configuration Code
    /// - `namespace`: Game namespace
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
    [[nodiscard]] auto get(
        GroupDefinitionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}");
            builder = builder.with_path_param("configurationCode", req.configuration_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a group configuration
    ///
    /// By its configuration code. This configuration defines the main rules of the service, and each namespace has its own configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `configurationCode`: Group Configuration Code
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
    [[nodiscard]] auto delete_(
        GroupDefinitionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}");
            builder = builder.with_path_param("configurationCode", req.configuration_code);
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

    /// update — Updates an existing group configuration
    ///
    /// By its configuration code. The groupAdminRoleId and groupMemberRoleId fields are read-only; update the member role to change permissions instead.
    ///
    /// Request fields:
    ///
    /// - `configurationCode`: Group Configuration Code
    /// - `namespace`: Game namespace
    ///
    /// PATCH /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}
    [[nodiscard]] auto update(
        GroupDefinitionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}");
            builder = builder.with_path_param("configurationCode", req.configuration_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_global_rule — Updates a global rule in a group configuration
    ///
    /// Based on the allowed action. Replaces the existing rule permissions with those provided in the request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed Action. The value should be any actions in the service
    /// - `configurationCode`: Group Configuration Code
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}
    [[nodiscard]] auto update_global_rule(
        GroupDefinitionsUpdateGlobalRuleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("configurationCode", req.configuration_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_global_rule — Deletes a global rule from a group configuration
    ///
    /// Based on the allowed action. Returns success even if the specified allowed action does not exist in the global rules.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:CONFIGURATION [UPDATE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed Action. The value should be any actions in the service
    /// - `configurationCode`: Group Configuration Code
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}
    [[nodiscard]] auto delete_global_rule(
        GroupDefinitionsDeleteGlobalRuleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateGroupConfigurationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/configuration/{configurationCode}/rules/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("configurationCode", req.configuration_code);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateGroupConfigurationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::group

#endif // !ACCELBYTE_GROUP_GROUP_DEFINITIONS_RESOURCE_H_