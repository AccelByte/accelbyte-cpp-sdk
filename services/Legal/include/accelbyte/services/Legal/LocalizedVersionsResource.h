// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_LOCALIZED_VERSIONS_RESOURCE_H_
#define ACCELBYTE_LEGAL_LOCALIZED_VERSIONS_RESOURCE_H_

#include "models/LegalModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::legal {

// LocalizedVersionsGetGlobalRequest — Retrieves a localized policy version
// GET /agreement/public/localized-policy-versions/{localizedPolicyVersionId}
struct LocalizedVersionsGetGlobalRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit LocalizedVersionsGetGlobalRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsGetRequest — Retrieves a localized policy version for a namespace
// GET /agreement/public/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
struct LocalizedVersionsGetRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit LocalizedVersionsGetRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsResource handles public-scoped localized-versions operations.
class LocalizedVersionsResource {
public:
    explicit LocalizedVersionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LocalizedVersionsResource(LocalizedVersionsResource const&) = delete;
    LocalizedVersionsResource(LocalizedVersionsResource&&) = default;
    auto operator=(LocalizedVersionsResource const&) -> LocalizedVersionsResource& = delete;
    auto operator=(LocalizedVersionsResource&&) -> LocalizedVersionsResource& = default;
    ~LocalizedVersionsResource() = default;

    /// get_global — Retrieves a localized policy version
    ///
    /// Retrieves a specific localized policy version, including the parent policy version and base policy version.
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to retrieve.
    ///
    /// GET /agreement/public/localized-policy-versions/{localizedPolicyVersionId}
    [[nodiscard]] auto get_global(
        LocalizedVersionsGetGlobalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveLocalizedPolicyVersionPublicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveLocalizedPolicyVersionPublicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/localized-policy-versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RetrieveLocalizedPolicyVersionPublicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a localized policy version for a namespace
    ///
    /// Retrieves a specific localized policy version within the namespace, including the parent policy version and base policy version.
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/public/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
    [[nodiscard]] auto get(
        LocalizedVersionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveLocalizedPolicyVersionPublicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveLocalizedPolicyVersionPublicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RetrieveLocalizedPolicyVersionPublicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// LocalizedVersionsDeleteRequest — Deletes a localized policy version
// DELETE /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{localizedPolicyVersionId}
struct LocalizedVersionsDeleteRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit LocalizedVersionsDeleteRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsListRequest — Retrieves localized versions of a country-specific policy
// GET /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}
struct LocalizedVersionsListRequest {
    // Required fields
    std::string policy_version_id;

    explicit LocalizedVersionsListRequest(std::string const& policy_version_id)
        : policy_version_id(policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsCreateRequest — Creates a localized version of a country-specific policy
// POST /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}
struct LocalizedVersionsCreateRequest {
    // Required fields
    std::string policy_version_id;
    models::CreateLocalizedPolicyVersionRequest body;

    explicit LocalizedVersionsCreateRequest(std::string const& policy_version_id, models::CreateLocalizedPolicyVersionRequest const& body)
        : policy_version_id(policy_version_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsGetRequest — Retrieves a localized version of a country-specific policy
// GET /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
struct LocalizedVersionsGetRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit LocalizedVersionsGetRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsUpdateRequest — Updates a localized version of a country-specific policy
// PUT /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
struct LocalizedVersionsUpdateRequest {
    // Required fields
    std::string localized_policy_version_id;
    models::UpdateLocalizedPolicyVersionRequest body;

    explicit LocalizedVersionsUpdateRequest(std::string const& localized_policy_version_id, models::UpdateLocalizedPolicyVersionRequest const& body)
        : localized_policy_version_id(localized_policy_version_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsGenerateUploadUrlRequest — Requests a pre-signed URL for uploading a policy attachment
// POST /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/attachments
struct LocalizedVersionsGenerateUploadUrlRequest {
    // Required fields
    std::string localized_policy_version_id;
    models::UploadPolicyVersionAttachmentRequest body;

    explicit LocalizedVersionsGenerateUploadUrlRequest(std::string const& localized_policy_version_id, models::UploadPolicyVersionAttachmentRequest const& body)
        : localized_policy_version_id(localized_policy_version_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsSetDefaultRequest — Sets a localized policy version as the default
// PATCH /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/default
struct LocalizedVersionsSetDefaultRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit LocalizedVersionsSetDefaultRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// LocalizedVersionsResource handles admin-scoped localized-versions operations.
class LocalizedVersionsResource {
public:
    explicit LocalizedVersionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LocalizedVersionsResource(LocalizedVersionsResource const&) = delete;
    LocalizedVersionsResource(LocalizedVersionsResource&&) = default;
    auto operator=(LocalizedVersionsResource const&) -> LocalizedVersionsResource& = delete;
    auto operator=(LocalizedVersionsResource&&) -> LocalizedVersionsResource& = default;
    ~LocalizedVersionsResource() = default;

    /// delete — Deletes a localized policy version
    ///
    /// Deletes a localized policy version. Deletion succeeds only if the parent policy version is not active and no user has accepted the localized version.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{localizedPolicyVersionId}
    [[nodiscard]] auto delete_(
        LocalizedVersionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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

    /// list — Retrieves localized versions of a country-specific policy
    ///
    /// Retrieve versions of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to retrieve localized versions for.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}
    [[nodiscard]] auto list(
        LocalizedVersionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveLocalizedPolicyVersionResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveLocalizedPolicyVersionResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyVersionId", req.policy_version_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveLocalizedPolicyVersionResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a localized version of a country-specific policy
    ///
    /// Create a version of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to create a localized version under.
    ///
    /// POST /agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}
    [[nodiscard]] auto create(
        LocalizedVersionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CreateLocalizedPolicyVersionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CreateLocalizedPolicyVersionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/versions/{policyVersionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyVersionId", req.policy_version_id);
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
                return nlohmann::json::parse(resp.body).get<models::CreateLocalizedPolicyVersionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a localized version of a country-specific policy
    ///
    /// Retrieve a version of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
    [[nodiscard]] auto get(
        LocalizedVersionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RetrieveLocalizedPolicyVersionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RetrieveLocalizedPolicyVersionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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
                return nlohmann::json::parse(resp.body).get<models::RetrieveLocalizedPolicyVersionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a localized version of a country-specific policy
    ///
    /// Update a version of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}
    [[nodiscard]] auto update(
        LocalizedVersionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UpdateLocalizedPolicyVersionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UpdateLocalizedPolicyVersionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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
                return nlohmann::json::parse(resp.body).get<models::UpdateLocalizedPolicyVersionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Requests a pre-signed URL for uploading a policy attachment
    ///
    /// Requests a pre-signed URL for uploading an attachment for a particular localized version of a base policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to attach a document to.
    /// - `namespace`: Game namespace
    ///
    /// POST /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/attachments
    [[nodiscard]] auto generate_upload_url(
        LocalizedVersionsGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UploadLocalizedPolicyVersionAttachmentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UploadLocalizedPolicyVersionAttachmentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/attachments");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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
                return nlohmann::json::parse(resp.body).get<models::UploadLocalizedPolicyVersionAttachmentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_default — Sets a localized policy version as the default
    ///
    /// Update a localized version policy to be the default.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to set as default.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/default
    [[nodiscard]] auto set_default(
        LocalizedVersionsSetDefaultRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/localized-policy-versions/{localizedPolicyVersionId}/default");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_LOCALIZED_VERSIONS_RESOURCE_H_