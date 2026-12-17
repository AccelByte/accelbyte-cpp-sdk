// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOBBY_BLOCKS_RESOURCE_H_
#define ACCELBYTE_LOBBY_BLOCKS_RESOURCE_H_

#include "models/LobbyModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::lobby {

// BlocksSyncRequest — Syncs the current user's blocked list with linked native first-party platform accounts
// PATCH /lobby/sync/namespaces/{namespace}/me/block
struct BlocksSyncRequest {
    // Required fields
    std::vector<models::ModelNativeUserBlockRequest> body;

    explicit BlocksSyncRequest(std::vector<models::ModelNativeUserBlockRequest> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// BlocksResource handles public-scoped blocks operations.
class BlocksResource {
public:
    explicit BlocksResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    BlocksResource(BlocksResource const&) = delete;
    BlocksResource(BlocksResource&&) = default;
    auto operator=(BlocksResource const&) -> BlocksResource& = delete;
    auto operator=(BlocksResource&&) -> BlocksResource& = default;
    ~BlocksResource() = default;

    /// sync — Syncs the current user's blocked list with linked native first-party platform accounts
    ///
    /// Sync blocked user using server to server call to native first party server.
    /// 				Supported platforms:
    /// 				ps5, ps4 and pspc : the default environment would be sp-int, can be override using psnEnv.
    /// 				psnEnv consist of sp-int (default), prod-qa, np
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /lobby/sync/namespaces/{namespace}/me/block
    [[nodiscard]] auto sync(
        BlocksSyncRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelNativeUserBlockResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelNativeUserBlockResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/lobby/sync/namespaces/{namespace}/me/block");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelNativeUserBlockResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace accelbyte::lobby

#endif // !ACCELBYTE_LOBBY_BLOCKS_RESOURCE_H_