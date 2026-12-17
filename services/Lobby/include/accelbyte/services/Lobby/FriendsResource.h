// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_FRIENDS_RESOURCE_H_
#define ACCELBYTE_LOBBY_FRIENDS_RESOURCE_H_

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

// FriendsListRequest — Lists friends in the current user's namespace
// GET /friends/namespaces/{namespace}/me
struct FriendsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListMyIncomingRequestsRequest — Lists incoming friend requests for the current user
// GET /friends/namespaces/{namespace}/me/incoming
struct FriendsListMyIncomingRequestsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListMyIncomingRequestsWithTimeRequest — Lists incoming friend requests with timestamp data for the current user
// GET /friends/namespaces/{namespace}/me/incoming-time
struct FriendsListMyIncomingRequestsWithTimeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListMyOutgoingRequestsRequest — Lists outgoing friend requests sent by the current user
// GET /friends/namespaces/{namespace}/me/outgoing
struct FriendsListMyOutgoingRequestsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListMyOutgoingRequestsWithTimeRequest — Lists outgoing friend requests with timestamp data for the current user
// GET /friends/namespaces/{namespace}/me/outgoing-time
struct FriendsListMyOutgoingRequestsWithTimeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListMyPlatformRequest — Lists friends with linked platform account data for the current user
// GET /friends/namespaces/{namespace}/me/platforms
struct FriendsListMyPlatformRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsSendMyRequestRequest — Sends a friend request to another user
// POST /friends/namespaces/{namespace}/me/request
struct FriendsSendMyRequestRequest {
    // Required fields
    models::ModelUserRequestFriendRequest body;

    explicit FriendsSendMyRequestRequest(models::ModelUserRequestFriendRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsAcceptRequestRequest — Accepts a pending incoming friend request
// POST /friends/namespaces/{namespace}/me/request/accept
struct FriendsAcceptRequestRequest {
    // Required fields
    models::ModelUserAcceptFriendRequest body;

    explicit FriendsAcceptRequestRequest(models::ModelUserAcceptFriendRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsCancelRequestRequest — Cancels an outgoing friend request
// POST /friends/namespaces/{namespace}/me/request/cancel
struct FriendsCancelRequestRequest {
    // Required fields
    models::ModelUserCancelFriendRequest body;

    explicit FriendsCancelRequestRequest(models::ModelUserCancelFriendRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsRejectMyRequestRequest — Rejects an incoming friend request
// POST /friends/namespaces/{namespace}/me/request/reject
struct FriendsRejectMyRequestRequest {
    // Required fields
    models::ModelUserRejectFriendRequest body;

    explicit FriendsRejectMyRequestRequest(models::ModelUserRejectFriendRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsGetStatusRequest — Retrieves the friendship status with a specified user
// GET /friends/namespaces/{namespace}/me/status/{friendId}
struct FriendsGetStatusRequest {
    // Required fields
    std::string friend_id;

    explicit FriendsGetStatusRequest(std::string const& friend_id)
        : friend_id(friend_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsUnfriendMyRequest — Removes a user from the current user's friend list
// POST /friends/namespaces/{namespace}/me/unfriend
struct FriendsUnfriendMyRequest {
    // Required fields
    models::ModelUserUnfriendRequest body;

    explicit FriendsUnfriendMyRequest(models::ModelUserUnfriendRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsBulkAddRequest — Adds users as friends in bulk without requiring confirmation
// POST /friends/namespaces/{namespace}/users/{userId}/add/bulk
struct FriendsBulkAddRequest {
    // Required fields
    std::string user_id;
    models::ModelBulkFriendsRequest body;

    explicit FriendsBulkAddRequest(std::string const& user_id, models::ModelBulkFriendsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsBulkRemoveRequest — Deletes friends and removes related friend requests in bulk
// POST /friends/namespaces/{namespace}/users/{userId}/delete/bulk
struct FriendsBulkRemoveRequest {
    // Required fields
    std::string user_id;
    models::ModelBulkFriendsRequest body;

    explicit FriendsBulkRemoveRequest(std::string const& user_id, models::ModelBulkFriendsRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsSyncMyRequest — Syncs the current user's friend list with linked native first-party platform accounts
// PATCH /friends/sync/namespaces/{namespace}/me
struct FriendsSyncMyRequest {
    // Required fields
    std::vector<models::ModelNativeFriendRequest> body;

    explicit FriendsSyncMyRequest(std::vector<models::ModelNativeFriendRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FriendsResource handles public-scoped friends operations.
class FriendsResource {
public:
    explicit FriendsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FriendsResource(FriendsResource const&) = delete;
    FriendsResource(FriendsResource&&) = default;
    auto operator=(FriendsResource const&) -> FriendsResource& = delete;
    auto operator=(FriendsResource&&) -> FriendsResource& = default;
    ~FriendsResource() = default;

    /// list — Lists friends in the current user's namespace
    ///
    /// Lists friends in the current user's namespace. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me
    [[nodiscard]] auto list(
        FriendsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserFriendsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserFriendsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserFriendsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_incoming_requests — Lists incoming friend requests for the current user
    ///
    /// Lists pending incoming friend requests for the current user in the namespace. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me/incoming
    [[nodiscard]] auto list_my_incoming_requests(
        FriendsListMyIncomingRequestsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserIncomingFriendsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserIncomingFriendsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/incoming");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserIncomingFriendsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_incoming_requests_with_time — Lists incoming friend requests with timestamp data for the current user
    ///
    /// Lists pending incoming friend requests for the current user, including the timestamp when the sender submitted each request. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me/incoming-time
    [[nodiscard]] auto list_my_incoming_requests_with_time(
        FriendsListMyIncomingRequestsWithTimeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoadIncomingFriendsWithTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoadIncomingFriendsWithTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/incoming-time");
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
                return nlohmann::json::parse(resp.body).get<models::ModelLoadIncomingFriendsWithTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_outgoing_requests — Lists outgoing friend requests sent by the current user
    ///
    /// Lists pending outgoing friend requests sent by the current user. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me/outgoing
    [[nodiscard]] auto list_my_outgoing_requests(
        FriendsListMyOutgoingRequestsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserOutgoingFriendsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserOutgoingFriendsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/outgoing");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserOutgoingFriendsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_outgoing_requests_with_time — Lists outgoing friend requests with timestamp data for the current user
    ///
    /// Lists pending outgoing friend requests the current user sent, including the timestamp when each request was submitted. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me/outgoing-time
    [[nodiscard]] auto list_my_outgoing_requests_with_time(
        FriendsListMyOutgoingRequestsWithTimeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoadOutgoingFriendsWithTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoadOutgoingFriendsWithTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/outgoing-time");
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
                return nlohmann::json::parse(resp.body).get<models::ModelLoadOutgoingFriendsWithTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my_platform — Lists friends with linked platform account data for the current user
    ///
    /// Lists the current user's friends along with their linked third-party platform accounts. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /friends/namespaces/{namespace}/me/platforms
    [[nodiscard]] auto list_my_platform(
        FriendsListMyPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListBulkUserPlatformsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListBulkUserPlatformsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/platforms");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListBulkUserPlatformsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_my_request — Sends a friend request to another user
    ///
    /// Sends a friend request to the specified user. Provide either `friendID` or `friendPublicID`; if both are present, `friendID` takes precedence. The request remains pending until accepted or rejected. Optionally include metadata, which is delivered in the friend request notification.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /friends/namespaces/{namespace}/me/request
    [[nodiscard]] auto send_my_request(
        FriendsSendMyRequestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/request");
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

    /// accept_request — Accepts a pending incoming friend request
    ///
    /// Accepts a pending incoming friend request from another user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /friends/namespaces/{namespace}/me/request/accept
    [[nodiscard]] auto accept_request(
        FriendsAcceptRequestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/request/accept");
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

    /// cancel_request — Cancels an outgoing friend request
    ///
    /// Cancels a previously sent outgoing friend request.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /friends/namespaces/{namespace}/me/request/cancel
    [[nodiscard]] auto cancel_request(
        FriendsCancelRequestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/request/cancel");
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

    /// reject_my_request — Rejects an incoming friend request
    ///
    /// Rejects a pending incoming friend request from another user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /friends/namespaces/{namespace}/me/request/reject
    [[nodiscard]] auto reject_my_request(
        FriendsRejectMyRequestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/request/reject");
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

    /// get_status — Retrieves the friendship status with a specified user
    ///
    /// Returns the friendship status between the current user and the specified user.
    ///
    /// Status codes:
    /// - `0` — not friends
    /// - `1` — outgoing request sent
    /// - `2` — incoming request received
    /// - `3` — friends
    ///
    /// Request fields:
    ///
    /// - `friendId`: AccelByte user ID of the friend whose relationship status to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /friends/namespaces/{namespace}/me/status/{friendId}
    [[nodiscard]] auto get_status(
        FriendsGetStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserGetFriendshipStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserGetFriendshipStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/status/{friendId}");
            builder = builder.with_path_param("friendId", req.friend_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserGetFriendshipStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unfriend_my — Removes a user from the current user's friend list
    ///
    /// Removes the specified user from the current user's friend list.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /friends/namespaces/{namespace}/me/unfriend
    [[nodiscard]] auto unfriend_my(
        FriendsUnfriendMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/me/unfriend");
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

    /// bulk_add — Adds users as friends in bulk without requiring confirmation
    ///
    /// Adds one or more users as friends in bulk without requiring confirmation from the target users.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /friends/namespaces/{namespace}/users/{userId}/add/bulk
    [[nodiscard]] auto bulk_add(
        FriendsBulkAddRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/users/{userId}/add/bulk");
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

    /// bulk_remove — Deletes friends and removes related friend requests in bulk
    ///
    /// Removes one or more users from the friend list and deletes any related pending friend requests in bulk.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /friends/namespaces/{namespace}/users/{userId}/delete/bulk
    [[nodiscard]] auto bulk_remove(
        FriendsBulkRemoveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelBulkFriendsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelBulkFriendsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/friends/namespaces/{namespace}/users/{userId}/delete/bulk");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelBulkFriendsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_my — Syncs the current user's friend list with linked native first-party platform accounts
    ///
    /// Syncs the current user's friend list with their linked native first-party platform accounts. Supported platforms: steam (uses a binary platform ticket), ps4, ps5, and pspc (use an authorization code from Sony OAuth).
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /friends/sync/namespaces/{namespace}/me
    [[nodiscard]] auto sync_my(
        FriendsSyncMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelNativeFriendSyncResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelNativeFriendSyncResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/friends/sync/namespaces/{namespace}/me");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelNativeFriendSyncResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// FriendsListRequest — Lists friends for a specified user
// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}
struct FriendsListRequest {
    // Required fields
    std::string user_id;

    explicit FriendsListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> friend_id;
    std::optional<std::vector<std::string>> friend_ids;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListIncomingRequestsRequest — Lists incoming friend requests for a specified user
// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/incoming
struct FriendsListIncomingRequestsRequest {
    // Required fields
    std::string user_id;

    explicit FriendsListIncomingRequestsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> friend_id;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsListFriendsOfFriendsRequest — Lists friends and friends of friends for a specified user
// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/of-friends
struct FriendsListFriendsOfFriendsRequest {
    // Required fields
    std::string user_id;

    explicit FriendsListFriendsOfFriendsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> friend_id;
    std::optional<int64_t> limit;
    std::optional<bool> nopaging;
    std::optional<int64_t> offset;
};

// FriendsListOutgoingRequestsRequest — Lists outgoing friend requests for a specified user
// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/outgoing
struct FriendsListOutgoingRequestsRequest {
    // Required fields
    std::string user_id;

    explicit FriendsListOutgoingRequestsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// FriendsResource handles admin-scoped friends operations.
class FriendsResource {
public:
    explicit FriendsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FriendsResource(FriendsResource const&) = delete;
    FriendsResource(FriendsResource&&) = default;
    auto operator=(FriendsResource const&) -> FriendsResource& = delete;
    auto operator=(FriendsResource&&) -> FriendsResource& = default;
    ~FriendsResource() = default;

    /// list — Lists friends for a specified user
    ///
    /// Lists friends for the specified user in the namespace. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `friendId`: Friend userId
    /// - `friendIds`: Friend userIds
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto list(
        FriendsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetFriendsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetFriendsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.friend_id.has_value())
                builder = builder.with_query_param("friendId", req.friend_id.value());
            if (req.friend_ids.has_value()) {
                std::string joined;
                for (auto const& v : req.friend_ids.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("friendIds", joined);
            }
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetFriendsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_incoming_requests — Lists incoming friend requests for a specified user
    ///
    /// Lists pending incoming friend requests for the specified user. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `friendId`: Friend userId
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/incoming
    [[nodiscard]] auto list_incoming_requests(
        FriendsListIncomingRequestsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoadIncomingFriendsWithTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoadIncomingFriendsWithTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/incoming");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.friend_id.has_value())
                builder = builder.with_query_param("friendId", req.friend_id.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelLoadIncomingFriendsWithTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_friends_of_friends — Lists friends and friends of friends for a specified user
    ///
    /// Lists the friends and friends-of-friends for the specified user in the namespace. Supports offset/limit pagination. The `subjectId` in the response may differ from the requested `userId` when the user is not a direct friend.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `friendId`: Friend userId to check if the user is friend of friend
    /// - `limit`: Number of results to return
    /// - `nopaging`: No paging for faster performance, next will always empty regardless of the data
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/of-friends
    [[nodiscard]] auto list_friends_of_friends(
        FriendsListFriendsOfFriendsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelFriendshipConnectionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelFriendshipConnectionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/of-friends");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.friend_id.has_value())
                builder = builder.with_query_param("friendId", req.friend_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.nopaging.has_value())
                builder = builder.with_query_param("nopaging", req.nopaging.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelFriendshipConnectionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_outgoing_requests — Lists outgoing friend requests for a specified user
    ///
    /// Lists pending outgoing friend requests for the specified user. Supports offset/limit pagination via the `limit` and `offset` query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FRIENDS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/outgoing
    [[nodiscard]] auto list_outgoing_requests(
        FriendsListOutgoingRequestsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoadOutgoingFriendsWithTimeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoadOutgoingFriendsWithTimeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/lobby/v1/admin/friend/namespaces/{namespace}/users/{userId}/outgoing");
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
                return nlohmann::json::parse(resp.body).get<models::ModelLoadOutgoingFriendsWithTimeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_FRIENDS_RESOURCE_H_