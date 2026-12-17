// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_REWARDS_RESOURCE_H_
#define ACCELBYTE_PLATFORM_REWARDS_RESOURCE_H_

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

// RewardsGetByCodeRequest — Retrieves a reward by its code
// GET /platform/public/namespaces/{namespace}/rewards/byCode
struct RewardsGetByCodeRequest {
    // Required fields
    std::string reward_code;

    explicit RewardsGetByCodeRequest(std::string const& reward_code)
        : reward_code(reward_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsListRequest — Queries rewards by criteria
// GET /platform/public/namespaces/{namespace}/rewards/byCriteria
struct RewardsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> event_topic;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::vector<std::string>> sort_by;
};

// RewardsGetRequest — Retrieves a reward by its identifier
// GET /platform/public/namespaces/{namespace}/rewards/{rewardId}
struct RewardsGetRequest {
    // Required fields
    std::string reward_id;

    explicit RewardsGetRequest(std::string const& reward_id)
        : reward_id(reward_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsResource handles public-scoped rewards operations.
class RewardsResource {
public:
    explicit RewardsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RewardsResource(RewardsResource const&) = delete;
    RewardsResource(RewardsResource&&) = default;
    auto operator=(RewardsResource const&) -> RewardsResource& = delete;
    auto operator=(RewardsResource&&) -> RewardsResource& = default;
    ~RewardsResource() = default;

    /// get_by_code — Retrieves a reward by its code
    ///
    /// Retrieves a reward by its reward code.
    ///
    /// Required permission: NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardCode`: Reward code to look up.
    ///
    /// GET /platform/public/namespaces/{namespace}/rewards/byCode
    [[nodiscard]] auto get_by_code(
        RewardsGetByCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/rewards/byCode");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("rewardCode", req.reward_code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries rewards by criteria
    ///
    /// Queries rewards by criteria. Returns paginated results using offset and limit.
    ///
    /// Required permission: NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `eventTopic`: Filters rewards by event topic.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order for results (e.g., createdAt:asc, rewardCode:desc).
    ///
    /// GET /platform/public/namespaces/{namespace}/rewards/byCriteria
    [[nodiscard]] auto list(
        RewardsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/rewards/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.event_topic.has_value())
                builder = builder.with_query_param("eventTopic", req.event_topic.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a reward by its identifier
    ///
    /// Retrieves a reward by its identifier.
    ///
    /// Required permission: NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier.
    ///
    /// GET /platform/public/namespaces/{namespace}/rewards/{rewardId}
    [[nodiscard]] auto get(
        RewardsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/public/namespaces/{namespace}/rewards/{rewardId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// RewardsCreateRequest — Creates a reward
// POST /platform/admin/namespaces/{namespace}/rewards
struct RewardsCreateRequest {
    // Required fields
    models::RewardCreate body;

    explicit RewardsCreateRequest(models::RewardCreate const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsListRequest — Queries rewards by criteria
// GET /platform/admin/namespaces/{namespace}/rewards/byCriteria
struct RewardsListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> event_topic;
    std::optional<int32_t> limit;
    std::optional<int32_t> offset;
    std::optional<std::vector<std::string>> sort_by;
};

// RewardsExportRequest — Exports all reward configurations for a namespace
// GET /platform/admin/namespaces/{namespace}/rewards/export
struct RewardsExportRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsImportRequest — Imports reward configurations for a namespace
// POST /platform/admin/namespaces/{namespace}/rewards/import
struct RewardsImportRequest {
    // Required fields
    bool replace_existing;

    explicit RewardsImportRequest(bool const& replace_existing)
        : replace_existing(replace_existing) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<accelbyte::FilePart> file;
};

// RewardsGetRequest — Retrieves a reward by identifier
// GET /platform/admin/namespaces/{namespace}/rewards/{rewardId}
struct RewardsGetRequest {
    // Required fields
    std::string reward_id;

    explicit RewardsGetRequest(std::string const& reward_id)
        : reward_id(reward_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsUpdateRequest — Updates a reward
// PUT /platform/admin/namespaces/{namespace}/rewards/{rewardId}
struct RewardsUpdateRequest {
    // Required fields
    std::string reward_id;
    models::RewardUpdate body;

    explicit RewardsUpdateRequest(std::string const& reward_id, models::RewardUpdate const& body)
        : reward_id(reward_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsDeleteRequest — Deletes a reward permanently
// DELETE /platform/admin/namespaces/{namespace}/rewards/{rewardId}
struct RewardsDeleteRequest {
    // Required fields
    std::string reward_id;

    explicit RewardsDeleteRequest(std::string const& reward_id)
        : reward_id(reward_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsMatchEventRequest — Checks if an event matches a reward condition
// PUT /platform/admin/namespaces/{namespace}/rewards/{rewardId}/match
struct RewardsMatchEventRequest {
    // Required fields
    std::string reward_id;
    models::EventPayload body;

    explicit RewardsMatchEventRequest(std::string const& reward_id, models::EventPayload const& body)
        : reward_id(reward_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsDeleteConditionRequest — Deletes a reward condition record
// DELETE /platform/admin/namespaces/{namespace}/rewards/{rewardId}/record
struct RewardsDeleteConditionRequest {
    // Required fields
    std::string reward_id;
    models::DeleteRewardConditionRequest body;

    explicit RewardsDeleteConditionRequest(std::string const& reward_id, models::DeleteRewardConditionRequest const& body)
        : reward_id(reward_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// RewardsResource handles admin-scoped rewards operations.
class RewardsResource {
public:
    explicit RewardsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    RewardsResource(RewardsResource const&) = delete;
    RewardsResource(RewardsResource&&) = default;
    auto operator=(RewardsResource const&) -> RewardsResource& = delete;
    auto operator=(RewardsResource&&) -> RewardsResource& = default;
    ~RewardsResource() = default;

    /// create — Creates a reward
    ///
    /// Creates a reward with the specified code, conditions, and reward items. Acceptable values for rewardItem identityType are ITEM_ID and ITEM_SKU.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /platform/admin/namespaces/{namespace}/rewards
    [[nodiscard]] auto create(
        RewardsCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards");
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
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Queries rewards by criteria
    ///
    /// Queries rewards in the namespace by event topic. Returns paginated results using offset and limit.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `eventTopic`: Event topic to filter rewards by.
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Default is namespace:asc,rewardCode:asc, allow values: [namespace, namespace:asc, namespace:desc, rewardCode, rewardCode:asc, rewardCode:desc, createdAt:asc, createdAt:desc],and support sort group, eg: sortBy=namespace:asc,rewardCode:asc
    ///
    /// GET /platform/admin/namespaces/{namespace}/rewards/byCriteria
    [[nodiscard]] auto list(
        RewardsListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardPagingSlicedResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardPagingSlicedResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/byCriteria");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.event_topic.has_value())
                builder = builder.with_query_param("eventTopic", req.event_topic.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value()) {
                std::string joined;
                for (auto const& v : req.sort_by.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("sortBy", joined);
            }
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardPagingSlicedResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// export — Exports all reward configurations for a namespace
    ///
    /// Exports reward configurations for the namespace into a JSON file.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /platform/admin/namespaces/{namespace}/rewards/export
    [[nodiscard]] auto export_(
        RewardsExportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<uint8_t>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/export");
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

    /// import — Imports reward configurations for a namespace
    ///
    /// Imports reward configurations for the namespace from a JSON file. Set replaceExisting to true to overwrite rewards with matching codes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `replaceExisting`: Whether to overwrite existing rewards with matching codes.
    /// - `file`: JSON file containing reward configurations to import.
    ///
    /// POST /platform/admin/namespaces/{namespace}/rewards/import
    [[nodiscard]] auto import(
        RewardsImportRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/import");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("replaceExisting", req.replace_existing ? "true" : "false");
            if (req.file.has_value())
                builder = builder.with_multipart_file("file", req.file.value());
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

    /// get — Retrieves a reward by identifier
    ///
    /// Retrieves a reward by its identifier.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier to retrieve.
    ///
    /// GET /platform/admin/namespaces/{namespace}/rewards/{rewardId}
    [[nodiscard]] auto get(
        RewardsGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/{rewardId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a reward
    ///
    /// Updates reward properties including conditions and reward items. Acceptable values for rewardItem identityType are ITEM_ID and ITEM_SKU.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier to update.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/rewards/{rewardId}
    [[nodiscard]] auto update(
        RewardsUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/{rewardId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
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
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a reward permanently
    ///
    /// Deletes the specified reward permanently.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier to delete.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/rewards/{rewardId}
    [[nodiscard]] auto delete_(
        RewardsDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::RewardInfo, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::RewardInfo, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/{rewardId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::RewardInfo>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// match_event — Checks if an event matches a reward condition
    ///
    /// [TEST FACILITY ONLY] Forbidden in live environment. Other detail info: Returns: match result
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier to check the condition for.
    ///
    /// PUT /platform/admin/namespaces/{namespace}/rewards/{rewardId}/match
    [[nodiscard]] auto match_event(
        RewardsMatchEventRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ConditionMatchResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ConditionMatchResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/{rewardId}/match");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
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
                return nlohmann::json::parse(resp.body).get<models::ConditionMatchResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_condition — Deletes a reward condition record
    ///
    /// Deletes a reward condition record by reward ID and optional condition name. For test use only; forbidden in live environments.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:REWARD [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `rewardId`: Reward identifier.
    ///
    /// DELETE /platform/admin/namespaces/{namespace}/rewards/{rewardId}/record
    [[nodiscard]] auto delete_condition(
        RewardsDeleteConditionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/platform/admin/namespaces/{namespace}/rewards/{rewardId}/record");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("rewardId", req.reward_id);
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

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_REWARDS_RESOURCE_H_