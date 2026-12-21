// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_IAP_RESOURCE_H_
#define ACCELBYTE_PLATFORM_IAP_RESOURCE_H_

#include "models/PlatformModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::platform {

// IapGetItemMappingRequest — Retrieves the IAP item mapping for a platform
// GET /platform/public/namespaces/{namespace}/iap/item/mapping
struct IapGetItemMappingRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> platform;
};

// IapResource handles public-scoped iap operations.
class IapResource {
public:
    explicit IapResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapResource(IapResource const&) = delete;
    IapResource(IapResource&&) = default;
    auto operator=(IapResource const&) -> IapResource& = delete;
    auto operator=(IapResource&&) -> IapResource& = default;
    ~IapResource() = default;

    /// get_item_mapping — Retrieves the IAP item mapping for a platform
    ///
    /// Get iap item mapping.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platform`: Third-party platform identifier to retrieve the IAP mapping for.
    ///
    /// GET /platform/public/namespaces/{namespace}/iap/item/mapping
    [[nodiscard]] auto get_item_mapping(
        IapGetItemMappingRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPItemMappingInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPItemMappingInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/iap/item/mapping");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.platform.has_value())
                builder = builder.with_query_param("platform", req.platform.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPItemMappingInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// IapGetItemConfigRequest — Retrieves the IAP item configuration
// GET /platform/admin/namespaces/{namespace}/iap/config/item
struct IapGetItemConfigRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapUpdateItemConfigRequest — Updates the IAP item configuration
// PUT /platform/admin/namespaces/{namespace}/iap/config/item
struct IapUpdateItemConfigRequest {
    // Required fields
    models::IAPItemConfigUpdate body;

    explicit IapUpdateItemConfigRequest(models::IAPItemConfigUpdate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapDeleteItemRequest — Deletes an IAP item configuration
// DELETE /platform/admin/namespaces/{namespace}/iap/config/item
struct IapDeleteItemRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// IapRefundRequest — Refunds a Steam IAP order
// PUT /platform/admin/namespaces/{namespace}/iap/steam/orders/{iapOrderNo}/refund
struct IapRefundRequest {
    // Required fields
    std::string iap_order_no;

    explicit IapRefundRequest(std::string const& iap_order_no)
        : iap_order_no(iap_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGetOrderDetailsRequest — Retrieves IAP order consumption details by order number
// GET /platform/admin/namespaces/{namespace}/iap/{iapOrderNo}/consumedetails
struct IapGetOrderDetailsRequest {
    // Required fields
    std::string iap_order_no;

    explicit IapGetOrderDetailsRequest(std::string const& iap_order_no)
        : iap_order_no(iap_order_no) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapListRequest — Queries IAP orders for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap
struct IapListRequest {
    // Required fields
    std::string user_id;

    explicit IapListRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> product_id;
    std::optional<std::string> start_time;
    std::optional<std::string> status;
    std::optional<std::string> type;
};

// IapListAllRequest — Queries all IAP orders for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/all
struct IapListAllRequest {
    // Required fields
    std::string user_id;

    explicit IapListAllRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapGetConsumeHistoryRequest — Queries IAP consumption history for a user
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/consume/history
struct IapGetConsumeHistoryRequest {
    // Required fields
    std::string user_id;

    explicit IapGetConsumeHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> end_time;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> start_time;
    std::optional<std::string> status;
    std::optional<std::string> type;
};

// IapMockGrantRequest — Mocks IAP item fulfillment without receipt validation
// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/mock/receipt
struct IapMockGrantRequest {
    // Required fields
    std::string user_id;
    models::MockIAPReceipt body;

    explicit IapMockGrantRequest(std::string const& user_id, models::MockIAPReceipt const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapListOrderLineItemsRequest — Queries line items for an IAP order
// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/orders/{iapOrderNo}/line_items
struct IapListOrderLineItemsRequest {
    // Required fields
    std::string iap_order_no;
    std::string user_id;

    explicit IapListOrderLineItemsRequest(std::string const& iap_order_no, std::string const& user_id)
        : iap_order_no(iap_order_no), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// IapResource handles admin-scoped iap operations.
class IapResource {
public:
    explicit IapResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    IapResource(IapResource const&) = delete;
    IapResource(IapResource&&) = default;
    auto operator=(IapResource const&) -> IapResource& = delete;
    auto operator=(IapResource&&) -> IapResource& = default;
    ~IapResource() = default;

    /// get_item_config — Retrieves the IAP item configuration
    ///
    /// Get iap item config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/config/item
    [[nodiscard]] auto get_item_config(
        IapGetItemConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPItemConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPItemConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/item");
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
                return nlohmann::json::parse(resp.body).get<models::IAPItemConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_item_config — Updates the IAP item configuration
    ///
    /// Update iap item config. Other detail info: Returns: updated iap item config
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/config/item
    [[nodiscard]] auto update_item_config(
        IapUpdateItemConfigRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPItemConfigInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPItemConfigInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/item");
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
                return nlohmann::json::parse(resp.body).get<models::IAPItemConfigInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_item — Deletes an IAP item configuration
    ///
    /// Delete a iap item config.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IAP:CONFIG [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/iap/config/item
    [[nodiscard]] auto delete_item(
        IapDeleteItemRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/config/item");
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

    /// refund — Refunds a Steam IAP order
    ///
    /// Only support steam transaction mode
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP
    ///
    /// Request fields:
    ///
    /// - `iapOrderNo`: IAP order number to refund.
    /// - `namespace`: Game namespace
    ///
    /// PUT /platform/admin/namespaces/{namespace}/iap/steam/orders/{iapOrderNo}/refund
    [[nodiscard]] auto refund(
        IapRefundRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/steam/orders/{iapOrderNo}/refund");
            builder = builder.with_path_param("iapOrderNo", req.iap_order_no);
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
                return nlohmann::json::parse(resp.body).get<models::IAPOrderInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_order_details — Retrieves IAP order consumption details by order number
    ///
    /// Get IAP Order Consume Details by IAP Order Number.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INTEGRATION [READ]
    ///
    /// Request fields:
    ///
    /// - `iapOrderNo`: IAP order number to retrieve consumption details for.
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/iap/{iapOrderNo}/consumedetails
    [[nodiscard]] auto get_order_details(
        IapGetOrderDetailsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::IAPOrderConsumeDetailInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::IAPOrderConsumeDetailInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/iap/{iapOrderNo}/consumedetails");
            builder = builder.with_path_param("iapOrderNo", req.iap_order_no);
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::IAPOrderConsumeDetailInfo>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries IAP orders for a user
    ///
    /// Query IAP orders. Other detail info: Returns: paginated iap orders
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `productId`: Filter by product identifier.
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `status`: Filter by IAP order status.
    /// - `type`: Filter by IAP provider type.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap
    [[nodiscard]] auto list(
        IapListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.product_id.has_value())
                builder = builder.with_query_param("productId", req.product_id.value());
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPOrderPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_all — Queries all IAP orders for a user
    ///
    /// Query all user IAP orders. Other detail info: Returns: list of iap orders
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/all
    [[nodiscard]] auto list_all(
        IapListAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPOrderPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPOrderPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/all");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPOrderPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_consume_history — Queries IAP consumption history for a user
    ///
    /// Query IAP consume history. Other detail info: Returns: paginated iap consume history
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `endTime`: End time is exclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `startTime`: Start time is inclusive, using ISO 8601 format e.g. yyyy-MM-dd'T'HH:mm:ssZZ
    /// - `status`: Filter by consumption status.
    /// - `type`: Filter by IAP provider type.
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/consume/history
    [[nodiscard]] auto get_consume_history(
        IapGetConsumeHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::IAPConsumeHistoryPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::IAPConsumeHistoryPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/consume/history");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.end_time.has_value())
                builder = builder.with_query_param("endTime", req.end_time.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.start_time.has_value())
                builder = builder.with_query_param("startTime", req.start_time.value());
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::IAPConsumeHistoryPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// mock_grant — Mocks IAP item fulfillment without receipt validation
    ///
    /// [TEST FACILITY ONLY] Mocks IAP item fulfillment without receipt validation. For test use only; forbidden in live environments.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /platform/admin/namespaces/{namespace}/users/{userId}/iap/mock/receipt
    [[nodiscard]] auto mock_grant(
        IapMockGrantRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/mock/receipt");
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

    /// list_order_line_items — Queries line items for an IAP order
    ///
    /// Query IAP order ine items. Other detail info: Returns: paginated iap orders
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:IAP [READ]
    ///
    /// Request fields:
    ///
    /// - `iapOrderNo`: IAP order number to retrieve line items for.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/users/{userId}/iap/orders/{iapOrderNo}/line_items
    [[nodiscard]] auto list_order_line_items(
        IapListOrderLineItemsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::IAPOrderLineItemInfo>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::IAPOrderLineItemInfo>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/users/{userId}/iap/orders/{iapOrderNo}/line_items");
            builder = builder.with_path_param("iapOrderNo", req.iap_order_no);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::IAPOrderLineItemInfo>>();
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

#endif // !ACCELBYTE_PLATFORM_IAP_RESOURCE_H_