// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_APP_UI_RESOURCE_H_
#define ACCELBYTE_CSM_APP_UI_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// AppUiListRequest — Lists all App UI instances in a namespace
// GET /csm/v1/admin/namespaces/{namespace}/app-ui
struct AppUiListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
};

// AppUiCreateRequest — Creates an App UI instance
// POST /csm/v1/admin/namespaces/{namespace}/app-ui
struct AppUiCreateRequest {
    // Required fields
    models::ApimodelCreateAppUIRequest body;

    explicit AppUiCreateRequest(models::ApimodelCreateAppUIRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppUiDeleteRequest — Deletes an App UI instance
// DELETE /csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}
struct AppUiDeleteRequest {
    // Required fields
    std::string app_ui_name;

    explicit AppUiDeleteRequest(std::string const& app_ui_name)
        : app_ui_name(app_ui_name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AppUiUploadAssetsRequest — Uploads App UI assets as a ZIP archive
// POST /csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}/files/upload
struct AppUiUploadAssetsRequest {
    // Required fields
    std::string app_ui_name;
    accelbyte::FilePart file;

    explicit AppUiUploadAssetsRequest(std::string const& app_ui_name, accelbyte::FilePart const& file)
        : app_ui_name(app_ui_name), file(file) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> version;
};

// AppUiResource handles admin-scoped app-ui operations.
class AppUiResource {
public:
    explicit AppUiResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AppUiResource(AppUiResource const&) = delete;
    AppUiResource(AppUiResource&&) = default;
    auto operator=(AppUiResource const&) -> AppUiResource& = delete;
    auto operator=(AppUiResource&&) -> AppUiResource& = default;
    ~AppUiResource() = default;

    /// list — Lists all App UI instances in a namespace
    ///
    /// Retrieves a paginated list of App UI instances. Supports filtering by name and pagination using limit/offset.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APPUI [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Filter by app UI name
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/app-ui
    [[nodiscard]] auto list(
        AppUiListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelListAppUIResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelListAppUIResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/app-ui");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelListAppUIResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates an App UI instance
    ///
    /// Creates a new App UI configuration. The App UI can be hosted by AccelByte (the default) or externally.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APPUI [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /csm/v1/admin/namespaces/{namespace}/app-ui
    [[nodiscard]] auto create(
        AppUiCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelAppUIResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelAppUIResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/app-ui");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelAppUIResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an App UI instance
    ///
    /// Permanently deletes an App UI instance and schedules cleanup of associated S3 assets.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APPUI [DELETE]
    ///
    /// Request fields:
    ///
    /// - `appUiName`: Name of the App UI instance to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}
    [[nodiscard]] auto delete_(
        AppUiDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}");
            builder = builder.with_path_param("appUiName", req.app_ui_name);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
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

    /// upload_assets — Uploads App UI assets as a ZIP archive
    ///
    /// Uploads a ZIP archive of App UI static assets (HTML, CSS, JS, and similar). Files are stored in S3 and served with immutable caching.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:APPUI [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `appUiName`: Name of the App UI instance the assets belong to.
    /// - `namespace`: Game namespace
    /// - `version`: Version label for the uploaded assets. Defaults to `default` when omitted.
    /// - `file`: Zip file containing App UI assets
    ///
    /// POST /csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}/files/upload
    [[nodiscard]] auto upload_assets(
        AppUiUploadAssetsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelUploadFileResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelUploadFileResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/app-ui/{appUiName}/files/upload");
            builder = builder.with_path_param("appUiName", req.app_ui_name);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.version.has_value())
                builder = builder.with_query_param("version", req.version.value());
            builder = builder.with_multipart_file("file", req.file);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelUploadFileResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_APP_UI_RESOURCE_H_