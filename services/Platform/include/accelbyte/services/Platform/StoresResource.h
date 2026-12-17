// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_STORES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_STORES_RESOURCE_H_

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

// StoresListRequest — Lists all stores in a namespace
// GET /platform/public/namespaces/{namespace}/stores
struct StoresListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresResource handles public-scoped stores operations.
class StoresResource {
public:
    explicit StoresResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StoresResource(StoresResource const&) = delete;
    StoresResource(StoresResource&&) = default;
    auto operator=(StoresResource const&) -> StoresResource& = delete;
    auto operator=(StoresResource&&) -> StoresResource& = default;
    ~StoresResource() = default;

    /// list — Lists all stores in a namespace
    ///
    /// Lists all stores in the namespace. Users with PREVIEW or SANDBOX permissions can view draft stores.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/public/namespaces/{namespace}/stores
    [[nodiscard]] auto list(
        StoresListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::StoreInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::StoreInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/stores");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::StoreInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// StoresGetCatalogConfigRequest — Retrieves the catalog configuration
// GET /platform/admin/namespaces/{namespace}/catalog/configs
struct StoresGetCatalogConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresUpdateCatalogConfigRequest — Updates the catalog configuration
// PUT /platform/admin/namespaces/{namespace}/catalog/configs
struct StoresUpdateCatalogConfigRequest {
    // Required fields
    models::CatalogConfigUpdate body;

    explicit StoresUpdateCatalogConfigRequest(models::CatalogConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresListRequest — Lists stores in a namespace
// GET /platform/admin/namespaces/{namespace}/stores
struct StoresListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresCreateRequest — Creates a store
// POST /platform/admin/namespaces/{namespace}/stores
struct StoresCreateRequest {
    // Required fields
    models::StoreCreate body;

    explicit StoresCreateRequest(models::StoreCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresGetCatalogDefinitionRequest — Retrieves the catalog definition
// GET /platform/admin/namespaces/{namespace}/stores/catalogDefinition
struct StoresGetCatalogDefinitionRequest {
    // Required fields
    std::string catalog_type;

    explicit StoresGetCatalogDefinitionRequest(std::string const& catalog_type)
        : catalog_type(catalog_type) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresDownloadTemplateRequest — Downloads CSV templates for store import
// GET /platform/admin/namespaces/{namespace}/stores/downloadCSVTemplates
struct StoresDownloadTemplateRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresExportCsvRequest — Exports a store to CSV format
// POST /platform/admin/namespaces/{namespace}/stores/exportByCSV
struct StoresExportCsvRequest {
    // Required fields
    models::ExportStoreToCSVRequest body;

    explicit StoresExportCsvRequest(models::ExportStoreToCSVRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresGetPublishedRequest — Retrieves the published store
// GET /platform/admin/namespaces/{namespace}/stores/published
struct StoresGetPublishedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresDeletePublishedRequest — Deletes the published store
// DELETE /platform/admin/namespaces/{namespace}/stores/published
struct StoresDeletePublishedRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresGetBackupRequest — Retrieves the published store's backup
// GET /platform/admin/namespaces/{namespace}/stores/published/backup
struct StoresGetBackupRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresRollbackRequest — Rolls back the published store
// PUT /platform/admin/namespaces/{namespace}/stores/published/rollback
struct StoresRollbackRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresGetRequest — Retrieves a store
// GET /platform/admin/namespaces/{namespace}/stores/{storeId}
struct StoresGetRequest {
    // Required fields
    std::string store_id;

    explicit StoresGetRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresUpdateRequest — Updates a store
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}
struct StoresUpdateRequest {
    // Required fields
    std::string store_id;
    models::StoreUpdate body;

    explicit StoresUpdateRequest(std::string const& store_id, models::StoreUpdate const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresDeleteRequest — Deletes a store
// DELETE /platform/admin/namespaces/{namespace}/stores/{storeId}
struct StoresDeleteRequest {
    // Required fields
    std::string store_id;

    explicit StoresDeleteRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresCloneRequest — Clones a store
// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/clone
struct StoresCloneRequest {
    // Required fields
    std::string store_id;

    explicit StoresCloneRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> target_store_id;
};

// StoresGetImportHistoryRequest — Queries store import history
// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/import/history
struct StoresGetImportHistoryRequest {
    // Required fields
    std::string store_id;

    explicit StoresGetImportHistoryRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> start;
    std::optional<bool> success;
};

// StoresImportCsvRequest — Imports a store from CSV format
// POST /platform/admin/namespaces/{namespace}/stores/{storeId}/importByCSV
struct StoresImportCsvRequest {
    // Required fields
    std::string store_id;

    explicit StoresImportCsvRequest(std::string const& store_id)
        : store_id(store_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> category;
    std::optional<accelbyte::FilePart> display;
    std::optional<accelbyte::FilePart> item;
    std::optional<std::string> notes;
    std::optional<accelbyte::FilePart> section;
};

// StoresImportRequest — Imports a store from a file
// PUT /platform/v2/admin/namespaces/{namespace}/stores/import
struct StoresImportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> store_id;
    std::optional<bool> strict_mode;
    std::optional<accelbyte::FilePart> file;
};

// StoresExportRequest — Exports a store's items
// POST /platform/v2/admin/namespaces/{namespace}/stores/{storeId}/export
struct StoresExportRequest {
    // Required fields
    std::string store_id;
    models::ExportStoreRequest body;

    explicit StoresExportRequest(std::string const& store_id, models::ExportStoreRequest const& body)
        : store_id(store_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// StoresResource handles admin-scoped stores operations.
class StoresResource {
public:
    explicit StoresResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    StoresResource(StoresResource const&) = delete;
    StoresResource(StoresResource&&) = default;
    auto operator=(StoresResource const&) -> StoresResource& = delete;
    auto operator=(StoresResource&&) -> StoresResource& = default;
    ~StoresResource() = default;

    /// get_catalog_config — Retrieves the catalog configuration
    ///
    /// Get catalog config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/catalog/configs
    [[nodiscard]] auto get_catalog_config(
        StoresGetCatalogConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CatalogConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CatalogConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/configs");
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
                return nlohmann::json::parse(resp.body).get<models::CatalogConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_catalog_config — Updates the catalog configuration
    ///
    /// Update catalog config. Other detail info: Returns: updated catalog config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE[UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/catalog/configs
    [[nodiscard]] auto update_catalog_config(
        StoresUpdateCatalogConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::CatalogConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::CatalogConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/catalog/configs");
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
                return nlohmann::json::parse(resp.body).get<models::CatalogConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists stores in a namespace
    ///
    /// Lists all stores available in the specified namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores
    [[nodiscard]] auto list(
        StoresListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::StoreInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::StoreInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::StoreInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a store
    ///
    /// Creates a new unpublished store in the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/stores
    [[nodiscard]] auto create(
        StoresCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores");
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
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_catalog_definition — Retrieves the catalog definition
    ///
    /// Retrieves the catalog definition used for importing and exporting store data by CSV.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE[READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `catalogType`: Catalog type to retrieve the definition for.
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/catalogDefinition
    [[nodiscard]] auto get_catalog_definition(
        StoresGetCatalogDefinitionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::CatalogDefinitionInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::CatalogDefinitionInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/catalogDefinition");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("catalogType", req.catalog_type);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::CatalogDefinitionInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// download_template — Downloads CSV templates for store import
    ///
    /// Downloads CSV templates used for importing store data.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/downloadCSVTemplates
    [[nodiscard]] auto download_template(
        StoresDownloadTemplateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/downloadCSVTemplates");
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export_csv — Exports a store to CSV format
    ///
    /// Exports store catalog data to CSV format.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/stores/exportByCSV
    [[nodiscard]] auto export_csv(
        StoresExportCsvRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/exportByCSV");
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_published — Retrieves the published store
    ///
    /// Retrieves basic information for the published store, excluding category and item details.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/published
    [[nodiscard]] auto get_published(
        StoresGetPublishedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/published");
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
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_published — Deletes the published store
    ///
    /// Deletes the published store, including all categories and items. Do not call this operation after the store launches publicly.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/stores/published
    [[nodiscard]] auto delete_published(
        StoresDeletePublishedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/published");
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
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_backup — Retrieves the published store's backup
    ///
    /// Retrieves the backup snapshot for the published store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/published/backup
    [[nodiscard]] auto get_backup(
        StoresGetBackupRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreBackupInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreBackupInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/published/backup");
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
                return nlohmann::json::parse(resp.body).get<models::StoreBackupInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// rollback — Rolls back the published store
    ///
    /// Rolls back the published store to its previous backup state.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/published/rollback
    [[nodiscard]] auto rollback(
        StoresRollbackRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/published/rollback");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a store
    ///
    /// Retrieves data for the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to retrieve.
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/{storeId}
    [[nodiscard]] auto get(
        StoresGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a store
    ///
    /// Updates basic information for the specified store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to update.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}
    [[nodiscard]] auto update(
        StoresUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a store
    ///
    /// Deletes a store. Unpublish the store before deleting it.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to delete.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/stores/{storeId}
    [[nodiscard]] auto delete_(
        StoresDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// clone — Clones a store
    ///
    /// Clones a store, typically to copy draft changes into the published store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to clone from.
    /// - `targetStoreId`: Store identifier to clone into. Defaults to the published store.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/stores/{storeId}/clone
    [[nodiscard]] auto clone(
        StoresCloneRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::StoreInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::StoreInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/clone");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.target_store_id.has_value())
                builder = builder.with_query_param("targetStoreId", req.target_store_id.value());
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::StoreInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_import_history — Queries store import history
    ///
    /// Queries the import history for the specified store. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to query import history for.
    /// - `end`: End of the date range filter (ISO 8601 timestamp).
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default createdAt:desc. Allowed values: [createdAt:asc, createdAt:desc]
    /// - `start`: Start of the date range filter (ISO 8601 timestamp).
    /// - `success`: When true, returns only successful imports.
    ///
    /// GET /platform/admin/namespaces/{namespace}/stores/{storeId}/import/history
    [[nodiscard]] auto get_import_history(
        StoresGetImportHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ImportStoreHistoryPagingResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ImportStoreHistoryPagingResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/import/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.end.has_value())
                builder = builder.with_query_param("end", req.end.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.start.has_value())
                builder = builder.with_query_param("start", req.start.value());
            if (req.success.has_value())
                builder = builder.with_query_param("success", req.success.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ImportStoreHistoryPagingResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import_csv — Imports a store from CSV format
    ///
    /// Imports store data from a CSV file. The import must include at least one of: item, section, display, or category.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store identifier to import into.
    /// - `category`: Include category data from the CSV file.
    /// - `display`: Include display data from the CSV file.
    /// - `item`: Include item data from the CSV file.
    /// - `notes`: Notes for this import operation.
    /// - `section`: Include section data from the CSV file.
    ///
    /// POST /platform/admin/namespaces/{namespace}/stores/{storeId}/importByCSV
    [[nodiscard]] auto import_csv(
        StoresImportCsvRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ImportStoreResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ImportStoreResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/stores/{storeId}/importByCSV");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
            builder = builder.with_bearer_token();
            if (req.category.has_value())
                builder = builder.with_multipart_file("category", req.category.value());
            if (req.display.has_value())
                builder = builder.with_multipart_file("display", req.display.value());
            if (req.item.has_value())
                builder = builder.with_multipart_file("item", req.item.value());
            if (req.notes.has_value())
                builder = builder.with_form_param("notes", req.notes.value());
            if (req.section.has_value())
                builder = builder.with_multipart_file("section", req.section.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ImportStoreResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// import — Imports a store from a file
    ///
    /// Imports a store from a file.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Default we will use published store id,and will create published store if it dose not exist
    /// - `strictMode`: Default strict mode is true, if strict mode is false, will not do any validation.
    /// - `file`: Store export file to import.
    ///
    /// PUT /platform/v2/admin/namespaces/{namespace}/stores/import
    [[nodiscard]] auto import(
        StoresImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ImportStoreResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ImportStoreResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/v2/admin/namespaces/{namespace}/stores/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.store_id.has_value())
                builder = builder.with_query_param("storeId", req.store_id.value());
            if (req.strict_mode.has_value())
                builder = builder.with_query_param("strictMode", req.strict_mode.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ImportStoreResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports a store's items
    ///
    /// Exports all or a selected subset of items from a store.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:STORE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `storeId`: Store ID.
    ///
    /// POST /platform/v2/admin/namespaces/{namespace}/stores/{storeId}/export
    [[nodiscard]] auto export_(
        StoresExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/v2/admin/namespaces/{namespace}/stores/{storeId}/export");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("storeId", req.store_id);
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
                return nlohmann::json::parse(resp.body).get<std::vector<uint8_t>>();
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

#endif // !ACCELBYTE_PLATFORM_STORES_RESOURCE_H_