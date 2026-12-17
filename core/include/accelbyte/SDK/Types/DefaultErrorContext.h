// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_DEFAULTERRORCONTEXT_H_
#define ACCELBYTE_SDK_TYPES_DEFAULTERRORCONTEXT_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/ErrorContext.h"

// STL
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

namespace accelbyte {

struct DefaultErrorContext : public ErrorContext {
    ErrorSource              source_val{ErrorSource::Http};
    ErrorKind                kind_val{ErrorKind::Unknown};
    std::string              message_val;
    std::string              sdk_version_val;
    std::string              request_id_val;
    std::chrono::system_clock::time_point timestamp_val{};
    int64_t                  duration_ms_val{};
    std::string              ags_code_val;
    std::optional<HttpRequest>  http_request_val;
    std::optional<HttpResponse> http_response_val;

    auto source() const -> ErrorSource override { return source_val; }
    auto kind() const -> ErrorKind override { return kind_val; }
    auto message() const -> std::string const& override { return message_val; }
    auto sdk_version() const -> std::string const& override { return sdk_version_val; }
    auto request_id() const -> std::string const& override { return request_id_val; }
    auto timestamp() const -> std::chrono::system_clock::time_point override { return timestamp_val; }
    auto duration_ms() const -> int64_t override { return duration_ms_val; }
    auto ags_code() const -> std::string const& override { return ags_code_val; }
    auto http_request() const -> std::optional<HttpRequest> override { return http_request_val; }
    auto http_response() const -> std::optional<HttpResponse> override { return http_response_val; }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_DEFAULTERRORCONTEXT_H_
