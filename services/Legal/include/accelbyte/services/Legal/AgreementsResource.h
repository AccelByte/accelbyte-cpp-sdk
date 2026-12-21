// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LEGAL_AGREEMENTS_RESOURCE_H_
#define ACCELBYTE_LEGAL_AGREEMENTS_RESOURCE_H_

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

// AgreementsUpdateConsentRequest — Accepts or revokes marketing preference consent
// PATCH /agreement/public/agreements/localized-policy-versions/preferences
struct AgreementsUpdateConsentRequest {
    // Required fields
    std::vector<models::AcceptAgreementRequest> body;

    explicit AgreementsUpdateConsentRequest(std::vector<models::AcceptAgreementRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsAcceptRequest — Accepts a localized policy version
// POST /agreement/public/agreements/localized-policy-versions/{localizedPolicyVersionId}
struct AgreementsAcceptRequest {
    // Required fields
    std::string localized_policy_version_id;

    explicit AgreementsAcceptRequest(std::string const& localized_policy_version_id)
        : localized_policy_version_id(localized_policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsListMyAcceptedRequest — Retrieves the current user's accepted legal agreements
// GET /agreement/public/agreements/policies
struct AgreementsListMyAcceptedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsBulkAcceptRequest — Accepts policy versions in bulk
// POST /agreement/public/agreements/policies
struct AgreementsBulkAcceptRequest {
    // Required fields
    std::vector<models::AcceptAgreementRequest> body;

    explicit AgreementsBulkAcceptRequest(std::vector<models::AcceptAgreementRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsResource handles public-scoped agreements operations.
class AgreementsResource {
public:
    explicit AgreementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AgreementsResource(AgreementsResource const&) = delete;
    AgreementsResource(AgreementsResource&&) = default;
    auto operator=(AgreementsResource const&) -> AgreementsResource& = delete;
    auto operator=(AgreementsResource&&) -> AgreementsResource& = default;
    ~AgreementsResource() = default;

    /// update_consent — Accepts or revokes marketing preference consent
    ///
    /// Change marketing preference consent.
    ///
    /// PATCH /agreement/public/agreements/localized-policy-versions/preferences
    [[nodiscard]] auto update_consent(
        AgreementsUpdateConsentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/public/agreements/localized-policy-versions/preferences");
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

    /// accept — Accepts a localized policy version
    ///
    /// Accepts a legal policy version. Supply with localized version policy id to accept an agreement
    ///
    /// Request fields:
    ///
    /// - `localizedPolicyVersionId`: ID of the localized policy version to accept.
    ///
    /// POST /agreement/public/agreements/localized-policy-versions/{localizedPolicyVersionId}
    [[nodiscard]] auto accept(
        AgreementsAcceptRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/public/agreements/localized-policy-versions/{localizedPolicyVersionId}");
            builder = builder.with_path_param("localizedPolicyVersionId", req.localized_policy_version_id);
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

    /// list_my_accepted — Retrieves the current user's accepted legal agreements
    ///
    /// Retrieve accepted Legal Agreements.
    ///
    /// GET /agreement/public/agreements/policies
    [[nodiscard]] auto list_my_accepted(
        AgreementsListMyAcceptedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveAcceptedAgreementResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveAcceptedAgreementResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/public/agreements/policies");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveAcceptedAgreementResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_accept — Accepts policy versions in bulk
    ///
    /// Accepts many legal policy versions all at once. Supply with localized version policy id to accept an agreement.
    ///
    /// POST /agreement/public/agreements/policies
    [[nodiscard]] auto bulk_accept(
        AgreementsBulkAcceptRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AcceptAgreementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AcceptAgreementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/public/agreements/policies");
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
                return nlohmann::json::parse(resp.body).get<models::AcceptAgreementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// AgreementsUpdateConsentRequest — Updates a user's preference consent settings
// PATCH /agreement/admin/agreements/localized-policy-versions/preferences/namespaces/{namespace}/userId/{userId}
struct AgreementsUpdateConsentRequest {
    // Required fields
    std::string user_id;
    std::vector<models::AcceptAgreementRequest> body;

    explicit AgreementsUpdateConsentRequest(std::string const& user_id, std::vector<models::AcceptAgreementRequest> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsBulkGetAcceptedRequest — Retrieves accepted legal agreements for a set of users
// POST /agreement/admin/namespaces/{namespace}/agreements
struct AgreementsBulkGetAcceptedRequest {
    // Required fields
    models::UsersAgreementsRequest body;

    explicit AgreementsBulkGetAcceptedRequest(models::UsersAgreementsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsListAcceptedRequest — Retrieves accepted legal agreements for a user
// GET /agreement/admin/namespaces/{namespace}/agreements/policies/users/{userId}
struct AgreementsListAcceptedRequest {
    // Required fields
    std::string user_id;

    explicit AgreementsListAcceptedRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> exclude_other_namespaces_policies;
};

// AgreementsListUsersByVersionRequest — Retrieves users who have accepted a specific policy version
// GET /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users
struct AgreementsListUsersByVersionRequest {
    // Required fields
    std::string policy_version_id;

    explicit AgreementsListUsersByVersionRequest(std::string const& policy_version_id)
        : policy_version_id(policy_version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> convert_game_user_id;
    std::optional<std::string> keyword;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
};

// AgreementsGenerateExportedCsvDownloadUrlRequest — Downloads an exported CSV of users' accepted agreements
// GET /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/download
struct AgreementsGenerateExportedCsvDownloadUrlRequest {
    // Required fields
    std::string export_id;

    explicit AgreementsGenerateExportedCsvDownloadUrlRequest(std::string const& export_id)
        : export_id(export_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// AgreementsStartCsvExportRequest — Starts an export of users' accepted agreements to CSV
// POST /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/initiate
struct AgreementsStartCsvExportRequest {
    // Required fields
    std::string policy_version_id;
    std::string start;

    explicit AgreementsStartCsvExportRequest(std::string const& policy_version_id, std::string const& start)
        : policy_version_id(policy_version_id), start(start) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end;
};

// AgreementsBulkAcceptOnBehalfRequest — Accepts a set of policy versions on behalf of a user
// POST /agreement/admin/namespaces/{namespace}/users/{userId}/agreements/policies
struct AgreementsBulkAcceptOnBehalfRequest {
    // Required fields
    std::string user_id;
    std::string client_id;
    std::string country_code;
    std::vector<models::AcceptAgreementRequest> body;

    explicit AgreementsBulkAcceptOnBehalfRequest(std::string const& user_id, std::string const& client_id, std::string const& country_code, std::vector<models::AcceptAgreementRequest> const& body)
        : user_id(user_id), client_id(client_id), country_code(country_code), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> publisher_user_id;
};

// AgreementsResource handles admin-scoped agreements operations.
class AgreementsResource {
public:
    explicit AgreementsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    AgreementsResource(AgreementsResource const&) = delete;
    AgreementsResource(AgreementsResource&&) = default;
    auto operator=(AgreementsResource const&) -> AgreementsResource& = delete;
    auto operator=(AgreementsResource&&) -> AgreementsResource& = default;
    ~AgreementsResource() = default;

    /// update_consent — Updates a user's preference consent settings
    ///
    /// Will Update Preference Consent
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /agreement/admin/agreements/localized-policy-versions/preferences/namespaces/{namespace}/userId/{userId}
    [[nodiscard]] auto update_consent(
        AgreementsUpdateConsentRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/agreement/admin/agreements/localized-policy-versions/preferences/namespaces/{namespace}/userId/{userId}");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// bulk_get_accepted — Retrieves accepted legal agreements for a set of users
    ///
    /// Returns all accepted legal agreements for each user, including agreements of game users when the publisher user has a corresponding game account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /agreement/admin/namespaces/{namespace}/agreements
    [[nodiscard]] auto bulk_get_accepted(
        AgreementsBulkGetAcceptedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::UserAgreementsResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::UserAgreementsResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/agreements");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::UserAgreementsResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_accepted — Retrieves accepted legal agreements for a user
    ///
    /// Will return all accepted Legal Agreements for specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `excludeOtherNamespacesPolicies`: Whether to restrict the query to policies in this namespace only. Defaults to false.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/agreements/policies/users/{userId}
    [[nodiscard]] auto list_accepted(
        AgreementsListAcceptedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::RetrieveAcceptedAgreementResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::RetrieveAcceptedAgreementResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/agreements/policies/users/{userId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.exclude_other_namespaces_policies.has_value())
                builder = builder.with_query_param("excludeOtherNamespacesPolicies", req.exclude_other_namespaces_policies.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::RetrieveAcceptedAgreementResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_users_by_version — Retrieves users who have accepted a specific policy version
    ///
    /// Returns all users who have accepted a specific policy version. Supports offset/limit pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `convertGameUserId`: In the publisher legal scenario, whether to return the publisher user ID instead of the game user ID in the response.
    /// - `keyword`: Display name or email or username
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `policyVersionId`: ID of the policy version to filter accepted agreements by.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users
    [[nodiscard]] auto list_users_by_version(
        AgreementsListUsersByVersionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::PagedRetrieveUserAcceptedAgreementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::PagedRetrieveUserAcceptedAgreementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/agreements/policy-versions/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("policyVersionId", req.policy_version_id);
            if (req.convert_game_user_id.has_value())
                builder = builder.with_query_param("convertGameUserId", req.convert_game_user_id.value() ? "true" : "false");
            if (req.keyword.has_value())
                builder = builder.with_query_param("keyword", req.keyword.value());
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
                return nlohmann::json::parse(resp.body).get<models::PagedRetrieveUserAcceptedAgreementResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_exported_csv_download_url — Downloads an exported CSV of users' accepted agreements
    ///
    /// Checks the status of an export process. If the export is complete, returns a download URL for the CSV file.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `exportId`: ID of the export job to retrieve.
    ///
    /// GET /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/download
    [[nodiscard]] auto generate_exported_csv_download_url(
        AgreementsGenerateExportedCsvDownloadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::DownloadExportedAgreementsInCSVResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::DownloadExportedAgreementsInCSVResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/download");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("exportId", req.export_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::DownloadExportedAgreementsInCSVResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start_csv_export — Starts an export of users' accepted agreements to CSV
    ///
    /// Starts an export of users who have accepted a specific policy version into a CSV file. To check export status once started, use the download operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:LEGAL [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `end`: End time of signing date to retrieve, will use current time if not specified. Using ISO 8601 format yyyy-MM-dd'T'HH:mm:ss'Z', e.g. 2024-01-01T00:00:00Z
    /// - `policyVersionId`: ID of the policy version to export accepted agreements for.
    /// - `start`: Start time of signing date to retrieve. Using ISO 8601 format yyyy-MM-dd'T'HH:mm:ss'Z', e.g. 2024-01-01T00:00:00Z
    ///
    /// POST /agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/initiate
    [[nodiscard]] auto start_csv_export(
        AgreementsStartCsvExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::InitiateExportAgreementsToCSVResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::InitiateExportAgreementsToCSVResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/agreements/policy-versions/users/export-csv/initiate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("policyVersionId", req.policy_version_id);
            builder = builder.with_query_param("start", req.start);
            if (req.end.has_value())
                builder = builder.with_query_param("end", req.end.value());
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::InitiateExportAgreementsToCSVResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_accept_on_behalf — Accepts a set of policy versions on behalf of a user
    ///
    /// Accepts many legal policy versions all at once. Supply with localized version policy id and user ID to accept an agreement.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:LEGAL [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `publisherUserId`: AccelByte user ID of the publisher account, used for publisher legal scenarios.
    /// - `clientId`: OAuth client ID
    /// - `countryCode`: ISO 3166-1 alpha-2 country code to scope the policy acceptance.
    ///
    /// POST /agreement/admin/namespaces/{namespace}/users/{userId}/agreements/policies
    [[nodiscard]] auto bulk_accept_on_behalf(
        AgreementsBulkAcceptOnBehalfRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AcceptAgreementResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AcceptAgreementResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/agreement/admin/namespaces/{namespace}/users/{userId}/agreements/policies");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("clientId", req.client_id);
            builder = builder.with_query_param("countryCode", req.country_code);
            if (req.publisher_user_id.has_value())
                builder = builder.with_query_param("publisherUserId", req.publisher_user_id.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AcceptAgreementResponse>();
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

#endif // !ACCELBYTE_LEGAL_AGREEMENTS_RESOURCE_H_