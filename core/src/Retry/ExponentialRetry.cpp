// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Retry/ExponentialRetry.h"
#include "RetryClassification.h"

// STL
#include <algorithm>
#include <cmath>
#include <random>
#include <string>

using accelbyte::retry_detail::is_safe_method;

namespace accelbyte {

ExponentialRetry::ExponentialRetry(Config cfg)
    : cfg_(cfg)
{
}

ExponentialRetry::ExponentialRetry()
    : ExponentialRetry(Config{})
{
}

auto ExponentialRetry::should_retry(
    HttpRequest const& req,
    HttpResponse const* resp,
    Error const* err,
    int attempt) const -> RetryDecision
{
    if (attempt >= cfg_.max_attempts)
    {
        return {false, 0};
    }

    if (!retry_detail::is_retriable_outcome(resp, err))
    {
        return {false, 0};
    }

    double base_ms = static_cast<double>(cfg_.base_delay.count());
    double delay_ms = base_ms * std::pow(cfg_.multiplier, attempt - 1);

    // Jitter first, then the cap: the delay never exceeds max_delay.
    double const jitter_factor = std::max(0.0, cfg_.jitter_factor);
    if (jitter_factor > 0.0)
    {
        thread_local std::mt19937 rng{std::random_device{}()};
        std::uniform_real_distribution<double> jitter(1.0 - jitter_factor, 1.0 + jitter_factor);
        delay_ms *= jitter(rng);
    }
    delay_ms = std::min(delay_ms, static_cast<double>(cfg_.max_delay.count()));
    delay_ms = std::max(delay_ms, 0.0);

    return {true, static_cast<int>(delay_ms)};
}

auto ExponentialRetry::default_config() -> Config
{
    return Config{};
}

} // namespace accelbyte
