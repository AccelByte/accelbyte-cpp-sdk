// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_CSM_IMAGES_RESOURCE_H_
#define ACCELBYTE_CSM_IMAGES_RESOURCE_H_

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

// ImagesListRequest — Get a list of container images (v5)
// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/images
struct ImagesListRequest {
    // Required fields
    std::string app;

    explicit ImagesListRequest(std::string const& app)
        : app(app) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> cached;
};

// ImagesDeleteRequest — Delete app images (v5)
// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/images
struct ImagesDeleteRequest {
    // Required fields
    std::string app;
    models::ApimodelDeleteAppImagesV5Request body;

    explicit ImagesDeleteRequest(std::string const& app, models::ApimodelDeleteAppImagesV5Request const& body)
        : app(app), body(body) {}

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

    /// list — Get a list of container images (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:IMAGE [READ]&lt;/code&gt;
    ///
    /// Get a list of container images. Default &#39;cached&#39; parameter is &#39;true&#39;.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    /// - `cached`: Get Cached Images
    ///
    /// GET /csm/v5/admin/namespaces/{namespace}/apps/{app}/images
    [[nodiscard]] auto list(
        ImagesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelGetAppImageListV5Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelGetAppImageListV5Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/images");
            builder = builder.with_path_param("app", req.app);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.cached.has_value())
                builder = builder.with_query_param("cached", req.cached.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelGetAppImageListV5Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Delete app images (v5)
    ///
    /// Required permission : &lt;code&gt;ADMIN:NAMESPACE:{namespace}:EXTEND:IMAGE [DELETE]&lt;/code&gt;
    ///
    /// Deletes the provided image tags from the app image repository.
    /// Returns 409 if any requested tag is currently referenced by the
    /// app&#39;s latest deployment.
    ///
    /// Request fields:
    ///
    /// - `app`: App Name
    /// - `namespace`: Game namespace
    ///
    /// DELETE /csm/v5/admin/namespaces/{namespace}/apps/{app}/images
    [[nodiscard]] auto delete_(
        ImagesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/csm/v5/admin/namespaces/{namespace}/apps/{app}/images");
            builder = builder.with_path_param("app", req.app);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::csm

#endif // !ACCELBYTE_CSM_IMAGES_RESOURCE_H_