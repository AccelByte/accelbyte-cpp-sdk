// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_MEMBERSHIP_RESOURCE_H_
#define ACCELBYTE_GROUP_MEMBERSHIP_RESOURCE_H_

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

// MembershipListRequest — Lists members of a group
// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}/members
struct MembershipListRequest {
    // Required fields
    std::string group_id;

    explicit MembershipListRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
};

// MembershipLeaveV1Request — Leaves the current group
// POST /group/v1/public/namespaces/{namespace}/leave
struct MembershipLeaveV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipGetV1Request — Retrieves group membership information for a user
// GET /group/v1/public/namespaces/{namespace}/users/{userId}
struct MembershipGetV1Request {
    // Required fields
    std::string user_id;

    explicit MembershipGetV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipKickV1Request — Kicks a member from a group
// POST /group/v1/public/namespaces/{namespace}/users/{userId}/kick
struct MembershipKickV1Request {
    // Required fields
    std::string user_id;

    explicit MembershipKickV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipLeaveRequest — Leaves the current group
// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/leave
struct MembershipLeaveRequest {
    // Required fields
    std::string group_id;

    explicit MembershipLeaveRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipListMyJoinedRequest — Lists groups the current user has joined
// GET /group/v2/public/namespaces/{namespace}/users/me/groups
struct MembershipListMyJoinedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// MembershipKickRequest — Kicks a member from the group
// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/kick
struct MembershipKickRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit MembershipKickRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipGetRequest — Retrieves the membership status of a user in a group
// GET /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/status
struct MembershipGetRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit MembershipGetRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipResource handles public-scoped membership operations.
class MembershipResource {
public:
    explicit MembershipResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MembershipResource(MembershipResource const&) = delete;
    MembershipResource(MembershipResource&&) = default;
    auto operator=(MembershipResource const&) -> MembershipResource& = delete;
    auto operator=(MembershipResource&&) -> MembershipResource& = default;
    ~MembershipResource() = default;

    /// list — Lists members of a group
    ///
    /// Lists all members of a group. Supports pagination via the limit, offset, and order query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Sort group members list by User ID with ascending as default order. Set it 'desc' for descending order
    ///
    /// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}/members
    [[nodiscard]] auto list(
        MembershipListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/members");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupMemberListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// leave_v1 — Leaves the current group
    ///
    /// Leaves a group. Group admins cannot leave their group. Returns 404 if the user does not belong to any group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/leave
    [[nodiscard]] [[deprecated("Deprecated: use leave() instead. This is API v1, an older version kept for compatibility.")]] auto leave_v1(
        MembershipLeaveV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsLeaveGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsLeaveGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/leave");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsLeaveGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v1 — Retrieves group membership information for a user
    ///
    /// Returns 404 if the user does not belong to any group.
    ///
    /// Group member statuses:
    ///
    /// *   JOIN — user has a pending join request
    /// *   INVITE — user has a pending invitation
    /// *   JOINED — user is an active member
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /group/v1/public/namespaces/{namespace}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v1, an older version kept for compatibility.")]] auto get_v1(
        MembershipGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/{userId}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserGroupInformationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// kick_v1 — Kicks a member from a group
    ///
    /// Removes a member from a group. Requires the GROUP:KICK [CREATE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v1/public/namespaces/{namespace}/users/{userId}/kick
    [[nodiscard]] [[deprecated("Deprecated: use kick() instead. This is API v1, an older version kept for compatibility.")]] auto kick_v1(
        MembershipKickV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsKickGroupMemberResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsKickGroupMemberResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/{userId}/kick");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsKickGroupMemberResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// leave — Leaves the current group
    ///
    /// Leaves a group. Group admins cannot leave their group. Returns 404 if the user does not belong to any group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to leave.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/leave
    [[nodiscard]] auto leave(
        MembershipLeaveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsLeaveGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsLeaveGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/leave");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsLeaveGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_joined — Lists groups the current user has joined
    ///
    /// Returns a warning status if the user does not belong to any group. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/public/namespaces/{namespace}/users/me/groups
    [[nodiscard]] auto list_my_joined(
        MembershipListMyJoinedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/me/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupMemberListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// kick — Kicks a member from the group
    ///
    /// Removes the specified member from the group. Verifies the member's group membership and the caller's role permission before processing.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/kick
    [[nodiscard]] auto kick(
        MembershipKickRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsKickGroupMemberResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsKickGroupMemberResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/kick");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsKickGroupMemberResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves the membership status of a user in a group
    ///
    /// Retrieves the current membership status for the specified user in the group. Verifies the member's group membership and the caller's role permission before returning the result.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/status
    [[nodiscard]] auto get(
        MembershipGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/status");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserGroupInformationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// MembershipListRequest — Lists members of a group
// GET /group/v1/admin/namespaces/{namespace}/groups/{groupId}/members
struct MembershipListRequest {
    // Required fields
    std::string group_id;

    explicit MembershipListRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
};

// MembershipListJoinedRequest — Lists groups a user has joined
// GET /group/v2/admin/namespaces/{namespace}/users/{userId}/groups
struct MembershipListJoinedRequest {
    // Required fields
    std::string user_id;

    explicit MembershipListJoinedRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// MembershipGetRequest — Retrieves a user's group membership status
// GET /group/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/status
struct MembershipGetRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit MembershipGetRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MembershipResource handles admin-scoped membership operations.
class MembershipResource {
public:
    explicit MembershipResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MembershipResource(MembershipResource const&) = delete;
    MembershipResource(MembershipResource&&) = default;
    auto operator=(MembershipResource const&) -> MembershipResource& = delete;
    auto operator=(MembershipResource&&) -> MembershipResource& = default;
    ~MembershipResource() = default;

    /// list — Lists members of a group
    ///
    /// Lists all members of a group. Supports pagination via the limit, offset, and order query parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:GROUP:MEMBER [READ]
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Sort group members list by User ID with ascending as default order. Set it 'desc' for descending order
    ///
    /// GET /group/v1/admin/namespaces/{namespace}/groups/{groupId}/members
    [[nodiscard]] auto list(
        MembershipListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/admin/namespaces/{namespace}/groups/{groupId}/members");
            builder = builder.with_path_param("groupId", req.group_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupMemberListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_joined — Lists groups a user has joined
    ///
    /// Lists groups that a user has joined. Returns a warning status if the user does not belong to any group. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/admin/namespaces/{namespace}/users/{userId}/groups
    [[nodiscard]] auto list_joined(
        MembershipListJoinedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetGroupMemberListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/admin/namespaces/{namespace}/users/{userId}/groups");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetGroupMemberListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user's group membership status
    ///
    /// Retrieves the group membership status of a user for a specific group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /group/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/status
    [[nodiscard]] auto get(
        MembershipGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetUserGroupInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/admin/namespaces/{namespace}/users/{userId}/groups/{groupId}/status");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetUserGroupInformationResponse>();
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

#endif // !ACCELBYTE_GROUP_MEMBERSHIP_RESOURCE_H_