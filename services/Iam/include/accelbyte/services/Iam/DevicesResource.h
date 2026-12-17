// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_DEVICES_RESOURCE_H_
#define ACCELBYTE_IAM_DEVICES_RESOURCE_H_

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

// DevicesListRequest — Retrieves devices a user has used to log in
// GET /iam/v4/admin/namespaces/{namespace}/devices
struct DevicesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> user_id;
};

// DevicesListBannedAllRequest — Retrieves banned devices with pagination
// GET /iam/v4/admin/namespaces/{namespace}/devices/banned
struct DevicesListBannedAllRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> device_type;
    std::optional<std::string> end_date;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> start_date;
};

// DevicesListBannedUserRequest — Retrieves device bans for a user
// GET /iam/v4/admin/namespaces/{namespace}/devices/bans
struct DevicesListBannedUserRequest {
    // Required fields
    std::string user_id;

    explicit DevicesListBannedUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesBanRequest — Bans a device
// POST /iam/v4/admin/namespaces/{namespace}/devices/bans
struct DevicesBanRequest {
    // Required fields
    models::ModelDeviceBanRequest body;

    explicit DevicesBanRequest(models::ModelDeviceBanRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesGetBannedRequest — Retrieves a device ban configuration
// GET /iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}
struct DevicesGetBannedRequest {
    // Required fields
    std::string ban_id;

    explicit DevicesGetBannedRequest(std::string const& ban_id)
        : ban_id(ban_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesUpdateBannedRequest — Updates a device ban configuration
// PUT /iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}
struct DevicesUpdateBannedRequest {
    // Required fields
    std::string ban_id;
    models::ModelDeviceBanUpdateRequest body;

    explicit DevicesUpdateBannedRequest(std::string const& ban_id, models::ModelDeviceBanUpdateRequest const& body)
        : ban_id(ban_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesGenerateReportRequest — Generates a device activity report
// GET /iam/v4/admin/namespaces/{namespace}/devices/report
struct DevicesGenerateReportRequest {
    // Required fields
    std::string device_type;

    explicit DevicesGenerateReportRequest(std::string const& device_type)
        : device_type(device_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_date;
    std::optional<std::string> start_date;
};

// DevicesListTypesRequest — Retrieves available device types
// GET /iam/v4/admin/namespaces/{namespace}/devices/types
struct DevicesListTypesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesListBannedRequest — Retrieves ban records for a device
// GET /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/bans
struct DevicesListBannedRequest {
    // Required fields
    std::string device_id;

    explicit DevicesListBannedRequest(std::string const& device_id)
        : device_id(device_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesUnbanRequest — Unbans a device
// PUT /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/unban
struct DevicesUnbanRequest {
    // Required fields
    std::string device_id;

    explicit DevicesUnbanRequest(std::string const& device_id)
        : device_id(device_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesListUsersRequest — Retrieves users who have logged in on a device
// GET /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/users
struct DevicesListUsersRequest {
    // Required fields
    std::string device_id;

    explicit DevicesListUsersRequest(std::string const& device_id)
        : device_id(device_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// DevicesResource handles admin-scoped devices operations.
class DevicesResource {
public:
    explicit DevicesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    DevicesResource(DevicesResource const&) = delete;
    DevicesResource(DevicesResource&&) = default;
    auto operator=(DevicesResource const&) -> DevicesResource& = delete;
    auto operator=(DevicesResource&&) -> DevicesResource& = default;
    ~DevicesResource() = default;

    /// list — Retrieves devices a user has used to log in
    ///
    /// Returns the devices a user has used to log in.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices
    [[nodiscard]] auto list(
        DevicesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDevicesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDevicesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelDevicesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_banned_all — Retrieves banned devices with pagination
    ///
    /// Returns banned devices. Supports offset/limit pagination and filtering by device type and date range.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `deviceType`: The device type to filter by.
    /// - `endDate`: Filter bans created on or before this date. Format: ISO 8601.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startDate`: Filter bans created on or after this date. Format: ISO 8601.
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/banned
    [[nodiscard]] auto list_banned_all(
        DevicesListBannedAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceBannedResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceBannedResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/banned");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.device_type.has_value())
                builder = builder.with_query_param("deviceType", req.device_type.value());
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceBannedResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_banned_user — Retrieves device bans for a user
    ///
    /// Returns device bans for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/bans
    [[nodiscard]] auto list_banned_user(
        DevicesListBannedUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceBansResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceBansResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/bans");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("userId", req.user_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceBansResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// ban — Bans a device
    ///
    /// Creates a new device ban.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/admin/namespaces/{namespace}/devices/bans
    [[nodiscard]] auto ban(
        DevicesBanRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/bans");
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

    /// get_banned — Retrieves a device ban configuration
    ///
    /// Returns the device ban configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `banId`: Identifier of the ban record to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}
    [[nodiscard]] auto get_banned(
        DevicesGetBannedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceBanResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceBanResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}");
            builder = builder.with_path_param("banId", req.ban_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceBanResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_banned — Updates a device ban configuration
    ///
    /// Updates an existing device ban configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `banId`: Identifier of the ban record to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}
    [[nodiscard]] auto update_banned(
        DevicesUpdateBannedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/bans/{banId}");
            builder = builder.with_path_param("banId", req.ban_id);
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

    /// generate_report — Generates a device activity report
    ///
    /// Generates a report of device activity, filtered by device type and date range.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `endDate`: Filter activity on or before this date. Format: ISO 8601.
    /// - `startDate`: Filter activity on or after this date. Format: ISO 8601.
    /// - `deviceType`: The device type to filter by.
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/report
    [[nodiscard]] auto generate_report(
        DevicesGenerateReportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/report");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("deviceType", req.device_type);
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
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

    /// list_types — Retrieves available device types
    ///
    /// Returns the list of available device types.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/types
    [[nodiscard]] auto list_types(
        DevicesListTypesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceTypesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceTypesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/types");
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
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceTypesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_banned — Retrieves ban records for a device
    ///
    /// Returns ban records for the specified device.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [READ]
    ///
    /// Request fields:
    ///
    /// - `deviceId`: Unique identifier for the device.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/bans
    [[nodiscard]] auto list_banned(
        DevicesListBannedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceBansResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceBansResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/bans");
            builder = builder.with_path_param("deviceId", req.device_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceBansResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unban — Unbans a device
    ///
    /// Removes the ban from the specified device.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DEVICE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `deviceId`: Unique identifier for the device.
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/unban
    [[nodiscard]] auto unban(
        DevicesUnbanRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/unban");
            builder = builder.with_path_param("deviceId", req.device_id);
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_users — Retrieves users who have logged in on a device
    ///
    /// Returns users who have logged in on the specified device.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `deviceId`: Unique identifier for the device.
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/users
    [[nodiscard]] auto list_users(
        DevicesListUsersRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelDeviceUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelDeviceUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/devices/{deviceId}/users");
            builder = builder.with_path_param("deviceId", req.device_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelDeviceUsersResponse>();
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

#endif // !ACCELBYTE_IAM_DEVICES_RESOURCE_H_