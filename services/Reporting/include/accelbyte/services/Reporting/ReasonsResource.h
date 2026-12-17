// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_REPORTING_REASONS_RESOURCE_H_
#define ACCELBYTE_REPORTING_REASONS_RESOURCE_H_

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

// ReasonsListGroupsRequest — Lists reason groups for a namespace
// GET /reporting/v1/public/namespaces/{namespace}/reasonGroups
struct ReasonsListGroupsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ReasonsListRequest — Lists reasons for a namespace
// GET /reporting/v1/public/namespaces/{namespace}/reasons
struct ReasonsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> group;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> title;
};

// ReasonsResource handles public-scoped reasons operations.
class ReasonsResource {
public:
    explicit ReasonsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReasonsResource(ReasonsResource const&) = delete;
    ReasonsResource(ReasonsResource&&) = default;
    auto operator=(ReasonsResource const&) -> ReasonsResource& = delete;
    auto operator=(ReasonsResource&&) -> ReasonsResource& = default;
    ~ReasonsResource() = default;

    /// list_groups — Lists reason groups for a namespace
    ///
    /// Lists reason groups by ID and title for the specified namespace. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /reporting/v1/public/namespaces/{namespace}/reasonGroups
    [[nodiscard]] auto list_groups(
        ReasonsListGroupsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReasonGroupListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReasonGroupListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/public/namespaces/{namespace}/reasonGroups");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiReasonGroupListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists reasons for a namespace
    ///
    /// Lists reasons for the specified namespace, optionally filtered by reason group or title. Supports offset/limit pagination.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `group`: Query reasons under specified reason group
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `title`: Query reason(s) by title
    ///
    /// GET /reporting/v1/public/namespaces/{namespace}/reasons
    [[nodiscard]] auto list(
        ReasonsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiPublicReasonListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiPublicReasonListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/public/namespaces/{namespace}/reasons");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.group.has_value())
                builder = builder.with_query_param("group", req.group.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.title.has_value())
                builder = builder.with_query_param("title", req.title.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiPublicReasonListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ReasonsListGroupsRequest — Lists reason groups in a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/reasonGroups
struct ReasonsListGroupsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ReasonsCreateGroupRequest — Creates a reason group
// POST /reporting/v1/admin/namespaces/{namespace}/reasonGroups
struct ReasonsCreateGroupRequest {
    // Required fields
    models::RestapiCreateReasonGroupRequest body;

    explicit ReasonsCreateGroupRequest(models::RestapiCreateReasonGroupRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsGetGroupRequest — Retrieves a reason group by ID
// GET /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
struct ReasonsGetGroupRequest {
    // Required fields
    std::string group_id;

    explicit ReasonsGetGroupRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsDeleteGroupRequest — Deletes a reason group
// DELETE /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
struct ReasonsDeleteGroupRequest {
    // Required fields
    std::string group_id;

    explicit ReasonsDeleteGroupRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsUpdateGroupRequest — Updates a reason group
// PATCH /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
struct ReasonsUpdateGroupRequest {
    // Required fields
    std::string group_id;
    models::RestapiUpdateReasonGroupRequest body;

    explicit ReasonsUpdateGroupRequest(std::string const& group_id, models::RestapiUpdateReasonGroupRequest const& body)
        : group_id(group_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsListRequest — Lists reasons in a namespace
// GET /reporting/v1/admin/namespaces/{namespace}/reasons
struct ReasonsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> group;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> title;
};

// ReasonsCreateRequest — Creates a report reason
// POST /reporting/v1/admin/namespaces/{namespace}/reasons
struct ReasonsCreateRequest {
    // Required fields
    models::RestapiCreateReasonRequest body;

    explicit ReasonsCreateRequest(models::RestapiCreateReasonRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsListAllRequest — Retrieves all reasons without pagination
// GET /reporting/v1/admin/namespaces/{namespace}/reasons/all
struct ReasonsListAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsListUnusedRequest — Lists reasons not used by any moderation rule
// GET /reporting/v1/admin/namespaces/{namespace}/reasons/unused
struct ReasonsListUnusedRequest {
    // Required fields
    std::string category;

    explicit ReasonsListUnusedRequest(std::string const& category)
        : category(category) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> extension_category;
};

// ReasonsGetRequest — Retrieves a single report reason
// GET /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
struct ReasonsGetRequest {
    // Required fields
    std::string reason_id;

    explicit ReasonsGetRequest(std::string const& reason_id)
        : reason_id(reason_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsDeleteRequest — Deletes a report reason
// DELETE /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
struct ReasonsDeleteRequest {
    // Required fields
    std::string reason_id;

    explicit ReasonsDeleteRequest(std::string const& reason_id)
        : reason_id(reason_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsUpdateRequest — Updates a report reason
// PATCH /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
struct ReasonsUpdateRequest {
    // Required fields
    std::string reason_id;
    models::RestapiCreateReasonRequest body;

    explicit ReasonsUpdateRequest(std::string const& reason_id, models::RestapiCreateReasonRequest const& body)
        : reason_id(reason_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ReasonsResource handles admin-scoped reasons operations.
class ReasonsResource {
public:
    explicit ReasonsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ReasonsResource(ReasonsResource const&) = delete;
    ReasonsResource(ReasonsResource&&) = default;
    auto operator=(ReasonsResource const&) -> ReasonsResource& = delete;
    auto operator=(ReasonsResource&&) -> ReasonsResource& = default;
    ~ReasonsResource() = default;

    /// list_groups — Lists reason groups in a namespace
    ///
    /// Lists reason groups for a namespace, returning each group's ID and title. Supports offset/limit pagination. To retrieve the reasons within a group, call the get reason group operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasonGroups
    [[nodiscard]] auto list_groups(
        ReasonsListGroupsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReasonGroupListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReasonGroupListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasonGroups");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiReasonGroupListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_group — Creates a reason group
    ///
    /// Creates a reason group to make querying reasons easier. Reasons can then be queried by specifying the group title. Group titles are case-insensitive — you cannot create a group titled **reason** if one already exists titled **Reason**.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/reasonGroups
    [[nodiscard]] auto create_group(
        ReasonsCreateGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasonGroups");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiReasonGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_group — Retrieves a reason group by ID
    ///
    /// Retrieves a reason group and its associated reasons by ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Reason group ID
    /// - `namespace`: Game namespace
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
    [[nodiscard]] auto get_group(
        ReasonsGetGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiReasonGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_group — Deletes a reason group
    ///
    /// Deletes the reason group with the specified ID from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [DELETE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Reason group ID
    /// - `namespace`: Game namespace
    ///
    /// DELETE /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
    [[nodiscard]] auto delete_group(
        ReasonsDeleteGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}");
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

    /// update_group — Updates a reason group
    ///
    /// Reason group titles are case-insensitive: you cannot create a group titled 'reason' if one titled 'Reason' already exists. When updating without reason IDs, the group retains its current reasons.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `groupId`: Reason group ID
    /// - `namespace`: Game namespace
    ///
    /// PATCH /reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}
    [[nodiscard]] auto update_group(
        ReasonsUpdateGroupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiReasonGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasonGroups/{groupId}");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiReasonGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists reasons in a namespace
    ///
    /// Lists reasons for a namespace with offset/limit pagination. Filter results by reason group title or reason title.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `group`: Query reasons under specified reason group
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `title`: Query reason(s) by title
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasons
    [[nodiscard]] auto list(
        ReasonsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiAdminReasonListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiAdminReasonListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.group.has_value())
                builder = builder.with_query_param("group", req.group.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.title.has_value())
                builder = builder.with_query_param("title", req.title.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiAdminReasonListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a report reason
    ///
    /// Creates a report reason that users can select when submitting a report.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /reporting/v1/admin/namespaces/{namespace}/reasons
    [[nodiscard]] auto create(
        ReasonsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiAdminReasonResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all — Retrieves all reasons without pagination
    ///
    /// Returns all reasons in the namespace in a single response, without pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasons/all
    [[nodiscard]] auto list_all(
        ReasonsListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiAdminAllReasonsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiAdminAllReasonsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons/all");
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
                return nlohmann::json::parse(resp.body).get<models::RestapiAdminAllReasonsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_unused — Lists reasons not used by any moderation rule
    ///
    /// Lists reasons in the namespace that are not assigned to any moderation rule.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `extensionCategory`: Extension category to further filter unused reasons.
    /// - `category`: Report category to filter unused reasons for.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasons/unused
    [[nodiscard]] auto list_unused(
        ReasonsListUnusedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiUnusedReasonListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiUnusedReasonListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons/unused");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("category", req.category);
            if (req.extension_category.has_value())
                builder = builder.with_query_param("extensionCategory", req.extension_category.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiUnusedReasonListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a single report reason
    ///
    /// Retrieves the report reason with the specified ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `reasonId`: Report reason ID.
    ///
    /// GET /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
    [[nodiscard]] auto get(
        ReasonsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("reasonId", req.reason_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RestapiAdminReasonResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a report reason
    ///
    /// Deletes the report reason with the specified ID from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `reasonId`: Report reason ID.
    ///
    /// DELETE /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
    [[nodiscard]] auto delete_(
        ReasonsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("reasonId", req.reason_id);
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

    /// update — Updates a report reason
    ///
    /// Updates the report reason with the specified ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REASON [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `reasonId`: Report reason ID.
    ///
    /// PATCH /reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}
    [[nodiscard]] auto update(
        ReasonsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RestapiAdminReasonResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/reporting/v1/admin/namespaces/{namespace}/reasons/{reasonId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("reasonId", req.reason_id);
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
                return nlohmann::json::parse(resp.body).get<models::RestapiAdminReasonResponse>();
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

#endif // !ACCELBYTE_REPORTING_REASONS_RESOURCE_H_