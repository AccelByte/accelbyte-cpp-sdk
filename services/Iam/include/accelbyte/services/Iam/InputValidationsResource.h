// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_INPUT_VALIDATIONS_RESOURCE_H_
#define ACCELBYTE_IAM_INPUT_VALIDATIONS_RESOURCE_H_

#include "models/IamModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::iam {

// InputValidationsListByNamespaceRequest — Public Get Input Validations
// GET /iam/v3/public/namespaces/{namespace}/inputValidations
struct InputValidationsListByNamespaceRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> default_on_empty;
    std::optional<std::string> language_code;
};

// InputValidationsGetByFieldRequest — Public Get Input Validation by field
// GET /iam/v3/public/namespaces/{namespace}/inputValidations/{field}
struct InputValidationsGetByFieldRequest {
    // Required fields
    std::string field;

    explicit InputValidationsGetByFieldRequest(std::string const& field)
        : field(field) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InputValidationsResource handles public-scoped input-validations operations.
class InputValidationsResource {
public:
    explicit InputValidationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InputValidationsResource(InputValidationsResource const&) = delete;
    InputValidationsResource(InputValidationsResource&&) = default;
    auto operator=(InputValidationsResource const&) -> InputValidationsResource& = delete;
    auto operator=(InputValidationsResource&&) -> InputValidationsResource& = default;
    ~InputValidationsResource() = default;

    /// list_by_namespace — Public Get Input Validations
    ///
    /// Supported namespace:
    /// - publisher namespace
    /// - studio namespace
    ///
    /// Returns the list of input validation configuration.
    /// &lt;code&gt;regex&lt;/code&gt; parameter will be returned if &lt;code&gt;isCustomRegex&lt;/code&gt; is true. Otherwise, it will be empty.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `defaultOnEmpty`: default true, will return default language if languageCode is empty or language not available
    /// - `languageCode`: Language Code for description
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/inputValidations
    [[nodiscard]] auto list_by_namespace(
        InputValidationsListByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInputValidationsPublicResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInputValidationsPublicResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/inputValidations");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.default_on_empty.has_value())
                builder = builder.with_query_param("defaultOnEmpty", req.default_on_empty.value() ? "true" : "false");
            if (req.language_code.has_value())
                builder = builder.with_query_param("languageCode", req.language_code.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelInputValidationsPublicResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_field — Public Get Input Validation by field
    ///
    /// Returns input validation configuration by field.
    /// Supported namespace:
    /// - publisher namespace
    /// - studio namespace
    ///
    /// Request fields:
    ///
    /// - `field`: Name of the input validation field to get: email, username, displayName, password or avatar
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/inputValidations/{field}
    [[nodiscard]] auto get_by_field(
        InputValidationsGetByFieldRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInputValidationConfigVersion, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInputValidationConfigVersion, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/inputValidations/{field}");
            builder = builder.with_path_param("field", req.field);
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
                return nlohmann::json::parse(resp.body).get<models::ModelInputValidationConfigVersion>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// InputValidationsListByNamespaceRequest — Admin Get Input Validations
// GET /iam/v3/admin/namespaces/{namespace}/inputValidations
struct InputValidationsListByNamespaceRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// InputValidationsUpdateByNamespaceRequest — Admin Update Input Validations
// PUT /iam/v3/admin/namespaces/{namespace}/inputValidations
struct InputValidationsUpdateByNamespaceRequest {
    // Required fields
    std::vector<models::ModelInputValidationUpdatePayload> body;

    explicit InputValidationsUpdateByNamespaceRequest(std::vector<models::ModelInputValidationUpdatePayload> const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InputValidationsResetByNamespaceRequest — Admin Reset Input Validations
// DELETE /iam/v3/admin/namespaces/{namespace}/inputValidations/{field}
struct InputValidationsResetByNamespaceRequest {
    // Required fields
    std::string field;

    explicit InputValidationsResetByNamespaceRequest(std::string const& field)
        : field(field) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// InputValidationsResource handles admin-scoped input-validations operations.
class InputValidationsResource {
public:
    explicit InputValidationsResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    InputValidationsResource(InputValidationsResource const&) = delete;
    InputValidationsResource(InputValidationsResource&&) = default;
    auto operator=(InputValidationsResource const&) -> InputValidationsResource& = delete;
    auto operator=(InputValidationsResource&&) -> InputValidationsResource& = default;
    ~InputValidationsResource() = default;

    /// list_by_namespace — Admin Get Input Validations
    ///
    /// Returns the list of input validation configuration.
    /// Supported namespace:
    /// - publisher namespace
    /// - studio namespace
    ///
    /// &lt;code&gt;regex&lt;/code&gt; parameter will be returned if &lt;code&gt;isCustomRegex&lt;/code&gt; is true. Otherwise, it will be empty.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INPUTVALIDATION [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/inputValidations
    [[nodiscard]] auto list_by_namespace(
        InputValidationsListByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInputValidationsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInputValidationsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/inputValidations");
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
                return nlohmann::json::parse(resp.body).get<models::ModelInputValidationsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_by_namespace — Admin Update Input Validations
    ///
    /// Updates input validation configuration.
    /// Supported namespace:
    /// - publisher namespace
    /// - studio namespace
    ///
    /// Supported &lt;code&gt;field&lt;/code&gt;:
    /// - displayName
    /// - password
    /// - username
    /// - email
    /// - avatar
    ///
    /// If &lt;code&gt;isCustomRegex&lt;/code&gt; is set to true, &lt;code&gt;regex&lt;/code&gt; parameter will be used as input validation and the other parameters will be ignored. Otherwise, &lt;code&gt;regex&lt;/code&gt; parameter will be ignored and regex for input validation will be generated based on the combination of the other parameters.
    /// If &lt;code&gt;allowUnicode&lt;/code&gt; is set to true, unicode regex pattern will be use as the input validation and the other parameters will be ignored.
    /// Supported &lt;code&gt;letterCase&lt;/code&gt;:
    /// - lowercase
    /// - uppercase
    /// - mixed: uppercase and lowercase
    /// - any: uppercase and/or lowercase
    ///
    /// To allow flexible non-word special characters, use &lt;code&gt;allowAllSpecialCharacters&lt;/code&gt;.
    /// If &lt;code&gt;allowAllSpecialCharacters&lt;/code&gt; is set to true, &lt;code&gt;specialCharacters&lt;/code&gt; will be forced to empty.
    /// Supported &lt;code&gt;specialCharacterLocation&lt;/code&gt;:
    /// - anywhere
    /// - middle
    ///
    /// If &lt;code&gt;specialCharacters&lt;/code&gt; is empty, &lt;code&gt;specialCharacterLocation&lt;/code&gt; and &lt;code&gt;maxRepeatingSpecialCharacter&lt;/code&gt; will be ignored.
    /// &lt;code&gt;minCharType&lt;/code&gt; is used to identify how many required criteria in the regex. The supported criteria are number, letter, special character, and letter case. If set to 0 or 1, all criteria are optional. It can be set as much as the number of criteria enabled.
    /// If &lt;code&gt;blockedWord&lt;/code&gt; is set by an admin, any user input containing a blocked word will be rejected during account creation, upgrade, or update.
    /// If &lt;code&gt;avatarConfig&lt;/code&gt; is set, will use this config and skip all the other validation conditions.
    ///
    /// These are the boundary values for string length:
    /// minLength: 1,
    /// maxLength: 256
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INPUTVALIDATION [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/inputValidations
    [[nodiscard]] auto update_by_namespace(
        InputValidationsUpdateByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/inputValidations");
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

    /// reset_by_namespace — Admin Reset Input Validations
    ///
    /// Resets input validation to the default input validation configurations.
    /// Supported namespace:
    /// - publisher namespace
    /// - studio namespace
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INPUTVALIDATION [DELETE]
    ///
    /// Request fields:
    ///
    /// - `field`: Name of the input validation field to reset: email, username, displayName, password, avatar
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/inputValidations/{field}
    [[nodiscard]] auto reset_by_namespace(
        InputValidationsResetByNamespaceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/inputValidations/{field}");
            builder = builder.with_path_param("field", req.field);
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

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_INPUT_VALIDATIONS_RESOURCE_H_