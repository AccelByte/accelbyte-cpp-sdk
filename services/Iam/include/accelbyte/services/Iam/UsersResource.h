// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_IAM_USERS_RESOURCE_H_
#define ACCELBYTE_IAM_USERS_RESOURCE_H_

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

// UsersGetLinkingStatusRequest — Retrieves the async account linking progress status
// GET /iam/v3/public/namespaces/{namespace}/requests/{requestId}/async/status
struct UsersGetLinkingStatusRequest {
    // Required fields
    std::string request_id;

    explicit UsersGetLinkingStatusRequest(std::string const& request_id)
        : request_id(request_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSearchRequest — Searches for users by display name, username, or third-party display name
// GET /iam/v3/public/namespaces/{namespace}/users
struct UsersSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> by;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> platform_by;
    std::optional<std::string> platform_id;
    std::optional<std::string> query;
};

// UsersCreateV3Request — Creates a new user account
// POST /iam/v3/public/namespaces/{namespace}/users
struct UsersCreateV3Request {
    // Required fields
    models::ModelUserCreateRequest body;

    explicit UsersCreateV3Request(models::ModelUserCreateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCheckAvailabilityRequest — Checks whether a user account field value is available
// GET /iam/v3/public/namespaces/{namespace}/users/availability
struct UsersCheckAvailabilityRequest {
    // Required fields
    std::string field;
    std::string query;

    explicit UsersCheckAvailabilityRequest(std::string const& field, std::string const& query)
        : field(field), query(query) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSendVerificationCodeRequest — Sends a verification code to a new account's email address
// POST /iam/v3/public/namespaces/{namespace}/users/code/request
struct UsersSendVerificationCodeRequest {
    // Required fields
    models::ModelSendRegisterVerificationCodeRequest body;

    explicit UsersSendVerificationCodeRequest(models::ModelSendRegisterVerificationCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersValidateRegistrationCodeRequest — Verifies the registration code
// POST /iam/v3/public/namespaces/{namespace}/users/code/verify
struct UsersValidateRegistrationCodeRequest {
    // Required fields
    models::ModelVerifyRegistrationCode body;

    explicit UsersValidateRegistrationCodeRequest(models::ModelVerifyRegistrationCode const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersRequestPasswordResetRequest — Requests a password reset code
// POST /iam/v3/public/namespaces/{namespace}/users/forgot
struct UsersRequestPasswordResetRequest {
    // Required fields
    models::ModelForgotPasswordRequest body;

    explicit UsersRequestPasswordResetRequest(models::ModelForgotPasswordRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersValidateInputRequest — Validates user input against configured validation rules
// POST /iam/v3/public/namespaces/{namespace}/users/input/validation
struct UsersValidateInputRequest {
    // Required fields
    models::ModelUserInputValidationRequest body;

    explicit UsersValidateInputRequest(models::ModelUserInputValidationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetInvitationRequest — Retrieves a user invitation
// GET /iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}
struct UsersGetInvitationRequest {
    // Required fields
    std::string invitation_id;

    explicit UsersGetInvitationRequest(std::string const& invitation_id)
        : invitation_id(invitation_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateFromInvitationV3Request — Creates a user account from an invitation
// POST /iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}
struct UsersCreateFromInvitationV3Request {
    // Required fields
    std::string invitation_id;
    models::ModelUserCreateRequest body;

    explicit UsersCreateFromInvitationV3Request(std::string const& invitation_id, models::ModelUserCreateRequest const& body)
        : invitation_id(invitation_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSetMyRequest — Updates the current user's profile
// PUT /iam/v3/public/namespaces/{namespace}/users/me
struct UsersSetMyRequest {
    // Required fields
    models::ModelPublicUserUpdateRequest body;

    explicit UsersSetMyRequest(models::ModelPublicUserUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateMyV3Request — Updates the current user's profile
// PATCH /iam/v3/public/namespaces/{namespace}/users/me
struct UsersUpdateMyV3Request {
    // Required fields
    models::ModelPublicUserUpdateRequest body;

    explicit UsersUpdateMyV3Request(models::ModelPublicUserUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSendMyVerificationCodeRequest — Sends a verification code to the current user's email address
// POST /iam/v3/public/namespaces/{namespace}/users/me/code/request
struct UsersSendMyVerificationCodeRequest {
    // Required fields
    models::ModelSendVerificationCodeRequest body;

    explicit UsersSendMyVerificationCodeRequest(models::ModelSendVerificationCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersValidateCodeRequest — Validates or consumes a verification code for the current user
// POST /iam/v3/public/namespaces/{namespace}/users/me/code/verify
struct UsersValidateCodeRequest {
    // Required fields
    models::ModelUserVerificationRequest body;

    explicit UsersValidateCodeRequest(models::ModelUserVerificationRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpgradeAndValidateMyRequest — Verifies or consumes a code to upgrade a headless account
// POST /iam/v3/public/namespaces/{namespace}/users/me/headless/code/verify
struct UsersUpgradeAndValidateMyRequest {
    // Required fields
    models::ModelUpgradeHeadlessAccountWithVerificationCodeRequest body;

    explicit UsersUpgradeAndValidateMyRequest(models::ModelUpgradeHeadlessAccountWithVerificationCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersStartUpgradeMyV3Request — Upgrades a headless account to a full account with email
// POST /iam/v3/public/namespaces/{namespace}/users/me/headless/verify
struct UsersStartUpgradeMyV3Request {
    // Required fields
    models::ModelUpgradeHeadlessAccountV3Request body;

    explicit UsersStartUpgradeMyV3Request(models::ModelUpgradeHeadlessAccountV3Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> need_verification_code;
};

// UsersUpdateMyPasswordRequest — Updates the current user's password
// PUT /iam/v3/public/namespaces/{namespace}/users/me/password
struct UsersUpdateMyPasswordRequest {
    // Required fields
    models::ModelUserPasswordUpdateV3Request body;

    explicit UsersUpdateMyPasswordRequest(models::ModelUserPasswordUpdateV3Request const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateFromPublisherRequest — Creates a game namespace user from a publisher account
// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/justice/{targetNamespace}
struct UsersCreateFromPublisherRequest {
    // Required fields
    std::string target_namespace;

    explicit UsersCreateFromPublisherRequest(std::string const& target_namespace)
        : target_namespace(target_namespace) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersLinkPlatformAccountRequest — Links the current user's account to a third-party platform
// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}
struct UsersLinkPlatformAccountRequest {
    // Required fields
    std::string platform_id;
    std::string ticket;

    explicit UsersLinkPlatformAccountRequest(std::string const& platform_id, std::string const& ticket)
        : platform_id(platform_id), ticket(ticket) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
    std::optional<std::string> code_verifier;
    std::optional<std::string> redirect_uri;
};

// UsersUnlinkPlatformAllRequest — Unlinks the current user's account from a platform across all namespaces
// DELETE /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/all
struct UsersUnlinkPlatformAllRequest {
    // Required fields
    std::string platform_id;

    explicit UsersUnlinkPlatformAllRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersForceLinkPlatformRequest — Links the current user's account to a platform, overriding any existing link.
// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/force
struct UsersForceLinkPlatformRequest {
    // Required fields
    std::string platform_id;
    std::string ticket;

    explicit UsersForceLinkPlatformRequest(std::string const& platform_id, std::string const& ticket)
        : platform_id(platform_id), ticket(ticket) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
    std::optional<std::string> code_verifier;
    std::optional<std::string> redirect_uri;
};

// UsersGetPlatformWebLinkRequest — Generates a third-party platform login URL for web account linking
// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link
struct UsersGetPlatformWebLinkRequest {
    // Required fields
    std::string platform_id;

    explicit UsersGetPlatformWebLinkRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
    std::optional<std::string> redirect_uri;
};

// UsersHandleWebAuthCallbackRequest — Creates the third-party platform account link after the authorization redirect.
// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/establish
struct UsersHandleWebAuthCallbackRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit UsersHandleWebAuthCallbackRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
};

// UsersResolveWebAuthRedirectRequest — Processes the third-party web link callback and returns link status
// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/process
struct UsersResolveWebAuthRedirectRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit UsersResolveWebAuthRedirectRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
};

// UsersGetPlatformWebReauthRequest — Initiate Platform Web Re-authentication
// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth
struct UsersGetPlatformWebReauthRequest {
    // Required fields
    std::string platform_id;
    std::string operation;

    explicit UsersGetPlatformWebReauthRequest(std::string const& platform_id, std::string const& operation)
        : platform_id(platform_id), operation(operation) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> client_id;
    std::optional<std::string> redirect_uri;
};

// UsersProcessPlatformWebReauthCallbackRequest — Platform Web Re-auth Callback
// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/establish
struct UsersProcessPlatformWebReauthCallbackRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit UsersProcessPlatformWebReauthCallbackRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
};

// UsersProcessPlatformWebReauthRedirectRequest — Complete Platform Web Re-auth
// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/process
struct UsersProcessPlatformWebReauthRedirectRequest {
    // Required fields
    std::string platform_id;
    std::string state;

    explicit UsersProcessPlatformWebReauthRedirectRequest(std::string const& platform_id, std::string const& state)
        : platform_id(platform_id), state(state) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
};

// UsersListLinkedPlatformsRequest — Retrieves users' basic info and linked third-party platform info
// POST /iam/v3/public/namespaces/{namespace}/users/platforms
struct UsersListLinkedPlatformsRequest {
    // Required fields
    models::ModelUsersPlatformInfosRequest body;

    explicit UsersListLinkedPlatformsRequest(models::ModelUsersPlatformInfosRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersResetPasswordRequest — Resets a user's password
// POST /iam/v3/public/namespaces/{namespace}/users/reset
struct UsersResetPasswordRequest {
    // Required fields
    models::ModelResetPasswordRequest body;

    explicit UsersResetPasswordRequest(models::ModelResetPasswordRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBansRequest — Retrieves ban records for a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/bans
struct UsersListBansRequest {
    // Required fields
    std::string user_id;

    explicit UsersListBansRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UsersListDistinctActivePlatformAccountsRequest — Retrieves distinct platform accounts linked to a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/distinctPlatforms
struct UsersListDistinctActivePlatformAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListDistinctActivePlatformAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetInformationRequest — Retrieves a user's profile and linked platform accounts
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/information
struct UsersGetInformationRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetInformationRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetLoginHistoryRequest — Retrieves login history for a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/logins/histories
struct UsersGetLoginHistoryRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetLoginHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<double> after;
    std::optional<double> before;
    std::optional<int64_t> limit;
};

// UsersListPlatformAccountsRequest — Retrieves platform accounts linked to a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms
struct UsersListPlatformAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListPlatformAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
    std::optional<std::string> platform_id;
};

// UsersListAccelbyteAccountsRequest — Retrieves Justice platform accounts for a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/justice
struct UsersListAccelbyteAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListAccelbyteAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersForceLinkPlatformWithProgressionRequest — Links a platform account and transfers game progression, overriding any existing link.
// POST /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/linkWithProgression
struct UsersForceLinkPlatformWithProgressionRequest {
    // Required fields
    std::string user_id;
    models::ModelLinkPlatformAccountWithProgressionRequest body;

    explicit UsersForceLinkPlatformWithProgressionRequest(std::string const& user_id, models::ModelLinkPlatformAccountWithProgressionRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetPublisherRequest — Retrieves the publisher account for a user
// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/publisher
struct UsersGetPublisherRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetPublisherRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersValidatePasswordRequest — Validates a user's password
// POST /iam/v3/public/namespaces/{namespace}/users/{userId}/validate
struct UsersValidatePasswordRequest {
    // Required fields
    std::string user_id;
    std::string password;

    explicit UsersValidatePasswordRequest(std::string const& user_id, std::string const& password)
        : user_id(user_id), password(password) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersRequestPasswordResetGlobalRequest — Requests a password reset code
// POST /iam/v3/public/users/forgot
struct UsersRequestPasswordResetGlobalRequest {
    // Required fields
    models::ModelForgotPasswordWithoutNamespaceRequest body;

    explicit UsersRequestPasswordResetGlobalRequest(models::ModelForgotPasswordWithoutNamespaceRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMyRequest — Retrieves the current user's profile
// GET /iam/v3/public/users/me
struct UsersGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> include_all_platforms;
};

// UsersSendVerificationCodeForwardRequest — Sends a verification code using an upgrade token
// POST /iam/v3/public/users/me/code/request/forward
struct UsersSendVerificationCodeForwardRequest {
    // Required fields
    models::ModelSendVerificationCodeRequest body;

    explicit UsersSendVerificationCodeForwardRequest(models::ModelSendVerificationCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMyLinkingConflictRequest — Retrieves linking conflicts when linking a headless account to a full account
// GET /iam/v3/public/users/me/headless/link/conflict
struct UsersGetMyLinkingConflictRequest {
    // Required fields
    std::string one_time_link_code;

    explicit UsersGetMyLinkingConflictRequest(std::string const& one_time_link_code)
        : one_time_link_code(one_time_link_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersLinkMyHeadlessAccountRequest — Links a headless account to the current full account
// POST /iam/v3/public/users/me/headless/linkWithProgression
struct UsersLinkMyHeadlessAccountRequest {
    // Required fields
    models::ModelLinkHeadlessAccountRequest body;

    explicit UsersLinkMyHeadlessAccountRequest(models::ModelLinkHeadlessAccountRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMyLinkRedirectionRequest — Retrieves the redirect URI after account linking
// GET /iam/v3/public/users/me/link/redirection
struct UsersGetMyLinkRedirectionRequest {
    // Required fields
    std::string one_time_link_code;

    explicit UsersGetMyLinkRedirectionRequest(std::string const& one_time_link_code)
        : one_time_link_code(one_time_link_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMyProfileUpdatePolicyRequest — Retrieves profile update status for the current user
// GET /iam/v3/public/users/me/profileStatus
struct UsersGetMyProfileUpdatePolicyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSendVerificationLinkRequest — Sends a verification link to the current user's email address
// POST /iam/v3/public/users/me/verify_link/request
struct UsersSendVerificationLinkRequest {
    // Required fields
    models::ModelSendVerificationLinkRequest body;

    explicit UsersSendVerificationLinkRequest(models::ModelSendVerificationLinkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetOpenidInfoRequest — Retrieves the current user's OpenID Connect user info
// GET /iam/v3/public/users/userinfo
struct UsersGetOpenidInfoRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersVerifyEmailRequest — Verifies a user's email using a verification link code
// GET /iam/v3/public/users/verify_link/verify
struct UsersVerifyEmailRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> code;
};

// UsersListByPlatformIdRequest — Lists AccelByte user IDs by platform user IDs
// POST /iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users
struct UsersListByPlatformIdRequest {
    // Required fields
    std::string platform_id;
    models::ModelPlatformUserIDRequest body;

    explicit UsersListByPlatformIdRequest(std::string const& platform_id, models::ModelPlatformUserIDRequest const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> raw_puid;
};

// UsersGetByPlatformUserIdRequest — Retrieves a user by platform user ID
// GET /iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}
struct UsersGetByPlatformUserIdRequest {
    // Required fields
    std::string platform_id;
    std::string platform_user_id;

    explicit UsersGetByPlatformUserIdRequest(std::string const& platform_id, std::string const& platform_user_id)
        : platform_id(platform_id), platform_user_id(platform_user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateTestRequest — Creates a test user without sending a verification email
// POST /iam/v4/public/namespaces/{namespace}/test_users
struct UsersCreateTestRequest {
    // Required fields
    models::AccountCreateTestUserRequest body;

    explicit UsersCreateTestRequest(models::AccountCreateTestUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateRequest — Creates a new user account
// POST /iam/v4/public/namespaces/{namespace}/users
struct UsersCreateRequest {
    // Required fields
    models::AccountCreateUserRequest body;

    explicit UsersCreateRequest(models::AccountCreateUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateFromInvitationRequest — Creates a user account from an invitation
// POST /iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}
struct UsersCreateFromInvitationRequest {
    // Required fields
    std::string invitation_id;
    models::AccountCreateUserRequest body;

    explicit UsersCreateFromInvitationRequest(std::string const& invitation_id, models::AccountCreateUserRequest const& body)
        : invitation_id(invitation_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersAcceptPlatformInviteRequest — Creates a user account from an invitation and links a platform account
// POST /iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}/platform
struct UsersAcceptPlatformInviteRequest {
    // Required fields
    std::string invitation_id;
    models::ModelPlatformInviteAcceptRequest body;

    explicit UsersAcceptPlatformInviteRequest(std::string const& invitation_id, models::ModelPlatformInviteAcceptRequest const& body)
        : invitation_id(invitation_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateMyRequest — Updates the current user's profile
// PATCH /iam/v4/public/namespaces/{namespace}/users/me
struct UsersUpdateMyRequest {
    // Required fields
    models::ModelPublicUserUpdateRequest body;

    explicit UsersUpdateMyRequest(models::ModelPublicUserUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateMyEmailRequest — Updates the current user's email address
// PUT /iam/v4/public/namespaces/{namespace}/users/me/email
struct UsersUpdateMyEmailRequest {
    // Required fields
    models::ModelEmailUpdateRequest body;

    explicit UsersUpdateMyEmailRequest(models::ModelEmailUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpgradeAndValidateRequest — Upgrades a headless account and verifies the email address
// POST /iam/v4/public/namespaces/{namespace}/users/me/headless/code/verify
struct UsersUpgradeAndValidateRequest {
    // Required fields
    models::AccountUpgradeHeadlessAccountWithVerificationCodeRequest body;

    explicit UsersUpgradeAndValidateRequest(models::AccountUpgradeHeadlessAccountWithVerificationCodeRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersStartUpgradeMyRequest — Upgrades a headless account to a full account
// POST /iam/v4/public/namespaces/{namespace}/users/me/headless/verify
struct UsersStartUpgradeMyRequest {
    // Required fields
    models::AccountUpgradeHeadlessAccountRequest body;

    explicit UsersStartUpgradeMyRequest(models::AccountUpgradeHeadlessAccountRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersRevokeTrustedDeviceRequest — Removes the trusted device for the current user
// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/device
struct UsersRevokeTrustedDeviceRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetRequest — Retrieves public information for a user
// GET /iam/v4/public/namespaces/{namespace}/users/{userId}
struct UsersGetRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersInviteAdminRequest — Invites a game studio admin user to a new namespace
// POST /iam/v4/public/users/invite
struct UsersInviteAdminRequest {
    // Required fields
    models::ModelPublicInviteUserRequest body;

    explicit UsersInviteAdminRequest(models::ModelPublicInviteUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreatePlatformInviteRequest — Creates a game studio invitation from a platform account
// POST /iam/v4/public/users/invite/platform
struct UsersCreatePlatformInviteRequest {
    // Required fields
    models::ModelPlatformInviteUserRequest body;

    explicit UsersCreatePlatformInviteRequest(models::ModelPlatformInviteUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCheckPlatformInviteRequest — Checks the account state of a platform account before studio sign up
// POST /iam/v4/public/users/invite/platform/check
struct UsersCheckPlatformInviteRequest {
    // Required fields
    models::ModelPlatformInviteCheckRequest body;

    explicit UsersCheckPlatformInviteRequest(models::ModelPlatformInviteCheckRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpgradeAndValidateForwardRequest — Upgrades a headless account and verifies the email address with redirect
// POST /iam/v4/public/users/me/headless/code/verify/forward
struct UsersUpgradeAndValidateForwardRequest {
    // Required fields
    models::AccountUpgradeHeadlessAccountWithVerificationCodeForwardRequest body;

    explicit UsersUpgradeAndValidateForwardRequest(models::AccountUpgradeHeadlessAccountWithVerificationCodeForwardRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersResource handles public-scoped users operations.
class UsersResource {
public:
    explicit UsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UsersResource(UsersResource const&) = delete;
    UsersResource(UsersResource&&) = default;
    auto operator=(UsersResource const&) -> UsersResource& = delete;
    auto operator=(UsersResource&&) -> UsersResource& = default;
    ~UsersResource() = default;

    /// get_linking_status — Retrieves the async account linking progress status
    ///
    /// Returns the status of an async account linking request. Users can only request their own linking status.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `requestId`: Request ID of the link status
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/requests/{requestId}/async/status
    [[nodiscard]] auto get_linking_status(
        UsersGetLinkingStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelReAuthRequest, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelReAuthRequest, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/requests/{requestId}/async/status");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("requestId", req.request_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelReAuthRequest>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search — Searches for users by display name, username, or third-party display name
    ///
    /// Search all users on the specified namespace that match the query on these fields: display name, unique display name, username or by 3rd party display name.
    /// The query length must be between 3 and 30 characters. For email address queries (i.e. contains '@'), the allowed length is 3 to 40 characters. Otherwise, the query returns no results.
    /// The default limit value is 20.
    ///
    /// ## Searching by 3rd party platform
    ///
    /// **Note: searching by 3rd party platform display name will use exact query, not fuzzy query.**
    ///
    /// Step when searching by 3rd party platform display name:
    ///   1. set **by** to **thirdPartyPlatform**
    ///   2. set **platformId** to the the supported platform ID
    ///   3. set **platformBy** to __platformDisplayName__
    ///
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// 	- steam
    /// 	- steamopenid
    /// - PSN group (psn):
    /// 	- ps4web
    /// 	- ps4
    /// 	- ps5
    /// - XBOX group(xbox):
    /// 	- live
    /// 	- xblweb
    /// - Oculus group (oculusgroup):
    /// 	- oculus
    /// 	- oculusweb
    /// - Google group (google):
    /// 	- google
    /// 	- googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// - You can use either platform id or platform group as **platformId** parameter.
    /// - **Nintendo platform user id**: Append the Environment ID to the NSA ID using a colon separator. e.g kmzwa8awaa:dd1
    ///
    /// ## IP Rate Limit validation
    ///
    /// This operation has IP rate limit validation, which activates when triggered excessively from the same IP address (returns 429).
    /// The default rule: 10 max requests per 30 seconds (per unique IP address).
    ///
    /// To mitigate unexpected issues in your implementation, consider these best practices:
    /// * Delay searching if the player continues typing in the search box, and only use the latest input provided.
    /// * Prevent players from double-clicking or making repeated clicks within a short time frame.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `by`: Search by given attribute, possible values are displayName, uniqueDisplayName, username, and thirdPartyPlatform
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platformBy`: Search platformBy given attribute, possible value is platformDisplayName
    /// - `platformId`: Third-party platform identifier
    /// - `query`: Query, can be either display name or username. Max character is 50
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users
    [[nodiscard]] auto search(
        UsersSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPublicUserInformationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPublicUserInformationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.by.has_value())
                builder = builder.with_query_param("by", req.by.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform_by.has_value())
                builder = builder.with_query_param("platformBy", req.platform_by.value());
            if (req.platform_id.has_value())
                builder = builder.with_query_param("platformId", req.platform_id.value());
            if (req.query.has_value())
                builder = builder.with_query_param("query", req.query.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelPublicUserInformationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_v3 — Creates a new user account
    ///
    /// Available Authentication Types:
    /// 1. **EMAILPASSWD**: an authentication type used for new user registration through email.
    ///
    /// **Note**:
    ///   * **uniqueDisplayName**: required when uniqueDisplayNameEnabled/UNIQUE_DISPLAY_NAME_ENABLED is true.
    ///   * **code**: required when mandatoryEmailVerificationEnabled config is true. Refer to the configuration from /iam/v3/public/namespaces/{namespace}/config/{configKey}.
    ///
    /// Country uses ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format: YYYY-MM-DD, e.g. 2019-04-29.
    /// Supports accepting agreements for the created user; supply the accepted agreements in acceptedPolicies.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users
    [[nodiscard]] [[deprecated("Deprecated: use create() instead. This is API v3, an older version kept for compatibility.")]] auto create_v3(
        UsersCreateV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_availability — Checks whether a user account field value is available
    ///
    /// Checks whether a user account field value is available.
    /// Supported fields:
    /// - displayName
    /// - uniqueDisplayName
    /// - username
    ///
    /// If the request includes an access token, the check excludes that user's own value, so a user can reuse their existing value when updating their account.
    ///
    /// Response codes:
    /// - Available: 404 (not found)
    /// - Not available: 204 (no content)
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `field`: The field to check availability for.
    /// - `query`: The value to check availability for.
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/availability
    [[nodiscard]] auto check_availability(
        UsersCheckAvailabilityRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/availability");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("field", req.field);
            builder = builder.with_query_param("query", req.query);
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

    /// send_verification_code — Sends a verification code to a new account's email address
    ///
    /// Validates the email address in the request. If the address is already in use, returns 409. If available, sends a verification code to the email address.
    /// Verify the code using the  operation.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/code/request
    [[nodiscard]] auto send_verification_code(
        UsersSendVerificationCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/code/request");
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

    /// validate_registration_code — Verifies the registration code
    ///
    /// Verify the registration code
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/code/verify
    [[nodiscard]] auto validate_registration_code(
        UsersValidateRegistrationCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelVerifyRegistrationCodeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelVerifyRegistrationCodeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/code/verify");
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
                return nlohmann::json::parse(resp.body).get<models::ModelVerifyRegistrationCodeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// request_password_reset — Requests a password reset code
    ///
    /// **Special note for publisher-game scenario:**
    /// Game clients should pass the game namespace path parameter; publisher clients should pass the publisher namespace path parameter.
    /// The password reset code is sent to the publisher account's email address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/forgot
    [[nodiscard]] auto request_password_reset(
        UsersRequestPasswordResetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/forgot");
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

    /// validate_input — Validates user input against configured validation rules
    ///
    /// Validates user input fields against the configured validation rules and profanity filter (if enabled). The namespace must be a publisher namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/input/validation
    [[nodiscard]] auto validate_input(
        UsersValidateInputRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserInputValidationResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserInputValidationResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/input/validation");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserInputValidationResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_invitation — Retrieves a user invitation
    ///
    /// Validates a user invitation. Returns 404 when not found or when the invitation has expired.
    ///
    /// Request fields:
    ///
    /// - `invitationId`: Invitation ID, should follow UUID version 4 without hyphen
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}
    [[nodiscard]] auto get_invitation(
        UsersGetInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserInvitation, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserInvitation, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}");
            builder = builder.with_path_param("invitationId", req.invitation_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserInvitation>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_from_invitation_v3 — Creates a user account from an invitation
    ///
    /// Creates a user with the roles specified in the invitation, using the submitted data.
    /// Users can log in after the submission is complete.
    /// Available Authentication Types:
    /// EMAILPASSWD: an authentication type used for new user registration through email.
    ///
    /// **Note**:
    ///   * **uniqueDisplayName**: required when uniqueDisplayNameEnabled/UNIQUE_DISPLAY_NAME_ENABLED is true.
    ///
    /// Country uses ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format: YYYY-MM-DD, e.g. 2019-04-29.
    ///
    /// Request fields:
    ///
    /// - `invitationId`: Invitation ID, should follow UUID version 4 without hyphen
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}
    [[nodiscard]] [[deprecated("Deprecated: use create_from_invitation() instead. This is API v3, an older version kept for compatibility.")]] auto create_from_invitation_v3(
        UsersCreateFromInvitationV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserCreateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserCreateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/invite/{invitationId}");
            builder = builder.with_path_param("invitationId", req.invitation_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserCreateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_my — Updates the current user's profile
    ///
    /// Updates the current user profile based on the provided fields. A single request can update one or more fields.
    /// Supported fields: `country`, `displayName`, `languageTag`, `dateOfBirth`, `avatarUrl`, `userName`.
    /// Country uses ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format: YYYY-MM-DD, e.g. 2019-04-29.
    /// **Response logic when updating email address:**
    /// - When updating a verified email address, `newEmailAddress` receives the new email address.
    /// - When updating an unverified email address, `oldEmailAddress` and `emailAddress` hold the new email address.
    /// - When updating an email address that was previously verified and updated, `oldEmailAddress` and `emailAddress` show the previously verified address; `newEmailAddress` shows the newest address.
    ///
    /// **Important notes:**
    /// Provided for clients without PATCH support.
    /// If the client supports PATCH, use [PATCH] /iam/v3/public/namespaces/{namespace}/users/me instead.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/public/namespaces/{namespace}/users/me
    [[nodiscard]] auto set_my(
        UsersSetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my_v3 — Updates the current user's profile
    ///
    /// Updates the current user profile based on the provided fields. A single request can update one or more fields.
    /// Supported fields: `country`, `displayName`, `languageTag`, `dateOfBirth`, `avatarUrl`, `userName`.
    /// Country uses ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format: YYYY-MM-DD, e.g. 2019-04-29.
    /// **Response logic when updating email address:**
    /// - When updating a verified email address, `newEmailAddress` receives the new email address.
    /// - When updating an unverified email address, `oldEmailAddress` and `emailAddress` hold the new email address.
    /// - When updating an email address that was previously verified and updated, `oldEmailAddress` and `emailAddress` show the previously verified address; `newEmailAddress` shows the newest address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v3/public/namespaces/{namespace}/users/me
    [[nodiscard]] [[deprecated("Deprecated: use update_my() instead. This is API v3, an older version kept for compatibility.")]] auto update_my_v3(
        UsersUpdateMyV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_my_verification_code — Sends a verification code to the current user's email address
    ///
    /// Sends a verification code to the current user's email address.
    /// Available contexts:
    /// 1. **`UserAccountRegistration`**
    /// 	Used for verifying an email address during user account registration. Returns 409 if the email address is already verified.
    /// 	**_This is the default context if the Context field is empty._**
    /// 2. **`UpdateEmailAddress`**
    /// 	Used to verify the user before updating their email address (without checking whether the email address is already verified).
    /// 3. **`upgradeHeadlessAccount`**
    /// 	Used when the email address should be automatically verified on upgrading a headless account.
    /// 	The operation returns 409 if the email address is already in use by another account (returns 409).
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/code/request
    [[nodiscard]] auto send_my_verification_code(
        UsersSendMyVerificationCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/code/request");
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

    /// validate_code — Validates or consumes a verification code for the current user
    ///
    /// Redeems a verification code to verify the user's contact address. Consumes the code when `validateOnly` is false.
    /// Available contact type: **email**.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/code/verify
    [[nodiscard]] auto validate_code(
        UsersValidateCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/code/verify");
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

    /// upgrade_and_validate_my — Verifies or consumes a code to upgrade a headless account
    ///
    /// Upgrades a headless account by linking it with an email address and password. If validateOnly is false, also consumes the code and verifies the email address.
    /// This is a shortcut for upgrading a headless account and verifying the email address in a single call. After upgrade, the user can log in using the email address and password.
    /// Optionally updates user data fields immediately after the upgrade. Supported user data fields:
    /// - displayName
    /// - dateOfBirth: format YYYY-MM-DD, e.g. 2019-04-29
    /// - country: format ISO3166-1 alpha-2 two letter, e.g. US
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/headless/code/verify
    [[nodiscard]] auto upgrade_and_validate_my(
        UsersUpgradeAndValidateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/headless/code/verify");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start_upgrade_my_v3 — Upgrades a headless account to a full account with email
    ///
    /// When `NeedVerificationCode` is true, the operation sends a verification code to the email address. Verify the code using the /iam/v3/public/namespaces/{namespace}/users/me/code/verify operation.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `needVerificationCode`: Default false, will send verification code to email if true
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/headless/verify
    [[nodiscard]] [[deprecated("Deprecated: use start_upgrade_my() instead. This is API v3, an older version kept for compatibility.")]] auto start_upgrade_my_v3(
        UsersStartUpgradeMyV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/headless/verify");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.need_verification_code.has_value())
                builder = builder.with_query_param("needVerificationCode", req.need_verification_code.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my_password — Updates the current user's password
    ///
    /// Changes the current user's account password.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/public/namespaces/{namespace}/users/me/password
    [[nodiscard]] auto update_my_password(
        UsersUpdateMyPasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/password");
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

    /// create_from_publisher — Creates a game namespace user from a publisher account
    ///
    /// Create Justice User from Publisher User information. It will check first if Justice User on target namespace already exist.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `targetNamespace`: The game namespace to create the user in.
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/justice/{targetNamespace}
    [[nodiscard]] auto create_from_publisher(
        UsersCreateFromPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCreateJusticeUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCreateJusticeUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/justice/{targetNamespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("targetNamespace", req.target_namespace);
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
                return nlohmann::json::parse(resp.body).get<models::ModelCreateJusticeUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// link_platform_account — Links the current user's account to a third-party platform
    ///
    /// **Prerequisite:**
    /// Set up platform client configuration for the specific `platformId`. Configure the namespace service URL.
    /// ## Supported platforms:
    /// - **steam**: The ticket's value is the binary ticket returned by Steam.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The ticket's value is URL generated by Steam on web authentication
    /// - **facebook**: The ticket's value is the authorization code returned by Facebook OAuth
    /// - **google**: The ticket's value is the authorization code returned by Google OAuth
    /// - **googleplaygames**: The ticket's value is the authorization code returned by Google play games OAuth
    /// - **oculus**: The ticket's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The ticket's value is the authorization code returned by Twitch OAuth.
    /// - **android**: The ticket's value is the Android's device ID
    /// - **ios**: The ticket's value is the iOS's device ID.
    /// - **apple**: The ticket's value is the authorization code returned by Apple OAuth.
    /// - **device**: Every device that doesn't run Android or iOS falls into the device platform category. The ticket's value is the device's ID.
    /// - **discord**: The ticket's value is the authorization code returned by Discord OAuth.
    /// - **ps4web**: The ticket's value is the authorization code returned by PSN OAuth.
    /// - **ps4**: The ticket's value is the authorization code returned by PSN OAuth.
    /// - **ps5**: The ticket's value is the authorization code returned by PSN OAuth.
    /// - **xblweb**: The ticket's value is the authorization code returned by XBox Live OAuth.
    /// - **live**: The ticket's value is the XSTS token.
    /// - **awscognito**: The ticket's value is the aws cognito access token (JWT).
    /// - **epicgames**: The ticket's value is an access-token or authorization code obtained from Epicgames EOS Account Service.
    /// - **nintendo**: The ticket's value is the id_token returned by Nintendo OAuth.
    /// - **netflix**: The ticket's value is GAT (Gamer Access Token) returned by Netflix backend.
    /// - **snapchat**: The ticket's value is authorization code returned by Snapchat OAuth.
    /// - **for specific generic oauth (OIDC)**: The platform_token's value should be the same type as created OIDC auth type whether it is auth code, idToken or bearerToken.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `codeVerifier`: RFC 7636 PKCE code verifier. Required when the platform authorization code was requested with a code_challenge, as the Discord Social SDK does by default on Android and Meta Quest. Must be 43 to 128 unreserved characters. Also accepted as code_verifier.
    /// - `redirectUri`: [Special case for ps4web and xblweb platform] The same redirectUri as when the client request authorization code. The redirectUri when client request auth code need to be exactly same with redirectUri when IAM requesting exchange token to the Platform (ps4web, xblweb)
    /// - `ticket`: Ticket from platform, not contain whitespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}
    [[nodiscard]] auto link_platform_account(
        UsersLinkPlatformAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("codeVerifier", req.code_verifier.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirectUri", req.redirect_uri.value());
            builder = builder.with_form_param("ticket", req.ticket);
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

    /// unlink_platform_all — Unlinks the current user's account from a platform across all namespaces
    ///
    /// Unlinks the current user's account from a third-party platform across all namespaces.
    /// Platforms form account groups; you can use either a platform ID or platform group as the platformId path parameter.
    /// Example: to unlink a Steam account, you can use steamnetwork, steam, or steamopenid as the platformId.
    ///
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group (psn):
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox):
    /// - live
    /// - xblweb
    /// - Oculus group (oculusgroup):
    /// - oculus
    /// - oculusweb
    /// - Google group (google):
    /// - google
    /// - googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// - You can use either platform id or platform group as **platformId** parameter.
    /// - **Nintendo platform user id**: NSA ID must be appended with the Environment ID using a colon separator. e.g kmzwa8awaa:dd1
    ///
    /// Unlinking a platform account associated with a group:
    /// Unlinking a platform account in a group will also unlink all other accounts in that group.
    /// Example: unlinking from ps4 will also unlink ps5 and ps4web.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    ///
    /// DELETE /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/all
    [[nodiscard]] auto unlink_platform_all(
        UsersUnlinkPlatformAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/all");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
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

    /// force_link_platform — Links the current user's account to a platform, overriding any existing link.
    ///
    /// Force-links the current user's account to a platform.
    /// If this platform account is already linked to another user account, the operation force-links it and removes the platform from the conflicting user across all enrolled namespaces.
    /// If the current user has already linked (or linked and unlinked) to this platform with a different platform account, linking is not allowed.
    /// ## Supported platforms:
    /// - **steam**: The platform_token's value is the binary ticket returned by Steam.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The platform_token's value is URL generated by Steam on web authentication
    /// - **facebook**: The platform_token's value is the authorization code returned by Facebook OAuth
    /// - **google**: The platform_token's value is the authorization code returned by Google OAuth
    /// - **googleplaygames**: The platform_token's value is the authorization code returned by Google play games OAuth
    /// - **oculus**: The platform_token's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The platform_token's value is the authorization code returned by Twitch OAuth.
    /// - **discord**: The platform_token's value is the authorization code returned by Discord OAuth
    /// - **android**: The device_id is the Android's device ID
    /// - **ios**: The device_id is the iOS's device ID.
    /// - **apple**: The platform_token's value is the authorization code returned by Apple OAuth.(We will use this code to generate APP token)
    /// - **device**: Every device that does'nt run Android and iOS is categorized as a device. The device_id is the device's ID.
    /// - **justice**: The platform_token's value is the designated user's access token.
    /// - **epicgames**: The platform_token's value is an access-token obtained from Epicgames EOS Account Service.
    /// - **ps4**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **ps5**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **nintendo**: The platform_token's value is the id_token returned by Nintendo OAuth.
    /// - **awscognito**: The platform_token's value is the aws cognito access token or id token (JWT).
    /// - **live**: The platform_token's value is xbox XSTS token
    /// - **xblweb**: The platform_token's value is code returned by xbox after login
    /// - **netflix**: The platform_token's value is GAT (Gamer Access Token) returned by Netflix backend
    /// - **snapchat**: The platform_token's value is the authorization code returned by Snapchat OAuth.
    /// - **for specific generic oauth (OIDC)**: The platform_token's value should be the same type as created OIDC auth type whether it is auth code, idToken or bearerToken.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `codeVerifier`: RFC 7636 PKCE code verifier. Required when the platform authorization code was requested with a code_challenge, as the Discord Social SDK does by default on Android and Meta Quest. Must be 43 to 128 unreserved characters. Also accepted as code_verifier.
    /// - `redirectUri`: The same redirectUri as when the client requested the authorization code. Only read together with codeVerifier, and required by platforms that verify the redirect URI at token exchange. Defaults to the redirect URI configured on the platform client when omitted
    /// - `ticket`: Token from platform auth
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/force
    [[nodiscard]] auto force_link_platform(
        UsersForceLinkPlatformRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/force");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            if (req.code_verifier.has_value())
                builder = builder.with_form_param("codeVerifier", req.code_verifier.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_form_param("redirectUri", req.redirect_uri.value());
            builder = builder.with_form_param("ticket", req.ticket);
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

    /// get_platform_web_link — Generates a third-party platform login URL for web account linking
    ///
    /// Generates a third-party platform login page URL, which redirects to the establish linking operation after login.
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `clientId`: OAuth client ID
    /// - `redirectUri`: The redirect URI for the client after authentication.
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link
    [[nodiscard]] auto get_platform_web_link(
        UsersGetPlatformWebLinkRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelWebLinkingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelWebLinkingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.client_id.has_value())
                builder = builder.with_query_param("clientId", req.client_id.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_query_param("redirectUri", req.redirect_uri.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelWebLinkingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// handle_web_auth_callback — Creates the third-party platform account link after the authorization redirect.
    ///
    /// Called by the third-party platform after redirect to complete the account linking process.
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `code`: Authorization code from third party
    /// - `state`: State from third party redirect
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/establish
    [[nodiscard]] auto handle_web_auth_callback(
        UsersHandleWebAuthCallbackRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/establish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("state", req.state);
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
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

    /// resolve_web_auth_redirect — Processes the third-party web link callback and returns link status
    ///
    /// Processes a third-party account link and returns the link status directly rather than redirecting to the original page.
    /// The **state** parameter comes from the response of `/users/me/platforms/{platformId}/web/link`.
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `code`: Authorization code from third party
    /// - `state`: The state value returned by the web link generation operation.
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/process
    [[nodiscard]] auto resolve_web_auth_redirect(
        UsersResolveWebAuthRedirectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelReAuthRequest, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelReAuthRequest, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/link/process");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            builder = builder.with_form_param("state", req.state);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelReAuthRequest>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_platform_web_reauth — Initiate Platform Web Re-authentication
    ///
    /// Generates a redirect to a third party login page for re-authentication purpose.
    ///
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `platformId`: Platform ID
    /// - `clientId`: Client ID
    /// - `redirectUri`: Redirect URI
    /// - `operation`: Re-auth operation. 			**GDPR**: obtain a **gdpr_token** cookie after re-authentication completes.  			**LINK**: perform a platform account link.
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth
    [[nodiscard]] auto get_platform_web_reauth(
        UsersGetPlatformWebReauthRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelWebLinkingResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelWebLinkingResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("operation", req.operation);
            if (req.client_id.has_value())
                builder = builder.with_query_param("clientId", req.client_id.value());
            if (req.redirect_uri.has_value())
                builder = builder.with_query_param("redirectUri", req.redirect_uri.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelWebLinkingResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// process_platform_web_reauth_callback — Platform Web Re-auth Callback
    ///
    /// Callback endpoint for the third party to redirect to after authentication to complete the re-auth flow on the IAM side.
    ///
    /// The re-auth flow inside IAM depends on the **operation** parameter passed to &lt;code&gt;GET /users/me/platforms/{platformId}/web/reauth&lt;/code&gt; endpoint.
    /// For **operation=GDPR**, the **gdpr_token** cookie is set in the response headers on success.
    ///
    /// After completing the re-auth flow, it will redirect to the **redirectUri** defined when calling the &lt;code&gt;GET /users/me/platforms/{platformId}/web/reauth&lt;/code&gt; endpoint.
    ///
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `platformId`: Platform ID
    /// - `code`: Authorization code from third party
    /// - `state`: State from third party redirect
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/establish
    [[nodiscard]] auto process_platform_web_reauth_callback(
        UsersProcessPlatformWebReauthCallbackRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/establish");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("state", req.state);
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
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

    /// process_platform_web_reauth_redirect — Complete Platform Web Re-auth
    ///
    /// Completes the re-auth flow on the IAM side and returns the result directly instead of redirecting to the **redirectUri** defined when calling the &lt;code&gt;GET /users/me/platforms/{platformId}/web/reauth&lt;/code&gt; endpoint.
    ///
    /// The re-auth flow inside IAM depends on the **operation** parameter passed to &lt;code&gt;GET /users/me/platforms/{platformId}/web/reauth&lt;/code&gt; endpoint.
    /// For **operation=GDPR**, the **gdpr_token** cookie is set in the response headers on success.
    ///
    /// Supported platforms:
    /// - ps4web
    /// - xblweb
    /// - steamopenid
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - google
    /// - apple
    /// - snapchat
    /// - discord
    /// - amazon
    /// - oculusweb
    ///
    /// Request fields:
    ///
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    /// - `platformId`: Platform ID
    /// - `code`: Authorization code from third party
    /// - `state`: State, comes from the response of <code>GET /users/me/platforms/{platformId}/web/reauth</code> endpoint
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/process
    [[nodiscard]] auto process_platform_web_reauth_redirect(
        UsersProcessPlatformWebReauthRedirectRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelWebReauthProcessResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelWebReauthProcessResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/me/platforms/{platformId}/web/reauth/process");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_form_param("code", req.code.value());
            builder = builder.with_form_param("state", req.state);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelWebReauthProcessResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_linked_platforms — Retrieves users' basic info and linked third-party platform info
    ///
    /// Note:
    /// 	1. the max count of user ids in the request is 100
    /// 	2. if platform id is not empty, the result will only contain the corresponding platform infos
    /// 	3. if platform id is empty, the result will contain all the supported platform infos
    ///
    /// __Supported 3rd platforms:__
    ///
    /// * __PSN(ps4web, ps4, ps5)__
    ///   * account id
    ///   * display name
    ///   * avatar
    /// * __Xbox(live, xblweb)__
    ///   * xuid or pxuid
    ///   * display name
    /// * __Steam(steam, steamopenid)__
    ///   * steam id
    ///   * display name
    ///   * avatar
    /// * __EpicGames(epicgames)__
    ///   * epic account id
    ///   * display name
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/platforms
    [[nodiscard]] auto list_linked_platforms(
        UsersListLinkedPlatformsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUsersPlatformInfosResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUsersPlatformInfosResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/platforms");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUsersPlatformInfosResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// reset_password — Resets a user's password
    ///
    /// Resets a user's password using a verification code.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/reset
    [[nodiscard]] auto reset_password(
        UsersResetPasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/reset");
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

    /// list_bans — Retrieves ban records for a user
    ///
    /// Retrieves ban records for a user, with offset/limit pagination.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: Filter ban based on the ban status. If you set this, only active ban returned
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/bans
    [[nodiscard]] auto list_bans(
        UsersListBansRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/bans");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserBanV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_distinct_active_platform_accounts — Retrieves distinct platform accounts linked to a user
    ///
    /// Retrieves distinct platform accounts linked to a user. The operation groups results by platform; for each platform, the service returns the oldest linked account.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/distinctPlatforms
    [[nodiscard]] auto list_distinct_active_platform_accounts(
        UsersListDistinctActivePlatformAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/distinctPlatforms");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonDistinctPlatformResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_information — Retrieves a user's profile and linked platform accounts
    ///
    /// Retrieves a user's profile and linked platform accounts.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/information
    [[nodiscard]] auto get_information(
        UsersGetInformationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonUserInformation, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonUserInformation, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/information");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonUserInformation>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_login_history — Retrieves login history for a user
    ///
    /// Notes:
    /// - The limit range is 1 to 100.
    /// - Returns the first page when `after` and `before` parameters are empty.
    /// - Returns the next page when `after` contains a valid Unix timestamp.
    /// - Returns the previous page when `before` contains a valid Unix timestamp.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/logins/histories
    [[nodiscard]] auto get_login_history(
        UsersGetLoginHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoginHistoriesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoginHistoriesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/logins/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", std::to_string(req.after.value()));
            if (req.before.has_value())
                builder = builder.with_query_param("before", std::to_string(req.before.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelLoginHistoriesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_platform_accounts — Retrieves platform accounts linked to a user
    ///
    /// Retrieves platform accounts linked to a user.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// 	- steam
    /// 	- steamopenid
    /// - PSN group (psn):
    /// 	- ps4web
    /// 	- ps4
    /// 	- ps5
    /// - XBOX group(xbox):
    /// 	- live
    /// 	- xblweb
    /// - Oculus group (oculusgroup):
    /// 	- oculus
    /// 	- oculusweb
    /// - Google group (google):
    /// 	- google
    /// 	- googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// - You can use either platform id or platform group as **platformId** parameter.
    /// - **Nintendo platform user id**: Append the Environment ID to the NSA ID using a colon separator. e.g kmzwa8awaa:dd1
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms
    [[nodiscard]] auto list_platform_accounts(
        UsersListPlatformAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonUserLinkedPlatformsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonUserLinkedPlatformsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/platforms");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.platform_id.has_value())
                builder = builder.with_query_param("platformId", req.platform_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonUserLinkedPlatformsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_accelbyte_accounts — Retrieves Justice platform accounts for a user
    ///
    /// Retrieves the list of Justice platform accounts for the specified publisher namespace and user.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/justice
    [[nodiscard]] auto list_accelbyte_accounts(
        UsersListAccelbyteAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelGetUserMapping>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelGetUserMapping>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/justice");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelGetUserMapping>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// force_link_platform_with_progression — Links a platform account and transfers game progression, overriding any existing link.
    ///
    /// Force-updates another account's platform account relationship to the current user account. Transfers progression from the third-party platform binding account to the current account.
    /// Requires the same requestID used to check the async status.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/linkWithProgression
    [[nodiscard]] auto force_link_platform_with_progression(
        UsersForceLinkPlatformWithProgressionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/platforms/linkWithProgression");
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

    /// get_publisher — Retrieves the publisher account for a user
    ///
    /// **Restriction:**
    /// Path Parameter **namespace** must be a game namespace.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:PUBLISHER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/public/namespaces/{namespace}/users/{userId}/publisher
    [[nodiscard]] auto get_publisher(
        UsersGetPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetPublisherUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetPublisherUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/publisher");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetPublisherUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// validate_password — Validates a user's password
    ///
    /// Validates the user's password.
    ///
    /// **Authentication:**
    /// The _**userId**_ parameter should match the one in the access token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `password`: User password
    ///
    /// POST /iam/v3/public/namespaces/{namespace}/users/{userId}/validate
    [[nodiscard]] auto validate_password(
        UsersValidatePasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/namespaces/{namespace}/users/{userId}/validate");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_form_param("password", req.password);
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

    /// request_password_reset_global — Requests a password reset code
    ///
    /// The namespace path parameter is not required; the system resolves the namespace automatically:
    ///
    /// - Premium environment: uses the publisher namespace.
    /// - Shared Cloud:
    ///   - Admin Portal: the system looks up the user by email.
    ///   - Other clients: the system resolves the namespace from the client ID.
    ///
    /// **Note**:
    /// - The **clientId** parameter is required in Shared Cloud.
    /// - The namespace in the response is the publisher/studio namespace.
    ///
    /// POST /iam/v3/public/users/forgot
    [[nodiscard]] auto request_password_reset_global(
        UsersRequestPasswordResetGlobalRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelForgotPasswordResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelForgotPasswordResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/forgot");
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
                return nlohmann::json::parse(resp.body).get<models::ModelForgotPasswordResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my — Retrieves the current user's profile
    ///
    /// Get my user data
    ///
    /// __Supported 3rd platforms:__
    ///
    /// * __PSN(ps4web, ps4, ps5)__
    ///   * account id
    ///   * display name
    ///   * avatar
    /// * __Xbox(live, xblweb)__
    ///   * xuid or pxuid
    ///   * display name
    /// * __Steam(steam, steamopenid)__
    ///   * steam id
    ///   * display name
    ///   * avatar
    /// * __EpicGames(epicgames)__
    ///   * epic account id
    ///   * display name
    ///
    /// Request fields:
    ///
    /// - `includeAllPlatforms`: Include all linked platform infos
    ///
    /// GET /iam/v3/public/users/me
    [[nodiscard]] auto get_my(
        UsersGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me");
            builder = builder.with_bearer_token();
            if (req.include_all_platforms.has_value())
                builder = builder.with_query_param("includeAllPlatforms", req.include_all_platforms.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_verification_code_forward — Sends a verification code using an upgrade token
    ///
    /// Requires the `upgradeToken` in the request.
    /// Available contexts:
    /// 1. **upgradeHeadlessAccount**
    /// 	Used when the email address should be automatically verified on upgrading a headless account. Returns 409 if the email address is already in use by another account.
    ///
    /// POST /iam/v3/public/users/me/code/request/forward
    [[nodiscard]] auto send_verification_code_forward(
        UsersSendVerificationCodeForwardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/code/request/forward");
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

    /// get_my_linking_conflict — Retrieves linking conflicts when linking a headless account to a full account
    ///
    /// Note:
    /// 1. The current account must be a full account.
    /// 2. The current account must not link to the headless account's third-party platform.
    ///
    /// After resolving the conflict, call `/iam/v3/public/users/me/headless/linkWithProgression [POST]`.
    ///
    /// Request fields:
    ///
    /// - `oneTimeLinkCode`: One time linking code
    ///
    /// GET /iam/v3/public/users/me/headless/link/conflict
    [[nodiscard]] auto get_my_linking_conflict(
        UsersGetMyLinkingConflictRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetLinkHeadlessAccountConflictResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetLinkHeadlessAccountConflictResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/headless/link/conflict");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("oneTimeLinkCode", req.one_time_link_code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetLinkHeadlessAccountConflictResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// link_my_headless_account — Links a headless account to the current full account
    ///
    /// Note:
    /// 1. My account should be full account
    /// 2. My account not linked to headless account's third platform.
    ///
    /// POST /iam/v3/public/users/me/headless/linkWithProgression
    [[nodiscard]] auto link_my_headless_account(
        UsersLinkMyHeadlessAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/headless/linkWithProgression");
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

    /// get_my_link_redirection — Retrieves the redirect URI after account linking
    ///
    /// Returns the redirect URI after account linking. Returns 404 if the redirect URI is not found.
    ///
    /// Request fields:
    ///
    /// - `oneTimeLinkCode`: One-time code used for the account linking redirect.
    ///
    /// GET /iam/v3/public/users/me/link/redirection
    [[nodiscard]] auto get_my_link_redirection(
        UsersGetMyLinkRedirectionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelOneTimeCodeLinkRedirectionResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelOneTimeCodeLinkRedirectionResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/link/redirection");
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("oneTimeLinkCode", req.one_time_link_code);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelOneTimeCodeLinkRedirectionResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_my_profile_update_policy — Retrieves profile update status for the current user
    ///
    /// Is for user to get self profile update allow status.
    /// Note: If the config is not found, this API will return a config with unlimited.
    ///
    /// GET /iam/v3/public/users/me/profileStatus
    [[nodiscard]] auto get_my_profile_update_policy(
        UsersGetMyProfileUpdatePolicyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserProfileUpdateAllowStatus, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserProfileUpdateAllowStatus, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/profileStatus");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserProfileUpdateAllowStatus>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_verification_link — Sends a verification link to the current user's email address
    ///
    /// Sends a verification link to the email address. Does not send if the email address is already verified.
    ///
    /// POST /iam/v3/public/users/me/verify_link/request
    [[nodiscard]] auto send_verification_link(
        UsersSendVerificationLinkRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/me/verify_link/request");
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

    /// get_openid_info — Retrieves the current user's OpenID Connect user info
    ///
    /// Returns user info matching the OpenID Connect standard. See: https://openid.net/specs/openid-connect-core-1_0.html#UserInfo
    ///
    /// GET /iam/v3/public/users/userinfo
    [[nodiscard]] auto get_openid_info(
        UsersGetOpenidInfoRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPublicOpenIDUserInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPublicOpenIDUserInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/userinfo");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelPublicOpenIDUserInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// verify_email — Verifies a user's email using a verification link code
    ///
    /// Verifies a user's email address using the verification code from `/users/me/verify_link/request`.
    ///
    /// Request fields:
    ///
    /// - `code`: Verification code from the `/users/me/verify_link/request` operation.
    ///
    /// GET /iam/v3/public/users/verify_link/verify
    [[nodiscard]] auto verify_email(
        UsersVerifyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/public/users/verify_link/verify");
            builder = builder.with_bearer_token();
            if (req.code.has_value())
                builder = builder.with_query_param("code", req.code.value());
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

    /// list_by_platform_id — Lists AccelByte user IDs by platform user IDs
    ///
    /// Lists AccelByte user IDs matching the given platform user IDs in the namespace. Accepts 100 or fewer platform user IDs per request.
    ///
    /// Supported platform:
    /// - steam
    /// - steamopenid
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - live
    /// - xblweb
    /// - oculus
    /// - if query by app user id, please set the param `pidType` to `OCULUS_APP_USER_ID`
    /// - oculusweb
    /// - facebook
    /// - google
    /// - googleplaygames
    /// - twitch
    /// - discord
    /// - apple
    /// - device
    /// - justice
    /// - epicgames
    /// - nintendo
    /// - awscognito
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// **nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. e.g kmzwa8awaa:dd1
    /// If the request exceeds the maximum size, the max count will be in response body's messageVariables: "messageVariables": {"maxCount": "100"}
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `rawPUID`: When true, returns raw platform user IDs. When false, the service returns some platform user IDs in encrypted form.
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users
    [[nodiscard]] auto list_by_platform_id(
        UsersListByPlatformIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonUserPlatforms, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonUserPlatforms, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.raw_puid.has_value())
                builder = builder.with_query_param("rawPUID", req.raw_puid.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonUserPlatforms>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_platform_user_id — Retrieves a user by platform user ID
    ///
    /// Returns user information for the given platform ID and platform user ID.
    /// Platforms form account groups; you can use either platform ID or platform group as platformId path parameter.
    /// For example, for the Steam network platform, you can use steamnetwork, steam, or steamopenid as the platformId path parameter.
    /// If the target platform is not linked to the current user, returns only public information.
    /// ----------
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// 	- steam
    /// 	- steamopenid
    /// - PSN group (psn):
    /// 	- ps4web
    /// 	- ps4
    /// 	- ps5
    /// - XBOX group(xbox):
    /// 	- live
    /// 	- xblweb
    /// - Oculus group (oculusgroup):
    /// 	- oculus
    /// 	- oculusweb
    /// - Google group (google):
    /// 	- google
    /// 	- googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// - You can use either platform id or platform group as **platformId** parameter.
    /// - **Nintendo platform user id**: Append the Environment ID to the NSA ID using a colon separator. e.g kmzwa8awaa:dd1
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `platformUserId`: User identifier on the third-party platform
    ///
    /// GET /iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}
    [[nodiscard]] auto get_by_platform_user_id(
        UsersGetByPlatformUserIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("platformUserId", req.platform_user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_test — Creates a test user without sending a verification email
    ///
    /// Creates a test user without sending a verification email.
    ///
    /// **Required attributes:**
    /// - verified: whether this new user is verified
    /// - authType: possible value is EMAILPASSWD
    /// - emailAddress: must pass the configured input validation rules
    /// - username: must pass the configured input validation rules
    /// - password: must pass the configured input validation rules
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - dateOfBirth: YYYY-MM-DD, e.g. 1990-01-01. Valid values are between 1905-01-01 and the current date.
    ///
    /// **Optional attributes:**
    /// - displayName: must pass the configured input validation rules
    ///
    /// Also accepts agreed policies for the created user via the acceptedPolicies attribute.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/test_users
    [[nodiscard]] auto create_test(
        UsersCreateTestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/test_users");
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
                return nlohmann::json::parse(resp.body).get<models::AccountCreateUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new user account
    ///
    /// Creates a new user with a unique email address and username.
    ///
    /// **Required attributes:**
    /// - authType: possible value is EMAILPASSWD
    /// - emailAddress: must pass the configured input validation rules
    /// - username: must pass the configured input validation rules
    /// - password: must pass the configured input validation rules
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - dateOfBirth: YYYY-MM-DD, e.g. 1990-01-01. Valid values are between 1905-01-01 and the current date.
    /// - uniqueDisplayName: required when uniqueDisplayNameEnabled/UNIQUE_DISPLAY_NAME_ENABLED is true; must pass the configured input validation rules
    /// - code: required when mandatoryEmailVerificationEnabled is true
    ///
    /// **Optional attributes:**
    /// - displayName: must pass the configured input validation rules
    ///
    /// Also accepts agreed policies for the created user via the acceptedPolicies attribute.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users
    [[nodiscard]] auto create(
        UsersCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users");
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
                return nlohmann::json::parse(resp.body).get<models::AccountCreateUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_from_invitation — Creates a user account from an invitation
    ///
    /// Creates a user from the roles saved in the invitation and submits the provided data. The user can log in after completing this operation.
    ///
    /// Available authentication types:
    ///
    /// EMAILPASSWD: handles new user registration through email.
    ///
    /// **Note**: `uniqueDisplayName` applies when `uniqueDisplayNameEnabled`/`UNIQUE_DISPLAY_NAME_ENABLED` is true.
    ///
    /// Required attributes:
    /// - authType: possible value is EMAILPASSWD
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - dateOfBirth: YYYY-MM-DD, e.g. 1990-01-01. Valid values are between 1905-01-01 and the current date.
    /// - displayName: must pass the configured input validation rules
    /// - password: must pass the configured input validation rules
    /// - username: must pass the configured input validation rules
    ///
    /// Request fields:
    ///
    /// - `invitationId`: Invitation ID, should follow UUID version 4 without hyphen
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}
    [[nodiscard]] auto create_from_invitation(
        UsersCreateFromInvitationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}");
            builder = builder.with_path_param("invitationId", req.invitation_id);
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
                return nlohmann::json::parse(resp.body).get<models::AccountCreateUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// accept_platform_invite — Creates a user account from an invitation and links a platform account
    ///
    /// Creates the admin account of an invitation created by [PublicCreatePlatformInviteV4], links the platform account of the linking token to it, and finishes the login. It is the platform version of [CreateUserFromInvitationV4]: the account has no password and the email address and display name come from the invitation. Only works in multi-tenant mode for the Admin Portal client, and when admin platform sign up is enabled.
    ///
    /// The linking token must come from the authorize flow. The user is logged in by redirecting to the **`redirectUri`** in the response, which carries the authorization code. The linking token is consumed.
    ///
    /// If the call fails after the account is created, calling it again with the same linking token and invitation finishes the sign up.
    ///
    /// Required attributes:
    /// - linkingToken: linking token returned by the platform login when the platform account is not linked
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - reachMinimumAge: must be true
    ///
    /// Request fields:
    ///
    /// - `invitationId`: Invitation ID, should follow UUID version 4 without hyphen
    /// - `namespace`: Accepts alphanumeric, with hyphens allowed between segments
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}/platform
    [[nodiscard]] auto accept_platform_invite(
        UsersAcceptPlatformInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformInviteAcceptResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformInviteAcceptResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/invite/{invitationId}/platform");
            builder = builder.with_path_param("invitationId", req.invitation_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformInviteAcceptResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my — Updates the current user's profile
    ///
    /// Updates the current user's profile. A single request can update one or more fields.
    ///
    /// Supported fields: `country`, `displayName`, `languageTag`, `dateOfBirth`, `avatarUrl`, `userName`.
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - dateOfBirth: YYYY-MM-DD, e.g. 2019-04-29.
    ///
    /// **Email address update response logic:**
    /// - If the current email has been confirmed, `newEmailAddress` contains the new email address.
    /// - If the current email is not verified, `emailAddress` and `oldEmailAddress` contain the new email address.
    /// - If the email was verified and later updated, `emailAddress` and `oldEmailAddress` contain the previously verified email; `newEmailAddress` contains the newest email address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v4/public/namespaces/{namespace}/users/me
    [[nodiscard]] auto update_my(
        UsersUpdateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my_email — Updates the current user's email address
    ///
    /// Updates the current user's email address. Requires a verification code obtained from the code request operation with the `UpdateEmailAddress` context.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v4/public/namespaces/{namespace}/users/me/email
    [[nodiscard]] auto update_my_email(
        UsersUpdateMyEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/email");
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

    /// upgrade_and_validate — Upgrades a headless account and verifies the email address
    ///
    /// Upgrades a headless account by linking it with an email address, username, and password, and verifies the email address in a single call.
    ///
    /// To get a verification code, use the send verification code operation.
    ///
    /// Optionally updates user data immediately after the upgrade. Supported fields:
    /// - `displayName`
    /// - `dateOfBirth`: format YYYY-MM-DD, e.g. 2019-04-29
    /// - `country`: format ISO3166-1 alpha-2 two letter, e.g. US
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/headless/code/verify
    [[nodiscard]] auto upgrade_and_validate(
        UsersUpgradeAndValidateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/headless/code/verify");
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
                return nlohmann::json::parse(resp.body).get<models::AccountUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// start_upgrade_my — Upgrades a headless account to a full account
    ///
    /// Upgrade headless account to full account without verifying email address. Client does not need to provide verification code which sent to email address.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/public/namespaces/{namespace}/users/me/headless/verify
    [[nodiscard]] auto start_upgrade_my(
        UsersStartUpgradeMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/headless/verify");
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
                return nlohmann::json::parse(resp.body).get<models::AccountUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_trusted_device — Removes the trusted device for the current user
    ///
    /// (For testing only) Removes the trusted device for the current user. Requires device_token in the cookie.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// DELETE /iam/v4/public/namespaces/{namespace}/users/me/mfa/device
    [[nodiscard]] auto revoke_trusted_device(
        UsersRevokeTrustedDeviceRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/me/mfa/device");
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

    /// get — Retrieves public information for a user
    ///
    /// Returns only the user's public profile information.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v4/public/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto get(
        UsersGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserPublicInfoResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserPublicInfoResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/public/namespaces/{namespace}/users/{userId}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserPublicInfoResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// invite_admin — Invites a game studio admin user to a new namespace
    ///
    /// Invites a game studio admin user to a new namespace in multi-tenant mode. Returns an error when multi-tenant mode is not enabled.
    ///
    /// - **`emailAddress`**: email address of the user receiving the invitation
    /// - **`namespace`**: new namespace to create for the user
    /// - **`namespaceDisplayName`**: display name of the new namespace
    /// - **`additionalData`** (optional): UTM parameter data
    ///
    /// Invited users are also assigned the User role by default.
    ///
    /// POST /iam/v4/public/users/invite
    [[nodiscard]] auto invite_admin(
        UsersInviteAdminRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/users/invite");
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
                return nlohmann::json::parse(resp.body).get<models::ModelInviteUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_platform_invite — Creates a game studio invitation from a platform account
    ///
    /// Creates the invitation for a new game studio namespace from a verified platform account. It is the platform version of [PublicInviteUserV4]: the email address comes from the linking token and no invitation email is sent. Only works in multi-tenant mode for the Admin Portal client, and when admin platform sign up is enabled. The call does not consume the linking token.
    ///
    /// - **`linkingToken`**: linking token returned by the platform login when the platform account is not linked
    /// - **`namespace`**: new namespace to create for the user
    /// - **`namespaceDisplayName`**: display name of the new namespace
    /// - **`displayName`** (optional): display name of the user, the name of the platform account is used when empty
    /// - **`additionalData`** (optional): extra data as a JSON object string, such as UTM parameters
    ///
    /// The display name must pass the input validation rules, and be unique when unique display name is enabled. When it does not, the error carries the checked name in **`messageVariables.displayName`**, so the caller can ask for another one.
    ///
    /// Calling again with the same namespace and the same platform account returns the existing invitation. A platform account keeps one pending invitation: calling with another namespace replaces the earlier invitation and frees its namespace. The invitation can only be accepted with the platform account that created it.
    ///
    /// POST /iam/v4/public/users/invite/platform
    [[nodiscard]] auto create_platform_invite(
        UsersCreatePlatformInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformInviteUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformInviteUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/users/invite/platform");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformInviteUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// check_platform_invite — Checks the account state of a platform account before studio sign up
    ///
    /// Checks what the Admin Portal login website should do with a platform account that is not linked to any account. Only works in multi-tenant mode for the Admin Portal client, and when admin platform sign up is enabled. The call has no side effect and does not consume the linking token.
    ///
    /// - **`linkingToken`**: linking token returned by the platform login when the platform account is not linked
    ///
    /// Result **`status`**:
    /// - **`new`**: no account uses the email address, the user can sign up a new studio
    /// - **`link`**: an admin account uses the email address, the user can link the platform account to it by logging in with the password
    /// - **`taken`**: a non-admin account (for example a player) uses the email address, so sign up is not possible. The email address is not returned.
    ///
    /// POST /iam/v4/public/users/invite/platform/check
    [[nodiscard]] auto check_platform_invite(
        UsersCheckPlatformInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelPlatformInviteCheckResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelPlatformInviteCheckResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/users/invite/platform/check");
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
                return nlohmann::json::parse(resp.body).get<models::ModelPlatformInviteCheckResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upgrade_and_validate_forward — Upgrades a headless account and verifies the email address with redirect
    ///
    /// Forward version of the headless account upgrade. Upgrades a headless account by linking it with an email address, username, and password, and verifies the email address in a single call.
    ///
    /// To get a verification code, use the send verification code operation.
    ///
    /// Optionally updates user data immediately after the upgrade when profile fields are included.
    ///
    /// POST /iam/v4/public/users/me/headless/code/verify/forward
    [[nodiscard]] auto upgrade_and_validate_forward(
        UsersUpgradeAndValidateForwardRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/public/users/me/headless/code/verify/forward");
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

namespace admin {

// UsersListAdminsRequest — Lists admin users in a namespace
// GET /iam/v3/admin/namespaces/{namespace}/admins
struct UsersListAdminsRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<std::string> end_date;
    std::optional<int64_t> limit;
    std::optional<std::string> query;
    std::optional<std::string> role_id;
    std::optional<std::string> start_date;
};

// UsersListByPlatformIdRequest — Lists user IDs by platform user ID
// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users
struct UsersListByPlatformIdRequest {
    // Required fields
    std::string platform_id;
    models::ModelPlatformUserIDRequestV1 body;

    explicit UsersListByPlatformIdRequest(std::string const& platform_id, models::ModelPlatformUserIDRequestV1 const& body)
        : platform_id(platform_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> raw_pid;
    std::optional<bool> raw_puid;
};

// UsersGetByPlatformUserIdRequest — Retrieves a user by platform user ID
// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}
struct UsersGetByPlatformUserIdRequest {
    // Required fields
    std::string platform_id;
    std::string platform_user_id;

    explicit UsersGetByPlatformUserIdRequest(std::string const& platform_id, std::string const& platform_user_id)
        : platform_id(platform_id), platform_user_id(platform_user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> pid_type;
};

// UsersGetByEmailRequest — Retrieves a user by email address
// GET /iam/v3/admin/namespaces/{namespace}/users
struct UsersGetByEmailRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> email_address;
};

// UsersBulkUpdateRequest — Updates users in bulk
// PUT /iam/v3/admin/namespaces/{namespace}/users
struct UsersBulkUpdateRequest {
    // Required fields
    models::ModelUsersUpdateRequest body;

    explicit UsersBulkUpdateRequest(models::ModelUsersUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkGetBansRequest — Retrieves bans for a list of users
// POST /iam/v3/admin/namespaces/{namespace}/users/bans
struct UsersBulkGetBansRequest {
    // Required fields
    models::ModelGetBulkUserBansRequest body;

    explicit UsersBulkGetBansRequest(models::ModelGetBulkUserBansRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> ban_type;
};

// UsersBulkGetRequest — Retrieves users by user ID
// POST /iam/v3/admin/namespaces/{namespace}/users/bulk
struct UsersBulkGetRequest {
    // Required fields
    models::ModelAdminBulkUserRequest body;

    explicit UsersBulkGetRequest(models::ModelAdminBulkUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkGetPlatformsRequest — Retrieves platform information for a list of users
// POST /iam/v3/admin/namespaces/{namespace}/users/bulk/platforms
struct UsersBulkGetPlatformsRequest {
    // Required fields
    models::ModelUserIDsRequest body;

    explicit UsersBulkGetPlatformsRequest(models::ModelUserIDsRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListByCursorRequest — Retrieves users using cursor-based pagination
// POST /iam/v3/admin/namespaces/{namespace}/users/cursor
struct UsersListByCursorRequest {
    // Required fields
    models::ModelCursorGetUserRequest body;

    explicit UsersListByCursorRequest(models::ModelCursorGetUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersInviteV3Request — Invites a user to the namespace
// POST /iam/v3/admin/namespaces/{namespace}/users/invite
struct UsersInviteV3Request {
    // Required fields
    models::ModelInviteUserRequestV3 body;

    explicit UsersInviteV3Request(models::ModelInviteUserRequestV3 const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSearchPlatformLinkingHistoryRequest — Searches link history for a platform user ID
// GET /iam/v3/admin/namespaces/{namespace}/users/linkhistories
struct UsersSearchPlatformLinkingHistoryRequest {
    // Required fields
    std::string platform_id;

    explicit UsersSearchPlatformLinkingHistoryRequest(std::string const& platform_id)
        : platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> platform_user_id;
};

// UsersListUsersWithAccelbyteAccountRequest — Lists users with Justice platform accounts
// GET /iam/v3/admin/namespaces/{namespace}/users/platforms/justice
struct UsersListUsersWithAccelbyteAccountRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UsersSearchRequest — Searches users in the namespace
// GET /iam/v3/admin/namespaces/{namespace}/users/search
struct UsersSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> by;
    std::optional<std::string> end_date;
    std::optional<bool> include_total;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> platform_by;
    std::optional<std::string> platform_id;
    std::optional<std::string> query;
    std::optional<std::string> role_ids;
    std::optional<std::string> selected_fields;
    std::optional<bool> skip_login_queue;
    std::optional<std::string> start_date;
    std::optional<std::string> tag_ids;
    std::optional<bool> test_account;
};

// UsersBulkGetByEmailRequest — Retrieves users by email address in bulk
// POST /iam/v3/admin/namespaces/{namespace}/users/search/bulk
struct UsersBulkGetByEmailRequest {
    // Required fields
    models::ModelListEmailAddressRequest body;

    explicit UsersBulkGetByEmailRequest(models::ModelListEmailAddressRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetRequest — Retrieves a user by user ID
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}
struct UsersGetRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateV3Request — Updates a user
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}
struct UsersUpdateV3Request {
    // Required fields
    std::string user_id;
    models::ModelUserUpdateRequest body;

    explicit UsersUpdateV3Request(std::string const& user_id, models::ModelUserUpdateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListBansRequest — Retrieves ban records for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans
struct UsersListBansRequest {
    // Required fields
    std::string user_id;

    explicit UsersListBansRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> active_only;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
};

// UsersBanRequest — Bans a user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans
struct UsersBanRequest {
    // Required fields
    std::string user_id;
    models::ModelBanCreateRequest body;

    explicit UsersBanRequest(std::string const& user_id, models::ModelBanCreateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetBanSummaryRequest — Retrieves a summary of ban records for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/summary
struct UsersGetBanSummaryRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetBanSummaryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateBanRequest — Enables or disables a ban for a user
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/{banId}
struct UsersUpdateBanRequest {
    // Required fields
    std::string ban_id;
    std::string user_id;
    models::ModelBanUpdateRequest body;

    explicit UsersUpdateBanRequest(std::string const& ban_id, std::string const& user_id, models::ModelBanUpdateRequest const& body)
        : ban_id(ban_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSendVerificationCodeRequest — Sends a verification code to a user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/code/request
struct UsersSendVerificationCodeRequest {
    // Required fields
    std::string user_id;
    models::ModelSendVerificationCodeRequest body;

    explicit UsersSendVerificationCodeRequest(std::string const& user_id, models::ModelSendVerificationCodeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersValidateCodeRequest — Verifies or consumes a verification code for a user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/code/verify
struct UsersValidateCodeRequest {
    // Required fields
    std::string user_id;
    models::ModelUserVerificationRequestV1 body;

    explicit UsersValidateCodeRequest(std::string const& user_id, models::ModelUserVerificationRequestV1 const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListVerificationCodesRequest — Retrieves active verification codes for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/codes
struct UsersListVerificationCodesRequest {
    // Required fields
    std::string user_id;

    explicit UsersListVerificationCodesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetDeletionStatusRequest — Retrieves deletion status for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status
struct UsersGetDeletionStatusRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetDeletionStatusRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateDeletionStatusRequest — Updates deletion status for a user
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status
struct UsersUpdateDeletionStatusRequest {
    // Required fields
    std::string user_id;
    models::ModelUpdateUserDeletionStatusRequest body;

    explicit UsersUpdateDeletionStatusRequest(std::string const& user_id, models::ModelUpdateUserDeletionStatusRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListDistinctActivePlatformAccountsRequest — Retrieves distinct platform accounts linked to a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/distinctPlatforms
struct UsersListDistinctActivePlatformAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListDistinctActivePlatformAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpgradeAndValidateRequest — Verifies or consumes a verification code
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/headless/code/verify
struct UsersUpgradeAndValidateRequest {
    // Required fields
    std::string user_id;
    models::ModelUpgradeHeadlessAccountWithVerificationCodeRequest body;

    explicit UsersUpgradeAndValidateRequest(std::string const& user_id, models::ModelUpgradeHeadlessAccountWithVerificationCodeRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersDeleteRequest — Deletes a user's information
// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/information
struct UsersDeleteRequest {
    // Required fields
    std::string user_id;

    explicit UsersDeleteRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetLoginHistoryRequest — Retrieves login history for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/logins/histories
struct UsersGetLoginHistoryRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetLoginHistoryRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<double> after;
    std::optional<double> before;
    std::optional<int64_t> limit;
};

// UsersUpdatePasswordRequest — Updates a user's password
// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/password
struct UsersUpdatePasswordRequest {
    // Required fields
    std::string user_id;
    models::ModelUserPasswordUpdateV3Request body;

    explicit UsersUpdatePasswordRequest(std::string const& user_id, models::ModelUserPasswordUpdateV3Request const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSetPermissionsRequest — Replaces a user's permissions
// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
struct UsersSetPermissionsRequest {
    // Required fields
    std::string user_id;
    models::AccountcommonPermissionsV1 body;

    explicit UsersSetPermissionsRequest(std::string const& user_id, models::AccountcommonPermissionsV1 const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersAddPermissionRequest — Adds permissions to the user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
struct UsersAddPermissionRequest {
    // Required fields
    std::string user_id;
    models::AccountcommonPermissionsV1 body;

    explicit UsersAddPermissionRequest(std::string const& user_id, models::AccountcommonPermissionsV1 const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkRemovePermissionsRequest — Deletes user permissions
// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
struct UsersBulkRemovePermissionsRequest {
    // Required fields
    std::string user_id;
    std::vector<models::ModelPermissionDeleteRequest> body;

    explicit UsersBulkRemovePermissionsRequest(std::string const& user_id, std::vector<models::ModelPermissionDeleteRequest> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersRemovePermissionRequest — Deletes a permission from a user
// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions/{resource}/{action}
struct UsersRemovePermissionRequest {
    // Required fields
    int64_t action;
    std::string resource;
    std::string user_id;

    explicit UsersRemovePermissionRequest(int64_t const& action, std::string const& resource, std::string const& user_id)
        : action(action), resource(resource), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListPlatformAccountsRequest — Lists platform accounts linked to a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms
struct UsersListPlatformAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListPlatformAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> after;
    std::optional<std::string> before;
    std::optional<int64_t> limit;
    std::optional<std::string> platform_id;
    std::optional<std::string> target_namespace;
};

// UsersListDistinctPlatformAccountsRequest — Lists distinct third-party platforms linked to a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/distinct
struct UsersListDistinctPlatformAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListDistinctPlatformAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> status;
};

// UsersListAccelbyteAccountsRequest — Lists Justice platform accounts for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice
struct UsersListAccelbyteAccountsRequest {
    // Required fields
    std::string user_id;

    explicit UsersListAccelbyteAccountsRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMappingRequest — Retrieves the namespace user ID mapping for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}
struct UsersGetMappingRequest {
    // Required fields
    std::string target_namespace;
    std::string user_id;

    explicit UsersGetMappingRequest(std::string const& target_namespace, std::string const& user_id)
        : target_namespace(target_namespace), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> create_if_not_found;
};

// UsersCreateFromPublisherRequest — Creates a Justice user from a publisher user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}
struct UsersCreateFromPublisherRequest {
    // Required fields
    std::string target_namespace;
    std::string user_id;

    explicit UsersCreateFromPublisherRequest(std::string const& target_namespace, std::string const& user_id)
        : target_namespace(target_namespace), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersLinkPlatformAccountForcedRequest — Links a platform account to a user
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link
struct UsersLinkPlatformAccountForcedRequest {
    // Required fields
    std::string user_id;
    models::ModelLinkPlatformAccountRequest body;

    explicit UsersLinkPlatformAccountForcedRequest(std::string const& user_id, models::ModelLinkPlatformAccountRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> skip_conflict;
};

// UsersGetPlatformLinkingHistoryRequest — Lists platform link history for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link/histories
struct UsersGetPlatformLinkingHistoryRequest {
    // Required fields
    std::string user_id;
    std::string platform_id;

    explicit UsersGetPlatformLinkingHistoryRequest(std::string const& user_id, std::string const& platform_id)
        : user_id(user_id), platform_id(platform_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUnlinkPlatformAllRequest — Unlinks a user's account from a platform across all namespaces
// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/all
struct UsersUnlinkPlatformAllRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;

    explicit UsersUnlinkPlatformAllRequest(std::string const& platform_id, std::string const& user_id)
        : platform_id(platform_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersLinkPlatformAccountRequest — Links a user's account to a platform
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link
struct UsersLinkPlatformAccountRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;
    std::string ticket;

    explicit UsersLinkPlatformAccountRequest(std::string const& platform_id, std::string const& user_id, std::string const& ticket)
        : platform_id(platform_id), user_id(user_id), ticket(ticket) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
};

// UsersDeletePlatformLinkingRestrictionRequest — Removes a user's platform linking restriction
// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link/restrictions
struct UsersDeletePlatformLinkingRestrictionRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;

    explicit UsersDeletePlatformLinkingRestrictionRequest(std::string const& platform_id, std::string const& user_id)
        : platform_id(platform_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetPlatformLinkStatusRequest — Checks the link status of a third-party platform token
// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/linkStatus
struct UsersGetPlatformLinkStatusRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;
    std::string platform_token;

    explicit UsersGetPlatformLinkStatusRequest(std::string const& platform_id, std::string const& user_id, std::string const& platform_token)
        : platform_id(platform_id), user_id(user_id), platform_token(platform_token) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> app_id;
};

// UsersGetPlatformAccountMetadataRequest — Retrieves platform account metadata for a user
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/metadata
struct UsersGetPlatformAccountMetadataRequest {
    // Required fields
    std::string platform_id;
    std::string user_id;

    explicit UsersGetPlatformAccountMetadataRequest(std::string const& platform_id, std::string const& user_id)
        : platform_id(platform_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> cross_namespace;
};

// UsersSetRolesV3Request — Replaces the roles assigned to a user
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/roles
struct UsersSetRolesV3Request {
    // Required fields
    std::string user_id;
    std::vector<models::ModelNamespaceRoleRequest> body;

    explicit UsersSetRolesV3Request(std::string const& user_id, std::vector<models::ModelNamespaceRoleRequest> const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetStateRequest — Retrieves the state of a user account
// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/state
struct UsersGetStateRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetStateRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateStatusRequest — Enables or disables a user account
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/status
struct UsersUpdateStatusRequest {
    // Required fields
    std::string user_id;
    models::ModelUpdateUserStatusRequest body;

    explicit UsersUpdateStatusRequest(std::string const& user_id, models::ModelUpdateUserStatusRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateTrustedIdentityRequest — Updates a user's identity without email notification
// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/trustly/identity
struct UsersUpdateTrustedIdentityRequest {
    // Required fields
    std::string user_id;
    models::ModelUserIdentityUpdateRequest body;

    explicit UsersUpdateTrustedIdentityRequest(std::string const& user_id, models::ModelUserIdentityUpdateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersForceVerifyRequest — Verifies a user account
// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/verify
struct UsersForceVerifyRequest {
    // Required fields
    std::string user_id;

    explicit UsersForceVerifyRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMyRequest — Retrieves the current user account
// GET /iam/v3/admin/users/me
struct UsersGetMyRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListInvitationHistoriesRequest — Lists invitation histories for studio namespaces
// GET /iam/v4/admin/invitationHistories
struct UsersListInvitationHistoriesRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UsersGetInvitationHistoryRequest — Retrieves invitation history for a specific namespace
// GET /iam/v4/admin/namespaces/{namespace}/invitationHistories
struct UsersGetInvitationHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetUserInvitationHistoryRequest — Retrieves user invitation history for a specific namespace
// GET /iam/v4/admin/namespaces/{namespace}/invitationHistories/users
struct UsersGetUserInvitationHistoryRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// UsersCreateTestRequest — Creates test users without sending verification emails
// POST /iam/v4/admin/namespaces/{namespace}/test_users
struct UsersCreateTestRequest {
    // Required fields
    models::AccountCreateTestUsersRequest body;

    explicit UsersCreateTestRequest(models::AccountCreateTestUsersRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersCreateRequest — Creates a new user account
// POST /iam/v4/admin/namespaces/{namespace}/users
struct UsersCreateRequest {
    // Required fields
    models::AccountCreateUserRequest body;

    explicit UsersCreateRequest(models::AccountCreateUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkUpdateAccountTypeRequest — Updates user account types in bulk.
// PATCH /iam/v4/admin/namespaces/{namespace}/users/bulk/accountType
struct UsersBulkUpdateAccountTypeRequest {
    // Required fields
    models::ModelBulkAccountTypeUpdateRequest body;

    explicit UsersBulkUpdateAccountTypeRequest(models::ModelBulkAccountTypeUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersBulkCheckValidRequest — Checks whether user IDs are valid
// POST /iam/v4/admin/namespaces/{namespace}/users/bulk/validate
struct UsersBulkCheckValidRequest {
    // Required fields
    models::ModelCheckValidUserIDRequest body;

    explicit UsersBulkCheckValidRequest(models::ModelCheckValidUserIDRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateRequest — Updates a user's profile
// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}
struct UsersUpdateRequest {
    // Required fields
    std::string user_id;
    models::ModelUserUpdateRequest body;

    explicit UsersUpdateRequest(std::string const& user_id, models::ModelUserUpdateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateEmailRequest — Updates a user's email address
// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}/email
struct UsersUpdateEmailRequest {
    // Required fields
    std::string user_id;
    models::ModelEmailUpdateRequest body;

    explicit UsersUpdateEmailRequest(std::string const& user_id, models::ModelEmailUpdateRequest const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersGetMfaStatusRequest — Retrieves a user's 2FA status
// GET /iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/status
struct UsersGetMfaStatusRequest {
    // Required fields
    std::string user_id;

    explicit UsersGetMfaStatusRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersListRolesRequest — Lists roles assigned to a user
// GET /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
struct UsersListRolesRequest {
    // Required fields
    std::string user_id;

    explicit UsersListRolesRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersSetRolesRequest — Replaces all roles assigned to a user
// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
struct UsersSetRolesRequest {
    // Required fields
    std::string user_id;
    models::ModelAddUserRoleV4Request body;

    explicit UsersSetRolesRequest(std::string const& user_id, models::ModelAddUserRoleV4Request const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersAssignRoleRequest — Adds roles to a user's current role assignments.
// POST /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
struct UsersAssignRoleRequest {
    // Required fields
    std::string user_id;
    models::ModelAddUserRoleV4Request body;

    explicit UsersAssignRoleRequest(std::string const& user_id, models::ModelAddUserRoleV4Request const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersRevokeRoleRequest — Removes roles from a user
// DELETE /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
struct UsersRevokeRoleRequest {
    // Required fields
    std::string user_id;
    models::ModelRemoveUserRoleV4Request body;

    explicit UsersRevokeRoleRequest(std::string const& user_id, models::ModelRemoveUserRoleV4Request const& body)
        : user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersInviteRequest — Invites a user and assigns a role
// POST /iam/v4/admin/users/invite
struct UsersInviteRequest {
    // Required fields
    models::ModelInviteUserRequest body;

    explicit UsersInviteRequest(models::ModelInviteUserRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersUpdateMyRequest — Updates the current admin user's profile
// PATCH /iam/v4/admin/users/me
struct UsersUpdateMyRequest {
    // Required fields
    models::ModelUserUpdateRequest body;

    explicit UsersUpdateMyRequest(models::ModelUserUpdateRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// UsersResource handles admin-scoped users operations.
class UsersResource {
public:
    explicit UsersResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    UsersResource(UsersResource const&) = delete;
    UsersResource(UsersResource&&) = default;
    auto operator=(UsersResource const&) -> UsersResource& = delete;
    auto operator=(UsersResource&&) -> UsersResource& = default;
    ~UsersResource() = default;

    /// list_admins — Lists admin users in a namespace
    ///
    /// Lists all users with admin role (role with `admin_role` set to true).
    ///
    /// Behavior:
    /// - When query is set, searches users whose email address or display name matches the query.
    /// - When `roleId` is set, searches users with the specified role.
    /// - When `startDate` and `endDate` are set, searches users created within that date range.
    /// - When `startDate` is set, searches users created from that date onward.
    /// - When `endDate` is set, searches users created up to that date.
    ///
    /// In multi-tenant mode:
    /// - A super admin searching in the super admin namespace returns all admin users.
    /// - A super admin searching in a game studio namespace returns all admin users under that namespace.
    /// - A studio admin searching in their studio namespace returns all admin users in that namespace.
    ///
    /// Returns all admins from all namespaces for callers in the publisher namespace. Otherwise, returns all admins from the path namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `endDate`: End Date, format YYYY-MM-DD
    /// - `limit`: Number of results to return
    /// - `query`: Query, can be either display name or email address
    /// - `roleId`: IAM role ID
    /// - `startDate`: Start Date, format YYYY-MM-DD
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/admins
    [[nodiscard]] auto list_admins(
        UsersListAdminsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUsersResponseWithPagination, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUsersResponseWithPagination, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/admins");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.query.has_value())
                builder = builder.with_query_param("query", req.query.value());
            if (req.role_id.has_value())
                builder = builder.with_query_param("roleId", req.role_id.value());
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetUsersResponseWithPagination>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_platform_id — Lists user IDs by platform user ID
    ///
    /// Lists AccelByte user IDs matching the given platform user IDs in the namespace.
    ///
    /// Supported platforms:
    /// - steam
    /// - steamopenid
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - live
    /// - xblweb
    /// - oculus
    /// - oculusweb
    /// - facebook
    /// - google
    /// - googleplaygames
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - justice
    /// - epicgames
    /// - nintendo
    /// - awscognito
    /// - netflix
    /// - snapchat
    /// - oidc platform id
    ///
    /// Note:
    /// **nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `rawPID`: Whether to return raw platform user IDs. When false, the service encrypts some platform user IDs. Deprecated; use `rawPUID` instead.
    /// - `rawPUID`: Whether to return raw platform user IDs. When false, the service encrypts some platform user IDs.
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users
    [[nodiscard]] auto list_by_platform_id(
        UsersListByPlatformIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonUserPlatforms, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonUserPlatforms, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_bearer_token();
            if (req.raw_pid.has_value())
                builder = builder.with_query_param("rawPID", req.raw_pid.value() ? "true" : "false");
            if (req.raw_puid.has_value())
                builder = builder.with_query_param("rawPUID", req.raw_puid.value() ? "true" : "false");
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonUserPlatforms>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_platform_user_id — Retrieves a user by platform user ID
    ///
    /// Retrieves user information by platform ID and platform user ID. Several platforms are grouped under account groups; specify either the platform ID or platform group as the `platformId`.
    ///
    /// Example: for the steam network platform, use steamnetwork, steam, or steamopenid as the `platformId`.
    ///
    /// **Supported platforms:**
    /// - Steam group (steamnetwork): steam, steamopenid
    /// - PSN group (psn): ps4web, ps4, ps5
    /// - XBOX group (xbox): live, xblweb
    /// - Oculus group (oculusgroup): oculus, oculusweb
    /// - Google group (google): google, googleplaygames
    /// - epicgames, facebook, twitch, discord, android, ios, apple, device, nintendo, awscognito, amazon, netflix, snapchat, oidc platform id
    ///
    /// Notes:
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    /// - **Oculus**: to query by app user ID, set the `pidType` parameter to OCULUS_APP_USER_ID (game namespace only).
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `platformUserId`: User identifier on the third-party platform
    /// - `pidType`: Platform User ID Type
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}
    [[nodiscard]] auto get_by_platform_user_id(
        UsersGetByPlatformUserIdRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/platforms/{platformId}/users/{platformUserId}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("platformUserId", req.platform_user_id);
            builder = builder.with_bearer_token();
            if (req.pid_type.has_value())
                builder = builder.with_query_param("pidType", req.pid_type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_email — Retrieves a user by email address
    ///
    /// Retrieves the user who owns the given email address.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `emailAddress`: Email Address, should follow OWASP email format
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users
    [[nodiscard]] auto get_by_email(
        UsersGetByEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.email_address.has_value())
                builder = builder.with_query_param("emailAddress", req.email_address.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update — Updates users in bulk
    ///
    /// Updates users in bulk based on the provided data.
    ///
    /// Supported fields:
    /// - skipLoginQueue
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/users
    [[nodiscard]] auto bulk_update(
        UsersBulkUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users");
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

    /// bulk_get_bans — Retrieves bans for a list of users
    ///
    /// Returns ban records for the specified user IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `activeOnly`: Filter ban based on the ban status. If you set this, only active ban returned
    /// - `banType`: Ban type to filter results by.
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/bans
    [[nodiscard]] auto bulk_get_bans(
        UsersBulkGetBansRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/bans");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.ban_type.has_value())
                builder = builder.with_query_param("banType", req.ban_type.value());
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserBanV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves users by user ID
    ///
    /// Retrieves user information for the given list of user IDs within the namespace.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/bulk
    [[nodiscard]] auto bulk_get(
        UsersBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserInformationResult, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserInformationResult, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListUserInformationResult>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_platforms — Retrieves platform information for a list of users
    ///
    /// Retrieves platform information for users by user ID.
    ///
    /// Notes:
    /// - The limit is 100 users per request.
    /// - For game namespaces, searches by game user ID; otherwise searches by publisher namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/bulk/platforms
    [[nodiscard]] auto bulk_get_platforms(
        UsersBulkGetPlatformsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListBulkUserPlatformsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListBulkUserPlatformsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/bulk/platforms");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListBulkUserPlatformsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_by_cursor — Retrieves users using cursor-based pagination
    ///
    /// 1. **Cursor-Based Retrieval**
    /// 	Fetches user records ordered by `created_at` ASC, `user_id` ASC for stable pagination.
    /// 	Pagination uses a cursor consisting of `created_at` and `user_id`.
    /// 2. **Field Selection**
    /// 	By default, only the user ID is returned.
    /// 	To include additional fields, specify them under the fields parameter.
    /// 	***Supported fields***: ['created_at', 'email_address']
    /// 	***Note***: The service silently ignores unsupported fields.
    /// 3. **Cursor Mechanics**
    /// 	The cursor consists of `created_at` and `user_id` from the last retrieved record.
    /// 	The next page fetches records strictly after the provided cursor.
    /// 	Records sharing the same `created_at` value as the cursor are excluded to prevent duplication.
    /// 4. **Usage**
    /// 	For the first request, omit the cursor.
    /// 	When the data array is empty, all available records have been retrieved.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/cursor
    [[nodiscard]] auto list_by_cursor(
        UsersListByCursorRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCursorGetUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCursorGetUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/cursor");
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
                return nlohmann::json::parse(resp.body).get<models::ModelCursorGetUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// invite_v3 — Invites a user to the namespace
    ///
    /// Invites an admin or non-admin user to the namespace and optionally assigns a role. The role must apply to the specified namespace. An admin user can only assign roles to namespaces where they have the required permission. When no role is specified, the service assigns only the User role. The invited user also receives the User role by default.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:INVITE [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/invite
    [[nodiscard]] [[deprecated("Deprecated: use invite() instead. This is API v3, an older version kept for compatibility.")]] auto invite_v3(
        UsersInviteV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/invite");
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
                return nlohmann::json::parse(resp.body).get<models::ModelInviteUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search_platform_linking_history — Searches link history for a platform user ID
    ///
    /// If limit is not defined, The default limit is 100
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platformUserId`: User identifier on the third-party platform
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/linkhistories
    [[nodiscard]] auto search_platform_linking_history(
        UsersSearchPlatformLinkingHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLinkingHistoryResponseWithPagination, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLinkingHistoryResponseWithPagination, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/linkhistories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("platformId", req.platform_id);
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform_user_id.has_value())
                builder = builder.with_query_param("platformUserId", req.platform_user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelLinkingHistoryResponseWithPagination>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_users_with_accelbyte_account — Lists users with Justice platform accounts
    ///
    /// **Requires publisher namespace.**
    ///
    /// Returns a list of user IDs and namespaces with their Justice platform accounts. If a user does not have a Justice platform account, the linkedPlatforms field is an empty array.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/platforms/justice
    [[nodiscard]] auto list_users_with_accelbyte_account(
        UsersListUsersWithAccelbyteAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonListUsersWithPlatformAccountsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonListUsersWithPlatformAccountsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/platforms/justice");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonListUsersWithPlatformAccountsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search — Searches users in the namespace
    ///
    /// Searches users in the namespace based on the provided filters.
    ///
    /// - By default, searches all users in the specified namespace.
    /// - When query is set, searches users whose email address, display name, username, or third-party account partially matches.
    /// - The query must be 3-30 characters (or 3-40 for email addresses containing '@'); otherwise, the operation returns no results.
    /// - When startDate and endDate are set, searches users created within that range.
    /// - When platformId is set and by is 'thirdparty', searches users by the linked platform.
    /// - When platformBy is set and by is 'thirdparty', searches by platformUserId or platformDisplayName.
    /// - Default limit is 100.
    ///
    /// Field selection:
    /// - By default, returns: displayName, authType, createdAt, uniqueDisplayName, deletionStatus, enabled, emailAddress, skipLoginQueue, testAccount.
    /// - To include additional fields, specify them in the selectedFields parameter.
    /// - Supported extra fields: country, emailVerified, avatarUrl, enabled.
    ///
    /// In multi-tenant mode, results depend on the admin role and the target namespace type.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `by`: Search by given attribute, possible values are emailAddress, displayName, uniqueDisplayName, username and thirdPartyPlatform
    /// - `endDate`: End Date, format YYYY-MM-DD
    /// - `includeTotal`: A flag whether this request should include total count, default false
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `platformBy`: Search platformBy given attribute, possible values are platformDisplayName
    /// - `platformId`: Third-party platform identifier
    /// - `query`: Query, can be either email address or display name
    /// - `roleIds`: Comma separated role ids
    /// - `selectedFields`: Comma separated selected fields.
    /// - `skipLoginQueue`: Whether to filter users exempted from the login queue. When not set, results include both exempted and non-exempted users.
    /// - `startDate`: Start Date, format YYYY-MM-DD
    /// - `tagIds`: Comma separated tag ids less than 4
    /// - `testAccount`: A flag to filter test account. if testAccount parameter is not defined, search result will include both real and test accounts
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/search
    [[nodiscard]] auto search(
        UsersSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelSearchUsersResponseWithPagination, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelSearchUsersResponseWithPagination, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/search");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.by.has_value())
                builder = builder.with_query_param("by", req.by.value());
            if (req.end_date.has_value())
                builder = builder.with_query_param("endDate", req.end_date.value());
            if (req.include_total.has_value())
                builder = builder.with_query_param("includeTotal", req.include_total.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.platform_by.has_value())
                builder = builder.with_query_param("platformBy", req.platform_by.value());
            if (req.platform_id.has_value())
                builder = builder.with_query_param("platformId", req.platform_id.value());
            if (req.query.has_value())
                builder = builder.with_query_param("query", req.query.value());
            if (req.role_ids.has_value())
                builder = builder.with_query_param("roleIds", req.role_ids.value());
            if (req.selected_fields.has_value())
                builder = builder.with_query_param("selectedFields", req.selected_fields.value());
            if (req.skip_login_queue.has_value())
                builder = builder.with_query_param("skipLoginQueue", req.skip_login_queue.value() ? "true" : "false");
            if (req.start_date.has_value())
                builder = builder.with_query_param("startDate", req.start_date.value());
            if (req.tag_ids.has_value())
                builder = builder.with_query_param("tagIds", req.tag_ids.value());
            if (req.test_account.has_value())
                builder = builder.with_query_param("testAccount", req.test_account.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelSearchUsersResponseWithPagination>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_email — Retrieves users by email address in bulk
    ///
    /// Searches for users matching the provided list of email addresses.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/search/bulk
    [[nodiscard]] auto bulk_get_by_email(
        UsersBulkGetByEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/search/bulk");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a user by user ID
    ///
    /// Admin Get User By User Id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto get(
        UsersGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_v3 — Updates a user
    ///
    /// Updates the specified user with the provided data. A single request can update one or more fields.
    ///
    /// Supported fields: country, displayName, languageTag, dateOfBirth, avatarUrl, userName, tags.
    ///
    /// - Country: ISO 3166-1 alpha-2 format.
    /// - Date of birth: YYYY-MM-DD format.
    /// - Tags: array of strings, up to 5, no duplicates. Send an empty array to clear all tags.
    ///
    /// **Email address update behavior:**
    /// - When the current email is verified, the service sets NewEmailAddress to the new email.
    /// - When the current email is not verified, the service sets LoginId, OldEmailAddress, and EmailAddress to the new email.
    /// - When the email was previously verified then updated, LoginId, OldEmailAddress, and EmailAddress hold the verified email and NewEmailAddress holds the new email.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}
    [[nodiscard]] [[deprecated("Deprecated: use update() instead. This is API v3, an older version kept for compatibility.")]] auto update_v3(
        UsersUpdateV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_bans — Retrieves ban records for a user
    ///
    /// Returns ban records. Omit the cursor to start from the first page.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `activeOnly`: Filter ban based on the ban status. If you set this, only active ban returned
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans
    [[nodiscard]] auto list_bans(
        UsersListBansRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserBanV3Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/bans");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.active_only.has_value())
                builder = builder.with_query_param("activeOnly", req.active_only.value() ? "true" : "false");
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserBanV3Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// ban — Bans a user
    ///
    /// Bans a user with a specific ban type. Retrieve available ban types and reasons from the ban types operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN:USER:{userId} [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans
    [[nodiscard]] auto ban(
        UsersBanRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserBanResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserBanResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/bans");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserBanResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_ban_summary — Retrieves a summary of ban records for a user
    ///
    /// Retrieves a summary of ban records for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/summary
    [[nodiscard]] auto get_ban_summary(
        UsersGetBanSummaryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserBanSummary, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserBanSummary, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/summary");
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
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserBanSummary>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_ban — Enables or disables a ban for a user
    ///
    /// Set ban status for a single user for a specific ban. Retrieve
    /// user ban and choose the ban ID. Set the form parameter to true/false to enable
    /// or disable the ban.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:BAN:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `banId`: Identifier of the ban record to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/{banId}
    [[nodiscard]] auto update_ban(
        UsersUpdateBanRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserBanResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserBanResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/bans/{banId}");
            builder = builder.with_path_param("banId", req.ban_id);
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserBanResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// send_verification_code — Sends a verification code to a user
    ///
    /// Sends a verification code to the user's email address.
    ///
    /// Available contexts:
    /// - **UserAccountRegistration**: Verifies the email address during account registration. Returns 409 if the email address is already verified. This is the default context when the Context field is empty.
    /// - **UpdateEmailAddress**: Verifies the user before updating their email address (without checking if already verified).
    /// - **upgradeHeadlessAccount**: Automatically verifies the email address when upgrading a headless account. Returns 409 if the email address is already in use by another user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/code/request
    [[nodiscard]] auto send_verification_code(
        UsersSendVerificationCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/code/request");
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

    /// validate_code — Verifies or consumes a verification code for a user
    ///
    /// Verifies and consumes a verification code to confirm the user's contact address. When validateOnly is true, verifies the code without consuming it.
    ///
    /// Available contact types: email, phone.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/code/verify
    [[nodiscard]] auto validate_code(
        UsersValidateCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/code/verify");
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

    /// list_verification_codes — Retrieves active verification codes for a user
    ///
    /// **[WARNING] For testing purposes only.**
    ///
    /// Retrieves active verification codes for the user. The service generates codes in the following scenarios:
    /// - After account registration
    /// - After reset password request
    /// - After headless account upgrade
    /// - After email address update request
    ///
    /// Only valid for publisher and studio namespaces.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CODE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/codes
    [[nodiscard]] auto list_verification_codes(
        UsersListVerificationCodesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelVerificationCodeResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelVerificationCodeResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/codes");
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
                return nlohmann::json::parse(resp.body).get<models::ModelVerificationCodeResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_deletion_status — Retrieves deletion status for a user
    ///
    /// Returns the account deletion status for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DELETIONSTATUS:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status
    [[nodiscard]] auto get_deletion_status(
        UsersGetDeletionStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserDeletionStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserDeletionStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserDeletionStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_deletion_status — Updates deletion status for a user
    ///
    /// Updates the account deletion status for the specified user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:DELETIONSTATUS:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status
    [[nodiscard]] auto update_deletion_status(
        UsersUpdateDeletionStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/deletion/status");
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

    /// list_distinct_active_platform_accounts — Retrieves distinct platform accounts linked to a user
    ///
    /// Retrieves all platform accounts linked to the user. The service groups results by platform with deduplication. When more than one account exists on the same platform, the service returns the oldest linked account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/distinctPlatforms
    [[nodiscard]] auto list_distinct_active_platform_accounts(
        UsersListDistinctActivePlatformAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/distinctPlatforms");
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
                return nlohmann::json::parse(resp.body).get<models::AccountcommonDistinctPlatformResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// upgrade_and_validate — Verifies or consumes a verification code
    ///
    /// When validateOnly is false, upgrades the headless account by linking it with the email address and password. After upgrading, the user can sign in using their email address and password. This operation also verifies the email address in the same call. Optionally updates user data fields after account upgrade.
    /// Supported user data fields:
    /// - displayName
    /// - dateOfBirth: format YYYY-MM-DD, e.g. 2019-04-29
    /// - country: format ISO 3166-1 alpha-2, e.g. US
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/headless/code/verify
    [[nodiscard]] auto upgrade_and_validate(
        UsersUpgradeAndValidateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/headless/code/verify");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes a user's information
    ///
    /// [WARNING] Deletes user data directly from the database, bypassing the GDPR deletion flow.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:INFORMATION:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/information
    [[nodiscard]] auto delete_(
        UsersDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/information");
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
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// get_login_history — Retrieves login history for a user
    ///
    /// Retrieves login history for the user. Returns the first page when called without a cursor.
    /// - Limit: 1-100.
    /// - Use the after parameter with a Unix timestamp for forward pagination.
    /// - Use the before parameter with a Unix timestamp for backward pagination.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:HISTORY:LOGIN:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/logins/histories
    [[nodiscard]] auto get_login_history(
        UsersGetLoginHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelLoginHistoriesResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelLoginHistoriesResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/logins/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", std::to_string(req.after.value()));
            if (req.before.has_value())
                builder = builder.with_query_param("before", std::to_string(req.before.value()));
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelLoginHistoriesResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_password — Updates a user's password
    ///
    /// Update User Password
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PASSWORD:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/password
    [[nodiscard]] auto update_password(
        UsersUpdatePasswordRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/password");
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

    /// set_permissions — Replaces a user's permissions
    ///
    /// Replaces the user's existing permissions with those specified.
    /// Schedule contains a cron string or date range (both are UTC, also in cron syntax) to indicate when a permission and action are in effect.
    /// Both schedule types accept quartz-compatible cron syntax, e.g. * * * * * * *.
    /// In a ranged schedule, the first element is the start date and the second is the end date.
    /// When a schedule is defined, the scheduled action must be valid, between 1 and 15, inclusive.
    /// Syntax reference
    /// Fields:
    /// 1. Seconds: 0-59 * / , -
    /// 2. Minutes: 0-59 * / , -
    /// 3. Hours: 0-23 * / , -
    /// 4. Day of month: 1-31 * / , - L W
    /// 5. Month: 1-12 JAN-DEC * / , -
    /// 6. Day of week: 0-6 SUN-SAT * / , - L #
    /// 7. Year: 1970-2099 * / , -
    ///
    /// Special characters:
    /// 1. *: all values in the fields, e.g. * in seconds fields indicates every second
    /// 2. /: increments of ranges, e.g. 3-59/15 in the minute field indicate the third minute of the hour and every 15 minutes thereafter
    /// 3. ,: separate items of a list, e.g. MON,WED,FRI in day of week
    /// 4. -: range, e.g. 2010-2018 indicates every year between 2010 and 2018, inclusive
    /// 5. L: last, e.g. When used in the day-of-week field, it allows you to specify constructs such as "the last Friday" (5L) of a given month. In the day-of-month field, it specifies the last day of the month.
    /// 6. W: business day, e.g. if you were to specify 15W as the value for the day-of-month field, the meaning is: "the nearest business day to the 15th of the month."
    /// 7. #: requires a number between one and five. It allows you to specify constructs such as "the second Friday" of a given month.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PERMISSION:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
    [[nodiscard]] auto set_permissions(
        UsersSetPermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions");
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

    /// add_permission — Adds permissions to the user
    ///
    /// Adds the specified permissions to the user's existing permissions.
    /// Schedule contains a cron string or date range (both are UTC, also in cron syntax) to indicate when a permission and action are in effect.
    /// Both schedule types accept quartz-compatible cron syntax, e.g. * * * * * * *.
    /// In a ranged schedule, the first element is the start date and the second is the end date.
    /// When a schedule is defined, the scheduled action must be valid, between 1 and 15, inclusive.
    /// Syntax reference
    /// Fields:
    /// 1. Seconds: 0-59 * / , -
    /// 1. Minutes: 0-59 * / , -
    /// 1. Hours: 0-23 * / , -
    /// 1. Day of month: 1-31 * / , - L W
    /// 1. Month: 1-12 JAN-DEC * / , -
    /// 1. Day of week: 0-6 SUN-SAT * / , - L #
    /// 1. Year: 1970-2099 * / , -
    ///
    /// Special characters:
    /// 1. *: all values in the fields, e.g. * in seconds fields indicates every second
    /// 1. /: increments of ranges, e.g. 3-59/15 in the minute field indicate the third minute of the hour and every 15 minutes thereafter
    /// 1. ,: separate items of a list, e.g. MON,WED,FRI in day of week
    /// 1. -: range, e.g. 2010-2018 indicates every year between 2010 and 2018, inclusive
    /// 1. L: last, e.g. When used in the day-of-week field, it allows you to specify constructs such as "the last Friday" (5L) of a given month. In the day-of-month field, it specifies the last day of the month.
    /// 1. W: business day, e.g. if you were to specify 15W as the value for the day-of-month field, the meaning is: "the nearest business day to the 15th of the month."
    /// 1. #: requires a number between one and five. It allows you to specify constructs such as "the second Friday" of a given month.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PERMISSION:USER:{userId} [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
    [[nodiscard]] auto add_permission(
        UsersAddPermissionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions");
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

    /// bulk_remove_permissions — Deletes user permissions
    ///
    /// Delete User Permission
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PERMISSION:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions
    [[nodiscard]] auto bulk_remove_permissions(
        UsersBulkRemovePermissionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions");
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

    /// remove_permission — Deletes a permission from a user
    ///
    /// Delete User Permission
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:PERMISSION:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `action`: Action (1..15)
    /// - `namespace`: Game namespace
    /// - `resource`: Resource Name
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions/{resource}/{action}
    [[nodiscard]] auto remove_permission(
        UsersRemovePermissionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/permissions/{resource}/{action}");
            builder = builder.with_path_param("action", std::to_string(req.action));
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("resource", req.resource);
            builder = builder.with_path_param("userId", req.user_id);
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

    /// list_platform_accounts — Lists platform accounts linked to a user
    ///
    /// Lists platform accounts linked to the user account.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// 	- steam
    /// 	- steamopenid
    /// - PSN group (psn):
    /// 	- ps4web
    /// 	- ps4
    /// 	- ps5
    /// - XBOX group(xbox):
    /// 	- live
    /// 	- xblweb
    /// - Oculus group (oculusgroup):
    /// 	- oculus
    /// 	- oculusweb
    /// - Google group (google):
    /// 	- google
    /// 	- googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - _oidc platform id_
    ///
    /// Note:
    /// - Specify either the platform ID or platform group as the **platformId** parameter.
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// ## Justice Platform Account
    /// The permission 'ADMIN:NAMESPACE:{namespace}:JUSTICE:USER:{userId}' [READ] is required to read the linked UserID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `after`: Cursor for forward pagination
    /// - `before`: Cursor for backward pagination
    /// - `limit`: Number of results to return
    /// - `platformId`: Third-party platform identifier
    /// - `targetNamespace`: Target Namespace, query platform account on specific namespace
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms
    [[nodiscard]] auto list_platform_accounts(
        UsersListPlatformAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonUserLinkedPlatformsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonUserLinkedPlatformsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.after.has_value())
                builder = builder.with_query_param("after", req.after.value());
            if (req.before.has_value())
                builder = builder.with_query_param("before", req.before.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.platform_id.has_value())
                builder = builder.with_query_param("platformId", req.platform_id.value());
            if (req.target_namespace.has_value())
                builder = builder.with_query_param("targetNamespace", req.target_namespace.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonUserLinkedPlatformsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_distinct_platform_accounts — Lists distinct third-party platforms linked to a user
    ///
    /// Retrieves distinct third-party platform accounts linked to the user, grouped by platform. For duplicate platforms, the service returns the oldest linked account.
    /// ------
    /// Supported status:
    /// - LINKED
    /// - RESTRICTIVELY_UNLINKED
    /// - UNLINKED
    /// - ALL
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `status`: Link status to filter results by. Valid values: LINKED, RESTRICTIVELY_UNLINKED, UNLINKED, ALL.
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/distinct
    [[nodiscard]] auto list_distinct_platform_accounts(
        UsersListDistinctPlatformAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountcommonDistinctPlatformResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/distinct");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.status.has_value())
                builder = builder.with_query_param("status", req.status.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::AccountcommonDistinctPlatformResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_accelbyte_accounts — Lists Justice platform accounts for a user
    ///
    /// Lists Justice platform accounts associated with the given publisher namespace and publisher user ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice
    [[nodiscard]] auto list_accelbyte_accounts(
        UsersListAccelbyteAccountsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelGetUserMappingV1>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelGetUserMappingV1>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice");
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
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelGetUserMappingV1>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_mapping — Retrieves the namespace user ID mapping for a user
    ///
    /// Retrieves the user ID mapping between publisher and game namespaces.
    /// If targetNamespace is a publisher namespace, returns the publisher user ID and namespace.
    /// If targetNamespace is a game namespace, returns the game user ID and namespace.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:JUSTICE:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `targetNamespace`: Namespace to retrieve the corresponding user ID for.
    /// - `userId`: AccelByte user ID
    /// - `createIfNotFound`: Create target namespace account if not found
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}
    [[nodiscard]] auto get_mapping(
        UsersGetMappingRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelGetUserMapping, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelGetUserMapping, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("targetNamespace", req.target_namespace);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.create_if_not_found.has_value())
                builder = builder.with_query_param("createIfNotFound", req.create_if_not_found.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelGetUserMapping>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_from_publisher — Creates a Justice user from a publisher user
    ///
    /// Create Justice User from Publisher User information. It will check first if Justice User on target namespace already exist.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `targetNamespace`: Namespace in which to create the Justice user.
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}
    [[nodiscard]] auto create_from_publisher(
        UsersCreateFromPublisherRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelCreateJusticeUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelCreateJusticeUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/justice/{targetNamespace}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("targetNamespace", req.target_namespace);
            builder = builder.with_path_param("userId", req.user_id);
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
                return nlohmann::json::parse(resp.body).get<models::ModelCreateJusticeUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// link_platform_account_forced — Links a platform account to a user
    ///
    /// Force-links a third-party platform account to a user, bypassing default conflict restrictions.
    /// By default, the service disallows the following cases:
    /// - The platform account already links to another user account.
    /// - The target account previously linked a different account on this platform.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `skipConflict`: Whether to unlink the platform account from its current account and force-link it to this user. Defaults to true.
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link
    [[nodiscard]] auto link_platform_account_forced(
        UsersLinkPlatformAccountForcedRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.skip_conflict.has_value())
                builder = builder.with_query_param("skipConflict", req.skip_conflict.value() ? "true" : "false");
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

    /// get_platform_linking_history — Lists platform link history for a user
    ///
    /// Retrieves the platform link history for a user.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group (psn):
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox):
    /// - live
    /// - xblweb
    /// - Oculus group (oculusgroup):
    /// - oculus
    /// - oculusweb
    /// - Google group (google):
    /// - google
    /// - googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - _oidc platform id_
    ///
    /// Note:
    /// - Specify either the platform ID or platform group as the **platformId** parameter.
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `platformId`: Third-party platform identifier
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link/histories
    [[nodiscard]] auto get_platform_linking_history(
        UsersGetPlatformLinkingHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserPlatformLinkHistories, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserPlatformLinkHistories, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/link/histories");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_query_param("platformId", req.platform_id);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserPlatformLinkHistories>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// unlink_platform_all — Unlinks a user's account from a platform across all namespaces
    ///
    /// Unlinks the user's account from a third-party platform across all namespaces.
    /// Several platforms are grouped under account groups; specify either the platform ID or platform group as the `platformId` path parameter.
    /// Example: to unlink a steam account, use steamnetwork, steam, or steamopenid as the `platformId`.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group (psn):
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox):
    /// - live
    /// - xblweb
    /// - Oculus group (oculusgroup):
    /// - oculus
    /// - oculusweb
    /// - Google group (google):
    /// - google
    /// - googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - _oidc platform id_
    ///
    /// Note:
    /// - Specify either the platform ID or platform group as the **platformId** parameter.
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// Unlinking a platform account associated with a group also unlinks all other platform accounts in that group.
    /// Example: unlinking from ps4 also unlinks ps5 and ps4web.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/all
    [[nodiscard]] auto unlink_platform_all(
        UsersUnlinkPlatformAllRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/all");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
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

    /// link_platform_account — Links a user's account to a platform
    ///
    /// **Prerequisite:** Platform client configuration must be set up for the specified `platformId`. Specify the Namespace service URL.
    /// ## Supported platforms:
    /// - **steam**: The ticket's value is the authentication code returned by Steam.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The ticket's value is the URL generated by Steam on web authentication.
    /// - **facebook**: The ticket's value is the authorization code returned by Facebook OAuth.
    /// - **google**: The ticket's value is the authorization code returned by Google OAuth.
    /// - **googleplaygames**: The ticket's value is the authorization code returned by Google play games OAuth.
    /// - **oculus**: The ticket's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The ticket's value is the authorization code returned by Twitch OAuth.
    /// - **android**: The ticket's value is the Android device ID.
    /// - **ios**: The ticket's value is the iOS device ID.
    /// - **apple**: The ticket's value is the authorization code returned by Apple OAuth.
    /// - **device**: Every device that doesn't run Android and iOS is categorized as a device platform. The ticket's value is the device's ID.
    /// - **discord**: The ticket's value is the authorization code returned by Discord OAuth.
    /// - **awscognito**: The ticket's value is the AWS Cognito access token (JWT).
    /// - **epicgames**: The ticket's value is an access token obtained from Epicgames EOS Account Service.
    /// - **nintendo**: The ticket's value is the authorization code (id_token) returned by Nintendo OAuth.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `ticket`: Ticket from platform
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link
    [[nodiscard]] auto link_platform_account(
        UsersLinkPlatformAccountRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            builder = builder.with_form_param("ticket", req.ticket);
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

    /// delete_platform_linking_restriction — Removes a user's platform linking restriction
    ///
    /// Removes the linking restriction for the user on the specified platform.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// - steam
    /// - steamopenid
    /// - PSN group (psn):
    /// - ps4web
    /// - ps4
    /// - ps5
    /// - XBOX group(xbox):
    /// - live
    /// - xblweb
    /// - Oculus group (oculusgroup):
    /// - oculus
    /// - oculusweb
    /// - Google group (google):
    /// - google
    /// - googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - _oidc platform id_
    ///
    /// Note:
    /// - Specify either the platform ID or platform group as the **platformId** parameter.
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link/restrictions
    [[nodiscard]] auto delete_platform_linking_restriction(
        UsersDeletePlatformLinkingRestrictionRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/link/restrictions");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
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

    /// get_platform_link_status — Checks the link status of a third-party platform token
    ///
    /// Checks whether the third-party user represented by the platform token is linked to the corresponding user ID.
    ///
    /// ## Supported platforms:
    /// - **steam**: The platform_token's value is the authentication code returned by Steam.
    /// - **steamopenid**: Steam's user authentication method using OpenID 2.0. The platform_token's value is the URL generated by Steam on web authentication.
    /// - **facebook**: The platform_token's value is the authorization code returned by Facebook OAuth.
    /// - **google**: The platform_token's value is the authorization code returned by Google OAuth.
    /// - **googleplaygames**: The platform_token's value is the authorization code returned by Google play games OAuth.
    /// - **oculus**: The platform_token's value is a string composed of Oculus's user ID and the nonce separated by a colon (:).
    /// - **twitch**: The platform_token's value is the authorization code returned by Twitch OAuth.
    /// - **discord**: The platform_token's value is the authorization code returned by Discord OAuth.
    /// - **android**: The device_id is the Android device ID.
    /// - **ios**: The device_id is the iOS device ID.
    /// - **apple**: The platform_token's value is the authorization code returned by Apple OAuth.
    /// - **device**: Every device that doesn't run Android and iOS is categorized as a device. The device_id is the device's ID.
    /// - **justice**: The platform_token's value is the designated user's access token.
    /// - **epicgames**: The platform_token's value is an access token obtained from Epicgames EOS Account Service.
    /// - **ps4**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **ps5**: The platform_token's value is the authorization code returned by Sony OAuth.
    /// - **nintendo**: The platform_token's value is the authorization code (id_token) returned by Nintendo OAuth.
    /// - **awscognito**: The platform_token's value is the AWS Cognito access token or ID token (JWT).
    /// - **live**: The platform_token's value is the Xbox XSTS token.
    /// - **xblweb**: The platform_token's value is the code returned by Xbox after login.
    /// - **netflix**: The platform_token's value is the GAT (Gamer Access Token) returned by Netflix.
    /// - **snapchat**: The platform_token's value is the authorization code returned by Snapchat OAuth.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    /// - `appId`: The application ID on the third-party platform that issued the ticket. Accepted only by platforms that authenticate their ticket against an application ID, which today means `steam` alone. Optional while the namespace is configured with a single App ID; mandatory once EnableMultipleAppIds is turned on for that platform's credential, where it must be one of the configured AppIds.
    /// - `platformToken`: Authentication token from the third-party platform.
    ///
    /// POST /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/linkStatus
    [[nodiscard]] auto get_platform_link_status(
        UsersGetPlatformLinkStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelTokenThirdPartyLinkStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelTokenThirdPartyLinkStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/linkStatus");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.app_id.has_value())
                builder = builder.with_form_param("appId", req.app_id.value());
            builder = builder.with_form_param("platformToken", req.platform_token);
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelTokenThirdPartyLinkStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_platform_account_metadata — Retrieves platform account metadata for a user
    ///
    /// Retrieves platform account metadata for a user.
    ///
    /// **Supported Platforms:**
    /// - Steam group (steamnetwork):
    /// 	- steam
    /// 	- steamopenid
    /// - PSN group (psn):
    /// 	- ps4web
    /// 	- ps4
    /// 	- ps5
    /// - XBOX group(xbox):
    /// 	- live
    /// 	- xblweb
    /// - Oculus group (oculusgroup):
    /// 	- oculus
    /// 	- oculusweb
    /// - Google group (google):
    /// 	- google
    /// 	- googleplaygames:
    /// - epicgames
    /// - facebook
    /// - twitch
    /// - discord
    /// - android
    /// - ios
    /// - apple
    /// - device
    /// - nintendo
    /// - awscognito
    /// - amazon
    /// - netflix
    /// - snapchat
    /// - _oidc platform id_
    ///
    /// Note:
    /// - Specify either the platform ID or platform group as the **platformId** parameter.
    /// - **Nintendo platform user ID**: Append the Environment ID to the NSA ID using a colon separator. Example: kmzwa8awaa:dd1
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `platformId`: Third-party platform identifier
    /// - `userId`: AccelByte user ID
    /// - `crossNamespace`: Whether to search across all namespaces. When true, searches all namespaces and returns the first match. Defaults to false.
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/metadata
    [[nodiscard]] auto get_platform_account_metadata(
        UsersGetPlatformAccountMetadataRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserPlatformMetadata, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserPlatformMetadata, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/platforms/{platformId}/metadata");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("platformId", req.platform_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.cross_namespace.has_value())
                builder = builder.with_query_param("crossNamespace", req.cross_namespace.value() ? "true" : "false");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserPlatformMetadata>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_roles_v3 — Replaces the roles assigned to a user
    ///
    /// Replaces the user's roles with those specified.
    /// An admin user can only assign a role with a namespace if they have the same permission required by the AdminAddUserRoleV4 operation.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/roles
    [[nodiscard]] [[deprecated("Deprecated: use set_roles() instead. This is API v3, an older version kept for compatibility.")]] auto set_roles_v3(
        UsersSetRolesV3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/roles");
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

    /// get_state — Retrieves the state of a user account
    ///
    /// Admin Get User State By User Id
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v3/admin/namespaces/{namespace}/users/{userId}/state
    [[nodiscard]] auto get_state(
        UsersGetStateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserStateResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserStateResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/state");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserStateResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_status — Enables or disables a user account
    ///
    /// Enables or disables a user account. Set enabled to true to enable the account or false to disable it.
    /// When disabling for **Account Disable** purpose, provide a reason:
    /// - **AdminDeactivateAccount**: when the disable request comes from an admin
    ///
    /// The service ignores the reason field when enabling an account.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USERSTATUS:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/status
    [[nodiscard]] auto update_status(
        UsersUpdateStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/status");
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

    /// update_trusted_identity — Updates a user's identity without email notification
    ///
    /// Updates a user's identity (email or password) using a Client Token only, when email notifications are off.
    /// The service marks the user's email as verified.
    ///
    /// Note:
    /// - emailAddress and password fields are both optional.
    /// - At least one field is required.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:IDENTITY [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /iam/v3/admin/namespaces/{namespace}/users/{userId}/trustly/identity
    [[nodiscard]] auto update_trusted_identity(
        UsersUpdateTrustedIdentityRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/trustly/identity");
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

    /// force_verify — Verifies a user account
    ///
    /// Force-verifies a user account without a verification code.
    /// Note:
    /// - namespace: only accepts publisher/studio namespace.
    /// - userId: only accepts publisher/studio user IDs.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v3/admin/namespaces/{namespace}/users/{userId}/verify
    [[nodiscard]] auto force_verify(
        UsersForceVerifyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v3/admin/namespaces/{namespace}/users/{userId}/verify");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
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

    /// get_my — Retrieves the current user account
    ///
    /// Get my user data
    ///
    /// GET /iam/v3/admin/users/me
    [[nodiscard]] auto get_my(
        UsersGetMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v3/admin/users/me");
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_invitation_histories — Lists invitation histories for studio namespaces
    ///
    /// Lists all invitation histories for new studio namespaces in multi-tenant mode. Returns an error when multi-tenant mode is not enabled.
    /// Accepted query parameters: namespace, offset, limit.
    ///
    /// Required permission: ADMIN:USER:INVITE [READ]
    ///
    /// Request fields:
    ///
    /// - `limit`: Number of results to return
    /// - `namespace`: Game namespace
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v4/admin/invitationHistories
    [[nodiscard]] auto list_invitation_histories(
        UsersListInvitationHistoriesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListInvitationHistoriesV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListInvitationHistoriesV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/invitationHistories");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListInvitationHistoriesV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_invitation_history — Retrieves invitation history for a specific namespace
    ///
    /// Returns invitation history for a specific new studio namespace in multi-tenant mode. Returns an error when multi-tenant mode is not enabled.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:INVITE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/invitationHistories
    [[nodiscard]] auto get_invitation_history(
        UsersGetInvitationHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInvitationHistoryResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInvitationHistoryResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/invitationHistories");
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
                return nlohmann::json::parse(resp.body).get<models::ModelInvitationHistoryResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user_invitation_history — Retrieves user invitation history for a specific namespace
    ///
    /// Returns the list of users' invitation history for a specific new studio namespace in multi-tenant mode. Returns an error when multi-tenant mode is not enabled.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:INVITE [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/invitationHistories/users
    [[nodiscard]] auto get_user_invitation_history(
        UsersGetUserInvitationHistoryRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelNamespaceInvitationHistoryUserV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelNamespaceInvitationHistoryUserV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/invitationHistories/users");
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
                return nlohmann::json::parse(resp.body).get<models::ModelNamespaceInvitationHistoryUserV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_test — Creates test users without sending verification emails
    ///
    /// Creates test users without sending verification code emails.
    ///
    /// **Request Body Notes:**
    /// - **count**: Number of test users to create. Up to 100.
    /// - **userInfo** (optional):
    /// 	- country: ISO3166-1 alpha-2 two letter, e.g. US
    /// - **`acceptedPolicies`** (optional): List of accepted agreements for the created users.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/admin/namespaces/{namespace}/test_users
    [[nodiscard]] auto create_test(
        UsersCreateTestRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountCreateTestUsersResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountCreateTestUsersResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/test_users");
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
                return nlohmann::json::parse(resp.body).get<models::AccountCreateTestUsersResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates a new user account
    ///
    /// Creates a new user with a unique email address and username.
    /// **Required attributes:**
    /// - authType: possible value is EMAILPASSWD
    /// - emailAddress: Refer to /v3/public/inputValidations for format rules.
    /// - username: Refer to /v3/public/inputValidations for format rules.
    /// - password: Refer to /v3/public/inputValidations for format rules.
    /// - country: ISO3166-1 alpha-2 two letter, e.g. US.
    /// - dateOfBirth: YYYY-MM-DD, e.g. 1990-01-01. Valid values are between 1905-01-01 and the current date.
    /// - uniqueDisplayName: Required when uniqueDisplayNameEnabled/UNIQUE_DISPLAY_NAME_ENABLED is true. Refer to /v3/public/inputValidations for format rules.
    ///
    /// **Optional attributes:**
    /// - displayName: Refer to /v3/public/inputValidations for format rules.
    /// Supports accepting agreements for the created user; supply the accepted agreements in acceptedPolicies.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [CREATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/admin/namespaces/{namespace}/users
    [[nodiscard]] auto create(
        UsersCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::AccountCreateUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users");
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
                return nlohmann::json::parse(resp.body).get<models::AccountCreateUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_update_account_type — Updates user account types in bulk.
    ///
    /// Changes the account type for the specified users.
    /// - set **testAccount** to `true` to mark users as test accounts
    /// - set **testAccount** to `false` to mark users as default accounts
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:TYPE:USER [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// PATCH /iam/v4/admin/namespaces/{namespace}/users/bulk/accountType
    [[nodiscard]] auto bulk_update_account_type(
        UsersBulkUpdateAccountTypeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/bulk/accountType");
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

    /// bulk_check_valid — Checks whether user IDs are valid
    ///
    /// Checks whether user IDs exist. Up to 50 user IDs per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /iam/v4/admin/namespaces/{namespace}/users/bulk/validate
    [[nodiscard]] auto bulk_check_valid(
        UsersBulkCheckValidRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListValidUserIDResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListValidUserIDResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/bulk/validate");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListValidUserIDResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update — Updates a user's profile
    ///
    /// Updates a user profile based on the provided fields. A single request can update one or more fields.
    /// Supported fields: `country`, `displayName`, `languageTag`, `dateOfBirth`, `avatarUrl`, `userName`.
    /// Country uses ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format: YYYY-MM-DD, e.g. 2019-04-29.
    ///
    /// **Response logic when updating email address:**
    /// - When updating a verified email address, `newEmailAddress` receives the new email address.
    /// - When updating an unverified email address, `oldEmailAddress` and `emailAddress` hold the new email address.
    /// - When updating an email address that was previously verified and updated, `oldEmailAddress` and `emailAddress` show the previously verified address; `newEmailAddress` shows the newest address.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}
    [[nodiscard]] auto update(
        UsersUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_email — Updates a user's email address
    ///
    /// Updates a user's email address. Requires a valid admin token to verify the admin's identity before updating.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}/email
    [[nodiscard]] auto update_email(
        UsersUpdateEmailRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/email");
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

    /// get_mfa_status — Retrieves a user's 2FA status
    ///
    /// Returns the 2FA status for a user.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId} [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/status
    [[nodiscard]] auto get_mfa_status(
        UsersGetMfaStatusRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserMFAStatusResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/mfa/status");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserMFAStatusResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_roles — Lists roles assigned to a user
    ///
    /// List roles assigned to a user
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:USER:* [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// GET /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
    [[nodiscard]] auto list_roles(
        UsersListRolesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/roles");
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
                return nlohmann::json::parse(resp.body).get<models::ModelListUserRolesV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// set_roles — Replaces all roles assigned to a user
    ///
    /// Replaces the user's current role assignments with the provided list. An admin user can only assign roles with **assignedNamespaces** if they have the required permission for that role.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:USER:* [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
    [[nodiscard]] auto set_roles(
        UsersSetRolesRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/roles");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelListUserRolesV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// assign_role — Adds roles to a user's current role assignments.
    ///
    /// Appends the specified roles to the user's current role assignments. An admin user can only assign roles with **assignedNamespaces** if they have the required permission for that role.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:USER:* [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
    [[nodiscard]] auto assign_role(
        UsersAssignRoleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelListUserRolesV4Response, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/roles");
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
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelListUserRolesV4Response>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// revoke_role — Removes roles from a user
    ///
    /// Remove a role from user's roles.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:ROLE:USER:* [DELETE]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /iam/v4/admin/namespaces/{namespace}/users/{userId}/roles
    [[nodiscard]] auto revoke_role(
        UsersRevokeRoleRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/iam/v4/admin/namespaces/{namespace}/users/{userId}/roles");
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

    /// invite — Invites a user and assigns a role
    ///
    /// Invites users to the namespace and assigns a role to them. The role must target a specific namespace. An admin can only assign roles with **`assignedNamespaces`** if they have the required permission.
    ///
    /// - **`emailAddresses`** (required): email addresses to invite
    /// - **`isAdmin`** (required): whether the invitee should have admin privileges
    /// - **`namespace`** (optional): target namespace; defaults to the publisher namespace
    /// - **`roleId`** (optional): role to assign; defaults to the User role
    /// - **`assignedNamespaces`** (optional): namespaces to assign the role to; only applies when a role is given
    ///
    /// Invited admins are also assigned the User role by default.
    ///
    /// Required permission: ADMIN:USER:INVITE [CREATE]
    ///
    /// POST /iam/v4/admin/users/invite
    [[nodiscard]] auto invite(
        UsersInviteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelInviteUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/invite");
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
                return nlohmann::json::parse(resp.body).get<models::ModelInviteUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_my — Updates the current admin user's profile
    ///
    /// This Endpoint support update user based on given data. **Single request can update single field or multi fields.**
    /// Supported field {country, displayName, languageTag, dateOfBirth, avatarUrl, userName}
    /// Country use ISO3166-1 alpha-2 two letter, e.g. US.
    /// Date of Birth format : YYYY-MM-DD, e.g. 2019-04-29.
    ///
    /// PATCH /iam/v4/admin/users/me
    [[nodiscard]] auto update_my(
        UsersUpdateMyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelUserResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelUserResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/iam/v4/admin/users/me");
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
                return nlohmann::json::parse(resp.body).get<models::ModelUserResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::iam

#endif // !ACCELBYTE_IAM_USERS_RESOURCE_H_