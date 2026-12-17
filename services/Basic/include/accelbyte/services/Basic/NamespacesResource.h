// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_BASIC_NAMESPACES_RESOURCE_H_
#define ACCELBYTE_BASIC_NAMESPACES_RESOURCE_H_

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

// NamespacesListRequest — Retrieves all namespaces
// GET /basic/v1/public/namespaces
struct NamespacesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
};

// NamespacesGetRequest — Retrieves namespace info
// GET /basic/v1/public/namespaces/{namespace}
struct NamespacesGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesListPublisherRequest — Retrieves publisher namespace info for a namespace
// GET /basic/v1/public/namespaces/{namespace}/publisher
struct NamespacesListPublisherRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesResource handles public-scoped namespaces operations.
class NamespacesResource {
public:
    explicit NamespacesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NamespacesResource(NamespacesResource const&) = delete;
    NamespacesResource(NamespacesResource&&) = default;
    auto operator=(NamespacesResource const&) -> NamespacesResource& = delete;
    auto operator=(NamespacesResource&&) -> NamespacesResource& = default;
    ~NamespacesResource() = default;

    /// list — Retrieves all namespaces
    ///
    /// Retrieves all game namespaces. Use the `activeOnly` query parameter to filter results to active namespaces only.
    ///
    /// Request fields:
    ///
    /// - `activeOnly`: Only retrieves active namespaces
    ///
    /// GET /basic/v1/public/namespaces
    [[nodiscard]] auto list(
        NamespacesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces");
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::NamespaceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves namespace info
    ///
    /// Retrieves information about the specified namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}
    [[nodiscard]] auto get(
        NamespacesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceSimpleInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceSimpleInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::NamespaceSimpleInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_publisher — Retrieves publisher namespace info for a namespace
    ///
    /// Retrieves information about the publisher namespace associated with the specified namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/public/namespaces/{namespace}/publisher
    [[nodiscard]] auto list_publisher(
        NamespacesListPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespacePublisherInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespacePublisherInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/public/namespaces/{namespace}/publisher");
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
                return nlohmann::json::parse(resp.body).get<models::NamespacePublisherInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// NamespacesListRequest — Retrieves all namespaces
// GET /basic/v1/admin/namespaces
struct NamespacesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<bool> is_testing;
};

// NamespacesCreateRequest — Creates a namespace
// POST /basic/v1/admin/namespaces
struct NamespacesCreateRequest {
    // Required fields
    models::NamespaceCreate body;

    explicit NamespacesCreateRequest(models::NamespaceCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesGetRequest — Retrieves a namespace
// GET /basic/v1/admin/namespaces/{namespace}
struct NamespacesGetRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
};

// NamespacesDeleteRequest — Deletes a namespace
// DELETE /basic/v1/admin/namespaces/{namespace}
struct NamespacesDeleteRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesUpdateRequest — Updates namespace basic info
// PATCH /basic/v1/admin/namespaces/{namespace}/basic
struct NamespacesUpdateRequest {
    // Required fields
    models::NamespaceUpdate body;

    explicit NamespacesUpdateRequest(models::NamespaceUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesListChildrenRequest — Retrieves child namespaces
// GET /basic/v1/admin/namespaces/{namespace}/child
struct NamespacesListChildrenRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
};

// NamespacesGetContextRequest — Retrieves context of namespace
// GET /basic/v1/admin/namespaces/{namespace}/context
struct NamespacesGetContextRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> refresh_on_cache_miss;
};

// NamespacesListGamesRequest — Retrieves game namespaces
// GET /basic/v1/admin/namespaces/{namespace}/game
struct NamespacesListGamesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
};

// NamespacesListPublisherRequest — Retrieves publisher namespace info for a namespace
// GET /basic/v1/admin/namespaces/{namespace}/publisher
struct NamespacesListPublisherRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesUpdateStatusRequest — Updates the active status of a namespace
// PATCH /basic/v1/admin/namespaces/{namespace}/status
struct NamespacesUpdateStatusRequest {
    // Required fields
    models::NamespaceStatusUpdate body;

    explicit NamespacesUpdateStatusRequest(models::NamespaceStatusUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesUpdateTestingFlagRequest — Update namespace testing flag
// PATCH /basic/v1/admin/namespaces/{namespace}/testingFlag
struct NamespacesUpdateTestingFlagRequest {
    // Required fields
    models::NamespaceTestingFlagUpdate body;

    explicit NamespacesUpdateTestingFlagRequest(models::NamespaceTestingFlagUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// NamespacesResource handles admin-scoped namespaces operations.
class NamespacesResource {
public:
    explicit NamespacesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    NamespacesResource(NamespacesResource const&) = delete;
    NamespacesResource(NamespacesResource&&) = default;
    auto operator=(NamespacesResource const&) -> NamespacesResource& = delete;
    auto operator=(NamespacesResource&&) -> NamespacesResource& = default;
    ~NamespacesResource() = default;

    /// list — Retrieves all namespaces
    ///
    /// Retrieves all game namespaces. Use the `activeOnly` query parameter to filter results to active namespaces only.
    ///
    /// Required permission: ADMIN:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `activeOnly`: Only retrieves active namespaces
    /// - `isTesting`: filter namespaces by testing flag (true, false, or empty for all)
    ///
    /// GET /basic/v1/admin/namespaces
    [[nodiscard]] auto list(
        NamespacesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces");
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.is_testing.has_value())
                builder = builder.with_query_param("isTesting", req.is_testing.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::NamespaceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a namespace
    ///
    /// Creates a new namespace, enabled by default. In multi-tenant mode, AccelByte fills `parentNamespace` automatically: studio or publisher tokens use the requester's namespace, game tokens use the studio namespace. The operation also creates an OAuth client and returns its ID. `displayName` rules: alphanumeric characters (upper and lowercase) and the special characters `'`, `,`, `.`, `-`. Must start and end with an alphanumeric character. Spaces and special characters cannot appear consecutively.
    ///
    /// Required permission: ADMIN:NAMESPACE [CREATE]
    ///
    /// POST /basic/v1/admin/namespaces
    [[nodiscard]] auto create(
        NamespacesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces");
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
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a namespace
    ///
    /// Retrieves the specified namespace. In multi-tenant mode, the response includes the `parentNamespace` field.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Only retrieves active namespaces
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}
    [[nodiscard]] auto get(
        NamespacesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a namespace
    ///
    /// Deletes the specified namespace and returns its details.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /basic/v1/admin/namespaces/{namespace}
    [[nodiscard]] auto delete_(
        NamespacesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}");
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
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates namespace basic info
    ///
    /// Updates the display name of the specified namespace. `displayName` rules: alphanumeric characters (upper and lowercase) and the special characters `'`, `,`, `.`, `-`. Must start and end with an alphanumeric character. Spaces and special characters cannot appear consecutively.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /basic/v1/admin/namespaces/{namespace}/basic
    [[nodiscard]] auto update(
        NamespacesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/basic");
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
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_children — Retrieves child namespaces
    ///
    /// Retrieves the child namespaces of the specified namespace. Publisher namespaces return their studio namespaces; studio namespaces return their game namespaces. Use the `activeOnly` parameter to filter results to active namespaces only.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Only retrieves active namespaces
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/child
    [[nodiscard]] auto list_children(
        NamespacesListChildrenRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/child");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::NamespaceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_context — Retrieves context of namespace
    ///
    /// Retrieves contextual metadata for the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `refreshOnCacheMiss`: Whether to refresh the context when absent from the cache.
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/context
    [[nodiscard]] auto get_context(
        NamespacesGetContextRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceContext, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceContext, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/context");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.refresh_on_cache_miss.has_value())
                builder = builder.with_query_param("refreshOnCacheMiss", req.refresh_on_cache_miss.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::NamespaceContext>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_games — Retrieves game namespaces
    ///
    /// Retrieves game namespaces. In multi-tenant mode, a super admin namespace returns all game namespaces across its studio namespaces. Use `activeOnly` to filter results to active namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Only retrieves active namespaces
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/game
    [[nodiscard]] auto list_games(
        NamespacesListGamesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::NamespaceInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/game");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::NamespaceInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_publisher — Retrieves publisher namespace info for a namespace
    ///
    /// Retrieves information about the publisher namespace associated with the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /basic/v1/admin/namespaces/{namespace}/publisher
    [[nodiscard]] auto list_publisher(
        NamespacesListPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespacePublisherInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespacePublisherInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/publisher");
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
                return nlohmann::json::parse(resp.body).get<models::NamespacePublisherInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Updates the active status of a namespace
    ///
    /// Changes the status of the specified namespace to `ACTIVE` or `INACTIVE`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /basic/v1/admin/namespaces/{namespace}/status
    [[nodiscard]] auto update_status(
        NamespacesUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/status");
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
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_testing_flag — Update namespace testing flag
    ///
    /// Update namespace testing flag.&lt;br&gt;In multi-tenant mode, this is only applicable for studio namespaces, not game namespaces.&lt;br&gt;Other detail info: &lt;ul&gt;&lt;li&gt;&lt;i&gt;Returns&lt;/i&gt;: updated namespace&lt;/li&gt;&lt;/ul&gt;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:NAMESPACE:TESTINGFLAG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: namespace, only accept alphabet and numeric
    ///
    /// PATCH /basic/v1/admin/namespaces/{namespace}/testingFlag
    [[nodiscard]] auto update_testing_flag(
        NamespacesUpdateTestingFlagRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::NamespaceInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::NamespaceInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/basic/v1/admin/namespaces/{namespace}/testingFlag");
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
                return nlohmann::json::parse(resp.body).get<models::NamespaceInfo>();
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

#endif // !ACCELBYTE_BASIC_NAMESPACES_RESOURCE_H_