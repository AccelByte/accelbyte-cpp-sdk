// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_PARTIES_RESOURCE_H_
#define ACCELBYTE_SESSION_PARTIES_RESOURCE_H_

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

// PartiesJoinByCodeRequest — Joins a party using an invite code
// POST /session/v1/public/namespaces/{namespace}/parties/users/me/join/code
struct PartiesJoinByCodeRequest {
    // Required fields
    models::ApimodelsJoinByCodeRequest body;

    explicit PartiesJoinByCodeRequest(models::ApimodelsJoinByCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesGetRequest — Retrieves party details
// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}
struct PartiesGetRequest {
    // Required fields
    std::string party_id;

    explicit PartiesGetRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesSetRequest — Updates a party
// PUT /session/v1/public/namespaces/{namespace}/parties/{partyId}
struct PartiesSetRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsUpdatePartyRequest body;

    explicit PartiesSetRequest(std::string const& party_id, models::ApimodelsUpdatePartyRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesUpdateRequest — Applies partial field updates to the specified party
// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}
struct PartiesUpdateRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsUpdatePartyRequest body;

    explicit PartiesUpdateRequest(std::string const& party_id, models::ApimodelsUpdatePartyRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesGenerateCodeRequest — Generates an invite code for a party
// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/code
struct PartiesGenerateCodeRequest {
    // Required fields
    std::string party_id;

    explicit PartiesGenerateCodeRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesRevokeCodeRequest — Revokes the party invite code
// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/code
struct PartiesRevokeCodeRequest {
    // Required fields
    std::string party_id;

    explicit PartiesRevokeCodeRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesInviteRequest — Invites a user to a party
// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/invite
struct PartiesInviteRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsSessionInviteRequest body;

    explicit PartiesInviteRequest(std::string const& party_id, models::ApimodelsSessionInviteRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesSetLeaderRequest — Promotes a new party leader for the specified party
// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/leader
struct PartiesSetLeaderRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsPromoteLeaderRequest body;

    explicit PartiesSetLeaderRequest(std::string const& party_id, models::ApimodelsPromoteLeaderRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesGetPasswordRequest — Get password of a password-protected party.
// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}/password
struct PartiesGetPasswordRequest {
    // Required fields
    std::string party_id;

    explicit PartiesGetPasswordRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesUpdatePasswordRequest — Update password of a password-protected party.
// PUT /session/v1/public/namespaces/{namespace}/parties/{partyId}/password
struct PartiesUpdatePasswordRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsUpdatePasswordRequest body;

    explicit PartiesUpdatePasswordRequest(std::string const& party_id, models::ApimodelsUpdatePasswordRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesJoinRequest — Joins a party by invitation or open joinability
// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/join
struct PartiesJoinRequest {
    // Required fields
    std::string party_id;
    models::ApimodelsJoinSessionRequest body;

    explicit PartiesJoinRequest(std::string const& party_id, models::ApimodelsJoinSessionRequest const& body)
        : party_id(party_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesLeaveRequest — Leaves the specified party
// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/leave
struct PartiesLeaveRequest {
    // Required fields
    std::string party_id;

    explicit PartiesLeaveRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesRejectInvitationRequest — Rejects an invitation to the specified party
// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/reject
struct PartiesRejectInvitationRequest {
    // Required fields
    std::string party_id;

    explicit PartiesRejectInvitationRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesCancelInvitationRequest — Cancels a pending invitation for the specified user
// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/cancel
struct PartiesCancelInvitationRequest {
    // Required fields
    std::string party_id;
    std::string user_id;

    explicit PartiesCancelInvitationRequest(std::string const& party_id, std::string const& user_id)
        : party_id(party_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesKickRequest — Kicks the specified player from the party
// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/kick
struct PartiesKickRequest {
    // Required fields
    std::string party_id;
    std::string user_id;

    explicit PartiesKickRequest(std::string const& party_id, std::string const& user_id)
        : party_id(party_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesCreateRequest — Creates a new party and adds the requester as leader
// POST /session/v1/public/namespaces/{namespace}/party
struct PartiesCreateRequest {
    // Required fields
    models::ApimodelsCreatePartyRequest body;

    explicit PartiesCreateRequest(models::ApimodelsCreatePartyRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesListMyRequest — Retrieves a list of the current user's parties
// GET /session/v1/public/namespaces/{namespace}/users/me/parties
struct PartiesListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> status;
};

// PartiesResource handles public-scoped parties operations.
class PartiesResource {
public:
    explicit PartiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PartiesResource(PartiesResource const&) = delete;
    PartiesResource(PartiesResource&&) = default;
    auto operator=(PartiesResource const&) -> PartiesResource& = delete;
    auto operator=(PartiesResource&&) -> PartiesResource& = default;
    ~PartiesResource() = default;

    /// join_by_code — Joins a party using an invite code
    ///
    /// Join a party by code. The user can join a party as long as the code is valid
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/parties/users/me/join/code
    [[nodiscard]] auto join_by_code(
        PartiesJoinByCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/users/me/join/code");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves party details
    ///
    /// Returns details for the specified party, including members and configuration.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to retrieve.
    ///
    /// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}
    [[nodiscard]] auto get(
        PartiesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set — Updates a party
    ///
    /// Updates party data, this operation overwrites the stored party data.
    ///
    /// Only the party's leader can update the join type.
    /// To update only specified fields, please use the Patch Party operation:
    /// method: PATCH
    ///
    /// Reserved attributes key:
    /// 1. preference: used to store preference of the leader and this is non-replaceable to keep the initial behavior of
    /// the session regardless the leader changes.
    /// 2. NATIVESESSIONTITLE: used for session sync, to define name of session displayed on PlayStation system UI.
    /// - ttlHours is how long the session will active, max value is 168 hours
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to update.
    ///
    /// PUT /session/v1/public/namespaces/{namespace}/parties/{partyId}
    [[nodiscard]] auto set(
        PartiesSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Applies partial field updates to the specified party
    ///
    /// Update specified fields from party data. Note: Only the party's leader can update the join type.
    ///
    /// Reserved attributes key:
    /// 1. preference: used to store preference of the leader and this is non-replaceable to keep the initial behavior of
    /// the session regardless the leader changes.
    /// 2. NATIVESESSIONTITLE: used for session sync, to define name of session displayed on PlayStation system UI.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to update.
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}
    [[nodiscard]] auto update(
        PartiesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_code — Generates an invite code for a party
    ///
    /// Generate a new code for the party. Only leader can generate a code.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to generate invite code for.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/code
    [[nodiscard]] auto generate_code(
        PartiesGenerateCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_code — Revokes the party invite code
    ///
    /// Revoke code of the party. Only leader can revoke a code.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to revoke invite code for.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/code
    [[nodiscard]] auto revoke_code(
        PartiesRevokeCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/code");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// invite — Invites a user to a party
    ///
    /// Invite a user to a party.
    /// platformID represents the native platform of the invitee. returns the corresponding native platform user ID.
    /// supported platforms:
    /// - STEAM
    /// - XBOX
    /// - PSN
    /// Metadata is optional parameter sent with the invitation notification but not permanently stored in the party.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID to invite the user to.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/invite
    [[nodiscard]] auto invite(
        PartiesInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsSessionInviteResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsSessionInviteResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/invite");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsSessionInviteResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_leader — Promotes a new party leader for the specified party
    ///
    /// Promotes a party member to be a party leader. Only leader can promote a new leader.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/leader
    [[nodiscard]] auto set_leader(
        PartiesSetLeaderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/leader");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_password — Get password of a password-protected party.
    ///
    /// Get the plaintext password of a PASSWORD_PROTECTED party. Only active members of the party may call this endpoint.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `partyId`: Party ID
    ///
    /// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}/password
    [[nodiscard]] auto get_password(
        PartiesGetPasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsGetPasswordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsGetPasswordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/password");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// update_password — Update password of a password-protected party.
    ///
    /// Update the password of a PASSWORD_PROTECTED party. Only the party leader may call this endpoint.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `partyId`: Party ID
    ///
    /// PUT /session/v1/public/namespaces/{namespace}/parties/{partyId}/password
    [[nodiscard]] auto update_password(
        PartiesUpdatePasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/password");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// join — Joins a party by invitation or open joinability
    ///
    /// Join a party. The user can join a party by accepting an invitation, or join any party with an "open" joinable setting.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    ///
    /// POST /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/join
    [[nodiscard]] auto join(
        PartiesJoinRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/join");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// leave — Leaves the specified party
    ///
    /// Removes the current user from the specified party.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/leave
    [[nodiscard]] auto leave(
        PartiesLeaveRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/leave");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// reject_invitation — Rejects an invitation to the specified party
    ///
    /// Rejects a pending invitation to the specified party for the current user.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/reject
    [[nodiscard]] auto reject_invitation(
        PartiesRejectInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/users/me/reject");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// cancel_invitation — Cancels a pending invitation for the specified user
    ///
    /// Cancels a pending party invitation for the specified user.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/cancel
    [[nodiscard]] auto cancel_invitation(
        PartiesCancelInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/cancel");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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

    /// kick — Kicks the specified player from the party
    ///
    /// Kick a player from a party. Requires invoker to be the party leader.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY:PLAYER [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/kick
    [[nodiscard]] auto kick(
        PartiesKickRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsKickResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsKickResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/users/{userId}/kick");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsKickResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new party and adds the requester as leader
    ///
    /// The service generates a join code automatically when the party is joinable.
    ///
    /// A user can be in 1 party at a time, so the service removes the requester from their previous party (if any) and adds them to this newly created party as leader.
    ///
    /// Session configuration name is optional.
    /// Default configuration name if empty:
    /// {
    /// "name": "default",
    /// "type": "NONE",
    /// "joinability": "OPEN",
    /// "minPlayers": 1,
    /// "maxPlayers": 8,
    /// "inviteTimeout": 60,
    /// "inactiveTimeout": 60,
    /// "textChat": false
    /// }
    /// When the caller provides a session configuration name, the service refers to the template for these empty fields:
    /// - textChat
    /// - minPlayers
    /// - maxPlayers
    /// - inviteTimeout
    /// - inactiveTimeout
    /// - type
    /// - joinability
    /// - configurationName
    /// - attributes
    ///
    /// Supported platforms:
    /// 1. STEAM
    /// 2. PSN
    /// 3. XBOX
    ///
    /// Reserved attributes key:
    /// 1. preference: used to store preference of the leader and this is non-replaceable and keeps the initial behavior of
    /// the session regardless the leader changes.
    /// 2. NATIVESESSIONTITLE: used for session sync, to define name of session displayed on PlayStation system UI.
    ///
    /// Session has 2 fields for user status: "status" and "statusV2". The "status" is there for backward-compatibility, therefore we encourage to just rely on "statusV2" for the more updated statuses.
    ///
    /// User statuses:
    /// 1. INVITED: by default, to join a session (except session with OPEN joinability or if session configuration has "autoJoin" sets to True) a user will receive an invite. The invitee will have the chance to respond within "inviteTimeout" which you can configure through session configuration.
    /// 2. TIMEOUT: when a user is invited to a session, they will receive an invite. Unless "disableResendInvite" sets to True in the session configuration, the user will also receive invite reminder every 30s until they respond to the invite.
    /// 3. REJECTED: when a user rejects an invite. To rejoin an INVITE_ONLY session, they will need to be re-invited and accept the invite.
    /// 4. JOINED: there are few ways of a user to join a session, by invite, direct join (depends on session joinability) or join by code. upon invite, once a user accepts an invite, their status will be changed to JOINED.
    /// 5. LEFT: user can leave a session. in case of party, a user can only be in 1 party at a time. therefore when they decide to create or join another party, they will be automatically removed from their initial party and their status will be changed to LEFT.
    /// 6. KICKED: only party leader can kick a member.
    /// 7. DISCONNECTED: if user still have reserved seat in the session and they disconnect lobby websocket, their status in the session will be changed to DISCONNECTED and field "members.previousStatus" of that user will contains the initial status before they disconnect lobby websocket. the user will be given chance to reconnect within "inactiveTimeout" which you can configure through session configuration.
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
    /// - If user still have a reserved seat in the session and they disconnect lobby websocket, their status in session(s) will be changed to DISCONNECTED and field "members.previousStatus" of that user will contains the initial status before they disconnect lobby websocket. This "members.previousStatus" used to track user's previous status before they disconnect websocket, since we still reserve a seat for them, therefore this field will be empty again after they websocket.
    /// - If the disconnected user is the leader of the session they're disconnected from, we will wait until "leaderElectionGracePeriod" is due, to promote the next oldest member as the new leader of the session. You can configure "leaderElectionGracePeriod" through session configuration.
    /// - The user will be given chance to reconnect within "inactiveTimeout" which you can configure through session configuration. If until "inactiveTimeout" is due and the user doesn't reconnect their websocket, they will be removed from session and their status will change to DROPPED. If the dropped user was the leader of the session, we will promote the next oldest member as leader.
    /// - By default, we will update user's status to what it was before disconnect, when the user reconnects lobby websocket, unless "manualRejoin" sets to True in the session configuration. When "manualRejoin" is enabled, after lobby websocket reconnect, the game client will need to manually invoke join session again to rejoin the session.
    /// - If the user was on INVITED state before the disconnect happened, the user's status will return back to INVITED after they reconnect.
    /// - ttlHours is how long the session will active, max value is 168 hours
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:PARTY [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/public/namespaces/{namespace}/party
    [[nodiscard]] auto create(
        PartiesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartySessionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/party");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartySessionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my — Retrieves a list of the current user's parties
    ///
    /// Query user's parties. By default, API will return a list of user's active parties.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: createdAt (default), updatedAt
    /// - `status`: User status to filter. supported status: INVITED,JOINED,CONNECTED,DISCONNECT
    ///
    /// GET /session/v1/public/namespaces/{namespace}/users/me/parties
    [[nodiscard]] auto list_my(
        PartiesListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartyQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartyQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/users/me/parties");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartyQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// PartiesSearchRequest — Queries parties in the namespace
// GET /session/v1/admin/namespaces/{namespace}/parties
struct PartiesSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> configuration_name;
    std::optional<std::string> from_time;
    std::optional<std::string> is_soft_deleted;
    std::optional<std::string> joinability;
    std::optional<std::string> key;
    std::optional<std::string> leader_id;
    std::optional<int64_t> limit;
    std::optional<std::string> member_id;
    std::optional<std::string> member_status;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
    std::optional<std::string> party_id;
    std::optional<std::string> to_time;
    std::optional<std::string> value;
};

// PartiesBulkDeleteRequest — Deletes parties in bulk
// DELETE /session/v1/admin/namespaces/{namespace}/parties/bulk
struct PartiesBulkDeleteRequest {
    // Required fields
    models::ApimodelsDeleteBulkPartySessionRequest body;

    explicit PartiesBulkDeleteRequest(models::ApimodelsDeleteBulkPartySessionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesSyncNativeRequest — Syncs the user's active party session to the native platform
// POST /session/v1/admin/namespaces/{namespace}/users/{userId}/native-sync
struct PartiesSyncNativeRequest {
    // Required fields
    std::string user_id;

    explicit PartiesSyncNativeRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PartiesResource handles admin-scoped parties operations.
class PartiesResource {
public:
    explicit PartiesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PartiesResource(PartiesResource const&) = delete;
    PartiesResource(PartiesResource&&) = default;
    auto operator=(PartiesResource const&) -> PartiesResource& = delete;
    auto operator=(PartiesResource&&) -> PartiesResource& = default;
    ~PartiesResource() = default;

    /// search — Queries parties in the namespace
    ///
    /// Returns parties in the namespace matching the specified criteria. Use offset and limit parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PARTY [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `configurationName`: Configuration template name
    /// - `fromTime`: Beginning of party creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    /// - `isSoftDeleted`: Game session is soft deleted. supported: TRUE, FALSE
    /// - `joinability`: Game session joinability to filter. joinability types: OPEN,CLOSED,INVITE_ONLY,FRIENDS_OF_MEMBERS,FRIENDS_OF_LEADER,FRIENDS_OF_FRIENDS
    /// - `key`: Attribute key
    /// - `leaderID`: User ID of the party leader to filter by.
    /// - `limit`: Number of results to return
    /// - `memberID`: User ID of the party member to filter by.
    /// - `memberStatus`: Member status to filter by.
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: createdAt (default), updatedAt
    /// - `partyID`: Party ID to filter results by.
    /// - `toTime`: End of party creation time range in RFC 3339 format e.g. 2022-10-21T07:20:50Z
    /// - `value`: Attribute value
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/parties
    [[nodiscard]] auto search(
        PartiesSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsPartyQueryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsPartyQueryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/parties");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.configuration_name.has_value())
                builder = builder.with_query_param("configurationName", req.configuration_name.value());
            if (req.from_time.has_value())
                builder = builder.with_query_param("fromTime", req.from_time.value());
            if (req.is_soft_deleted.has_value())
                builder = builder.with_query_param("isSoftDeleted", req.is_soft_deleted.value());
            if (req.joinability.has_value())
                builder = builder.with_query_param("joinability", req.joinability.value());
            if (req.key.has_value())
                builder = builder.with_query_param("key", req.key.value());
            if (req.leader_id.has_value())
                builder = builder.with_query_param("leaderID", req.leader_id.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.member_id.has_value())
                builder = builder.with_query_param("memberID", req.member_id.value());
            if (req.member_status.has_value())
                builder = builder.with_query_param("memberStatus", req.member_status.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            if (req.party_id.has_value())
                builder = builder.with_query_param("partyID", req.party_id.value());
            if (req.to_time.has_value())
                builder = builder.with_query_param("toTime", req.to_time.value());
            if (req.value.has_value())
                builder = builder.with_query_param("value", req.value.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsPartyQueryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_delete — Deletes parties in bulk
    ///
    /// Permanently removes multiple parties in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:PARTY [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/parties/bulk
    [[nodiscard]] auto bulk_delete(
        PartiesBulkDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsDeleteBulkPartySessionsAPIResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsDeleteBulkPartySessionsAPIResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/parties/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsDeleteBulkPartySessionsAPIResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// sync_native — Syncs the user's active party session to the native platform
    ///
    /// Trigger user's active party session to native platform.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:NATIVE:SYNC [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /session/v1/admin/namespaces/{namespace}/users/{userId}/native-sync
    [[nodiscard]] auto sync_native(
        PartiesSyncNativeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/users/{userId}/native-sync");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_PARTIES_RESOURCE_H_