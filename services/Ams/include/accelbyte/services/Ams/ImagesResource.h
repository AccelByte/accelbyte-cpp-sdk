// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_AMS_IMAGES_RESOURCE_H_
#define ACCELBYTE_AMS_IMAGES_RESOURCE_H_

#include "models/AmsModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ams {

namespace admin {

// ImagesListRequest — Retrieves a list of existing images
// GET /ams/v1/admin/namespaces/{namespace}/images
struct ImagesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> count;
    std::optional<std::string> in_use;
    std::optional<bool> is_protected;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> sort_direction;
    std::optional<std::string> status;
    std::optional<std::string> tag;
    std::optional<std::string> target_architecture;
};

// ImagesGetStorageRequest — Retrieves current usage for image storage
// GET /ams/v1/admin/namespaces/{namespace}/images-storage
struct ImagesGetStorageRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// ImagesGetRequest — Retrieves image details
// GET /ams/v1/admin/namespaces/{namespace}/images/{imageID}
struct ImagesGetRequest {
    // Required fields
    std::string image_id;

    explicit ImagesGetRequest(std::string const& image_id)
        : image_id(image_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ImagesMarkForDeletionRequest — Marks the image for deletion
// DELETE /ams/v1/admin/namespaces/{namespace}/images/{imageID}
struct ImagesMarkForDeletionRequest {
    // Required fields
    std::string image_id;

    explicit ImagesMarkForDeletionRequest(std::string const& image_id)
        : image_id(image_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ImagesUpdateRequest — Updates an image
// PATCH /ams/v1/admin/namespaces/{namespace}/images/{imageID}
struct ImagesUpdateRequest {
    // Required fields
    std::string image_id;
    models::ApiImageUpdate body;

    explicit ImagesUpdateRequest(std::string const& image_id, models::ApiImageUpdate const& body)
        : image_id(image_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ImagesUnmarkForDeletionRequest — Returns an image to active use
// POST /ams/v1/admin/namespaces/{namespace}/images/{imageID}/restore
struct ImagesUnmarkForDeletionRequest {
    // Required fields
    std::string image_id;

    explicit ImagesUnmarkForDeletionRequest(std::string const& image_id)
        : image_id(image_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ImagesResource handles admin-scoped images operations.
class ImagesResource {
public:
    explicit ImagesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ImagesResource(ImagesResource const&) = delete;
    ImagesResource(ImagesResource&&) = default;
    auto operator=(ImagesResource const&) -> ImagesResource& = delete;
    auto operator=(ImagesResource&&) -> ImagesResource& = default;
    ~ImagesResource() = default;

    /// list — Retrieves a list of existing images
    ///
    /// Returns images that currently exist in the linked account, including uploaded, uploading, and building images. This operation fails if the namespace is not linked to an account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `count`: The count of image list
    /// - `inUse`: Whether to return only images that are currently in use.
    /// - `isProtected`: The image protected
    /// - `name`: The image name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Field to sort the returned images by.
    /// - `sortDirection`: Sort direction for the returned images.
    /// - `status`: The image status
    /// - `tag`: The image tag
    /// - `targetArchitecture`: Target architecture to filter by. Supported values: `linux-x86_64`, `linux-arm_64`.
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/images
    [[nodiscard]] auto list(
        ImagesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiImageList, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiImageList, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.count.has_value())
                builder = builder.with_query_param("count", std::to_string(req.count.value()));
            if (req.in_use.has_value())
                builder = builder.with_query_param("inUse", req.in_use.value());
            if (req.is_protected.has_value())
                builder = builder.with_query_param("isProtected", req.is_protected.value() ? "true" : "false");
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sort_direction.has_value())
                builder = builder.with_query_param("sortDirection", req.sort_direction.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.tag.has_value())
                builder = builder.with_query_param("tag", req.tag.value());
            if (req.target_architecture.has_value())
                builder = builder.with_query_param("targetArchitecture", req.target_architecture.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiImageList>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_storage — Retrieves current usage for image storage
    ///
    /// Returns the account's image storage usage, including the free tier quota.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/images-storage
    [[nodiscard]] auto get_storage(
        ImagesGetStorageRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiImageStorage, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiImageStorage, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images-storage");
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
                return nlohmann::json::parse(resp.body).get<models::ApiImageStorage>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves image details
    ///
    /// Retrieves the specified image.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [READ]
    ///
    /// Request fields:
    ///
    /// - `imageID`: Unique identifier for the image to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /ams/v1/admin/namespaces/{namespace}/images/{imageID}
    [[nodiscard]] auto get(
        ImagesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiImageDetails, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiImageDetails, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images/{imageID}");
            builder = builder.with_path_param("imageID", req.image_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApiImageDetails>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// mark_for_deletion — Marks the image for deletion
    ///
    /// Marks an image for deletion. The image stops being available to fleets, and the cleanup process deletes it later.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `imageID`: Unique identifier for the image to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ams/v1/admin/namespaces/{namespace}/images/{imageID}
    [[nodiscard]] auto mark_for_deletion(
        ImagesMarkForDeletionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images/{imageID}");
            builder = builder.with_path_param("imageID", req.image_id);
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

    /// update — Updates an image
    ///
    /// Updates the image name, protection setting, and tags for the specified image.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `imageID`: Unique identifier for the image to update.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /ams/v1/admin/namespaces/{namespace}/images/{imageID}
    [[nodiscard]] auto update(
        ImagesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiImageDetails, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiImageDetails, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images/{imageID}");
            builder = builder.with_path_param("imageID", req.image_id);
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
                return nlohmann::json::parse(resp.body).get<models::ApiImageDetails>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unmark_for_deletion — Returns an image to active use
    ///
    /// Restores an image marked for deletion so fleets can use it again.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:AMS:IMAGE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `imageID`: Unique identifier for the image to restore.
    /// - `namespace`: Game namespace
    ///
    /// POST /ams/v1/admin/namespaces/{namespace}/images/{imageID}/restore
    [[nodiscard]] auto unmark_for_deletion(
        ImagesUnmarkForDeletionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ams/v1/admin/namespaces/{namespace}/images/{imageID}/restore");
            builder = builder.with_path_param("imageID", req.image_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ams

#endif // !ACCELBYTE_AMS_IMAGES_RESOURCE_H_