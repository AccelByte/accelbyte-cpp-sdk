// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_RETRY_LINEARRETRY_H_
#define ACCELBYTE_SDK_RETRY_LINEARRETRY_H_

// STL
#include <chrono>
#include <cstdint>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IHttpRetry.h"
#include "accelbyte/SDK/Types/Error.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

namespace accelbyte {

class LinearRetry : public IHttpRetry {
public:
    explicit LinearRetry(
        int32_t max_attempts = k_default_max_attempts,
        std::chrono::milliseconds delay = std::chrono::milliseconds{k_default_delay_ms});

    [[nodiscard]] auto should_retry(
        HttpRequest const& req,
        HttpResponse const* resp,
        Error const* err,
        int attempt) const -> RetryDecision override;

private:
    static constexpr int k_default_max_attempts{3};
    static constexpr int k_default_delay_ms{1000};

    int32_t max_attempts_{k_default_max_attempts};
    std::chrono::milliseconds delay_{k_default_delay_ms};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_RETRY_LINEARRETRY_H_
