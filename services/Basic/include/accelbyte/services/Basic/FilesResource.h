// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_FILES_RESOURCE_H_
#define ACCELBYTE_BASIC_FILES_RESOURCE_H_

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

// FilesGenerateUploadUrlRequest — Generates an upload URL
// POST /basic/v1/public/namespaces/{namespace}/folders/{folder}/files
struct FilesGenerateUploadUrlRequest {
    // Required fields
    std::string folder;
    std::string file_type;

    explicit FilesGenerateUploadUrlRequest(std::string const& folder, std::string const& file_type)
        : folder(folder), file_type(file_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FilesGenerateUserUploadUrlRequest — Generates an upload URL for user content
// POST /basic/v1/public/namespaces/{namespace}/users/{userId}/files
struct FilesGenerateUserUploadUrlRequest {
    // Required fields
    std::string user_id;
    std::string file_type;

    explicit FilesGenerateUserUploadUrlRequest(std::string const& user_id, std::string const& file_type)
        : user_id(user_id), file_type(file_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
};

// FilesResource handles public-scoped files operations.
class FilesResource {
public:
    explicit FilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FilesResource(FilesResource const&) = delete;
    FilesResource(FilesResource&&) = default;
    auto operator=(FilesResource const&) -> FilesResource& = delete;
    auto operator=(FilesResource&&) -> FilesResource& = default;
    ~FilesResource() = default;

    /// generate_upload_url — Generates an upload URL
    ///
    /// Generates a pre-signed upload URL for the specified folder. The URL is valid for 10 minutes.
    ///
    /// Required permission: NAMESPACE:{namespace}:FILEUPLOAD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `folder`: Destination folder for the uploaded file. Must be 1–6 characters; `\` and `<>` are not allowed.
    /// - `namespace`: Game namespace
    /// - `fileType`: One of the these types: jpeg, jpg, png, bmp, gif, mp3, bin, webp
    ///
    /// POST /basic/v1/public/namespaces/{namespace}/folders/{folder}/files
    [[nodiscard]] auto generate_upload_url(
        FilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/folders/{folder}/files");
            builder = builder.with_path_param("folder", req.folder);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("fileType", req.file_type);
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FileUploadUrlInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_user_upload_url — Generates an upload URL for user content
    ///
    /// Generates a pre-signed upload URL for user content. The URL is valid for 10 minutes. Storage limits vary by upload category:
    ///
    /// - **Default**: 10 files and 100 MB per user.
    /// - **Reporting**: 3 files and 30 MB per user per hour.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:FILEUPLOAD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `category`: Upload category. Supported categories: default, reporting
    /// - `fileType`: One of the these types: jpeg, jpg, png, bmp, gif, mp3, bin, webp
    ///
    /// POST /basic/v1/public/namespaces/{namespace}/users/{userId}/files
    [[nodiscard]] auto generate_user_upload_url(
        FilesGenerateUserUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/users/{userId}/files");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("fileType", req.file_type);
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FileUploadUrlInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// FilesGenerateUploadUrlRequest — Generates an upload URL
// POST /basic/v1/admin/namespaces/{namespace}/folders/{folder}/files
struct FilesGenerateUploadUrlRequest {
    // Required fields
    std::string folder;
    std::string file_type;

    explicit FilesGenerateUploadUrlRequest(std::string const& folder, std::string const& file_type)
        : folder(folder), file_type(file_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// FilesGenerateUserUploadUrlRequest — Generates an upload URL for user content
// POST /basic/v1/admin/namespaces/{namespace}/users/{userId}/files
struct FilesGenerateUserUploadUrlRequest {
    // Required fields
    std::string user_id;
    std::string file_type;

    explicit FilesGenerateUserUploadUrlRequest(std::string const& user_id, std::string const& file_type)
        : user_id(user_id), file_type(file_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> category;
};

// FilesResource handles admin-scoped files operations.
class FilesResource {
public:
    explicit FilesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    FilesResource(FilesResource const&) = delete;
    FilesResource(FilesResource&&) = default;
    auto operator=(FilesResource const&) -> FilesResource& = delete;
    auto operator=(FilesResource&&) -> FilesResource& = default;
    ~FilesResource() = default;

    /// generate_upload_url — Generates an upload URL
    ///
    /// Generates a pre-signed upload URL for the specified folder. The URL is valid for 10 minutes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:FILEUPLOAD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `folder`: Destination folder for the uploaded file. Must be 1–6 characters; `\` and `<>` are not allowed.
    /// - `namespace`: Game namespace
    /// - `fileType`: One of the these types: jpeg, jpg, png, bmp, gif, mp3, bin, webp, mp4, webm
    ///
    /// POST /basic/v1/admin/namespaces/{namespace}/folders/{folder}/files
    [[nodiscard]] auto generate_upload_url(
        FilesGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/folders/{folder}/files");
            builder = builder.with_path_param("folder", req.folder);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("fileType", req.file_type);
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FileUploadUrlInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_user_upload_url — Generates an upload URL for user content
    ///
    /// Generates a pre-signed upload URL for user content. The URL is valid for 10 minutes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:FILEUPLOAD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `category`: Upload category. Supported categories: default, reporting
    /// - `fileType`: One of the these types: jpeg, jpg, png, bmp, gif, mp3, bin, webp, mp4, webm
    ///
    /// POST /basic/v1/admin/namespaces/{namespace}/users/{userId}/files
    [[nodiscard]] auto generate_user_upload_url(
        FilesGenerateUserUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::FileUploadUrlInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/users/{userId}/files");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("fileType", req.file_type);
            if (req.category.has_value())
                builder = builder.with_query_param("category", req.category.value());
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::FileUploadUrlInfo>();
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

#endif // !ACCELBYTE_BASIC_FILES_RESOURCE_H_