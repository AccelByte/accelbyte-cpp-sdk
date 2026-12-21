// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_LOGIN_QUEUE_H_
#define ACCELBYTE_LOGIN_QUEUE_H_

#include "QueueResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::login_queue {

// ---------------------------------------------------------------------------
// LoginQueueAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class LoginQueueAdminAccessor {
public:
    explicit LoginQueueAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LoginQueueAdminAccessor(LoginQueueAdminAccessor const&) = delete;
    LoginQueueAdminAccessor(LoginQueueAdminAccessor&&) = default;
    auto operator=(LoginQueueAdminAccessor const&) -> LoginQueueAdminAccessor& = delete;
    auto operator=(LoginQueueAdminAccessor&&) -> LoginQueueAdminAccessor& = default;
    ~LoginQueueAdminAccessor() = default;

    [[nodiscard]] auto queue() -> admin::QueueResource { return admin::QueueResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// LoginQueueAccessor — top-level entry point for LoginQueue service.
// Usage:
//   sdk->login-queue().[resource]().[method](req, on_success, on_error)         // public
//   sdk->login-queue().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class LoginQueueAccessor {
public:
    explicit LoginQueueAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    LoginQueueAccessor(LoginQueueAccessor const&) = delete;
    LoginQueueAccessor(LoginQueueAccessor&&) = default;
    auto operator=(LoginQueueAccessor const&) -> LoginQueueAccessor& = delete;
    auto operator=(LoginQueueAccessor&&) -> LoginQueueAccessor& = default;
    ~LoginQueueAccessor() = default;

    [[nodiscard]] auto queue() -> QueueResource { return QueueResource(sdk_); }

    [[nodiscard]] auto admin() -> LoginQueueAdminAccessor { return LoginQueueAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use LoginQueue / LoginQueueAdmin instead of the verbose Accessor names.
using LoginQueue = LoginQueueAccessor;
using LoginQueueAdmin = LoginQueueAdminAccessor;

} // namespace accelbyte::login_queue

#endif // !ACCELBYTE_LOGIN_QUEUE_H_