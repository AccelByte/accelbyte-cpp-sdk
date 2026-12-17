// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_MATCH_FUNCTIONS_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_MATCH_FUNCTIONS_RESOURCE_H_

#include "models/MatchmakingModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::matchmaking {

namespace admin {

// MatchFunctionsListRequest — Lists match functions in the namespace
// GET /match2/v1/namespaces/{namespace}/match-functions
struct MatchFunctionsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// MatchFunctionsCreateRequest — Creates a match function
// POST /match2/v1/namespaces/{namespace}/match-functions
struct MatchFunctionsCreateRequest {
    // Required fields
    models::ApiMatchFunctionRequest body;

    explicit MatchFunctionsCreateRequest(models::ApiMatchFunctionRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchFunctionsGetRequest — Retrieves a match function by name
// GET /match2/v1/namespaces/{namespace}/match-functions/{name}
struct MatchFunctionsGetRequest {
    // Required fields
    std::string name;

    explicit MatchFunctionsGetRequest(std::string const& name)
        : name(name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchFunctionsUpdateRequest — Updates a match function
// PUT /match2/v1/namespaces/{namespace}/match-functions/{name}
struct MatchFunctionsUpdateRequest {
    // Required fields
    std::string name;
    models::ApiMatchFunctionRequest body;

    explicit MatchFunctionsUpdateRequest(std::string const& name, models::ApiMatchFunctionRequest const& body)
        : name(name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchFunctionsDeleteRequest — Deletes a match function
// DELETE /match2/v1/namespaces/{namespace}/match-functions/{name}
struct MatchFunctionsDeleteRequest {
    // Required fields
    std::string name;

    explicit MatchFunctionsDeleteRequest(std::string const& name)
        : name(name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// MatchFunctionsResource handles admin-scoped match-functions operations.
class MatchFunctionsResource {
public:
    explicit MatchFunctionsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    MatchFunctionsResource(MatchFunctionsResource const&) = delete;
    MatchFunctionsResource(MatchFunctionsResource&&) = default;
    auto operator=(MatchFunctionsResource const&) -> MatchFunctionsResource& = delete;
    auto operator=(MatchFunctionsResource&&) -> MatchFunctionsResource& = default;
    ~MatchFunctionsResource() = default;

    /// list — Lists match functions in the namespace
    ///
    /// Lists match functions registered in the namespace. Pagination is offset-based using the limit and offset query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:FUNCTIONS [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-functions
    [[nodiscard]] auto list(
        MatchFunctionsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListMatchFunctionsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListMatchFunctionsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-functions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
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
                return nlohmann::json::parse(resp.body).get<models::ApiListMatchFunctionsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a match function
    ///
    /// Creates a new matchmaking function.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:FUNCTIONS [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/namespaces/{namespace}/match-functions
    [[nodiscard]] auto create(
        MatchFunctionsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-functions");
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

    /// get — Retrieves a match function by name
    ///
    /// Returns a custom match function by its name.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:FUNCTIONS [READ]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the custom match function
    /// - `namespace`: Game namespace
    ///
    /// GET /match2/v1/namespaces/{namespace}/match-functions/{name}
    [[nodiscard]] auto get(
        MatchFunctionsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchFunctionConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchFunctionConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-functions/{name}");
            builder = builder.with_path_param("name", req.name);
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
                return nlohmann::json::parse(resp.body).get<models::ApiMatchFunctionConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a match function
    ///
    /// Updates an existing matchmaking function.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:FUNCTIONS [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the match function
    /// - `namespace`: Game namespace
    ///
    /// PUT /match2/v1/namespaces/{namespace}/match-functions/{name}
    [[nodiscard]] auto update(
        MatchFunctionsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiMatchFunctionConfig, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiMatchFunctionConfig, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-functions/{name}");
            builder = builder.with_path_param("name", req.name);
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
                return nlohmann::json::parse(resp.body).get<models::ApiMatchFunctionConfig>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a match function
    ///
    /// Deletes an existing match function.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:FUNCTIONS [DELETE]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the match function
    /// - `namespace`: Game namespace
    ///
    /// DELETE /match2/v1/namespaces/{namespace}/match-functions/{name}
    [[nodiscard]] auto delete_(
        MatchFunctionsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/match-functions/{name}");
            builder = builder.with_path_param("name", req.name);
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

} // namespace accelbyte::matchmaking

#endif // !ACCELBYTE_MATCHMAKING_MATCH_FUNCTIONS_RESOURCE_H_