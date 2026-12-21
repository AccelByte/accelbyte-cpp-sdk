// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Retry/LinearRetry.h"
#include "RetryClassification.h"

namespace accelbyte {

LinearRetry::LinearRetry(
    int32_t max_attempts,
    std::chrono::milliseconds delay)
    : max_attempts_(max_attempts),
      delay_(delay)
{
}

auto LinearRetry::should_retry(
    HttpRequest const& req,
    HttpResponse const* resp,
    Error const* err,
    int attempt) const -> RetryDecision
{
    if (attempt >= max_attempts_)
    {
        return {false, 0};
    }

    if (!retry_detail::is_retriable_outcome(resp, err))
    {
        return {false, 0};
    }

    return {true, static_cast<int>(delay_.count())};
}

} // namespace accelbyte
