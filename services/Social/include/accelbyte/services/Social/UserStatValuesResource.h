// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SOCIAL_USER_STAT_VALUES_RESOURCE_H_
#define ACCELBYTE_SOCIAL_USER_STAT_VALUES_RESOURCE_H_

#include "models/SocialModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::social {

// UserStatValuesBulkGetForUsersRequest — Retrieves stat item values for users in bulk
// GET /social/v1/public/namespaces/{namespace}/statitems/bulk
struct UserStatValuesBulkGetForUsersRequest {
    // Required fields
    std::string stat_code;
    std::string user_ids;

    explicit UserStatValuesBulkGetForUsersRequest(std::string const& stat_code, std::string const& user_ids)
        : stat_code(stat_code), user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkSetForUsersRequest — Replaces stat item values for users in bulk
// PUT /social/v1/public/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkSetForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemInc> body;

    explicit UserStatValuesBulkSetForUsersRequest(std::vector<models::BulkUserStatItemInc> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkUpdateForUsersV1Request — Updates stat item values for users in bulk
// PATCH /social/v1/public/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkUpdateForUsersV1Request {
    // Required fields
    std::vector<models::BulkUserStatItemInc> body;

    explicit UserStatValuesBulkUpdateForUsersV1Request(std::vector<models::BulkUserStatItemInc> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkResetForUsersRequest — Resets stat item values for users in bulk
// PUT /social/v1/public/namespaces/{namespace}/statitems/value/reset/bulk
struct UserStatValuesBulkResetForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemReset> body;

    explicit UserStatValuesBulkResetForUsersRequest(std::vector<models::BulkUserStatItemReset> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesListMyRequest — Lists the current user's stat items
// GET /social/v1/public/namespaces/{namespace}/users/me/statitems
struct UserStatValuesListMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::vector<std::string>> stat_codes;
    std::optional<std::vector<std::string>> tags;
};

// UserStatValuesBulkGetMyRequest — Lists the current user's stat item values in bulk
// GET /social/v1/public/namespaces/{namespace}/users/me/statitems/value/bulk
struct UserStatValuesBulkGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
    std::optional<std::vector<std::string>> stat_codes;
    std::optional<std::vector<std::string>> tags;
};

// UserStatValuesListRequest — Lists a user's stat items
// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statitems
struct UserStatValuesListRequest {
    // Required fields
    std::string user_id;

    explicit UserStatValuesListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> stat_codes;
    std::optional<std::string> tags;
};

// UserStatValuesBulkCreateRequest — Creates stat items for a user in bulk
// POST /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/bulk
struct UserStatValuesBulkCreateRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemCreate> body;

    explicit UserStatValuesBulkCreateRequest(std::string const& user_id, std::vector<models::BulkStatItemCreate> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkGetV1Request — Lists a user's stat item values in bulk
// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkGetV1Request {
    // Required fields
    std::string user_id;

    explicit UserStatValuesBulkGetV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
    std::optional<std::vector<std::string>> stat_codes;
    std::optional<std::vector<std::string>> tags;
};

// UserStatValuesBulkSetRequest — Replaces a user's stat item values in bulk
// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkSetRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemInc> body;

    explicit UserStatValuesBulkSetRequest(std::string const& user_id, std::vector<models::BulkStatItemInc> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkUpdateUserRequest — Updates a user's stat item values in bulk
// PATCH /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkUpdateUserRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemInc> body;

    explicit UserStatValuesBulkUpdateUserRequest(std::string const& user_id, std::vector<models::BulkStatItemInc> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkResetRequest — Resets a user's stat item values to defaults in bulk
// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
struct UserStatValuesBulkResetRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemReset> body;

    explicit UserStatValuesBulkResetRequest(std::string const& user_id, std::vector<models::BulkStatItemReset> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesCreateRequest — Creates a stat item for a user
// POST /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
struct UserStatValuesCreateRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesCreateRequest(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesDeleteRequest — Deletes a user's stat item
// DELETE /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
struct UserStatValuesDeleteRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesDeleteRequest(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesSetRequest — Replaces a user's stat item value
// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
struct UserStatValuesSetRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatItemInc body;

    explicit UserStatValuesSetRequest(std::string const& stat_code, std::string const& user_id, models::StatItemInc const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesUpdateV1Request — Updates a user's stat item value
// PATCH /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
struct UserStatValuesUpdateV1Request {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatItemInc body;

    explicit UserStatValuesUpdateV1Request(std::string const& stat_code, std::string const& user_id, models::StatItemInc const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesResetRequest — Resets a user's stat item to its default value
// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset
struct UserStatValuesResetRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesResetRequest(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkUpdateForUsersRequest — Updates stat item values for users in bulk
// PUT /social/v2/public/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkUpdateForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemUpdate> body;

    explicit UserStatValuesBulkUpdateForUsersRequest(std::vector<models::BulkUserStatItemUpdate> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkGetRequest — Lists a user's stat item values in bulk
// GET /social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkGetRequest {
    // Required fields
    std::string user_id;

    explicit UserStatValuesBulkGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
    std::optional<std::vector<std::string>> stat_codes;
    std::optional<std::vector<std::string>> tags;
};

// UserStatValuesBulkUpdateRequest — Updates a user's stat item values in bulk
// PUT /social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkUpdateRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemUpdate> body;

    explicit UserStatValuesBulkUpdateRequest(std::string const& user_id, std::vector<models::BulkStatItemUpdate> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesUpdateRequest — Updates a user's stat item value
// PUT /social/v2/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
struct UserStatValuesUpdateRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatItemUpdate body;

    explicit UserStatValuesUpdateRequest(std::string const& stat_code, std::string const& user_id, models::StatItemUpdate const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesResource handles public-scoped user-stat-values operations.
class UserStatValuesResource {
public:
    explicit UserStatValuesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserStatValuesResource(UserStatValuesResource const&) = delete;
    UserStatValuesResource(UserStatValuesResource&&) = default;
    auto operator=(UserStatValuesResource const&) -> UserStatValuesResource& = delete;
    auto operator=(UserStatValuesResource&&) -> UserStatValuesResource& = default;
    ~UserStatValuesResource() = default;

    /// bulk_get_for_users — Retrieves stat item values for users in bulk
    ///
    /// Retrieves stat item values for users in a namespace, filtered by a stat code.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: Stat code identifying the stat items to retrieve.
    /// - `userIds`: Comma separated user Ids
    ///
    /// GET /social/v1/public/namespaces/{namespace}/statitems/bulk
    [[nodiscard]] auto bulk_get_for_users(
        UserStatValuesBulkGetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserStatItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserStatItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statitems/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("statCode", req.stat_code);
            builder = builder.with_query_param("userIds", req.user_ids);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserStatItemInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_set_for_users — Replaces stat item values for users in bulk
    ///
    /// Replaces stat item values for users in bulk. Each entry specifies the user and the exact stat code value to set.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] auto bulk_set_for_users(
        UserStatValuesBulkSetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_for_users_v1 — Updates stat item values for users in bulk
    ///
    /// Updates stat item values for users in bulk. Each entry specifies the user and the stat code value to apply.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /social/v1/public/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_update_for_users() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_update_for_users_v1(
        UserStatValuesBulkUpdateForUsersV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_reset_for_users — Resets stat item values for users in bulk
    ///
    /// Resets stat item values for users in bulk. Each stat item is reset to its default value as defined in the statistic configuration.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/statitems/value/reset/bulk
    [[nodiscard]] auto bulk_reset_for_users(
        UserStatValuesBulkResetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/statitems/value/reset/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_my — Lists the current user's stat items
    ///
    /// Public list all statItems by pagination. Other detail info: Returns: stat items
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `statCode`, `statCode:asc`, `statCode:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/me/statitems
    [[nodiscard]] auto list_my(
        UserStatValuesListMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/me/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserStatItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_my — Lists the current user's stat item values in bulk
    ///
    /// Lists all stat item values for the current user. Unrecognised stat codes are silently ignored. Stat items not yet initialized return their default value.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `additionalKey`: Secondary identifier for scoping stat item lookups.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/me/statitems/value/bulk
    [[nodiscard]] auto bulk_get_my(
        UserStatValuesBulkGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/me/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists a user's stat items
    ///
    /// Public list all statItems by pagination. Other detail info: Returns: stat items
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results. Allowed values: `statCode`, `statCode:asc`, `statCode:desc`, `createdAt`, `createdAt:asc`, `createdAt:desc`, `updatedAt`, `updatedAt:asc`, `updatedAt:desc`. Sort fields combine with commas. Defaults to unsorted.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statitems
    [[nodiscard]] auto list(
        UserStatValuesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.stat_codes.has_value())
                builder = builder.with_query_param("statCodes", req.stat_codes.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserStatItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_create — Creates stat items for a user in bulk
    ///
    /// Bulk create statItems. Other detail info: Returns: bulk created result
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/bulk
    [[nodiscard]] auto bulk_create(
        UserStatValuesBulkCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_v1 — Lists a user's stat item values in bulk
    ///
    /// Lists all stat item values for the specified user. Unrecognised stat codes are silently ignored. Stat items not yet initialized return their default value.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item lookups.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_v1(
        UserStatValuesBulkGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_set — Replaces a user's stat item values in bulk
    ///
    /// Public bulk update user's statitems value. Other detail info: Returns: bulk updated result
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_set(
        UserStatValuesBulkSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_user — Updates a user's stat item values in bulk
    ///
    /// Public bulk update user's statitems value. Other detail info: Returns: bulk updated result
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_update_user(
        UserStatValuesBulkUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_reset — Resets a user's stat item values to defaults in bulk
    ///
    /// Public bulk reset user's statitems value for given namespace and user.
    /// Other detail info:
    /// + *Returns*: bulk updated result
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
    [[nodiscard]] auto bulk_reset(
        UserStatValuesBulkResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a stat item for a user
    ///
    /// Create user's statItem. Other detail info: Returns: created user's statItem
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat item to create.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
    [[nodiscard]] auto create(
        UserStatValuesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

    /// delete — Deletes a user's stat item
    ///
    /// Delete user's statItems given stat code. Other detail info: Returns: no content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat item to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
    [[nodiscard]] auto delete_(
        UserStatValuesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

    /// set — Replaces a user's stat item value
    ///
    /// Public update user's statitem value. Other detail info: Returns: updated user's statItem
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: Stat code identifying which stat item to replace.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
    [[nodiscard]] auto set(
        UserStatValuesSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_v1 — Updates a user's stat item value
    ///
    /// Public update user's statitem value. Other detail info: Returns: updated user's statItem
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: Stat code identifying which stat item to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v1, an older version kept for compatibility.")]] auto update_v1(
        UserStatValuesUpdateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Resets a user's stat item to its default value
    ///
    /// Reset user's statitem value for a given namespace and user.
    /// User's statitem value will be reset to the default value defined in the statistic configuration.
    ///
    /// Other detail info:
    /// + *Returns*: updated user's statItem
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat item to reset.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset
    [[nodiscard]] auto reset(
        UserStatValuesResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_for_users — Updates stat item values for users in bulk
    ///
    /// Updates stat item values for users in bulk using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). Each userId + statCode combination in the request must be unique to avoid race conditions; do not include duplicate entries for the same user and stat code with different strategies in the same request.
    ///
    /// Required permission: NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v2/public/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] auto bulk_update_for_users(
        UserStatValuesBulkUpdateForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/public/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Lists a user's stat item values in bulk
    ///
    /// Lists all stat item values for the specified user. Unrecognised stat codes are silently ignored. Stat items not yet initialized return their default value.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item queries.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_get(
        UserStatValuesBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Updates a user's stat item values in bulk
    ///
    /// Updates a user's stat item values in bulk using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). When you specify `additionalKey`, stat items use the key `userId_additionalKey`, enabling character-level stat tracking.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item updates. When specified, the system stores stat items under the key `userId_additionalKey`.
    ///
    /// PUT /social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_update(
        UserStatValuesBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/public/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a user's stat item value
    ///
    /// Updates a stat item value for a user using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). When you specify `additionalKey`, the stat item uses the key `userId_additionalKey`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat item to update.
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping the stat item update. When specified, the stat item uses the key `userId_additionalKey`.
    ///
    /// PUT /social/v2/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
    [[nodiscard]] auto update(
        UserStatValuesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/public/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// UserStatValuesBulkGetForUsersRequest — Retrieves stat item values for users in bulk
// GET /social/v1/admin/namespaces/{namespace}/statitems/bulk
struct UserStatValuesBulkGetForUsersRequest {
    // Required fields
    std::string stat_code;
    std::string user_ids;

    explicit UserStatValuesBulkGetForUsersRequest(std::string const& stat_code, std::string const& user_ids)
        : stat_code(stat_code), user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkSetForUsersRequest — Replaces stat item values for users in bulk
// PUT /social/v1/admin/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkSetForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemInc> body;

    explicit UserStatValuesBulkSetForUsersRequest(std::vector<models::BulkUserStatItemInc> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkUpdateForUsersV1Request — Updates stat item values for users in bulk
// PATCH /social/v1/admin/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkUpdateForUsersV1Request {
    // Required fields
    std::vector<models::BulkUserStatItemInc> body;

    explicit UserStatValuesBulkUpdateForUsersV1Request(std::vector<models::BulkUserStatItemInc> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkGetByCodeV1Request — Retrieves stat item values for users, returning defaults for missing items
// GET /social/v1/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault
struct UserStatValuesBulkGetByCodeV1Request {
    // Required fields
    std::string stat_code;
    std::vector<std::string> user_ids;

    explicit UserStatValuesBulkGetByCodeV1Request(std::string const& stat_code, std::vector<std::string> const& user_ids)
        : stat_code(stat_code), user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkResetForUsersRequest — Resets stat item values to defaults for users in bulk
// PUT /social/v1/admin/namespaces/{namespace}/statitems/value/reset/bulk
struct UserStatValuesBulkResetForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemReset> body;

    explicit UserStatValuesBulkResetForUsersRequest(std::vector<models::BulkUserStatItemReset> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesGetRequest — Retrieves stat item values for users by stat code
// GET /social/v1/admin/namespaces/{namespace}/stats/{statCode}/statitems
struct UserStatValuesGetRequest {
    // Required fields
    std::string stat_code;

    explicit UserStatValuesGetRequest(std::string const& stat_code)
        : stat_code(stat_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
};

// UserStatValuesListV1Request — Lists a user's stat items
// GET /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems
struct UserStatValuesListV1Request {
    // Required fields
    std::string user_id;

    explicit UserStatValuesListV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_public;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> stat_codes;
    std::optional<std::string> tags;
};

// UserStatValuesBulkCreateRequest — Creates stat items for a user in bulk
// POST /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/bulk
struct UserStatValuesBulkCreateRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemCreate> body;

    explicit UserStatValuesBulkCreateRequest(std::string const& user_id, std::vector<models::BulkStatItemCreate> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkSetRequest — Replaces a user's stat item values in bulk
// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkSetRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemInc> body;

    explicit UserStatValuesBulkSetRequest(std::string const& user_id, std::vector<models::BulkStatItemInc> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkUpdateUserRequest — Updates a user's stat item values in bulk
// PATCH /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkUpdateUserRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemInc> body;

    explicit UserStatValuesBulkUpdateUserRequest(std::string const& user_id, std::vector<models::BulkStatItemInc> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkResetV1Request — Resets a user's stat item values to defaults in bulk
// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
struct UserStatValuesBulkResetV1Request {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemReset> body;

    explicit UserStatValuesBulkResetV1Request(std::string const& user_id, std::vector<models::BulkStatItemReset> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesCreateRequest — Creates a stat item for a user
// POST /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
struct UserStatValuesCreateRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesCreateRequest(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesDeleteV1Request — Deletes a user's stat items
// DELETE /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
struct UserStatValuesDeleteV1Request {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesDeleteV1Request(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesUpdateV1Request — Updates a user's stat item value
// PATCH /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
struct UserStatValuesUpdateV1Request {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatItemInc body;

    explicit UserStatValuesUpdateV1Request(std::string const& stat_code, std::string const& user_id, models::StatItemInc const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesResetRequest — Resets a user's stat item value to its default
// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset
struct UserStatValuesResetRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatResetInfo body;

    explicit UserStatValuesResetRequest(std::string const& stat_code, std::string const& user_id, models::StatResetInfo const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesBulkUpdateForUsersRequest — Updates stat item values for users in bulk
// PUT /social/v2/admin/namespaces/{namespace}/statitems/value/bulk
struct UserStatValuesBulkUpdateForUsersRequest {
    // Required fields
    std::vector<models::BulkUserStatItemUpdate> body;

    explicit UserStatValuesBulkUpdateForUsersRequest(std::vector<models::BulkUserStatItemUpdate> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UserStatValuesBulkGetByCodeRequest — Retrieves stat item values for users in bulk by stat code
// GET /social/v2/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault
struct UserStatValuesBulkGetByCodeRequest {
    // Required fields
    std::string stat_code;
    std::vector<std::string> user_ids;

    explicit UserStatValuesBulkGetByCodeRequest(std::string const& stat_code, std::vector<std::string> const& user_ids)
        : stat_code(stat_code), user_ids(user_ids) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesListRequest — Lists a user's stat item values (legacy)
// GET /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesListRequest {
    // Required fields
    std::string user_id;

    explicit UserStatValuesListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
    std::optional<std::vector<std::string>> stat_codes;
    std::optional<std::vector<std::string>> tags;
};

// UserStatValuesBulkUpdateRequest — Updates a user's stat item values in bulk
// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
struct UserStatValuesBulkUpdateRequest {
    // Required fields
    std::string user_id;
    std::vector<models::BulkStatItemUpdate> body;

    explicit UserStatValuesBulkUpdateRequest(std::string const& user_id, std::vector<models::BulkStatItemUpdate> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesBulkGetRequest — Retrieves a user's stat item values in bulk by stat code
// POST /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk/getOrDefault
struct UserStatValuesBulkGetRequest {
    // Required fields
    std::string user_id;
    models::BulkUserStatItemByStatCodes body;

    explicit UserStatValuesBulkGetRequest(std::string const& user_id, models::BulkUserStatItemByStatCodes const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesBulkResetRequest — Resets a user's stat item values to defaults in bulk
// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
struct UserStatValuesBulkResetRequest {
    // Required fields
    std::string user_id;
    std::vector<models::ADTOObjectForResettingUserStatItems> body;

    explicit UserStatValuesBulkResetRequest(std::string const& user_id, std::vector<models::ADTOObjectForResettingUserStatItems> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesDeleteRequest — Deletes stat items for a user
// DELETE /social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
struct UserStatValuesDeleteRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;

    explicit UserStatValuesDeleteRequest(std::string const& stat_code, std::string const& user_id)
        : stat_code(stat_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesUpdateRequest — Updates a user's stat item value
// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
struct UserStatValuesUpdateRequest {
    // Required fields
    std::string stat_code;
    std::string user_id;
    models::StatItemUpdate body;

    explicit UserStatValuesUpdateRequest(std::string const& stat_code, std::string const& user_id, models::StatItemUpdate const& body)
        : stat_code(stat_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> additional_key;
};

// UserStatValuesResource handles admin-scoped user-stat-values operations.
class UserStatValuesResource {
public:
    explicit UserStatValuesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UserStatValuesResource(UserStatValuesResource const&) = delete;
    UserStatValuesResource(UserStatValuesResource&&) = default;
    auto operator=(UserStatValuesResource const&) -> UserStatValuesResource& = delete;
    auto operator=(UserStatValuesResource&&) -> UserStatValuesResource& = default;
    ~UserStatValuesResource() = default;

    /// bulk_get_for_users — Retrieves stat item values for users in bulk
    ///
    /// Retrieves stat item values for users by stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code to filter results by.
    /// - `userIds`: Comma separated user Ids
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/statitems/bulk
    [[nodiscard]] auto bulk_get_for_users(
        UserStatValuesBulkGetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserStatItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserStatItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statitems/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("statCode", req.stat_code);
            builder = builder.with_query_param("userIds", req.user_ids);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserStatItemInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_set_for_users — Replaces stat item values for users in bulk
    ///
    /// Replaces stat item values for users in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] auto bulk_set_for_users(
        UserStatValuesBulkSetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_for_users_v1 — Updates stat item values for users in bulk
    ///
    /// Updates stat item values for users in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /social/v1/admin/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_update_for_users() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_update_for_users_v1(
        UserStatValuesBulkUpdateForUsersV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_code_v1 — Retrieves stat item values for users, returning defaults for missing items
    ///
    /// Retrieves stat item values for users by stat code. Returns the default value for any user who does not have a stat item for the specified stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code to retrieve values for.
    /// - `userIds`: The list of user IDs to retrieve stat item values for.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get_by_code() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_by_code_v1(
        UserStatValuesBulkGetByCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("statCode", req.stat_code);
            {
                std::string joined;
                for (auto const& v : req.user_ids) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("userIds", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_reset_for_users — Resets stat item values to defaults for users in bulk
    ///
    /// Resets stat item values for users to the default value defined in the stat configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/statitems/value/reset/bulk
    [[nodiscard]] auto bulk_reset_for_users(
        UserStatValuesBulkResetForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/statitems/value/reset/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves stat item values for users by stat code
    ///
    /// Retrieves stat item values for all users by stat code, returning paginated results. Use `limit` and `offset` to navigate pages.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code to retrieve values for.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default is value:desc, allowed values: [value, value:asc, value:desc]
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/stats/{statCode}/statitems
    [[nodiscard]] auto get(
        UserStatValuesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemValuePagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemValuePagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatItemValuePagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_v1 — Lists a user's stat items
    ///
    /// Lists a user's stat items, returning paginated results. Use `limit` and `offset` to navigate pages.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `isPublic`: Filters results by visibility. When omitted, returns all stat items. Set to `false` to return only private stat items; set to `true` to return only public stat items.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default is updatedAt:asc, allow values: [statCode, statCode:asc, statCode:desc, createdAt, createdAt:asc, createdAt:desc, updatedAt, updatedAt:asc, updatedAt:desc],and support sort group, eg: sortBy=statCode:asc,createdAt:desc.
    /// - `statCodes`: Comma-separated stat codes to filter results by.
    /// - `tags`: Comma-separated tags to filter results by.
    ///
    /// GET /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        UserStatValuesListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UserStatItemPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.is_public.has_value())
                builder = builder.with_query_param("isPublic", req.is_public.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.stat_codes.has_value())
                builder = builder.with_query_param("statCodes", req.stat_codes.value());
            if (req.tags.has_value())
                builder = builder.with_query_param("tags", req.tags.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::UserStatItemPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_create — Creates stat items for a user in bulk
    ///
    /// Creates stat items for a user in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/bulk
    [[nodiscard]] auto bulk_create(
        UserStatValuesBulkCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_set — Replaces a user's stat item values in bulk
    ///
    /// Replaces a user's stat item values in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_set(
        UserStatValuesBulkSetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_user — Updates a user's stat item values in bulk
    ///
    /// Updates a user's stat item values in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_update_user(
        UserStatValuesBulkUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_reset_v1 — Resets a user's stat item values to defaults in bulk
    ///
    /// Resets a user's stat item values to their defaults in bulk.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_reset() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_reset_v1(
        UserStatValuesBulkResetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a stat item for a user
    ///
    /// Creates a stat item for a user with the specified stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat to create a stat item for.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
    [[nodiscard]] auto create(
        UserStatValuesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

    /// delete_v1 — Deletes a user's stat items
    ///
    /// Intended for testing. Use this operation for test cleanup only. Deletes a user's stat items for the specified stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat items to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        UserStatValuesDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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

    /// update_v1 — Updates a user's stat item value
    ///
    /// Updates a user's stat item value for the specified stat code.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat item to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v1, an older version kept for compatibility.")]] auto update_v1(
        UserStatValuesUpdateV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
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
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset — Resets a user's stat item value to its default
    ///
    /// Resets a user's stat item value to the default value defined in the stat configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code of the stat item to reset.
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: An optional secondary key for identifying a specific stat item variant to reset.
    ///
    /// PUT /social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset
    [[nodiscard]] auto reset(
        UserStatValuesResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v1/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value/reset");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_for_users — Updates stat item values for users in bulk
    ///
    /// Updates stat item values for users in bulk using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). Each userId + statCode combination in the request must be unique to avoid race conditions; do not include duplicate entries for the same user and stat code with different strategies in the same request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /social/v2/admin/namespaces/{namespace}/statitems/value/bulk
    [[nodiscard]] auto bulk_update_for_users(
        UserStatValuesBulkUpdateForUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/statitems/value/bulk");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_code — Retrieves stat item values for users in bulk by stat code
    ///
    /// Retrieves stat item values for users in a namespace, filtered by a stat code. Returns the default value for users who have not yet initialised the stat item.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `additionalKey`: Secondary identifier for scoping stat item queries.
    /// - `statCode`: Identifies the stat item to retrieve values for.
    /// - `userIds`: List of user IDs whose stat item values to retrieve.
    ///
    /// GET /social/v2/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault
    [[nodiscard]] auto bulk_get_by_code(
        UserStatValuesBulkGetByCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/statitems/value/bulk/getOrDefault");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("statCode", req.stat_code);
            {
                std::string joined;
                for (auto const& v : req.user_ids) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("userIds", joined);
            }
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists a user's stat item values (legacy)
    ///
    /// Lists all stat item values for the specified user. Deprecated — use the POST getOrDefault operation instead. Unrecognised stat codes are silently ignored. Stat items not yet initialized return their default value.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item queries.
    /// - `statCodes`: Filters results to the specified stat codes.
    /// - `tags`: Filters results by the specified tags.
    ///
    /// GET /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto list(
        UserStatValuesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            if (req.stat_codes.has_value()) {
                std::string joined;
                for (auto const& v : req.stat_codes.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("statCodes", joined);
            }
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Updates a user's stat item values in bulk
    ///
    /// Updates a user's stat item values in bulk using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). When you specify `additionalKey`, stat items use the key `userId_additionalKey`, enabling character-level stat tracking. Avoid duplicate `statCode` entries with different strategies in the same request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item updates. When specified, the system stores stat items under the key `userId_additionalKey`.
    ///
    /// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk
    [[nodiscard]] auto bulk_update(
        UserStatValuesBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves a user's stat item values in bulk by stat code
    ///
    /// Retrieves stat item values for a user by stat code. Returns the default value for stats that the user has not yet initialised. Accepts up to 20 stat codes per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item queries.
    ///
    /// POST /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk/getOrDefault
    [[nodiscard]] auto bulk_get(
        UserStatValuesBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ADTOObjectForUserStatItemValue>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/bulk/getOrDefault");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ADTOObjectForUserStatItemValue>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_reset — Resets a user's stat item values to defaults in bulk
    ///
    /// Bulk reset user's statitem values for given namespace and user.
    /// Other detail info:
    /// + *Returns*: bulk updated result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping stat item resets.
    ///
    /// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk
    [[nodiscard]] auto bulk_reset(
        UserStatValuesBulkResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::BulkStatOperationResult>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/statitems/value/reset/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::BulkStatOperationResult>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes stat items for a user
    ///
    /// Deletes stat items for a user with the given stat code. When you specify `additionalKey`, the system deletes only stat items matching that key; otherwise it deletes all stat items for the user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat items to delete.
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Scopes deletion to stat items matching this key. If omitted, the operation deletes all stat items for the user under the given stat code.
    ///
    /// DELETE /social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems
    [[nodiscard]] auto delete_(
        UserStatValuesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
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

    /// update — Updates a user's stat item value
    ///
    /// Updates a stat item value for a user using a specified update strategy. Supported strategies: `OVERRIDE` (set to new value), `INCREMENT` (add the value), `MAX` (set if larger), `MIN` (set if smaller). When you specify `additionalKey`, the stat item uses the key `userId_additionalKey`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:STATITEM [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `statCode`: The stat code identifying the stat item to update.
    /// - `userId`: AccelByte user ID
    /// - `additionalKey`: Secondary identifier for scoping the stat item update. When specified, the stat item uses the key `userId_additionalKey`.
    ///
    /// PUT /social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value
    [[nodiscard]] auto update(
        UserStatValuesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StatItemIncResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StatItemIncResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/social/v2/admin/namespaces/{namespace}/users/{userId}/stats/{statCode}/statitems/value");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("statCode", req.stat_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.additional_key.has_value())
                builder = builder.with_query_param("additionalKey", req.additional_key.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StatItemIncResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::social

#endif // !ACCELBYTE_SOCIAL_USER_STAT_VALUES_RESOURCE_H_