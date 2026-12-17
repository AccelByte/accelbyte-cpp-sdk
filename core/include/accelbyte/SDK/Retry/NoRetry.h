// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_RETRY_NORETRY_H_
#define ACCELBYTE_SDK_RETRY_NORETRY_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IHttpRetry.h"
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

namespace accelbyte {

class NoRetry : public IHttpRetry {
public:
    [[nodiscard]] auto should_retry(
        HttpRequest const& req,
        HttpResponse const* resp,
        Error const* err,
        int attempt) const -> RetryDecision override;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_RETRY_NORETRY_H_
