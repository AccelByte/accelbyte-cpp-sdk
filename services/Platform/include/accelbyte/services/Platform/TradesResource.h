// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_TRADES_RESOURCE_H_
#define ACCELBYTE_PLATFORM_TRADES_RESOURCE_H_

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

namespace admin {

// TradesCommitRequest — Commits a chain of trade operations
// POST /platform/admin/namespaces/{namespace}/trade/commit
struct TradesCommitRequest {
    // Required fields
    models::TradeChainedActionCommitRequest body;

    explicit TradesCommitRequest(models::TradeChainedActionCommitRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TradesGetHistoryByCriteriaRequest — Retrieves trade history by criteria
// GET /platform/admin/namespaces/{namespace}/trade/history/byCriteria
struct TradesGetHistoryByCriteriaRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::string> status;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// TradesGetHistoryByTransactionIdRequest — Retrieves trade history by transaction ID
// GET /platform/admin/namespaces/{namespace}/trade/{transactionId}
struct TradesGetHistoryByTransactionIdRequest {
    // Required fields
    std::string transaction_id;

    explicit TradesGetHistoryByTransactionIdRequest(std::string const& transaction_id)
        : transaction_id(transaction_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TradesResource handles admin-scoped trades operations.
class TradesResource {
public:
    explicit TradesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TradesResource(TradesResource const&) = delete;
    TradesResource(TradesResource&&) = default;
    auto operator=(TradesResource const&) -> TradesResource& = delete;
    auto operator=(TradesResource&&) -> TradesResource& = default;
    ~TradesResource() = default;

    /// commit — Commits a chain of trade operations
    ///
    /// Commits a chain of trade operations atomically. Supports FULFILL_ITEM actions.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TRADE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/trade/commit
    [[nodiscard]] auto commit(
        TradesCommitRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TradeChainActionHistoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TradeChainActionHistoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/trade/commit");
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
                return nlohmann::json::parse(resp.body).get<models::TradeChainActionHistoryInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history_by_criteria — Retrieves trade history by criteria
    ///
    /// Retrieves trade history based on the provided criteria. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TRADE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `status`: Status of the trade (SUCCESS/FAIL)
    /// - `type`: Trade type filter.
    /// - `userId`: AccelByte user ID
    ///
    /// GET /platform/admin/namespaces/{namespace}/trade/history/byCriteria
    [[nodiscard]] auto get_history_by_criteria(
        TradesGetHistoryByCriteriaRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TradeActionPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TradeActionPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/trade/history/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TradeActionPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_history_by_transaction_id — Retrieves trade history by transaction ID
    ///
    /// Retrieves the trade history entry for the specified transaction.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TRADE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `transactionId`: Transaction ID to query the trade history
    ///
    /// GET /platform/admin/namespaces/{namespace}/trade/{transactionId}
    [[nodiscard]] auto get_history_by_transaction_id(
        TradesGetHistoryByTransactionIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::TradeChainActionHistoryInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::TradeChainActionHistoryInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/trade/{transactionId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("transactionId", req.transaction_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::TradeChainActionHistoryInfo>();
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

#endif // !ACCELBYTE_PLATFORM_TRADES_RESOURCE_H_