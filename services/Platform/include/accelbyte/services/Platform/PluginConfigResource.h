// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_PLUGIN_CONFIG_RESOURCE_H_
#define ACCELBYTE_PLATFORM_PLUGIN_CONFIG_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

namespace admin {

// PluginConfigGetLootBoxRequest — Retrieves the lootbox plugin configuration
// GET /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
struct PluginConfigGetLootBoxRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUpdateLootBoxRequest — Updates the lootbox plugin configuration
// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
struct PluginConfigUpdateLootBoxRequest {
    // Required fields
    models::LootBoxPluginConfigUpdate body;

    explicit PluginConfigUpdateLootBoxRequest(models::LootBoxPluginConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigDeleteLootBoxRequest — Deletes the lootbox plugin configuration
// DELETE /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
struct PluginConfigDeleteLootBoxRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUploadLootBoxCertificateRequest — Uploads the lootbox plugin TLS certificate
// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/customConfig/cert
struct PluginConfigUploadLootBoxCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// PluginConfigGetLootBoxGrpcRequest — Retrieves lootbox plugin gRPC server information
// GET /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/grpcInfo
struct PluginConfigGetLootBoxGrpcRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> force;
};

// PluginConfigGetSectionRequest — Retrieves the section plugin configuration
// GET /platform/admin/namespaces/{namespace}/catalog/plugins/section
struct PluginConfigGetSectionRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUpdateSectionRequest — Updates the section plugin configuration
// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/section
struct PluginConfigUpdateSectionRequest {
    // Required fields
    models::SectionPluginConfigUpdate body;

    explicit PluginConfigUpdateSectionRequest(models::SectionPluginConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigDeleteLootSectionRequest — Deletes the section plugin configuration
// DELETE /platform/admin/namespaces/{namespace}/catalog/plugins/section
struct PluginConfigDeleteLootSectionRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUploadSectionCertificateRequest — Uploads the section plugin TLS certificate
// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/section/customConfig/cert
struct PluginConfigUploadSectionCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// PluginConfigGetRevocationRequest — Retrieves the revocation plugin config
// GET /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
struct PluginConfigGetRevocationRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUpdateRevocationRequest — Updates the revocation plugin config
// PUT /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
struct PluginConfigUpdateRevocationRequest {
    // Required fields
    models::RevocationPluginConfigUpdate body;

    explicit PluginConfigUpdateRevocationRequest(models::RevocationPluginConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigDeleteRevocationRequest — Deletes the revocation plugin config
// DELETE /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
struct PluginConfigDeleteRevocationRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// PluginConfigUploadRevocationCertificateRequest — Upload revocation plugin custom config tls cert
// PUT /platform/admin/namespaces/{namespace}/revocation/plugins/revocation/customConfig/cert
struct PluginConfigUploadRevocationCertificateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// PluginConfigResource handles admin-scoped plugin-config operations.
class PluginConfigResource {
public:
    explicit PluginConfigResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PluginConfigResource(PluginConfigResource const&) = delete;
    PluginConfigResource(PluginConfigResource&&) = default;
    auto operator=(PluginConfigResource const&) -> PluginConfigResource& = delete;
    auto operator=(PluginConfigResource&&) -> PluginConfigResource& = default;
    ~PluginConfigResource() = default;

    /// get_loot_box — Retrieves the lootbox plugin configuration
    ///
    /// Get lootbox plugin config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
    [[nodiscard]] auto get_loot_box(
        PluginConfigGetLootBoxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/lootbox");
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
                return nlohmann::json::parse(resp.body).get<models::LootBoxPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_loot_box — Updates the lootbox plugin configuration
    ///
    /// Update lootbox plugin config. Other detail info: Returns: updated service plugin config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
    [[nodiscard]] auto update_loot_box(
        PluginConfigUpdateLootBoxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/lootbox");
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
                return nlohmann::json::parse(resp.body).get<models::LootBoxPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_loot_box — Deletes the lootbox plugin configuration
    ///
    /// Deletes the lootbox plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox
    [[nodiscard]] auto delete_loot_box(
        PluginConfigDeleteLootBoxRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/lootbox");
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

    /// upload_loot_box_certificate — Uploads the lootbox plugin TLS certificate
    ///
    /// Uploads a TLS certificate for the lootbox plugin custom configuration. Returns the updated plugin configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: TLS certificate file (PEM format) for the lootbox plugin's custom gRPC connection.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/customConfig/cert
    [[nodiscard]] auto upload_loot_box_certificate(
        PluginConfigUploadLootBoxCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::LootBoxPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/customConfig/cert");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::LootBoxPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_loot_box_grpc — Retrieves lootbox plugin gRPC server information
    ///
    /// Get lootbox plugin gRPC info.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `force`: When true, forces a fresh connection check rather than returning cached information.
    ///
    /// GET /platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/grpcInfo
    [[nodiscard]] auto get_loot_box_grpc(
        PluginConfigGetLootBoxGrpcRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::GrpcServerInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::GrpcServerInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/lootbox/grpcInfo");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.force.has_value())
                builder = builder.with_query_param("force", req.force.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::GrpcServerInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_section — Retrieves the section plugin configuration
    ///
    /// Get section plugin config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/catalog/plugins/section
    [[nodiscard]] auto get_section(
        PluginConfigGetSectionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/section");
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
                return nlohmann::json::parse(resp.body).get<models::SectionPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_section — Updates the section plugin configuration
    ///
    /// Update section config. Other detail info: Returns: updated service plugin config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/section
    [[nodiscard]] auto update_section(
        PluginConfigUpdateSectionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/section");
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
                return nlohmann::json::parse(resp.body).get<models::SectionPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_loot_section — Deletes the section plugin configuration
    ///
    /// Delete section plugin config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/catalog/plugins/section
    [[nodiscard]] auto delete_loot_section(
        PluginConfigDeleteLootSectionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/section");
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

    /// upload_section_certificate — Uploads the section plugin TLS certificate
    ///
    /// Uploads a TLS certificate for the section plugin custom configuration. Returns the updated plugin configuration.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:CATALOG[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `file`: TLS certificate file (PEM format) for the section plugin's custom gRPC connection.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/catalog/plugins/section/customConfig/cert
    [[nodiscard]] auto upload_section_certificate(
        PluginConfigUploadSectionCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::SectionPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/plugins/section/customConfig/cert");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::SectionPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_revocation — Retrieves the revocation plugin config
    ///
    /// Get revocation plugin config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:REVOCATION[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
    [[nodiscard]] auto get_revocation(
        PluginConfigGetRevocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/plugins/revocation");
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
                return nlohmann::json::parse(resp.body).get<models::RevocationPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_revocation — Updates the revocation plugin config
    ///
    /// Update revocation plugin config. Other detail info: Returns: updated service plugin config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:REVOCATION[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
    [[nodiscard]] auto update_revocation(
        PluginConfigUpdateRevocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/plugins/revocation");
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
                return nlohmann::json::parse(resp.body).get<models::RevocationPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_revocation — Deletes the revocation plugin config
    ///
    /// Deletes the revocation plugin configuration for the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:REVOCATION[DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/revocation/plugins/revocation
    [[nodiscard]] auto delete_revocation(
        PluginConfigDeleteRevocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/plugins/revocation");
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

    /// upload_revocation_certificate — Upload revocation plugin custom config tls cert
    ///
    /// Upload revocation plugin custom config tls cert.Other detail info: &lt;ul&gt;&lt;li&gt;&lt;i&gt;Returns&lt;/i&gt;: updated service plugin config&lt;/li&gt;&lt;/ul&gt;
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PLUGIN:REVOCATION[UPDATE]
    ///
    /// PUT /platform/admin/namespaces/{namespace}/revocation/plugins/revocation/customConfig/cert
    [[nodiscard]] auto upload_revocation_certificate(
        PluginConfigUploadRevocationCertificateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RevocationPluginConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/revocation/plugins/revocation/customConfig/cert");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RevocationPluginConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_PLUGIN_CONFIG_RESOURCE_H_