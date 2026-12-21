// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_REQUESTS_RESOURCE_H_
#define ACCELBYTE_GROUP_REQUESTS_RESOURCE_H_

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

// RequestsAcceptInvitationV1Request — Accepts a group invitation
// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/accept
struct RequestsAcceptInvitationV1Request {
    // Required fields
    std::string group_id;

    explicit RequestsAcceptInvitationV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsRejectInvitationV1Request — Rejects a group invitation
// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/reject
struct RequestsRejectInvitationV1Request {
    // Required fields
    std::string group_id;

    explicit RequestsRejectInvitationV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsJoinV1Request — Joins a group or submits a join request
// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/join
struct RequestsJoinV1Request {
    // Required fields
    std::string group_id;

    explicit RequestsJoinV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsCancelInvitationV1Request — Cancels a join request
// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/join/cancel
struct RequestsCancelInvitationV1Request {
    // Required fields
    std::string group_id;

    explicit RequestsCancelInvitationV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsListJoinsV1Request — Lists join requests for a group
// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}/join/request
struct RequestsListJoinsV1Request {
    // Required fields
    std::string group_id;

    explicit RequestsListJoinsV1Request(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RequestsListInvitationRequest — Lists group invitations for the current user
// GET /group/v1/public/namespaces/{namespace}/users/me/invite/request
struct RequestsListInvitationRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RequestsInviteV1Request — Invites a user to a group
// POST /group/v1/public/namespaces/{namespace}/users/{userId}/invite
struct RequestsInviteV1Request {
    // Required fields
    std::string user_id;

    explicit RequestsInviteV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsAcceptJoinV1Request — Accepts a join request from a user
// POST /group/v1/public/namespaces/{namespace}/users/{userId}/join/accept
struct RequestsAcceptJoinV1Request {
    // Required fields
    std::string user_id;

    explicit RequestsAcceptJoinV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsRejectJoinV1Request — Rejects a join request from a user
// POST /group/v1/public/namespaces/{namespace}/users/{userId}/join/reject
struct RequestsRejectJoinV1Request {
    // Required fields
    std::string user_id;

    explicit RequestsRejectJoinV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsAcceptInvitationRequest — Accepts a group invitation
// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/accept
struct RequestsAcceptInvitationRequest {
    // Required fields
    std::string group_id;

    explicit RequestsAcceptInvitationRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsRejectInvitationRequest — Rejects a group invitation
// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/reject
struct RequestsRejectInvitationRequest {
    // Required fields
    std::string group_id;

    explicit RequestsRejectInvitationRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsListInvitationsRequest — Lists invite requests for a group
// GET /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/request
struct RequestsListInvitationsRequest {
    // Required fields
    std::string group_id;

    explicit RequestsListInvitationsRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RequestsJoinRequest — Joins a group or submits a join request
// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/join
struct RequestsJoinRequest {
    // Required fields
    std::string group_id;

    explicit RequestsJoinRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsListJoinsRequest — Lists join requests for a group
// GET /group/v2/public/namespaces/{namespace}/groups/{groupId}/join/request
struct RequestsListJoinsRequest {
    // Required fields
    std::string group_id;

    explicit RequestsListJoinsRequest(std::string const& group_id)
        : group_id(group_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RequestsListMyJoinRequestsRequest — Lists the current user's join requests
// GET /group/v2/public/namespaces/{namespace}/users/me/join/request
struct RequestsListMyJoinRequestsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// RequestsInviteRequest — Invites a user to a group
// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite
struct RequestsInviteRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit RequestsInviteRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsCancelInvitationRequest — Cancels an invitation to a group member
// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite/cancel
struct RequestsCancelInvitationRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit RequestsCancelInvitationRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsAcceptJoinRequest — Accepts a join request from a user
// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/accept
struct RequestsAcceptJoinRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit RequestsAcceptJoinRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsRejectJoinRequest — Rejects a join request from a user
// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/reject
struct RequestsRejectJoinRequest {
    // Required fields
    std::string group_id;
    std::string user_id;

    explicit RequestsRejectJoinRequest(std::string const& group_id, std::string const& user_id)
        : group_id(group_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RequestsResource handles public-scoped requests operations.
class RequestsResource {
public:
    explicit RequestsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RequestsResource(RequestsResource const&) = delete;
    RequestsResource(RequestsResource&&) = default;
    auto operator=(RequestsResource const&) -> RequestsResource& = delete;
    auto operator=(RequestsResource&&) -> RequestsResource& = default;
    ~RequestsResource() = default;

    /// accept_invitation_v1 — Accepts a group invitation
    ///
    /// Returns an error if the user has no pending invitation to the group or has already joined another group. Accepting the invitation removes all other pending invitations and join requests for the user. Existing members receive a notification when the new member joins.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group whose invitation to accept.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/accept
    [[nodiscard]] [[deprecated("Deprecated: use accept_invitation() instead. This is API v1, an older version kept for compatibility.")]] auto accept_invitation_v1(
        RequestsAcceptInvitationV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/accept");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reject_invitation_v1 — Rejects a group invitation
    ///
    /// Returns an error if the user has no pending invitation to the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group whose invitation to reject.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/reject
    [[nodiscard]] [[deprecated("Deprecated: use reject_invitation() instead. This is API v1, an older version kept for compatibility.")]] auto reject_invitation_v1(
        RequestsRejectInvitationV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/invite/reject");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// join_v1 — Joins a group or submits a join request
    ///
    /// Joins a group. The behavior depends on the group type:
    ///
    /// *   OPEN — the user becomes a member immediately
    /// *   PUBLIC — creates a join request that requires approval from a privileged member
    /// *   PRIVATE — does not allow joining
    ///
    /// Returns a status of JOINED or REQUESTED.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to join.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/join
    [[nodiscard]] [[deprecated("Deprecated: use join() instead. This is API v1, an older version kept for compatibility.")]] auto join_v1(
        RequestsJoinV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsJoinGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsJoinGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/join");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsJoinGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_invitation_v1 — Cancels a join request
    ///
    /// Cancels a pending request to join a group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to cancel the join request for.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v1/public/namespaces/{namespace}/groups/{groupId}/join/cancel
    [[nodiscard]] [[deprecated("Deprecated: use cancel_invitation() instead. This is API v1, an older version kept for compatibility.")]] auto cancel_invitation_v1(
        RequestsCancelInvitationV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/join/cancel");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_joins_v1 — Lists join requests for a group
    ///
    /// Lists pending join requests for a group. Requires the GROUP:JOIN [READ] member role permission. The requesting user must also be a member of the group. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/public/namespaces/{namespace}/groups/{groupId}/join/request
    [[nodiscard]] [[deprecated("Deprecated: use list_joins() instead. This is API v1, an older version kept for compatibility.")]] auto list_joins_v1(
        RequestsListJoinsV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/groups/{groupId}/join/request");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRequestsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_invitation — Lists group invitations for the current user
    ///
    /// Lists pending group invitations for the current user. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v1/public/namespaces/{namespace}/users/me/invite/request
    [[nodiscard]] auto list_invitation(
        RequestsListInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/me/invite/request");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRequestsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// invite_v1 — Invites a user to a group
    ///
    /// Requires the GROUP:INVITE [CREATE] member role permission. Returns an error if the user already has a pending join request. The invited user receives a lobby notification. Invited users with action 1 on GROUP:INVITE can also invite others.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v1/public/namespaces/{namespace}/users/{userId}/invite
    [[nodiscard]] [[deprecated("Deprecated: use invite() instead. This is API v1, an older version kept for compatibility.")]] auto invite_v1(
        RequestsInviteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserInvitationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserInvitationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/{userId}/invite");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserInvitationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// accept_join_v1 — Accepts a join request from a user
    ///
    /// Requires the GROUP:JOIN [CREATE] member role permission. Returns an error if the user has not requested to join the group or has already joined another group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v1/public/namespaces/{namespace}/users/{userId}/join/accept
    [[nodiscard]] [[deprecated("Deprecated: use accept_join() instead. This is API v1, an older version kept for compatibility.")]] auto accept_join_v1(
        RequestsAcceptJoinV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/{userId}/join/accept");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reject_join_v1 — Rejects a join request from a user
    ///
    /// Requires the GROUP:JOIN [CREATE] member role permission. Returns an error if the user has not requested to join the group or has already joined another group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v1/public/namespaces/{namespace}/users/{userId}/join/reject
    [[nodiscard]] [[deprecated("Deprecated: use reject_join() instead. This is API v1, an older version kept for compatibility.")]] auto reject_join_v1(
        RequestsRejectJoinV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v1/public/namespaces/{namespace}/users/{userId}/join/reject");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// accept_invitation — Accepts a group invitation
    ///
    /// Returns an error if the user has no pending invitation for the group or has already joined another group. Accepting the invitation removes all other pending invitations and join requests for the user. Existing members receive a notification when the new member joins.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group whose invitation to accept.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/accept
    [[nodiscard]] auto accept_invitation(
        RequestsAcceptInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/accept");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reject_invitation — Rejects a group invitation
    ///
    /// Returns an error if the user has no pending invitation for the specified group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group whose invitation to reject.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/reject
    [[nodiscard]] auto reject_invitation(
        RequestsRejectInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/reject");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_invitations — Lists invite requests for a group
    ///
    /// Lists pending invite requests for a group. Requires the GROUP:JOIN [READ] member role permission. The requesting user must also be a member of the group. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/request
    [[nodiscard]] auto list_invitations(
        RequestsListInvitationsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/invite/request");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRequestsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// join — Joins a group or submits a join request
    ///
    /// Joins a group. The behavior depends on the group type:
    ///
    /// *   OPEN — the user becomes a member immediately
    /// *   PUBLIC — creates a join request that requires approval from a privileged member
    /// *   PRIVATE — the group does not allow joining
    ///
    /// Returns a status of JOINED or REQUESTED.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group to join.
    /// - `namespace`: Game namespace
    ///
    /// POST /group/v2/public/namespaces/{namespace}/groups/{groupId}/join
    [[nodiscard]] auto join(
        RequestsJoinRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsJoinGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsJoinGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/join");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsJoinGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_joins — Lists join requests for a group
    ///
    /// Lists pending join requests for a group. Requires the GROUP:JOIN [READ] member role permission. The requesting user must also be a member of the group. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/public/namespaces/{namespace}/groups/{groupId}/join/request
    [[nodiscard]] auto list_joins(
        RequestsListJoinsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/groups/{groupId}/join/request");
            builder = builder.with_path_param("groupId", req.group_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRequestsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_join_requests — Lists the current user's join requests
    ///
    /// Lists pending join requests from the current user. Supports pagination via the limit and offset query parameters.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /group/v2/public/namespaces/{namespace}/users/me/join/request
    [[nodiscard]] auto list_my_join_requests(
        RequestsListMyJoinRequestsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetMemberRequestsListResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/me/join/request");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsGetMemberRequestsListResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// invite — Invites a user to a group
    ///
    /// Requires the GROUP:INVITE [CREATE] member role permission. Returns an error if the user already has a pending join request. The invited user receives a lobby notification.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite
    [[nodiscard]] auto invite(
        RequestsInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUserInvitationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUserInvitationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsUserInvitationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_invitation — Cancels an invitation to a group member
    ///
    /// Cancels an invitation sent to a user. Requires the GROUP:INVITE [DELETE] member role permission.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite/cancel
    [[nodiscard]] auto cancel_invitation(
        RequestsCancelInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCancelInvitationGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCancelInvitationGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/invite/cancel");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsCancelInvitationGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// accept_join — Accepts a join request from a user
    ///
    /// Requires the GROUP:JOIN [CREATE] member role permission. Returns an error if the user has not requested to join the group or has already joined another group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/accept
    [[nodiscard]] auto accept_join(
        RequestsAcceptJoinRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/accept");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reject_join — Rejects a join request from a user
    ///
    /// Returns an error if the requesting user has not asked to join the group or has already joined another group.
    ///
    /// Required client scope: social
    ///
    /// Request fields:
    ///
    /// - `groupId`: Unique identifier for the group.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/reject
    [[nodiscard]] auto reject_join(
        RequestsRejectJoinRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberRequestGroupResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/group/v2/public/namespaces/{namespace}/users/{userId}/groups/{groupId}/join/reject");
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberRequestGroupResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::group

#endif // !ACCELBYTE_GROUP_REQUESTS_RESOURCE_H_