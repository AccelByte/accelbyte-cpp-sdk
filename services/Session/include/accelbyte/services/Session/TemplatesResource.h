// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_SESSION_TEMPLATES_RESOURCE_H_
#define ACCELBYTE_SESSION_TEMPLATES_RESOURCE_H_

#include "models/SessionModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::session {

namespace admin {

// TemplatesCreateRequest — Creates a configuration template for parties and game sessions
// POST /session/v1/admin/namespaces/{namespace}/configuration
struct TemplatesCreateRequest {
    // Required fields
    models::ApimodelsCreateConfigurationTemplateRequest body;

    explicit TemplatesCreateRequest(models::ApimodelsCreateConfigurationTemplateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TemplatesListRequest — Retrieves configuration templates in the namespace
// GET /session/v1/admin/namespaces/{namespace}/configurations
struct TemplatesListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> order;
    std::optional<std::string> order_by;
};

// TemplatesGetRequest — Retrieves a configuration template by name
// GET /session/v1/admin/namespaces/{namespace}/configurations/{name}
struct TemplatesGetRequest {
    // Required fields
    std::string name;

    explicit TemplatesGetRequest(std::string const& name)
        : name(name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TemplatesUpdateRequest — Updates the named configuration template
// PUT /session/v1/admin/namespaces/{namespace}/configurations/{name}
struct TemplatesUpdateRequest {
    // Required fields
    std::string name;
    models::ApimodelsUpdateConfigurationTemplateRequest body;

    explicit TemplatesUpdateRequest(std::string const& name, models::ApimodelsUpdateConfigurationTemplateRequest const& body)
        : name(name), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TemplatesDeleteRequest — Deletes the named configuration template
// DELETE /session/v1/admin/namespaces/{namespace}/configurations/{name}
struct TemplatesDeleteRequest {
    // Required fields
    std::string name;

    explicit TemplatesDeleteRequest(std::string const& name)
        : name(name) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// TemplatesResource handles admin-scoped templates operations.
class TemplatesResource {
public:
    explicit TemplatesResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    TemplatesResource(TemplatesResource const&) = delete;
    TemplatesResource(TemplatesResource&&) = default;
    auto operator=(TemplatesResource const&) -> TemplatesResource& = delete;
    auto operator=(TemplatesResource&&) -> TemplatesResource& = default;
    ~TemplatesResource() = default;

    /// create — Creates a configuration template for parties and game sessions
    ///
    /// Create a configuration template for use across parties and game sessions.
    /// Session configuration mandatory :
    /// - name
    /// - joinability. supported values:
    /// - OPEN: user can join or rejoin the session without an invite
    /// - CLOSED: once the service creates a CLOSED session or updates joinability to CLOSED, member changes are not allowed and the service cancels remaining invites.
    /// - INVITE_ONLY: to join the session, the user must receive an invite or have a join code. When a user is kicked, leaves, or is rejected, they must receive a new invite to rejoin.
    /// - FRIENDS_OF_MEMBERS: only if a user is friend with at least one of the session members, they can join via code.
    /// - FRIENDS_OF_LEADER: only if a user is friend with the session leader, they can join via code.
    /// - FRIENDS_OF_FRIENDS: only friends of the leader OR friends of friends of the leader can join via code.
    /// - autoJoin: when enabled, players will automatically join the initial game session creation. Game session will not send any invite and players dont need to act upon it. default: false (disabled)
    /// - Type (example value : P2P, DS, NONE) if type empty, type defaults to NONE
    /// - MinPlayers (must greater or equal 0)
    /// - MaxPlayers (must greater than 0)
    /// - InviteTimeout (must greater or equal 0) if InviteTimeout equal 0 will be use default 60 seconds as the default
    /// - InactiveTimeout (must greater or equal 0) if InactiveTimeout equal 0 will be use default 60 seconds as the default
    /// - Persistent will only applies to session with type DS (example value true or false, default: false)
    /// - If Persistent True the session always active even DS removing or terminate and the session requests DS again until DS Ready or Busy.
    /// - To Stop Session Not request again to DS or want Delete Session can Delete Session using the Delete Game Session operation
    /// - If Persistent False the session will be inactive if all member left and DS terminate or removing
    /// - nativeSessionSetting:
    /// - XboxSessionTemplateName: the Xbox session template name used to define session join restrictions and max member count during native session sync.
    /// - XboxServiceConfigID: the XBox service configuration ID.
    /// - PSNServiceLabel: the PSN service label.
    /// - SessionTitle: the session title. In PSN, this will be used to define name of the session thats displayed on PlayStation system UI.
    /// - ShouldSync: to define whether the service needs to do session sync with native platform(s). Default: false (disabled).
    /// - PSNSupportedPlatforms: the PSN supported platforms. In PSN, if ShouldSync true and PSNSupportedPlatforms is empty, then PS5 will be set as default value.
    /// - PSNDisableSystemUIMenu: items whose operation from the PSN system software UI is to be disabled.
    /// - PSNBaseUrl this is for base URL PSN if not set will be default value https://s2s.sp-int.playstation.net. In a single namespace only 1 PSN Env that can be used. Multiple session template should refers to the same PSN Env as we have in IAM Service.
    /// - https://s2s.sp-int.playstation.net (DEV, need IP Whitelist)
    /// - https://s2s.prod-qa.playstation.net (QA Environment/PSN Certification)
    /// - https://s2s.np.playstation.net (Production)
    /// - localizedSessionName : for localized name and default language
    /// example value:
    /// "localizedSessionName":{
    /// "defaultLanguage" : "en-US"
    /// "localizedText" :{
    /// "en-US" : "title"
    /// }
    /// }
    /// - if the game client wants to enable push context to PSN, game client will need to store PSN_PUSH_CONTEXT_ID on the player attributes, otherwise Session service will try to populate from the session attributes or auto generate with random UUID if empty.
    /// - TieTeamsSessionLifetime (optional, default: false): If it is set to true, the lifetime of any partyId session inside teams attribute will be tied to the game session. Only applies when the teams partyId is game session.
    /// - DisableCodeGeneration (optional, default: false): If it is set to true, code will not be generated for party session automatically.
    /// - DSManualSetReady (optional, default: false): The DS need to call the specific operation to flag the DS for game session is ready to accept client connection.
    /// - EnableSecret (optional, default: false): if configuration template is created with TypeDS and EnableSecret is True, A secret will be created
    /// - LeaderElectionGracePeriod this is on second (optional, default:0) this is only use for party session, if value > 0 if leader disconnect will be wait until value reach and leader will be change after reach
    /// - ManualRejoin (optional, default: false): indicates if game client will handle manual rejoin upon websocket reconnection when enabled.
    /// - DisableResendInvite (optional, default: false): by default, the service will be sending invites until the user reacts to it. enabling this flag will prohibit the service to send reminder invites'.
    /// - appName (optional, default: empty string). Extend application name that uploaded to AccelByte extends deployment. The application is for custom/external DS management.
    /// - customURLGRPC (optional: default: empty string). Url for grpc server that server custom/external DS management. This value will be ignore when appName is filled. Value formatted as host:port. Example: yourdomain.com:9989
    /// - grpcSessionConfig (optional, default: empty object). Setting for grpc session extends. Session service will calls the grpc when any activity for the game sessions.
    /// - appName (required when customURL is empty) The extends app name that created and uploaded to AccelByte extends deployment.
    /// - customURL (required when appName is empty) The url for grpc server. Format is host:port. Example: mycustomdomain.com:9889. This will be ignore when appName is filled.
    /// - functionFlag (optional, default: -1) Flag to enable which function to calls when any event on the game sessions. The value is bitwise integer.
    /// - 0x1 is for created event. Event is sync, anything returned from the create event overrides the final game session.
    /// - 0x2 is for updated event. Event is async. Called when any update on the game session.
    /// - 0x4 is for deleted event. Event is async. Called when a game session is deleted.
    /// Example:
    /// - value 3: enable for created and updated
    /// - value 7: enable for created, updated, and deleted, etc
    /// - partyCodeGeneratorString (optional, default: 0123456789ABCDEFGHJKMNPQRSTVWXYZ)
    /// The code is generated by randomly selecting characters from the allowed set, with at least 6 characters long. Allowed characters:
    /// 0123456789ABCDEFGHJKMNPQRSTVWXYZ (All digits 0–9 and uppercase letters A–Z, excluding I, L, O, and U).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /session/v1/admin/namespaces/{namespace}/configuration
    [[nodiscard]] auto create(
        TemplatesCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configuration");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationTemplateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Retrieves configuration templates in the namespace
    ///
    /// Returns all configuration templates in the specified namespace. Use offset and limit parameters to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Name of the configuration template to filter results by.
    /// - `offset`: Number of results to skip for pagination
    /// - `order`: Order of the result. Supported: desc (default), asc
    /// - `orderBy`: Order result by specific attribute. Supported: createdAt (default), updatedAt
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/configurations
    [[nodiscard]] auto list(
        TemplatesListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationTemplatesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationTemplatesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.order.has_value())
                builder = builder.with_query_param("order", req.order.value());
            if (req.order_by.has_value())
                builder = builder.with_query_param("orderBy", req.order_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationTemplatesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a configuration template by name
    ///
    /// Returns the configuration template with the specified name.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [READ]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the configuration template to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /session/v1/admin/namespaces/{namespace}/configurations/{name}
    [[nodiscard]] auto get(
        TemplatesGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations/{name}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationTemplateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates the named configuration template
    ///
    /// Update the configuration template
    /// Session configuration mandatory :
    /// - name
    /// - joinability. supported values:
    /// - OPEN: user can join or rejoin the session without an invite
    /// - CLOSED: once the service creates a CLOSED session or updates joinability to CLOSED, member changes are not allowed and the service cancels remaining invites.
    /// - INVITE_ONLY: to join the session, the user must receive an invite or have a join code. When a user is kicked, leaves, or is rejected, they must receive a new invite to rejoin.
    /// - FRIENDS_OF_MEMBERS: only if a user is friend with at least one of the session members, they can join via code.
    /// - FRIENDS_OF_LEADER: only if a user is friend with the session leader, they can join via code.
    /// - FRIENDS_OF_FRIENDS: only friends of the leader OR friends of friends of the leader can join via code.
    /// - autoJoin: when enabled, players will automatically join the initial game session creation. Game session will not send any invite and players dont need to act upon it. default: false (disabled)
    /// - Type (example value : P2P, DS, NONE) if type empty, type defaults to NONE
    /// - MinPlayers (must greater or equal 0)
    /// - MaxPlayers (must greater than 0)
    /// - InviteTimeout (must greater or equal 0) if InviteTimeout equal 0 will be use default 60 seconds as the default
    /// - InactiveTimeout (must greater or equal 0) if InactiveTimeout equal 0 will be use default 60 seconds as the default
    /// - Persistent Flag only can use with type DS (example value true or false)
    /// - If Persistent True the session always active even DS removing or terminate and the session requests DS again until DS Ready or Busy.
    /// - To Stop Session Not request again to DS or want Delete Session can Delete Session using the Delete Game Session operation
    /// - If Persistent False the session will be inactive if all member left and DS terminate or removing
    /// - nativeSessionSetting:
    /// - XboxSessionTemplateName: the Xbox session template name used to define session join restrictions and max member count during native session sync.
    /// - XboxServiceConfigID: the XBox service configuration ID.
    /// - PSNServiceLabel: the PSN service label.
    /// - SessionTitle: the session title. In PSN, this will be used to define name of the session thats displayed on PlayStation system UI.
    /// - ShouldSync: to define whether the service needs to do session sync with native platform(s). Default: false (disabled).
    /// - PSNSupportedPlatforms: the PSN supported platforms. In PSN, if ShouldSync true and PSNSupportedPlatforms is empty, then PS5 will be set as default value.
    /// - PSNDisableSystemUIMenu: items whose operation from the PSN system software UI is to be disabled.
    /// - PSNBaseUrl this is for base URL PSN if not set will be default value https://s2s.sp-int.playstation.net. In a single namespace only 1 PSN Env that can be used. Multiple session template should refers to the same PSN Env as we have in IAM Service.
    /// - https://s2s.sp-int.playstation.net (DEV, need IP Whitelist)
    /// - https://s2s.prod-qa.playstation.net (QA Environment/PSN Certification)
    /// - https://s2s.np.playstation.net (Production)
    /// - localizedSessionName : for localized name and default language
    /// example value:
    /// "localizedSessionName":{
    /// "defaultLanguage" : "en-US"
    /// "localizedText" :{
    /// "en-US" : "title"
    /// }
    /// }
    /// - if the game client wants to enable push context to PSN, game client will need to store PSN_PUSH_CONTEXT_ID on the player attributes, otherwise Session service will try to populate from the session attributes or auto generate with random UUID if empty.
    /// - TieTeamsSessionLifetime: If it is set to true, the lifetime of any partyId session inside teams attribute will be tied to the game session. Only applies when the teams partyId is game session.
    /// - DisableCodeGeneration (optional, default: false): If it is set to true, code will not be generated for party session automatically.
    /// - DSManualSetReady (optional, default: false): The DS need to call the specific operation to flag the DS for game session is ready to accept client connection.
    /// - EnableSecret (optional, default: false): if configuration template is created with TypeDS and EnableSecret is True, A secret will be created.
    /// - ManualRejoin (optional, default: false): indicates if game client will handle manual rejoin upon websocket reconnection when enabled.
    /// - DisableResendInvite (optional, default: false): by default, the service will be sending invites until the user reacts to it. enabling this flag will prohibit the service to send reminder invites'.
    /// - appName (optional, default: empty string). Extend application name that uploaded to AccelByte extends deployment. The application is for custom/external DS management.
    /// - customURLGRPC (optional: default: empty string). Url for grpc server that server custom/external DS management. This value will be ignore when appName is filled. Value formatted as host:port. Example: yourdomain.com:9989
    /// - grpcSessionConfig (optional, default: empty object). Setting for grpc session extends. Session service will calls the grpc when any activity for the game sessions.
    /// - appName (required when customURL is empty) The extends app name that created and uploaded to AccelByte extends deployment.
    /// - customURL (required when appName is empty) The url for grpc server. Format is host:port. Example: mycustomdomain.com:9889. This will be ignore when appName is filled.
    /// - functionFlag (optional, default: -1) Flag to enable which function to calls when any event on the game sessions. The value is bitwise integer.
    /// - 0x1 is for created event. Event is sync, anything returned from the create event overrides the final game session.
    /// - 0x2 is for updated event. Event is async. Called when any update on the game session.
    /// - 0x4 is for deleted event. Event is async. Called when a game session is deleted.
    /// Example:
    /// - value 3: enable for created and updated
    /// - value 7: enable for created, updated, and deleted, etc
    /// - partyCodeGeneratorString (optional, default: 0123456789ABCDEFGHJKMNPQRSTVWXYZ)
    /// The code is generated by randomly selecting characters from the allowed set, with at least 6 characters long. Allowed characters:
    /// 0123456789ABCDEFGHJKMNPQRSTVWXYZ (All digits 0–9 and uppercase letters A–Z, excluding I, L, O, and U).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the configuration template to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /session/v1/admin/namespaces/{namespace}/configurations/{name}
    [[nodiscard]] auto update(
        TemplatesUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ApimodelsConfigurationTemplateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations/{name}");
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
                return nlohmann::json::parse(resp.body).get<models::ApimodelsConfigurationTemplateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes the named configuration template
    ///
    /// Permanently removes the named configuration template from the namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:SESSION:CONFIGURATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `name`: Name of the configuration template to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /session/v1/admin/namespaces/{namespace}/configurations/{name}
    [[nodiscard]] auto delete_(
        TemplatesDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/session/v1/admin/namespaces/{namespace}/configurations/{name}");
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

} // namespace accelbyte::session

#endif // !ACCELBYTE_SESSION_TEMPLATES_RESOURCE_H_