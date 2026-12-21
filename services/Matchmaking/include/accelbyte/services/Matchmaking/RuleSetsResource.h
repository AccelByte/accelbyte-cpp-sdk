// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_MATCHMAKING_RULE_SETS_RESOURCE_H_
#define ACCELBYTE_MATCHMAKING_RULE_SETS_RESOURCE_H_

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

// RuleSetsListRequest — Lists rule sets in the namespace
// GET /match2/v1/namespaces/{namespace}/rulesets
struct RuleSetsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
};

// RuleSetsCreateRequest — Creates a match rule set
// POST /match2/v1/namespaces/{namespace}/rulesets
struct RuleSetsCreateRequest {
    // Required fields
    models::ApiRuleSetPayload body;

    explicit RuleSetsCreateRequest(models::ApiRuleSetPayload const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RuleSetsGetRequest — Retrieves details for a rule set
// GET /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
struct RuleSetsGetRequest {
    // Required fields
    std::string ruleset;

    explicit RuleSetsGetRequest(std::string const& ruleset)
        : ruleset(ruleset) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RuleSetsUpdateRequest — Updates a match rule set
// PUT /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
struct RuleSetsUpdateRequest {
    // Required fields
    std::string ruleset;
    models::ApiRuleSetPayload body;

    explicit RuleSetsUpdateRequest(std::string const& ruleset, models::ApiRuleSetPayload const& body)
        : ruleset(ruleset), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RuleSetsDeleteRequest — Deletes a rule set
// DELETE /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
struct RuleSetsDeleteRequest {
    // Required fields
    std::string ruleset;

    explicit RuleSetsDeleteRequest(std::string const& ruleset)
        : ruleset(ruleset) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RuleSetsResource handles admin-scoped rule-sets operations.
class RuleSetsResource {
public:
    explicit RuleSetsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RuleSetsResource(RuleSetsResource const&) = delete;
    RuleSetsResource(RuleSetsResource&&) = default;
    auto operator=(RuleSetsResource const&) -> RuleSetsResource& = delete;
    auto operator=(RuleSetsResource&&) -> RuleSetsResource& = default;
    ~RuleSetsResource() = default;

    /// list — Lists rule sets in the namespace
    ///
    /// Lists rule sets registered in the namespace. Pagination is offset-based using the limit and offset query parameters.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:RULES [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Rule Set name
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /match2/v1/namespaces/{namespace}/rulesets
    [[nodiscard]] auto list(
        RuleSetsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiListRuleSetsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiListRuleSetsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/rulesets");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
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
                return nlohmann::json::parse(resp.body).get<models::ApiListRuleSetsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a match rule set
    ///
    /// Creates a new rule set.
    ///
    /// A rule set has a name and contains arbitrary data meaningful to one or more match functions. A match pool uses the name to select the rule set data to send to the match function when matchmaking in that pool.
    ///
    /// To use a custom rule set, set enable_custom_match_function=true. Default: false.
    ///
    /// When enable_custom_match_function=true, the rule set only checks whether the rule is valid JSON.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:RULES [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /match2/v1/namespaces/{namespace}/rulesets
    [[nodiscard]] auto create(
        RuleSetsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/rulesets");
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

    /// get — Retrieves details for a rule set
    ///
    /// Returns the configuration and details for the specified rule set.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:RULES [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleset`: Name of the rule set
    ///
    /// GET /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
    [[nodiscard]] auto get(
        RuleSetsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiRuleSetPayload, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiRuleSetPayload, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/rulesets/{ruleset}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleset", req.ruleset);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApiRuleSetPayload>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a match rule set
    ///
    /// Updates an existing matchmaking rule set.
    ///
    /// To use a custom rule set, set enable_custom_match_function=true. Default: false.
    ///
    /// When enable_custom_match_function=true, the rule set only checks whether the rule is valid JSON.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:RULES [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleset`: Name of the match rule set
    ///
    /// PUT /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
    [[nodiscard]] auto update(
        RuleSetsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApiRuleSetPayload, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApiRuleSetPayload, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/rulesets/{ruleset}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleset", req.ruleset);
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
                return nlohmann::json::parse(resp.body).get<models::ApiRuleSetPayload>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a rule set
    ///
    /// Deletes an existing rule set.
    ///
    /// Required permission: NAMESPACE:{namespace}:MATCHMAKING:RULES [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `ruleset`: Name of the rule set
    ///
    /// DELETE /match2/v1/namespaces/{namespace}/rulesets/{ruleset}
    [[nodiscard]] auto delete_(
        RuleSetsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/match2/v1/namespaces/{namespace}/rulesets/{ruleset}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("ruleset", req.ruleset);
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

#endif // !ACCELBYTE_MATCHMAKING_RULE_SETS_RESOURCE_H_