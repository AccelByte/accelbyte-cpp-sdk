// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_FILES_RESOURCE_H_
#define ACCELBYTE_CSM_FILES_RESOURCE_H_

#include "models/CsmModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::csm {

namespace admin {

// FilesGetRequest — Retrieves a hosted static file
// GET /csm/v1/admin/namespaces/{namespace}/files/{filePath}
struct FilesGetRequest {
    // Required fields
    std::string file_path;

    explicit FilesGetRequest(std::string const& file_path)
        : file_path(file_path) {}

    // Optional fields
    std::optional<std::string> namespace_;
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

    /// get — Retrieves a hosted static file
    ///
    /// Serves static files used by Extend features, such as App UI files. Files are served with immutable caching headers.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:EXTEND:FILES [READ]
    ///
    /// Request fields:
    ///
    /// - `filePath`: Path to file under namespace assets
    /// - `namespace`: Game namespace
    ///
    /// GET /csm/v1/admin/namespaces/{namespace}/files/{filePath}
    [[nodiscard]] auto get(
        FilesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v1/admin/namespaces/{namespace}/files/{filePath}");
            builder = builder.with_path_param("filePath", req.file_path);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_FILES_RESOURCE_H_