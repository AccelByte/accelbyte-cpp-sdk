// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Retry/NoRetry.h"

namespace accelbyte {

auto NoRetry::should_retry(
    HttpRequest const& req,
    HttpResponse const* resp,
    Error const* err,
    int attempt) const -> RetryDecision
{
    return {false, 0};
}

} // namespace accelbyte
