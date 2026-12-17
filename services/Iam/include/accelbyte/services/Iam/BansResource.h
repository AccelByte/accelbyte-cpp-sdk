// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_BANS_RESOURCE_H_
#define ACCELBYTE_IAM_BANS_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

namespace admin {

// BansListRequest — Lists all available ban types
// GET /iam/v3/admin/bans
struct BansListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// BansListReasonsRequest — Lists all available ban reasons
// GET /iam/v3/admin/bans/reasons
struct BansListReasonsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// BansListBannedUsersRequest — Lists users filtered by ban type
// GET /iam/v3/admin/namespaces/{namespace}/bans/users
struct BansListBannedUsersRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> ban_type;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// BansBulkBanUsersRequest — Applies a ban to the specified users
// POST /iam/v3/admin/namespaces/{namespace}/bans/users
struct BansBulkBanUsersRequest {
    // Required fields
    models::ModelBulkBanCreateRequest body;

    explicit BansBulkBanUsersRequest(models::ModelBulkBanCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BansBulkUnbanUsersRequest — Removes bans from users in bulk
// PATCH /iam/v3/admin/namespaces/{namespace}/bans/users/disabled
struct BansBulkUnbanUsersRequest {
    // Required fields
    models::ModelBulkUnbanCreateRequest body;

    explicit BansBulkUnbanUsersRequest(models::ModelBulkUnbanCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BansListTypesRequest — Lists ban types available in a namespace
// GET /iam/v3/admin/namespaces/{namespace}/bantypes
struct BansListTypesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// BansResource handles admin-scoped bans operations.
class BansResource {
public:
    explicit BansResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BansResource(BansResource const&) = delete;
    BansResource(BansResource&&) = default;
    auto operator=(BansResource const&) -> BansResource& = delete;
    auto operator=(BansResource&&) -> BansResource& = default;
    ~BansResource() = default;

    /// list — Lists all available ban types
    ///
    /// Ban type is the code available for ban assignment, applicable globally for any namespace.
    ///
    /// Required permission: ADMIN:BAN [READ]
    ///
    /// GET /iam/v3/admin/bans
    [[nodiscard]] auto list(
        BansListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonBans, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonBans, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/bans");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonBans>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_reasons — Lists all available ban reasons
    ///
    /// Ban reasons is the code available to justify ban assignment, applicable globally for any namespace.
    ///
    /// Required permission: ADMIN:BAN [READ]
    ///
    /// GET /iam/v3/admin/bans/reasons
    [[nodiscard]] auto list_reasons(
        BansListReasonsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonBanReasons, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonBanReasons, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/bans/reasons");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonBanReasons>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_banned_users — Lists users filtered by ban type
    ///
    /// Lists users with active bans within a namespace, filtered by ban type and status. Supports offset-based pagination using the limit and offset parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filter ban based on the ban status. If you set this, only active ban returned
    /// - `banType`: Filters results by ban type code.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/bans/users
    [[nodiscard]] auto list_banned_users(
        BansListBannedUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/bans/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.ban_type.has_value())
                builder = builder.with_query_param("banType", req.ban_type.value());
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserBanV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_ban_users — Applies a ban to the specified users
    ///
    /// Bans up to 100 users with a specified ban type. Retrieve available ban types and reasons from the bans list.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/bans/users
    [[nodiscard]] auto bulk_ban_users(
        BansBulkBanUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListBulkUserBanResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListBulkUserBanResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/bans/users");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListBulkUserBanResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_unban_users — Removes bans from users in bulk
    ///
    /// Removes bans from users in bulk. The limit is 100 users per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/bans/users/disabled
    [[nodiscard]] auto bulk_unban_users(
        BansBulkUnbanUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListBulkUserBanResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListBulkUserBanResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/bans/users/disabled");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListBulkUserBanResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_types — Lists ban types available in a namespace
    ///
    /// Ban type is the code available for ban assignment, applicable globally for any namespace.
    ///
    /// Required permission: ADMIN:BAN [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/bantypes
    [[nodiscard]] auto list_types(
        BansListTypesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonBans, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonBans, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/bantypes");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonBans>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_BANS_RESOURCE_H_