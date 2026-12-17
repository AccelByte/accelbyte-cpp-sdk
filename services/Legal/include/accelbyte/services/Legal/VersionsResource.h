// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_VERSIONS_RESOURCE_H_
#define ACCELBYTE_LEGAL_VERSIONS_RESOURCE_H_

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

namespace admin {

// VersionsDeleteRequest — Deletes a version of a policy
// DELETE /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}
struct VersionsDeleteRequest {
    // Required fields
    std::string policy_version_id;

    explicit VersionsDeleteRequest(std::string const& policy_version_id)
        : policy_version_id(policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VersionsUpdateRequest — Updates a version of a policy
// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}
struct VersionsUpdateRequest {
    // Required fields
    std::string policy_version_id;
    models::UpdatePolicyVersionRequest body;

    explicit VersionsUpdateRequest(std::string const& policy_version_id, models::UpdatePolicyVersionRequest const& body)
        : policy_version_id(policy_version_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VersionsPublishRequest — Publishes a country-specific policy version
// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/latest
struct VersionsPublishRequest {
    // Required fields
    std::string policy_version_id;

    explicit VersionsPublishRequest(std::string const& policy_version_id)
        : policy_version_id(policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> should_notify;
};

// VersionsUnpublishRequest — Revokes the published status of a policy version
// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/unpublish
struct VersionsUnpublishRequest {
    // Required fields
    std::string policy_version_id;

    explicit VersionsUnpublishRequest(std::string const& policy_version_id)
        : policy_version_id(policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VersionsListRequest — Retrieves versions of a country-specific policy
// GET /agreement/admin/namespaces/{namespace}/policies/{policyId}/versions
struct VersionsListRequest {
    // Required fields
    std::string policy_id;

    explicit VersionsListRequest(std::string const& policy_id)
        : policy_id(policy_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> version_id;
};

// VersionsCreateRequest — Creates a version of a country-specific policy
// POST /agreement/admin/namespaces/{namespace}/policies/{policyId}/versions
struct VersionsCreateRequest {
    // Required fields
    std::string policy_id;
    models::CreatePolicyVersionRequest body;

    explicit VersionsCreateRequest(std::string const& policy_id, models::CreatePolicyVersionRequest const& body)
        : policy_id(policy_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// VersionsResource handles admin-scoped versions operations.
class VersionsResource {
public:
    explicit VersionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    VersionsResource(VersionsResource const&) = delete;
    VersionsResource(VersionsResource&&) = default;
    auto operator=(VersionsResource const&) -> VersionsResource& = delete;
    auto operator=(VersionsResource&&) -> VersionsResource& = default;
    ~VersionsResource() = default;

    /// delete — Deletes a version of a policy
    ///
    /// Deletes a policy version. Deletion succeeds only if the version has no publication record and no user has accepted it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to delete.
    ///
    /// DELETE /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}
    [[nodiscard]] auto delete_(
        VersionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update — Updates a version of a policy
    ///
    /// Update a particular policy version.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to update.
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}
    [[nodiscard]] auto update(
        VersionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::UpdatePolicyVersionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::UpdatePolicyVersionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}");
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
                return nlohmann::json::parse(resp.body).get<models::UpdatePolicyVersionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// publish — Publishes a country-specific policy version
    ///
    /// Manually publish a version of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to publish.
    /// - `shouldNotify`: Whether to notify users when this version goes live.
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/latest
    [[nodiscard]] auto publish(
        VersionsPublishRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/latest");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyVersionId", req.policy_version_id);
            builder = builder.with_bearer_token();
            if (req.should_notify.has_value())
                builder = builder.with_query_param("shouldNotify", req.should_notify.value() ? "true" : "false");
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

    /// unpublish — Revokes the published status of a policy version
    ///
    /// Removes the published status from a policy version. The revert succeeds only if no user has accepted it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyVersionId`: ID of the policy version to revert to draft status.
    ///
    /// PATCH /agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/unpublish
    [[nodiscard]] auto unpublish(
        VersionsUnpublishRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/versions/{policyVersionId}/unpublish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyVersionId", req.policy_version_id);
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

    /// list — Retrieves versions of a country-specific policy
    ///
    /// Retrieve a version of a particular country specific policy. If version is not provided, the Legal Service will assume caller requesting all versions from country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyId`: ID of the policy to retrieve versions for.
    /// - `versionId`: ID of a specific version to retrieve. Omit to retrieve all versions.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/policies/{policyId}/versions
    [[nodiscard]] auto list(
        VersionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrievePolicyVersionResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrievePolicyVersionResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/{policyId}/versions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyId", req.policy_id);
            builder = builder.with_bearer_token();
            if (req.version_id.has_value())
                builder = builder.with_query_param("versionId", req.version_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrievePolicyVersionResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a version of a country-specific policy
    ///
    /// Create a version of a particular country-specific policy.
    ///
    /// Required permission: ADMIN:NAMESPACE:*:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `policyId`: ID of the policy to create a version under.
    ///
    /// POST /agreement/admin/namespaces/{namespace}/policies/{policyId}/versions
    [[nodiscard]] auto create(
        VersionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CreatePolicyVersionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CreatePolicyVersionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/policies/{policyId}/versions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("policyId", req.policy_id);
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
                return nlohmann::json::parse(resp.body).get<models::CreatePolicyVersionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::legal

#endif // !ACCELBYTE_LEGAL_VERSIONS_RESOURCE_H_