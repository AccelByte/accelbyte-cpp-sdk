// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_RETRY_EXPONENTIALRETRY_H_
#define ACCELBYTE_SDK_RETRY_EXPONENTIALRETRY_H_

// STL
#include <chrono>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IHttpRetry.h"
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

namespace accelbyte {

class ExponentialRetry : public IHttpRetry {
public:
    struct Config {
        static constexpr int    k_default_max_attempts{3};
        static constexpr int    k_default_base_delay_ms{1000};
        static constexpr int    k_default_max_delay_ms{30000};
        static constexpr double k_default_multiplier{2.0};
        static constexpr double k_default_jitter_factor{0.25};

        int max_attempts{k_default_max_attempts};
        std::chrono::milliseconds base_delay{k_default_base_delay_ms};
        std::chrono::milliseconds max_delay{k_default_max_delay_ms};
        double multiplier{k_default_multiplier};
        double jitter_factor{k_default_jitter_factor};
        // The method gate is not a policy setting: the retry loops retry only GET, HEAD, OPTIONS unless that
        // request opts in (HttpRequest::retry_non_idempotent), for every policy.
    };

    ExponentialRetry();
    explicit ExponentialRetry(Config cfg);

    [[nodiscard]] auto should_retry(
        HttpRequest const& req,
        HttpResponse const* resp,
        Error const* err,
        int attempt) const -> RetryDecision override;

    [[nodiscard]] static auto default_config() -> Config;

private:
    Config cfg_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_RETRY_EXPONENTIALRETRY_H_
