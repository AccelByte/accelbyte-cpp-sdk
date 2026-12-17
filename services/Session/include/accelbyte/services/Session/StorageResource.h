// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_STORAGE_RESOURCE_H_
#define ACCELBYTE_SESSION_STORAGE_RESOURCE_H_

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

// StorageGetPartyRequest — Retrieves the party session storage data
// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage
struct StorageGetPartyRequest {
    // Required fields
    std::string party_id;

    explicit StorageGetPartyRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertPartyRequest — Updates or inserts party session storage data for the specified user
// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}
struct StorageUpsertPartyRequest {
    // Required fields
    std::string party_id;
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertPartyRequest(std::string const& party_id, std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : party_id(party_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertPartyReservedRequest — Updates or inserts reserved party session storage data for the specified user
// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}/reserved
struct StorageUpsertPartyReservedRequest {
    // Required fields
    std::string party_id;
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertPartyReservedRequest(std::string const& party_id, std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : party_id(party_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertLeaderV1Request — Updates or inserts session storage data for the session leader
// PATCH /session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
struct StorageUpsertLeaderV1Request {
    // Required fields
    std::string session_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertLeaderV1Request(std::string const& session_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertRequest — Updates or inserts session storage data for the specified user
// PATCH /session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
struct StorageUpsertRequest {
    // Required fields
    std::string session_id;
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertRequest(std::string const& session_id, std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpdateLeaderRequest — Replace entire Session Storage Leader.
// PUT /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
struct StorageUpdateLeaderRequest {
    // Required fields
    std::string session_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpdateLeaderRequest(std::string const& session_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertLeaderRequest — Update partial Session Storage Leader.
// PATCH /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
struct StorageUpsertLeaderRequest {
    // Required fields
    std::string session_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertLeaderRequest(std::string const& session_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpdateUserRequest — Replace entire Session Storage User.
// PUT /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
struct StorageUpdateUserRequest {
    // Required fields
    std::string session_id;
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpdateUserRequest(std::string const& session_id, std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageUpsertUserRequest — Update partial Session Storage User.
// PATCH /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
struct StorageUpsertUserRequest {
    // Required fields
    std::string session_id;
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit StorageUpsertUserRequest(std::string const& session_id, std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : session_id(session_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageResource handles public-scoped storage operations.
class StorageResource {
public:
    explicit StorageResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StorageResource(StorageResource const&) = delete;
    StorageResource(StorageResource&&) = default;
    auto operator=(StorageResource const&) -> StorageResource& = delete;
    auto operator=(StorageResource&&) -> StorageResource& = default;
    ~StorageResource() = default;

    /// get_party — Retrieves the party session storage data
    ///
    /// Read Party Session Storage by partyID (with reserved and member).
    /// Contains "reserved" when Update Insert Party Session Reserved Storage User.
    /// Contains "member" when Update Insert Party Session Storage User.
    /// Party Storage example:
    /// ```
    /// {
    /// "reserved": {
    /// "userID1": {"key": "value"},
    /// "userID2": {"key": "value"},
    /// ...
    /// },
    /// "member": {
    /// "userID1": {"key": "value"},
    /// "userID2": {"key": "value"},
    /// ...
    /// }
    /// }
    /// ```
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    ///
    /// GET /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage
    [[nodiscard]] auto get_party(
        StorageGetPartyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/storage");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_party — Updates or inserts party session storage data for the specified user
    ///
    /// Update Insert Party Session Storage User. User can only update or insert their own party storage (non-immutable).
    /// can store generic json
    /// example json can store :
    /// ```
    /// {
    /// "key": "value",
    /// "number": 123,
    /// }
    /// ```
    /// The service stores the data in the "member" storage field
    /// example stored data :
    /// ```
    /// {
    /// "member": {
    /// "userID1": {"key": "value"},
    /// "userID2": {"key": "value"},
    /// ...
    /// }
    /// }
    /// ```
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}
    [[nodiscard]] auto upsert_party(
        StorageUpsertPartyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_party_reserved — Updates or inserts reserved party session storage data for the specified user
    ///
    /// **For Internal Use Only**
    /// Update Insert Party Session Reserved Storage User. User can only update or insert their own reserve storage (non-immutable).
    /// can store generic json
    /// example json can store :
    /// ```
    /// {
    /// "key": "value",
    /// "number": 123,
    /// }
    /// ```
    /// The service stores the data in the "reserved" storage field
    /// example stored data :
    /// ```
    /// {
    /// "reserved": {
    /// "userID1": {"key": "value"},
    /// "userID2": {"key": "value"},
    /// ...
    /// }
    /// }
    /// ```
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Unique identifier of the party, in UUID format.
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}/reserved
    [[nodiscard]] auto upsert_party_reserved(
        StorageUpsertPartyReservedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/parties/{partyId}/storage/users/{userId}/reserved");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("partyId", req.party_id);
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_leader_v1 — Updates or inserts session storage data for the session leader
    ///
    /// Update Insert Session Storage Leader. only Leader can update or insert user session storage data Leader.
    /// can store generic json
    /// example json can store :
    /// {
    /// "leader": {
    /// "leader": 1
    /// },
    /// "data": 123
    /// }
    /// game Admin can update or insert session storage
    /// Session Storage feature only available for Gamesession
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Unique identifier of the game session, in UUID format.
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
    [[nodiscard]] [[deprecated("Deprecated: use upsert_leader() instead. This is API v1, an older version kept for compatibility.")]] auto upsert_leader_v1(
        StorageUpsertLeaderV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert — Updates or inserts session storage data for the specified user
    ///
    /// Update Insert Session Storage User. user can only update or insert user session storage data itself.
    /// can store generic json
    /// example json can store :
    /// {
    /// "storage": {
    /// "storage": 1
    /// },
    /// "data": 123
    /// }
    /// game Admin can update or insert session storage
    /// Session Storage feature only available for Gamesession
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Unique identifier of the game session, in UUID format.
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
    [[nodiscard]] auto upsert(
        StorageUpsertRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v1/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_leader — Replace entire Session Storage Leader.
    ///
    /// Replace entire Session Storage Leader with the request body. No merging is performed.
    ///
    /// 			Leader (regular token): Only the session leader can replace leader storage. Complete replacement.
    /// 			Game Admin (client token): Can replace leader storage. Complete replacement.
    ///
    /// 			PUT semantics: The request body completely replaces the existing storage, no partial updates.
    /// 			Leader storage is separate from per-user storage and identified by session context, not userID.
    /// 			Example request:
    /// 			{
    /// 				&#34;gameState&#34;: {&#34;round&#34;: &#34;2&#34;},
    /// 				&#34;difficulty&#34;: &#34;hard&#34;
    /// 			}
    ///
    /// 			Session Storage feature only available for Gamesession.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: sessionID
    ///
    /// PUT /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
    [[nodiscard]] auto update_leader(
        StorageUpdateLeaderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_leader — Update partial Session Storage Leader.
    ///
    /// Update partial Session Storage Leader. Performs selective merge with existing leader storage data.
    ///
    /// 			Leader (regular token): Only the session leader can update leader storage. Merges patch with existing data, nil values delete keys.
    /// 			Game Admin (client token): Can update leader storage. Merges patch with existing data, nil values delete keys.
    ///
    /// 			Deep merge: Nested objects are recursively merged, not replaced. Absent keys in patch are preserved in storage.
    /// 			Leader storage is separate from per-user storage and identified by session context, not userID.
    /// 			Example patch:
    /// 			{
    /// 				&#34;gameState&#34;: {&#34;round&#34;: &#34;2&#34;},
    /// 				&#34;difficulty&#34;: null
    /// 			}
    ///
    /// 			Session Storage feature only available for Gamesession.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: sessionID
    ///
    /// PATCH /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader
    [[nodiscard]] auto upsert_leader(
        StorageUpsertLeaderRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/leader");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_user — Replace entire Session Storage User.
    ///
    /// Replace entire Session Storage User with the request body. No merging is performed.
    ///
    /// 			User (regular token): Can only replace own user session storage. Complete replacement.
    /// 			Game Admin (client token): Can replace any user&#39;s session storage. Complete replacement.
    ///
    /// 			PUT semantics: The request body completely replaces the existing storage, no partial updates.
    /// 			Example request:
    /// 			{
    /// 				&#34;weapon&#34;: &#34;sword&#34;,
    /// 				&#34;armor&#34;: &#34;leather&#34;
    /// 			}
    ///
    /// 			Session Storage feature only available for Gamesession.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: sessionID
    /// - `userId`: userID
    ///
    /// PUT /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
    [[nodiscard]] auto update_user(
        StorageUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upsert_user — Update partial Session Storage User.
    ///
    /// Update partial Session Storage User. Performs selective merge with existing storage data.
    ///
    /// 			User (regular token): Can only update own user session storage. Merges patch with existing data, nil values delete keys.
    /// 			Game Admin (client token): Can update any user&#39;s session storage. Merges patch with existing data, nil values delete keys.
    ///
    /// 			Deep merge: Nested objects are recursively merged, not replaced. Absent keys in patch are preserved in storage.
    /// 			Example patch:
    /// 			{
    /// 				&#34;weapon&#34;: &#34;sword&#34;,
    /// 				&#34;level&#34;: null
    /// 			}
    ///
    /// 			Session Storage feature only available for Gamesession.
    ///
    /// Required permission: NAMESPACE:{namespace}:SESSION:STORAGE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Namespace
    /// - `sessionId`: sessionID
    /// - `userId`: userID
    ///
    /// PATCH /session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
    [[nodiscard]] auto upsert_user(
        StorageUpsertUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/session/v2/public/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("sessionId", req.session_id);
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// StorageGetPartyRequest — Retrieves party session storage
// GET /session/v1/admin/namespaces/{namespace}/parties/{partyId}/storage
struct StorageGetPartyRequest {
    // Required fields
    std::string party_id;

    explicit StorageGetPartyRequest(std::string const& party_id)
        : party_id(party_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageGetRequest — Retrieves session storage for a game session
// GET /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage
struct StorageGetRequest {
    // Required fields
    std::string session_id;

    explicit StorageGetRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageDeleteRequest — Deletes session storage for a game session
// DELETE /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage
struct StorageDeleteRequest {
    // Required fields
    std::string session_id;

    explicit StorageDeleteRequest(std::string const& session_id)
        : session_id(session_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageGetUserRequest — Retrieves session storage for a user
// GET /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
struct StorageGetUserRequest {
    // Required fields
    std::string session_id;
    std::string user_id;

    explicit StorageGetUserRequest(std::string const& session_id, std::string const& user_id)
        : session_id(session_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StorageResource handles admin-scoped storage operations.
class StorageResource {
public:
    explicit StorageResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StorageResource(StorageResource const&) = delete;
    StorageResource(StorageResource&&) = default;
    auto operator=(StorageResource const&) -> StorageResource& = delete;
    auto operator=(StorageResource&&) -> StorageResource& = default;
    ~StorageResource() = default;

    /// get_party — Retrieves party session storage
    ///
    /// Read Party Session Storage by partyID
    /// Party Storage example:
    /// ```
    /// {
    /// "reserved": {
    /// "userID1": {"key": "value"},
    /// "userID2": {"key": "value"},
    /// ...
    /// }
    /// }
    /// ```
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:STORAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `partyId`: Party ID of the party to retrieve storage for.
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/parties/{partyId}/storage
    [[nodiscard]] auto get_party(
        StorageGetPartyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/parties/{partyId}/storage");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves session storage for a game session
    ///
    /// Read Session Storage by sessionID
    /// 			Session Storage feature only available for Gamesession
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:STORAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage
    [[nodiscard]] auto get(
        StorageGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes session storage for a game session
    ///
    /// Delete Session Storage By sessionID
    /// 			Session Storage feature only available for Gamesession
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:STORAGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage
    [[nodiscard]] auto delete_(
        StorageDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage");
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

    /// get_user — Retrieves session storage for a user
    ///
    /// Read Session Storage by sessionID and userID
    /// 			Session Storage feature only available for Gamesession
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:STORAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `sessionId`: Game session ID.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}
    [[nodiscard]] auto get_user(
        StorageGetUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/sessions/{sessionId}/storage/users/{userId}");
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
            try {
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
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

#endif // !ACCELBYTE_SESSION_STORAGE_RESOURCE_H_