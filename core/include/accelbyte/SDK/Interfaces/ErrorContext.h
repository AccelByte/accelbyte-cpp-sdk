// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_ERRORCONTEXT_H_
#define ACCELBYTE_SDK_INTERFACES_ERRORCONTEXT_H_

// AccelByte SDK
#include "accelbyte/SDK/Types/ErrorKind.h"
#include "accelbyte/SDK/Types/ErrorSource.h"
#include "accelbyte/SDK/Types/HttpRequest.h"
#include "accelbyte/SDK/Types/HttpResponse.h"

// STL
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

namespace accelbyte {

class ErrorContext {
public:
    virtual ~ErrorContext() = default;

    [[nodiscard]] virtual auto source() const -> ErrorSource = 0;
    [[nodiscard]] virtual auto kind() const -> ErrorKind = 0;
    [[nodiscard]] virtual auto message() const -> std::string const& = 0;
    [[nodiscard]] virtual auto sdk_version() const -> std::string const& = 0;
    [[nodiscard]] virtual auto request_id() const -> std::string const& = 0;
    [[nodiscard]] virtual auto timestamp() const -> std::chrono::system_clock::time_point = 0;
    [[nodiscard]] virtual auto duration_ms() const -> int64_t = 0;
    [[nodiscard]] virtual auto ags_code() const -> std::string const& = 0;
    [[nodiscard]] virtual auto http_request() const -> std::optional<HttpRequest> = 0;
    [[nodiscard]] virtual auto http_response() const -> std::optional<HttpResponse> = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_ERRORCONTEXT_H_
