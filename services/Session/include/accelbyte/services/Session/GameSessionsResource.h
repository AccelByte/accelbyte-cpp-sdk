// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_GAME_SESSIONS_RESOURCE_H_
#define ACCELBYTE_SESSION_GAME_SESSIONS_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

// GameSessionsCreateRequest — Creates a game session
// POST /session/v1/public/namespaces/{namespace}/gamesession
struct GameSessionsCreateRequest {
    // Required fields
    models::ApimodelsCreateGameSessionRequest body;

    explicit GameSessionsCreateRequest(models::ApimodelsCreateGameSessionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> resolve_max_active_session;
};

// GameSessionsListFilteredRequest — Queries game sessions using attribute filters
// POST /session/v1/public/namespaces/{namespace}/gamesessions
struct GameSessionsListFilteredRequest {
    // Required fields
    std::map<std::string, nlohmann::json> body;

    explicit GameSessionsListFilteredRequest(std::map<std::string, nlohmann::json> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsJoinByCodeRequest — Joins a game session using an invite code
// POST /session/v1/public/namespaces/{namespace}/gamesessions/join/code
struct GameSessionsJoinByCodeRequest {
    // Required fields
    models::ApimodelsJoinByCodeRequest body;

    explicit GameSessionsJoinByCodeRequest(models::ApimodelsJoinByCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsGetPodRequest — Retrieves a game session by server pod name
// GET /session/v1/public/namespaces/{namespace}/gamesessions/servers/{podName}
struct GameSessionsGetPodRequest {
    // Required fields
    std::string pod_name;

    explicit GameSessionsGetPodRequest(std::string const& pod_name)
        : pod_name(pod_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsGetRequest — Retrieves a game session
// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
struct GameSessionsGetRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsGetRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsSetRequest — Updates a game session
// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
struct GameSessionsSetRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsUpdateGameSessionRequest body;

    explicit GameSessionsSetRequest(std::string const& session_id, models::ApimodelsUpdateGameSessionRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsDeleteRequest — Deletes a game session
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
struct GameSessionsDeleteRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsDeleteRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsUpdateRequest — Applies partial field updates to the specified game session
// PATCH /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
struct GameSessionsUpdateRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsUpdateGameSessionRequest body;

    explicit GameSessionsUpdateRequest(std::string const& session_id, models::ApimodelsUpdateGameSessionRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsUpdateBackfillRequest — Updates the backfill ticket ID for a game session
// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/backfill
struct GameSessionsUpdateBackfillRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsUpdateGameSessionBackfillRequest body;

    explicit GameSessionsUpdateBackfillRequest(std::string const& session_id, models::ApimodelsUpdateGameSessionBackfillRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsGenerateCodeRequest — Generates an invite code for a game session
// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code
struct GameSessionsGenerateCodeRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsGenerateCodeRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsRevokeCodeRequest — Revokes the game session invite code
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code
struct GameSessionsRevokeCodeRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsRevokeCodeRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsInviteRequest — Invites a user to a game session
// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/invite
struct GameSessionsInviteRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsSessionInviteRequest body;

    explicit GameSessionsInviteRequest(std::string const& session_id, models::ApimodelsSessionInviteRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsJoinRequest — Joins a game session
// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/join
struct GameSessionsJoinRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsJoinSessionRequest body;

    explicit GameSessionsJoinRequest(std::string const& session_id, models::ApimodelsJoinSessionRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsSetLeaderRequest — Promotes a member to game session leader
// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leader
struct GameSessionsSetLeaderRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsPromoteLeaderRequest body;

    explicit GameSessionsSetLeaderRequest(std::string const& session_id, models::ApimodelsPromoteLeaderRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsLeaveRequest — Leaves a game session
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leave
struct GameSessionsLeaveRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsLeaveRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsKickRequest — Kicks a member from a game session (leader only)
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick
struct GameSessionsKickRequest {
    // Required fields
    std::string member_id;
    std::string session_id;

    explicit GameSessionsKickRequest(std::string const& member_id, std::string const& session_id)
        : member_id(member_id), session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsGetPasswordRequest — Get password of a password-protected game session.
// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password
struct GameSessionsGetPasswordRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsGetPasswordRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsUpdatePasswordRequest — Update password of a password-protected game session.
// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password
struct GameSessionsUpdatePasswordRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsUpdatePasswordRequest body;

    explicit GameSessionsUpdatePasswordRequest(std::string const& session_id, models::ApimodelsUpdatePasswordRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsRejectInvitationRequest — Rejects a game session invitation
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/reject
struct GameSessionsRejectInvitationRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsRejectInvitationRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsGetDedicatedServerSecretRequest — Retrieves the server secret for a game session
// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/secret
struct GameSessionsGetDedicatedServerSecretRequest {
    // Required fields
    std::string session_id;

    explicit GameSessionsGetDedicatedServerSecretRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsCancelInvitationRequest — Cancels a game session invitation
// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/users/{userId}/cancel
struct GameSessionsCancelInvitationRequest {
    // Required fields
    std::string session_id;
    std::string user_id;

    explicit GameSessionsCancelInvitationRequest(std::string const& session_id, std::string const& user_id)
        : session_id(session_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsListMyRequest — Retrieves a list of the current user's game sessions
// GET /session/v1/public/namespaces/{namespace}/users/me/gamesessions
struct GameSessionsListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> status;
};

// GameSessionsResource handles public-scoped game-sessions operations.
class GameSessionsResource {
public:
    explicit GameSessionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameSessionsResource(GameSessionsResource const&) = delete;
    GameSessionsResource(GameSessionsResource&&) = default;
    auto operator=(GameSessionsResource const&) -> GameSessionsResource& = delete;
    auto operator=(GameSessionsResource&&) -> GameSessionsResource& = default;
    ~GameSessionsResource() = default;

    /// create — Creates a game session
    ///
    /// Create a game session.
    /// Session configuration "name" is mandatory, the service takes the following values from the session template if not provided in the request:
    /// - type
    /// - joinability
    /// - autoJoin. If enabled (set to true), players provided in the request will automatically joined the initial game session creation. Game session will not send any invite and players dont need to act upon it.
    /// - minPlayers
    /// - maxPlayers
    /// - inviteTimeout
    /// - inactiveTimeout
    /// - attributes
    /// - dsSource
    /// - tieTeamsSessionLifetime
    /// - matchPool
    /// - clientVersion
    /// - deployment
    /// - serverName
    /// - textChat
    /// - autoJoin
    /// - requestedRegions
    /// - preferredClaimKeys
    /// - fallbackClaimKeys
    /// - customURLGRPC
    ///
    /// When the tieTeamsSessionLifetime is true, the lifetime of any partyId inside the teams attribute ties to the game session.
    /// Only applies when the teams partyId is a game session.
    ///
    /// Session has 2 fields for user status: "status" and "statusV2". The "status" is there for backward-compatibility, so we encourage relying on "statusV2" for the more current statuses.
    /// User statuses:
    /// 1. INVITED: by default, to join a session (except session with OPEN joinability or if session configuration has "autoJoin" sets to True) a user will receive an invite. The invitee will have the chance to respond within "inviteTimeout" which you can configure through session configuration.
    /// 2. TIMEOUT: when the service invites a user to a session, the user receives a notification. Unless "disableResendInvite" sets to True in the session configuration, the user will also receive invite reminder every 30s until they respond to the invite.
    /// 3. REJECTED: when a user rejects an invite. To rejoin an INVITE_ONLY session, they will need to be re-invited and accept the invite.
    /// 4. JOINED: there are few ways of a user to join a session, by invite, direct join (depends on session joinability) or join by code. upon invite, once a user accepts an invite, their status changes to JOINED.
    /// 5. LEFT: user can leave a session. in case of party, a user can only be in 1 party at a time. therefore when they decide to create or join another party, they will be automatically removed from their initial party and their status will be changed to LEFT.
    /// 6. KICKED: only party leader can kick a member.
    /// 7. DISCONNECTED: if user still have reserved seat in the session and they disconnect lobby websocket, their status in the session will be changed to DISCONNECTED and field the previousStatus field contains the member's status before they disconnected. the user will be given chance to reconnect within "inactiveTimeout" which you can configure through session configuration.
    /// 8. CONNECTED: when a user reconnect their lobby websocket, their status will change from DISCONNECTED to CONNECTED, only if they previously JOINED session. if they were on INVITED state before the disconnect happened, the user's status will return back to INVITED after they reconnect.
    /// 9. DROPPED: when "inactiveTimeout" is due and user never re-establish their websocket connection, we will drop them from the session.
    /// 10. TERMINATED: only applies to game session. If a game session (match) is ended, DS will end/delete the session and we will mark all remaining users' status to be TERMINATED.
    /// 11. CANCELLED: when a session joinability changes to CLOSED, any remaining invites will be canceled.
    ///
    /// User is considered as active if they're present in the session, which their status either CONNECTED or JOINED.
    /// User has a reserved seat in the session if their status either INVITED, JOINED, CONNECTED, DISCONNECTED. When user's' status change to other than these mentioned statuses, we will release the seat for other players to occupy.
    ///
    /// Managing the relation between session and lobby websocket connection:
    /// - Session relies on lobby to consider player's connection health to our backend. therefore a disruption to lobby websocket will be reflected in the user's status in all of their session(s).
    /// - If user still have a reserved seat in the session and they disconnect lobby websocket, their status in session(s) will be changed to DISCONNECTED and field the previousStatus field contains the member's status before they disconnected. This The previousStatus field tracks the member's status before disconnect; it clears once they reconnect.
    /// - If the disconnected user is the leader of the session they're disconnected from, we will wait until "leaderElectionGracePeriod" is due, to promote the next oldest member as the new leader of the session. You can configure "leaderElectionGracePeriod" through session configuration.
    /// - The user will be given chance to reconnect within "inactiveTimeout" which you can configure through session configuration. If until "inactiveTimeout" is due and the user doesn't reconnect their websocket, they will be removed from session and their status will change to DROPPED. If the dropped user was the leader of the session, we will promote the next oldest member as leader.
    /// - By default, we will update user's status to what it was before disconnect, when the user reconnects lobby websocket, unless "manualRejoin" sets to True in the session configuration. When "manualRejoin" is enabled, after lobby websocket reconnect, the game client will need to manually invoke join session again to rejoin the session.
    /// - If the user was on INVITED state before the disconnect happened, the user's status will return back to INVITED after they reconnect.
    ///
    /// When the session type is a DS, a DS creation request will be sent if number of active players reaches session's minPlayers.
    /// Session service has several DSInformation status to track DS request to DS providers:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers therefore DS has not yet requested.
    /// - REQUESTED: DS is being requested to DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, if you delete the game session, the DS request will be canceled.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it will terminate itself.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, so we encourage relying on "statusV2" for the more current statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request will be put in queue if they dont have available buffers, and DSMC will let the service knows when they finished spinning it up. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" only applicable for DSMC.
    ///
    /// By default, DS requests are sent to DSMC, but if dsSource is set to "AMS":
    /// - A DS will be requested from AMS instead of DSMC.
    /// - The server will be chosen based on a set of claim keys, in order of preference, to match with fleets.
    /// - The claim key list is built build from the preferredClaimKeys, fallbackClaimKeys, and clientVersion as follows:
    /// [preferredClaimKeys.., clientVersion, fallbackClaimKeys...]
    /// - ttlHours is how long the session will active, only non persistent can use this, max value is 168 hours
    /// for session override, refer to the session customization documentation.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `resolveMaxActiveSession`: If true, instead of returning an error when the initial members with status 'JOINED' (AutoJoin) have reached the active session limit, this operation returns success, and those members will become 'INVITED'
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesession
    [[nodiscard]] auto create(
        GameSessionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesession");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.resolve_max_active_session.has_value())
                builder = builder.with_query_param("resolveMaxActiveSession", req.resolve_max_active_session.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_filtered — Queries game sessions using attribute filters
    ///
    /// Query game sessions.
    ///
    /// By default, the service returns a list of available game sessions (joinability: open).
    /// Session service tracks DS requests to DS providers using these DSInformation status values:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers, so the service has not yet requested a DS.
    /// - REQUESTED: the service is requesting a DS from DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, deleting the game session cancels the DS request.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it shuts itself down.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request is queued when no buffers are available, and DSMC notifies the service when the DS is ready. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" values apply only to DSMC.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions
    [[nodiscard]] auto list_filtered(
        GameSessionsListFilteredRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// join_by_code — Joins a game session using an invite code
    ///
    /// Join a session by code. The user can join a session as long as the code is valid
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions/join/code
    [[nodiscard]] auto join_by_code(
        GameSessionsJoinByCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/join/code");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_pod — Retrieves a game session by server pod name
    ///
    /// Retrieves game session details by pod name.
    /// Session service tracks DS requests to DS providers using these DSInformation status values:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers, so the service has not yet requested a DS.
    /// - REQUESTED: the service is requesting a DS from DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, deleting the game session cancels the DS request.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it shuts itself down.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request is queued when no buffers are available, and DSMC notifies the service when the DS is ready. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" values apply only to DSMC.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `podName`: Name of the dedicated server pod.
    ///
    /// GET /session/v1/public/namespaces/{namespace}/gamesessions/servers/{podName}
    [[nodiscard]] auto get_pod(
        GameSessionsGetPodRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/servers/{podName}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("podName", req.pod_name);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a game session
    ///
    /// Get game session detail.
    /// Session will only be accessible from active players in the session, and client with the permission, except when joinability is OPEN.
    /// Session service tracks DS requests to DS providers using these DSInformation status values:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers, so the service has not yet requested a DS.
    /// - REQUESTED: the service is requesting a DS from DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, deleting the game session cancels the DS request.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it shuts itself down.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request is queued when no buffers are available, and DSMC notifies the service when the DS is ready. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" values apply only to DSMC.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
    [[nodiscard]] auto get(
        GameSessionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set — Updates a game session
    ///
    /// Updates a game session, this operation overwrites stored game session data.
    /// To update only specified fields, please use the Patch Game Session operation:
    /// method : PATCH
    /// - ttlHours is how long the session remains active, only non persistent can use this, max value is 168 hours
    /// To update DS attributes (clientVersion, deployment, requestedRegions) these take effect only before any DS request; otherwise the service ignores them.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
    [[nodiscard]] auto set(
        GameSessionsSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a game session
    ///
    /// Permanently removes the specified game session.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
    [[nodiscard]] auto delete_(
        GameSessionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// update — Applies partial field updates to the specified game session
    ///
    /// Update specified fields from game session data.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}
    [[nodiscard]] auto update(
        GameSessionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_backfill — Updates the backfill ticket ID for a game session
    ///
    /// Update game session backfill ticket id. Will override game session backfill ticket based on given request parameter
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/backfill
    [[nodiscard]] auto update_backfill(
        GameSessionsUpdateBackfillRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/backfill");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_code — Generates an invite code for a game session
    ///
    /// Generate a new code for the game session. Only leader can generate a code.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code
    [[nodiscard]] auto generate_code(
        GameSessionsGenerateCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_code — Revokes the game session invite code
    ///
    /// Revoke code of the game session. Only leader can revoke a code.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code
    [[nodiscard]] auto revoke_code(
        GameSessionsRevokeCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// invite — Invites a user to a game session
    ///
    /// Invite a user to a game session.
    /// platformID represents the native platform of the invitee. returns the corresponding native platform user ID.
    /// supported platforms:
    /// - STEAM
    /// - XBOX
    /// - PSN
    /// Metadata is optional parameter sent with the invitation notification but not permanently stored in the game session.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/invite
    [[nodiscard]] auto invite(
        GameSessionsInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/invite");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// join — Joins a game session
    ///
    /// Adds the current user to the specified game session.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/join
    [[nodiscard]] auto join(
        GameSessionsJoinRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/join");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_leader — Promotes a member to game session leader
    ///
    /// Promote game session member to become the new game session leader.
    ///
    /// Supported callers:
    /// - User (game session member) who is the current leader of the game session
    /// - Game Client
    /// - Dedicated Server (DS)
    ///
    /// Promotes the leader candidate meeting the following criteria:
    /// - Leader candidate is a member of the game session
    /// - Leader candidate has a "CONNECTED" or "JOINED" status
    /// - If the leader candidate is the current leader, then no promotion occurs
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leader
    [[nodiscard]] auto set_leader(
        GameSessionsSetLeaderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leader");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// leave — Leaves a game session
    ///
    /// Removes the current user from the specified game session.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leave
    [[nodiscard]] auto leave(
        GameSessionsLeaveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/leave");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// kick — Kicks a member from a game session (leader only)
    ///
    /// Kick member from a game session, only leader can kick member.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `memberId`: User ID of the member to kick.
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick
    [[nodiscard]] auto kick(
        GameSessionsKickRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick");
            builder = builder.with_path_param("memberId", req.member_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// get_password — Get password of a password-protected game session.
    ///
    /// Get the plaintext password of a PASSWORD_PROTECTED game session. Only active members of the session may call this endpoint.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: session ID
    ///
    /// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password
    [[nodiscard]] auto get_password(
        GameSessionsGetPasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGetPasswordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGetPasswordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGetPasswordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_password — Update password of a password-protected game session.
    ///
    /// Update the password of a PASSWORD_PROTECTED game session. Only the session leader may call this endpoint.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: session ID
    ///
    /// PUT /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password
    [[nodiscard]] auto update_password(
        GameSessionsUpdatePasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/password");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// reject_invitation — Rejects a game session invitation
    ///
    /// Reject a game session invitation.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/reject
    [[nodiscard]] auto reject_invitation(
        GameSessionsRejectInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/reject");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// get_dedicated_server_secret — Retrieves the server secret for a game session
    ///
    /// Returns the session secret for use by the game client
    /// constraints
    /// - EnableSecret = true
    /// - Type = "DS"
    /// - the service returns a secret only if enableSecret is true and type is DS
    ///
    /// if enableSecret = false
    /// - the service returns an empty secret as 200 OK
    ///
    /// Expected caller of this API
    /// - Game Client to get server secret
    ///
    /// In the Response you will get following:
    /// 200 OK returns the secret string.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:SECRET [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// GET /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/secret
    [[nodiscard]] auto get_dedicated_server_secret(
        GameSessionsGetDedicatedServerSecretRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsServerSecret, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsServerSecret, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/secret");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsServerSecret>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// cancel_invitation — Cancels a game session invitation
    ///
    /// Cancel a game session invitation.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:GAME:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/users/{userId}/cancel
    [[nodiscard]] auto cancel_invitation(
        GameSessionsCancelInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/gamesessions/{sessionId}/users/{userId}/cancel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_path_param("userId", req.user_id);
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

    /// list_my — Retrieves a list of the current user's game sessions
    ///
    /// Query user's game sessions.
    /// By default, the API returns a list of the user's active game sessions (INVITED,JOINED,CONNECTED).
    ///
    /// Session service tracks DS requests to DS providers using these DSInformation status values:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers, so the service has not yet requested a DS.
    /// - REQUESTED: the service is requesting a DS from DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, if you delete the game session, the service cancels the DS request.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it will terminate itself.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request will be put in queue if they dont have available buffers, and DSMC will let the service knows when they finished spinning it up. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" only applicable for DSMC.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: createdAt (default), updatedAt
    /// - `status`: Game session status to filter. supported status: INVITED,JOINED,CONNECTED
    ///
    /// GET /session/v1/public/namespaces/{namespace}/users/me/gamesessions
    [[nodiscard]] auto list_my(
        GameSessionsListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/me/gamesessions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// GameSessionsGetActiveRequest — Retrieves the active session for a member in a configuration
// GET /session/v1/admin/namespaces/{namespace}/configurations/{name}/memberactivesession/{userId}
struct GameSessionsGetActiveRequest {
    // Required fields
    std::string name;
    std::string user_id;

    explicit GameSessionsGetActiveRequest(std::string const& name, std::string const& user_id)
        : name(name), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsReconcileActiveCountRequest — Reconciles the max active session count for a configuration template
// POST /session/v1/admin/namespaces/{namespace}/configurations/{name}/reconcile
struct GameSessionsReconcileActiveCountRequest {
    // Required fields
    std::string name;
    models::ModelsRequestReconcileMaxActiveSession body;

    explicit GameSessionsReconcileActiveCountRequest(std::string const& name, models::ModelsRequestReconcileMaxActiveSession const& body)
        : name(name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsListRequest — Lists all game sessions in the namespace
// GET /session/v1/admin/namespaces/{namespace}/gamesessions
struct GameSessionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> configuration_name;
    std::optional<std::string> ds_pod_name;
    std::optional<std::string> from_time;
    std::optional<std::string> game_mode;
    std::optional<std::string> is_persistent;
    std::optional<std::string> is_soft_deleted;
    std::optional<std::string> joinability;
    std::optional<int64_t> limit;
    std::optional<std::string> match_pool;
    std::optional<std::string> member_id;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> session_id;
    std::optional<std::string> status;
    std::optional<std::string> status_v2;
    std::optional<std::string> to_time;
};

// GameSessionsListFilteredRequest — Queries game sessions using attribute filters
// POST /session/v1/admin/namespaces/{namespace}/gamesessions
struct GameSessionsListFilteredRequest {
    // Required fields
    std::map<std::string, nlohmann::json> body;

    explicit GameSessionsListFilteredRequest(std::map<std::string, nlohmann::json> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsBulkDeleteRequest — Deletes game sessions in bulk
// DELETE /session/v1/admin/namespaces/{namespace}/gamesessions/bulk
struct GameSessionsBulkDeleteRequest {
    // Required fields
    models::ApimodelsDeleteBulkGameSessionRequest body;

    explicit GameSessionsBulkDeleteRequest(models::ApimodelsDeleteBulkGameSessionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsSetDedicatedServerReadyRequest — Sets the DS as ready to accept connections
// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/ds
struct GameSessionsSetDedicatedServerReadyRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsSetDSReadyRequest body;

    explicit GameSessionsSetDedicatedServerReadyRequest(std::string const& session_id, models::ApimodelsSetDSReadyRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsUpdateDedicatedServerRequest — Updates DS information for a game session asynchronous process
// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/dsinformation
struct GameSessionsUpdateDedicatedServerRequest {
    // Required fields
    std::string session_id;
    models::ApimodelsUpdateGamesessionDSInformationRequest body;

    explicit GameSessionsUpdateDedicatedServerRequest(std::string const& session_id, models::ApimodelsUpdateGamesessionDSInformationRequest const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsKickRequest — Kicks a member from a game session
// DELETE /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick
struct GameSessionsKickRequest {
    // Required fields
    std::string member_id;
    std::string session_id;

    explicit GameSessionsKickRequest(std::string const& member_id, std::string const& session_id)
        : member_id(member_id), session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsUpdateMemberRequest — Updates the status of a game session member
// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/status/{statusType}
struct GameSessionsUpdateMemberRequest {
    // Required fields
    std::string member_id;
    std::string session_id;
    std::string status_type;

    explicit GameSessionsUpdateMemberRequest(std::string const& member_id, std::string const& session_id, std::string const& status_type)
        : member_id(member_id), session_id(session_id), status_type(status_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// GameSessionsListNativeRequest — Lists native sessions in the namespace
// GET /session/v1/admin/namespaces/{namespace}/native-sessions
struct GameSessionsListNativeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
};

// GameSessionsResource handles admin-scoped game-sessions operations.
class GameSessionsResource {
public:
    explicit GameSessionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    GameSessionsResource(GameSessionsResource const&) = delete;
    GameSessionsResource(GameSessionsResource&&) = default;
    auto operator=(GameSessionsResource const&) -> GameSessionsResource& = delete;
    auto operator=(GameSessionsResource&&) -> GameSessionsResource& = default;
    ~GameSessionsResource() = default;

    /// get_active — Retrieves the active session for a member in a configuration
    ///
    /// Returns the active session for the specified user in the given configuration template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the configuration template.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/configurations/{name}/memberactivesession/{userId}
    [[nodiscard]] auto get_active(
        GameSessionsGetActiveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsMemberActiveSession, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsMemberActiveSession, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations/{name}/memberactivesession/{userId}");
            builder = builder.with_path_param("name", req.name);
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
                return nlohmann::json::parse(resp.body).get<models::ModelsMemberActiveSession>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reconcile_active_count — Reconciles the max active session count for a configuration template
    ///
    /// Reconciles the max active session count for the given configuration template.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the configuration template to reconcile.
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/admin/namespaces/{namespace}/configurations/{name}/reconcile
    [[nodiscard]] auto reconcile_active_count(
        GameSessionsReconcileActiveCountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations/{name}/reconcile");
            builder = builder.with_path_param("name", req.name);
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

    /// list — Lists all game sessions in the namespace
    ///
    /// Returns all game sessions in the namespace. Supports filtering by configuration, status, joinability, and member. Use offset and limit parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `configurationName`: Configuration template name
    /// - `dsPodName`: Pod name of a dedicated server
    /// - `fromTime`: Beginning of game session creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    /// - `gameMode`: Game mode to filter results by.
    /// - `isPersistent`: Game session is Persistent. supported: TRUE, FALSE
    /// - `isSoftDeleted`: Game session is soft deleted. supported: TRUE, FALSE
    /// - `joinability`: Game session joinability to filter. joinability types: OPEN,CLOSED,INVITE_ONLY,FRIENDS_OF_MEMBERS,FRIENDS_OF_LEADER,FRIENDS_OF_FRIENDS
    /// - `limit`: Number of results to return
    /// - `matchPool`: Matchmaking pool
    /// - `memberID`: Member user ID
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: createdAt (default), updatedAt
    /// - `sessionID`: Game session ID
    /// - `status`: Game session status to filter. supported status: NEED_TO_REQUEST,REQUESTED,AVAILABLE,FAILED_TO_REQUEST,DS_ERROR,PREPARING
    /// - `statusV2`: Game session status to filter. supported status: NEED_TO_REQUEST,REQUESTED,AVAILABLE,FAILED_TO_REQUEST,UNKNOWN,ENDED,DS_ERROR,PREPARING,DS_CANCELLED
    /// - `toTime`: End of game session creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/gamesessions
    [[nodiscard]] auto list(
        GameSessionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.configuration_name.has_value())
                builder = builder.with_query_param("configurationName", req.configuration_name.value());
            if (req.ds_pod_name.has_value())
                builder = builder.with_query_param("dsPodName", req.ds_pod_name.value());
            if (req.from_time.has_value())
                builder = builder.with_query_param("fromTime", req.from_time.value());
            if (req.game_mode.has_value())
                builder = builder.with_query_param("gameMode", req.game_mode.value());
            if (req.is_persistent.has_value())
                builder = builder.with_query_param("isPersistent", req.is_persistent.value());
            if (req.is_soft_deleted.has_value())
                builder = builder.with_query_param("isSoftDeleted", req.is_soft_deleted.value());
            if (req.joinability.has_value())
                builder = builder.with_query_param("joinability", req.joinability.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.match_pool.has_value())
                builder = builder.with_query_param("matchPool", req.match_pool.value());
            if (req.member_id.has_value())
                builder = builder.with_query_param("memberID", req.member_id.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.session_id.has_value())
                builder = builder.with_query_param("sessionID", req.session_id.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.status_v2.has_value())
                builder = builder.with_query_param("statusV2", req.status_v2.value());
            if (req.to_time.has_value())
                builder = builder.with_query_param("toTime", req.to_time.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_filtered — Queries game sessions using attribute filters
    ///
    /// Query game sessions by admin.
    ///
    /// By default, the service returns a list of available game sessions (joinability: open).
    /// Session service tracks DS requests to DS providers using these DSInformation status values:
    /// - NEED_TO_REQUEST: number of active players hasn't reached session's minPlayers, so the service has not yet requested a DS.
    /// - REQUESTED: the service is requesting a DS from DSMC.
    /// - PREPARING: DS needs to call manual set ready for the game session
    /// - AVAILABLE: DS is ready to use. The DSMC status for this DS is either READY/BUSY.
    /// - FAILED_TO_REQUEST: DSMC fails to spin up a DS for session.
    /// - DS_ERROR: DS provider fails to spin up the DS or the DS itself becomes unreachable
    /// - DS_CANCELLED: when DSMC is preparing the DS, DSMC will give a temporary DS. In this phase, deleting the game session cancels the DS request.
    /// - ENDED: when a game session (match) has finished and DS has done its job, it shuts itself down.
    /// - UNKNOWN: if any unknown DS status is detected.
    /// DSInformation has 2 fields for DS status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    /// DS Source can be DSMC, AMS or custom. In DSMC, a DS request is queued when no buffers are available, and DSMC notifies the service when the DS is ready. While AMS doesn't have a concept of queue. Therefore some "DSInformation.statusV2" values apply only to DSMC.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/admin/namespaces/{namespace}/gamesessions
    [[nodiscard]] auto list_filtered(
        GameSessionsListFilteredRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGameSessionQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsGameSessionQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete — Deletes game sessions in bulk
    ///
    /// Permanently removes multiple game sessions in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/gamesessions/bulk
    [[nodiscard]] auto bulk_delete(
        GameSessionsBulkDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsDeleteBulkGameSessionsAPIResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsDeleteBulkGameSessionsAPIResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsDeleteBulkGameSessionsAPIResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_dedicated_server_ready — Sets the DS as ready to accept connections
    ///
    /// When ds_manual_set_ready is true in the session template, the DS must call this operation to notify game clients that it accepts connections.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/ds
    [[nodiscard]] auto set_dedicated_server_ready(
        GameSessionsSetDedicatedServerReadyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/ds");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// update_dedicated_server — Updates DS information for a game session asynchronous process
    ///
    /// Updates DS information for a game session. Used in the custom DS asynchronous flow and called after the service receives a response from the async RPC.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/dsinformation
    [[nodiscard]] auto update_dedicated_server(
        GameSessionsUpdateDedicatedServerRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/dsinformation");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// kick — Kicks a member from a game session
    ///
    /// Kick member from a game session.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [DELETE]
    ///
    /// Request fields:
    ///
    /// - `memberId`: User ID of the member to kick.
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick
    [[nodiscard]] auto kick(
        GameSessionsKickRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/kick");
            builder = builder.with_path_param("memberId", req.member_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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

    /// update_member — Updates the status of a game session member
    ///
    /// Update a game session member status.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:GAME [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `memberId`: User ID of the game session member.
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    /// - `statusType`: Member status to set. Valid values: INVITED, REJECTED, JOINED, LEFT. Lowercase values are automatically converted to uppercase.
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/status/{statusType}
    [[nodiscard]] auto update_member(
        GameSessionsUpdateMemberRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsUpdateGameSessionMemberStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsUpdateGameSessionMemberStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/gamesessions/{sessionId}/members/{memberId}/status/{statusType}");
            builder = builder.with_path_param("memberId", req.member_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
            builder = builder.with_path_param("statusType", req.status_type);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsUpdateGameSessionMemberStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_native — Lists native sessions in the namespace
    ///
    /// Returns native platform sessions in the namespace. Use offset and limit parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:NATIVE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Order of the result by createdAt. Supported: desc (default), asc
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/native-sessions
    [[nodiscard]] auto list_native(
        GameSessionsListNativeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsNativeSessionPagingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsNativeSessionPagingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/native-sessions");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsNativeSessionPagingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_GAME_SESSIONS_RESOURCE_H_