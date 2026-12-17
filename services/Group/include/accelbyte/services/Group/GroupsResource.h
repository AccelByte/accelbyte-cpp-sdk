// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_GROUPS_RESOURCE_H_
#define ACCELBYTE_GROUP_GROUPS_RESOURCE_H_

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

// GroupsListRequest — Lists public and open groups
// GET /group/v1/public/namespaces/{namespace}/groups
struct GroupsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> group_name;
    std::optional<std::string> group_region;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsCreateV1Request — Creates a new group
// POST /group/v1/public/namespaces/{namespace}/groups
struct GroupsCreateV1Request {
    // Required fields
    models::ModelsPublicCreateNewGroupRequest body;

    explicit GroupsCreateV1Request(models::ModelsPublicCreateNewGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsGetRequest — Retrieves group information
// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}
struct GroupsGetRequest {
    // Required fields
    std::string group_id;

    explicit GroupsGetRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsSetV1Request — Replaces an existing group
// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}
struct GroupsSetV1Request {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupRequest body;

    explicit GroupsSetV1Request(std::string const& group_id, models::ModelsUpdateGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteV1Request — Deletes a group
// DELETE /group/v1/public/namespaces/{namespace}/groups/{groupId}
struct GroupsDeleteV1Request {
    // Required fields
    std::string group_id;

    explicit GroupsDeleteV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateV1Request — Updates an existing group
// PATCH /group/v1/public/namespaces/{namespace}/groups/{groupId}
struct GroupsUpdateV1Request {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupRequest body;

    explicit GroupsUpdateV1Request(std::string const& group_id, models::ModelsUpdateGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateCustomAttributesV1Request — Replaces custom attributes for a group
// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/attributes/custom
struct GroupsUpdateCustomAttributesV1Request {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupCustomAttributesRequest body;

    explicit GroupsUpdateCustomAttributesV1Request(std::string const& group_id, models::ModelsUpdateGroupCustomAttributesRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateCustomRuleV1Request — Updates custom rules for a group
// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/custom
struct GroupsUpdateCustomRuleV1Request {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupCustomRuleRequest body;

    explicit GroupsUpdateCustomRuleV1Request(std::string const& group_id, models::ModelsUpdateGroupCustomRuleRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdatePredefinedRuleV1Request — Updates a predefined rule in a group
// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
struct GroupsUpdatePredefinedRuleV1Request {
    // Required fields
    std::string allowed_action;
    std::string group_id;
    models::ModelsUpdateGroupPredefinedRuleRequest body;

    explicit GroupsUpdatePredefinedRuleV1Request(std::string const& allowed_action, std::string const& group_id, models::ModelsUpdateGroupPredefinedRuleRequest const& body)
        : allowed_action(allowed_action), group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeletePredefinedRuleV1Request — Deletes a predefined rule from a group
// DELETE /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
struct GroupsDeletePredefinedRuleV1Request {
    // Required fields
    std::string allowed_action;
    std::string group_id;

    explicit GroupsDeletePredefinedRuleV1Request(std::string const& allowed_action, std::string const& group_id)
        : allowed_action(allowed_action), group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsCreateRequest — Creates a new group
// POST /group/v2/public/namespaces/{namespace}/groups
struct GroupsCreateRequest {
    // Required fields
    models::ModelsPublicCreateNewGroupRequest body;

    explicit GroupsCreateRequest(models::ModelsPublicCreateNewGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsBulkGetRequest — Retrieves groups by IDs
// POST /group/v2/public/namespaces/{namespace}/groups/bulk
struct GroupsBulkGetRequest {
    // Required fields
    models::ModelsGetGroupListRequest body;

    explicit GroupsBulkGetRequest(models::ModelsGetGroupListRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsSetRequest — Replaces an existing group
// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}
struct GroupsSetRequest {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupRequest body;

    explicit GroupsSetRequest(std::string const& group_id, models::ModelsUpdateGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteRequest — Deletes a group
// DELETE /group/v2/public/namespaces/{namespace}/groups/{groupId}
struct GroupsDeleteRequest {
    // Required fields
    std::string group_id;

    explicit GroupsDeleteRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateRequest — Updates an existing group
// PATCH /group/v2/public/namespaces/{namespace}/groups/{groupId}
struct GroupsUpdateRequest {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupRequest body;

    explicit GroupsUpdateRequest(std::string const& group_id, models::ModelsUpdateGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateCustomAttributesRequest — Replaces custom attributes for a group
// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/attributes/custom
struct GroupsUpdateCustomAttributesRequest {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupCustomAttributesRequest body;

    explicit GroupsUpdateCustomAttributesRequest(std::string const& group_id, models::ModelsUpdateGroupCustomAttributesRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdateCustomRuleRequest — Updates custom rules for a group
// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/custom
struct GroupsUpdateCustomRuleRequest {
    // Required fields
    std::string group_id;
    models::ModelsUpdateGroupCustomRuleRequest body;

    explicit GroupsUpdateCustomRuleRequest(std::string const& group_id, models::ModelsUpdateGroupCustomRuleRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsUpdatePredefinedRuleRequest — Updates a predefined rule in a group
// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
struct GroupsUpdatePredefinedRuleRequest {
    // Required fields
    std::string allowed_action;
    std::string group_id;
    models::ModelsUpdateGroupPredefinedRuleRequest body;

    explicit GroupsUpdatePredefinedRuleRequest(std::string const& allowed_action, std::string const& group_id, models::ModelsUpdateGroupPredefinedRuleRequest const& body)
        : allowed_action(allowed_action), group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeletePredefinedRuleRequest — Deletes a predefined rule from a group
// DELETE /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
struct GroupsDeletePredefinedRuleRequest {
    // Required fields
    std::string allowed_action;
    std::string group_id;

    explicit GroupsDeletePredefinedRuleRequest(std::string const& allowed_action, std::string const& group_id)
        : allowed_action(allowed_action), group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsResource handles public-scoped groups operations.
class GroupsResource {
public:
    explicit GroupsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupsResource(GroupsResource const&) = delete;
    GroupsResource(GroupsResource&&) = default;
    auto operator=(GroupsResource const&) -> GroupsResource& = delete;
    auto operator=(GroupsResource&&) -> GroupsResource& = default;
    ~GroupsResource() = default;

    /// list — Lists public and open groups
    ///
    /// Lists OPEN and PUBLIC groups in the namespace. Supports filtering by group name and region. Use the limit and offset parameters to paginate results.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `groupName`: Query Group Name
    /// - `groupRegion`: Query Group Region
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/public/namespaces/{namespace}/groups
    [[nodiscard]] auto list(
        GroupsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.group_name.has_value())
                builder = builder.with_query_param("groupName", req.group_name.value());
            if (req.group_region.has_value())
                builder = builder.with_query_param("groupRegion", req.group_region.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_v1 — Creates a new group
    ///
    /// Specify **groupName** and **groupRegion** (required). Optionally include **groupDescription**, **groupIcon**, and **customAttributes**.
    ///
    /// Group rules (**groupRules**) can define custom rules and predefined rules scoped to this group:
    ///
    /// *   **allowedAction**: available actions — joinGroup or createGroup
    /// *   **ruleAttribute**: player attribute to check
    /// *   **ruleCriteria**: comparison type — EQUAL, MINIMUM, or MAXIMUM
    /// *   **ruleValue**: value to compare against
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/groups
    [[nodiscard]] [[deprecated("Deprecated: use create() instead. This is API v1, an older version kept for compatibility.")]] auto create_v1(
        GroupsCreateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves group information
    ///
    /// By its ID.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto get(
        GroupsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_v1 — Replaces an existing group
    ///
    /// Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to replace.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] [[deprecated("Deprecated: use set() instead. This is API v1, an older version kept for compatibility.")]] auto set_v1(
        GroupsSetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_v1 — Deletes a group
    ///
    /// Requires the GROUP [DELETE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        GroupsDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// update_v1 — Updates an existing group
    ///
    /// Supports partial updates — only the provided fields change. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /group/v1/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v1, an older version kept for compatibility.")]] auto update_v1(
        GroupsUpdateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_custom_attributes_v1 — Replaces custom attributes for a group
    ///
    /// Replaces all custom attributes for a group. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/attributes/custom
    [[nodiscard]] [[deprecated("Deprecated: use update_custom_attributes() instead. This is API v1, an older version kept for compatibility.")]] auto update_custom_attributes_v1(
        GroupsUpdateCustomAttributesV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/attributes/custom");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_custom_rule_v1 — Updates custom rules for a group
    ///
    /// Updates the custom rules for a group. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/custom
    [[nodiscard]] [[deprecated("Deprecated: use update_custom_rule() instead. This is API v1, an older version kept for compatibility.")]] auto update_custom_rule_v1(
        GroupsUpdateCustomRuleV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/custom");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_predefined_rule_v1 — Updates a predefined rule in a group
    ///
    /// For the specified allowed action. If the group does not yet define the action, the operation adds it. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed action, any available action in service
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
    [[nodiscard]] [[deprecated("Deprecated: use update_predefined_rule() instead. This is API v1, an older version kept for compatibility.")]] auto update_predefined_rule_v1(
        GroupsUpdatePredefinedRuleV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_predefined_rule_v1 — Deletes a predefined rule from a group
    ///
    /// Based on the allowed action. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed action, any available action in service
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
    [[nodiscard]] [[deprecated("Deprecated: use delete_predefined_rule() instead. This is API v1, an older version kept for compatibility.")]] auto delete_predefined_rule_v1(
        GroupsDeletePredefinedRuleV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// create — Creates a new group
    ///
    /// Required fields: **groupName** and **groupRegion**. Optional fields: **groupDescription**, **groupIcon**, and **customAttributes**.
    ///
    /// Group rules (**groupRules**) can define custom rules and predefined rules scoped to this group:
    ///
    /// *   **allowedAction**: available actions — joinGroup or inviteGroup
    /// *   **ruleAttribute**: player attribute to check
    /// *   **ruleCriteria**: comparison type — EQUAL, MINIMUM, or MAXIMUM
    /// *   **ruleValue**: value to compare against
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups
    [[nodiscard]] auto create(
        GroupsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves groups by IDs
    ///
    /// Retrieves a list of groups by their IDs.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups/bulk
    [[nodiscard]] auto bulk_get(
        GroupsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set — Replaces an existing group
    ///
    /// Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to replace.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto set(
        GroupsSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a group
    ///
    /// Requires the GROUP [DELETE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v2/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto delete_(
        GroupsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// update — Updates an existing group
    ///
    /// Supports partial updates — only provided fields take effect. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /group/v2/public/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto update(
        GroupsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_custom_attributes — Replaces custom attributes for a group
    ///
    /// Replaces all custom attributes for a group. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/attributes/custom
    [[nodiscard]] auto update_custom_attributes(
        GroupsUpdateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/attributes/custom");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_custom_rule — Updates custom rules for a group
    ///
    /// Updates the custom rules for a group. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/custom
    [[nodiscard]] auto update_custom_rule(
        GroupsUpdateCustomRuleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/custom");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_predefined_rule — Updates a predefined rule in a group
    ///
    /// For the specified allowed action. If the action is not yet defined in the group, the operation adds it. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed action, any available action in service
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// PUT /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
    [[nodiscard]] auto update_predefined_rule(
        GroupsUpdatePredefinedRuleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_predefined_rule — Deletes a predefined rule from a group
    ///
    /// Based on the allowed action. Requires the GROUP [UPDATE] member role permission. Verifies that the requesting user belongs to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `allowedAction`: Allowed action, any available action in service
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}
    [[nodiscard]] auto delete_predefined_rule(
        GroupsDeletePredefinedRuleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/rules/defined/{allowedAction}");
            builder = builder.with_path_param("allowedAction", req.allowed_action);
            builder = builder.with_path_param("groupId", req.group_id);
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

namespace admin {

// GroupsListRequest — Lists groups in a namespace
// GET /group/v1/admin/namespaces/{namespace}/groups
struct GroupsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> configuration_code;
    std::optional<std::string> group_name;
    std::optional<std::string> group_region;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// GroupsGetRequest — Retrieves a group by ID
// GET /group/v1/admin/namespaces/{namespace}/groups/{groupId}
struct GroupsGetRequest {
    // Required fields
    std::string group_id;

    explicit GroupsGetRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsDeleteRequest — Deletes an existing group
// DELETE /group/v1/admin/namespaces/{namespace}/groups/{groupId}
struct GroupsDeleteRequest {
    // Required fields
    std::string group_id;

    explicit GroupsDeleteRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsBulkGetRequest — Retrieves groups by IDs
// POST /group/v2/admin/namespaces/{namespace}/groups/bulk
struct GroupsBulkGetRequest {
    // Required fields
    models::ModelsGetGroupListRequest body;

    explicit GroupsBulkGetRequest(models::ModelsGetGroupListRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GroupsResource handles admin-scoped groups operations.
class GroupsResource {
public:
    explicit GroupsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GroupsResource(GroupsResource const&) = delete;
    GroupsResource(GroupsResource&&) = default;
    auto operator=(GroupsResource const&) -> GroupsResource& = delete;
    auto operator=(GroupsResource&&) -> GroupsResource& = default;
    ~GroupsResource() = default;

    /// list — Lists groups in a namespace
    ///
    /// Lists all groups in the namespace across all configuration types. Supports filtering by configuration code, group name, and region. Use the limit and offset parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `configurationCode`: Query Group Configuration Code
    /// - `groupName`: Query Group Name
    /// - `groupRegion`: Query Group Region
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/groups
    [[nodiscard]] auto list(
        GroupsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/groups");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.configuration_code.has_value())
                builder = builder.with_query_param("configurationCode", req.configuration_code.value());
            if (req.group_name.has_value())
                builder = builder.with_query_param("groupName", req.group_name.value());
            if (req.group_region.has_value())
                builder = builder.with_query_param("groupRegion", req.group_region.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a group by ID
    ///
    /// Retrieves group information by its ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto get(
        GroupsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an existing group
    ///
    /// Deletes a group by its ID. Returns 404 if the group does not exist.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:{groupId} [DELETE]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /group/v1/admin/namespaces/{namespace}/groups/{groupId}
    [[nodiscard]] auto delete_(
        GroupsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/groups/{groupId}");
            builder = builder.with_path_param("groupId", req.group_id);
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

    /// bulk_get — Retrieves groups by IDs
    ///
    /// Retrieves a list of groups by their IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/admin/namespaces/{namespace}/groups/bulk
    [[nodiscard]] auto bulk_get(
        GroupsBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/admin/namespaces/{namespace}/groups/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupsResponse>();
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

#endif // !ACCELBYTE_GROUP_GROUPS_RESOURCE_H_