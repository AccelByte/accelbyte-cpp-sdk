// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_PROFILES_RESOURCE_H_
#define ACCELBYTE_BASIC_PROFILES_RESOURCE_H_

#include "models/BasicModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::basic {

// ProfilesBulkGetPublicByUserIdsRequest — Retrieves public user profile info by user IDs
// GET /basic/v1/public/namespaces/{namespace}/profiles/public
struct ProfilesBulkGetPublicByUserIdsRequest {
    // Required fields
    std::string user_ids;

    explicit ProfilesBulkGetPublicByUserIdsRequest(std::string const& user_ids)
        : user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesBulkGetPublicRequest — Retrieves public user profile info in bulk by user IDs
// POST /basic/v1/public/namespaces/{namespace}/profiles/public
struct ProfilesBulkGetPublicRequest {
    // Required fields
    models::UserProfileBulkRequest body;

    explicit ProfilesBulkGetPublicRequest(models::UserProfileBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetByPublicIdRequest — Retrieves public user profile by public ID
// GET /basic/v1/public/namespaces/{namespace}/profiles/public/byPublicId
struct ProfilesGetByPublicIdRequest {
    // Required fields
    std::string public_id;

    explicit ProfilesGetByPublicIdRequest(std::string const& public_id)
        : public_id(public_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetMyRequest — Retrieves my profile
// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles
struct ProfilesGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateMyRequest — Updates my profile
// PUT /basic/v1/public/namespaces/{namespace}/users/me/profiles
struct ProfilesUpdateMyRequest {
    // Required fields
    models::UserProfileUpdate body;

    explicit ProfilesUpdateMyRequest(models::UserProfileUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesCreateMyRequest — Creates my profile
// POST /basic/v1/public/namespaces/{namespace}/users/me/profiles
struct ProfilesCreateMyRequest {
    // Required fields
    models::UserProfilePrivateCreate body;

    explicit ProfilesCreateMyRequest(models::UserProfilePrivateCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetMyPrivateCustomAttributesRequest — Retrieves my private custom attributes
// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes
struct ProfilesGetMyPrivateCustomAttributesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateMyPrivateCustomAttributesRequest — Updates my private custom attributes
// PUT /basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes
struct ProfilesUpdateMyPrivateCustomAttributesRequest {
    // Required fields
    std::map<std::string, nlohmann::json> body;

    explicit ProfilesUpdateMyPrivateCustomAttributesRequest(std::map<std::string, nlohmann::json> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetMyZipCodeRequest — Retrieves my zip code
// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode
struct ProfilesGetMyZipCodeRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateMyZipCodeRequest — Updates my zip code
// PATCH /basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode
struct ProfilesUpdateMyZipCodeRequest {
    // Required fields
    models::UserZipCodeUpdate user_zip_code_update;

    explicit ProfilesUpdateMyZipCodeRequest(models::UserZipCodeUpdate const& user_zip_code_update)
        : user_zip_code_update(user_zip_code_update) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetRequest — Retrieves user profile
// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesGetRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateRequest — Updates user profile
// PUT /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesUpdateRequest {
    // Required fields
    std::string user_id;
    models::UserProfileUpdate body;

    explicit ProfilesUpdateRequest(std::string const& user_id, models::UserProfileUpdate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesCreateRequest — Creates user profile
// POST /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesCreateRequest {
    // Required fields
    std::string user_id;
    models::UserProfileCreate body;

    explicit ProfilesCreateRequest(std::string const& user_id, models::UserProfileCreate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetCustomAttributesRequest — Retrieves user custom attributes
// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes
struct ProfilesGetCustomAttributesRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetCustomAttributesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateCustomAttributesRequest — Updates custom attributes for a user
// PUT /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes
struct ProfilesUpdateCustomAttributesRequest {
    // Required fields
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit ProfilesUpdateCustomAttributesRequest(std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetPublicRequest — Retrieves public user profile info
// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/public
struct ProfilesGetPublicRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetPublicRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateStatusRequest — Updates user profile status
// PATCH /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/status
struct ProfilesUpdateStatusRequest {
    // Required fields
    std::string user_id;
    models::UserProfileStatusUpdate body;

    explicit ProfilesUpdateStatusRequest(std::string const& user_id, models::UserProfileStatusUpdate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesResource handles public-scoped profiles operations.
class ProfilesResource {
public:
    explicit ProfilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProfilesResource(ProfilesResource const&) = delete;
    ProfilesResource(ProfilesResource&&) = default;
    auto operator=(ProfilesResource const&) -> ProfilesResource& = delete;
    auto operator=(ProfilesResource&&) -> ProfilesResource& = default;
    ~ProfilesResource() = default;

    /// bulk_get_public_by_user_ids — Retrieves public user profile info by user IDs
    ///
    /// Retrieves public profile information for the specified user IDs.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userIds`: User IDs, should follow UUID version 4 without hyphen, separate the IDs using comma
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/profiles/public
    [[nodiscard]] auto bulk_get_public_by_user_ids(
        ProfilesBulkGetPublicByUserIdsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/profiles/public");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("userIds", req.user_ids);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserProfilePublicInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_public — Retrieves public user profile info in bulk by user IDs
    ///
    /// Retrieves public profile information for a list of user IDs.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /basic/v1/public/namespaces/{namespace}/profiles/public
    [[nodiscard]] auto bulk_get_public(
        ProfilesBulkGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/profiles/public");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserProfilePublicInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_public_id — Retrieves public user profile by public ID
    ///
    /// Retrieves the public user profile associated with the given public ID.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `publicId`: User public id
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/profiles/public/byPublicId
    [[nodiscard]] auto get_by_public_id(
        ProfilesGetByPublicIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePublicInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePublicInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/profiles/public/byPublicId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_query_param("publicId", req.public_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserProfilePublicInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my — Retrieves my profile
    ///
    /// Retrieves the profile of the authenticated user in the specified namespace. Use the publisher namespace to get the publisher user profile, or the game namespace to get the game user profile. Language format: `en`, `en-US`. Timezone: IANA format, e.g. `Asia/Shanghai`.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles
    [[nodiscard]] auto get_my(
        ProfilesGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my — Updates my profile
    ///
    /// Updates the authenticated user's profile in the target namespace. If the token's namespace differs from the target namespace, AccelByte automatically maps the user ID. Language format: `en`, `en-US`. Timezone: IANA format, e.g. `Asia/Shanghai`.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /basic/v1/public/namespaces/{namespace}/users/me/profiles
    [[nodiscard]] auto update_my(
        ProfilesUpdateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_my — Creates my profile
    ///
    /// Creates the authenticated user's profile in the specified namespace. Use the publisher namespace to create a publisher user profile, or the game namespace for a game user profile. Language format: `en`, `en-US`. Timezone: IANA format, e.g. `Asia/Shanghai`.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /basic/v1/public/namespaces/{namespace}/users/me/profiles
    [[nodiscard]] auto create_my(
        ProfilesCreateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my_private_custom_attributes — Retrieves my private custom attributes
    ///
    /// Retrieves the private custom attributes of the authenticated user's profile.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes
    [[nodiscard]] auto get_my_private_custom_attributes(
        ProfilesGetMyPrivateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my_private_custom_attributes — Updates my private custom attributes
    ///
    /// Updates the private custom attributes of the authenticated user's profile. The body must be a JSON object.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes
    [[nodiscard]] auto update_my_private_custom_attributes(
        ProfilesUpdateMyPrivateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles/privateCustomAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my_zip_code — Retrieves my zip code
    ///
    /// Retrieves the zip code from the authenticated user's profile.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode
    [[nodiscard]] auto get_my_zip_code(
        ProfilesGetMyZipCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserZipCode, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserZipCode, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode");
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
                return nlohmann::json::parse(resp.body).get<models::UserZipCode>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my_zip_code — Updates my zip code
    ///
    /// Updates the zip code in the authenticated user's profile.
    ///
    /// Required permission: NAMESPACE:{namespace}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode
    [[nodiscard]] auto update_my_zip_code(
        ProfilesUpdateMyZipCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserZipCode, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserZipCode, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/me/profiles/zipCode");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.user_zip_code_update).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserZipCode>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves user profile
    ///
    /// Retrieves the profile of the specified user.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto get(
        ProfilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfileInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfileInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfileInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates user profile
    ///
    /// Updates the profile of the specified user. Language format: `en`, `en-US`. Timezone: IANA format, e.g. `Asia/Shanghai`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto update(
        ProfilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfileInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfileInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfileInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates user profile
    ///
    /// Creates a profile for the specified user. Language format: `en`, `en-US`. Timezone: IANA format, e.g. `Asia/Shanghai`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PROFILE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto create(
        ProfilesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfileInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfileInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfileInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_custom_attributes — Retrieves user custom attributes
    ///
    /// Retrieves the custom attributes of the specified user's profile.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes
    [[nodiscard]] auto get_custom_attributes(
        ProfilesGetCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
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

    /// update_custom_attributes — Updates custom attributes for a user
    ///
    /// Updates the custom attributes of the specified user's profile. The body must be a JSON object.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes
    [[nodiscard]] auto update_custom_attributes(
        ProfilesUpdateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/customAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_public — Retrieves public user profile info
    ///
    /// Retrieves the public profile of the specified user.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/public
    [[nodiscard]] auto get_public(
        ProfilesGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePublicInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePublicInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/public");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserProfilePublicInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates user profile status
    ///
    /// Updates the status of the specified user's profile to `ACTIVE` or `INACTIVE`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/status
    [[nodiscard]] auto update_status(
        ProfilesUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfileInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfileInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/profiles/status");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfileInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ProfilesGetByPublicIdRequest — Retrieves user profile by public ID
// GET /basic/v1/admin/namespaces/{namespace}/profiles/byPublicId
struct ProfilesGetByPublicIdRequest {
    // Required fields
    std::string public_id;

    explicit ProfilesGetByPublicIdRequest(std::string const& public_id)
        : public_id(public_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesBulkGetPublicRequest — Retrieves public user profile info by user IDs
// POST /basic/v1/admin/namespaces/{namespace}/profiles/public
struct ProfilesBulkGetPublicRequest {
    // Required fields
    models::UserProfileBulkRequest body;

    explicit ProfilesBulkGetPublicRequest(models::UserProfileBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetRequest — Retrieves user profile
// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesGetRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateRequest — Updates user profile
// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesUpdateRequest {
    // Required fields
    std::string user_id;
    models::UserProfileAdmin body;

    explicit ProfilesUpdateRequest(std::string const& user_id, models::UserProfileAdmin const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesDeleteRequest — Deletes user profile
// DELETE /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
struct ProfilesDeleteRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesDeleteRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetCustomAttributesRequest — Retrieves user custom attributes
// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes
struct ProfilesGetCustomAttributesRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetCustomAttributesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateCustomAttributesRequest — Updates custom attributes for a user
// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes
struct ProfilesUpdateCustomAttributesRequest {
    // Required fields
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit ProfilesUpdateCustomAttributesRequest(std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesGetPrivateCustomAttributesRequest — Retrieves user private custom attributes
// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes
struct ProfilesGetPrivateCustomAttributesRequest {
    // Required fields
    std::string user_id;

    explicit ProfilesGetPrivateCustomAttributesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdatePrivateCustomAttributesRequest — Updates private custom attributes for a user
// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes
struct ProfilesUpdatePrivateCustomAttributesRequest {
    // Required fields
    std::string user_id;
    std::map<std::string, nlohmann::json> body;

    explicit ProfilesUpdatePrivateCustomAttributesRequest(std::string const& user_id, std::map<std::string, nlohmann::json> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesUpdateStatusRequest — Updates user profile status
// PATCH /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/status
struct ProfilesUpdateStatusRequest {
    // Required fields
    std::string user_id;
    models::UserProfileStatusUpdate body;

    explicit ProfilesUpdateStatusRequest(std::string const& user_id, models::UserProfileStatusUpdate const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ProfilesResource handles admin-scoped profiles operations.
class ProfilesResource {
public:
    explicit ProfilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ProfilesResource(ProfilesResource const&) = delete;
    ProfilesResource(ProfilesResource&&) = default;
    auto operator=(ProfilesResource const&) -> ProfilesResource& = delete;
    auto operator=(ProfilesResource&&) -> ProfilesResource& = default;
    ~ProfilesResource() = default;

    /// get_by_public_id — Retrieves user profile by public ID
    ///
    /// Retrieves a user profile by its public ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `publicId`: User public id
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/profiles/byPublicId
    [[nodiscard]] auto get_by_public_id(
        ProfilesGetByPublicIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfileInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfileInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/profiles/byPublicId");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("publicId", req.public_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserProfileInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_public — Retrieves public user profile info by user IDs
    ///
    /// Retrieves public user profile information for a list of user IDs. Accepts up to 100 user IDs per request.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /basic/v1/admin/namespaces/{namespace}/profiles/public
    [[nodiscard]] auto bulk_get_public(
        ProfilesBulkGetPublicRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserProfilePublicInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/profiles/public");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserProfilePublicInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves user profile
    ///
    /// Retrieves the profile of the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto get(
        ProfilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates user profile
    ///
    /// Updates the profile of the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto update(
        ProfilesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes user profile
    ///
    /// Deletes the profile of the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles
    [[nodiscard]] auto delete_(
        ProfilesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_custom_attributes — Retrieves user custom attributes
    ///
    /// Retrieves the custom attributes of the specified user's profile.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes
    [[nodiscard]] auto get_custom_attributes(
        ProfilesGetCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_custom_attributes — Updates custom attributes for a user
    ///
    /// Updates the custom attributes of the specified user's profile. The body must be a JSON object.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes
    [[nodiscard]] auto update_custom_attributes(
        ProfilesUpdateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/customAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_private_custom_attributes — Retrieves user private custom attributes
    ///
    /// Retrieves the private custom attributes of the specified user's profile.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes
    [[nodiscard]] auto get_private_custom_attributes(
        ProfilesGetPrivateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_private_custom_attributes — Updates private custom attributes for a user
    ///
    /// Updates the private custom attributes of the specified user's profile. The body must be a JSON object.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes
    [[nodiscard]] auto update_private_custom_attributes(
        ProfilesUpdatePrivateCustomAttributesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::map<std::string, nlohmann::json>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/privateCustomAttributes");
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
                return nlohmann::json::parse(resp.body).get<std::map<std::string, nlohmann::json>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates user profile status
    ///
    /// Updates the status of the specified user's profile to `ACTIVE` or `INACTIVE`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:PROFILE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/status
    [[nodiscard]] auto update_status(
        ProfilesUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserProfilePrivateInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/profiles/status");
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
                return nlohmann::json::parse(resp.body).get<models::UserProfilePrivateInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::basic

#endif // !ACCELBYTE_BASIC_PROFILES_RESOURCE_H_