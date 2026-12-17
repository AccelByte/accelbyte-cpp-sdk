// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_IHTTPRETRY_H_
#define ACCELBYTE_SDK_INTERFACES_IHTTPRETRY_H_

// AccelByte SDK
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

namespace accelbyte {

struct RetryDecision {
    bool should_retry{};
    int delay{};
};

class IHttpRetry {
public:
    virtual ~IHttpRetry() = default;

    [[nodiscard]] virtual auto should_retry(
        HttpRequest const& req,
        HttpResponse const* resp,
        Error const* err,
        int attempt) const -> RetryDecision = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_IHTTPRETRY_H_
