// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_HTTPRESPONSE_H_
#define ACCELBYTE_SDK_TYPES_HTTPRESPONSE_H_

// STL
#include <string>
#include <unordered_map>

namespace accelbyte {

struct HttpResponse {
    int status_code{};
    std::unordered_map<std::string, std::string> headers{};
    std::string body{};
    // Request that produced this response; stamped by the HTTP layer (used by make_http_error).
    std::string method{};
    std::string url{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_HTTPRESPONSE_H_
