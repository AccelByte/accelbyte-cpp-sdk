// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_HTTPUTIL_HTTPERRORUTIL_H_
#define ACCELBYTE_SDK_HTTPUTIL_HTTPERRORUTIL_H_

#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/ErrorKind.h>
#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResponse.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <nlohmann/json.hpp>
#include <string>
#include <utility>
#include <variant>

namespace accelbyte {

// HTTP status -> ErrorKind. 401/403 AuthError, 429 RateLimited, other 4xx ClientError,
// 5xx ServerError, anything else Unknown.
[[nodiscard]] inline auto classify_http_status(int status_code) -> ErrorKind {
    if (status_code == 401 || status_code == 403) return ErrorKind::AuthError;
    if (status_code == 429) return ErrorKind::RateLimited;
    if (status_code >= 400 && status_code < 500) return ErrorKind::ClientError;
    if (status_code >= 500 && status_code < 600) return ErrorKind::ServerError;
    return ErrorKind::Unknown;
}

// curl result code (CURLcode) -> ErrorKind. Numeric values are fixed by libcurl's ABI;
// DefaultHttpClient.cpp static_asserts them against the real constants.
[[nodiscard]] inline auto classify_curl_code(int curl_code) -> ErrorKind {
    switch (curl_code) {
        case 1:  // CURLE_UNSUPPORTED_PROTOCOL
        case 3:  // CURLE_URL_MALFORMAT
        case 82: // CURLE_SSL_CRL_BADFILE
        // Permanent certificate/CA problems: retrying cannot help, so not retryable.
        case 58: // CURLE_SSL_CERTPROBLEM
        case 60: // CURLE_PEER_FAILED_VERIFICATION
        case 77: // CURLE_SSL_CACERT_BADFILE
        case 83: // CURLE_SSL_ISSUER_ERROR
            return ErrorKind::ConfigError;
        case 5:  // CURLE_COULDNT_RESOLVE_PROXY
        case 6:  // CURLE_COULDNT_RESOLVE_HOST
        case 7:  // CURLE_COULDNT_CONNECT
        case 35: // CURLE_SSL_CONNECT_ERROR
        case 52: // CURLE_GOT_NOTHING
        case 55: // CURLE_SEND_ERROR
        case 56: // CURLE_RECV_ERROR
        case 16: // CURLE_HTTP2 (framing layer)
        case 18: // CURLE_PARTIAL_FILE
        case 51: // legacy CURLE_PEER_FAILED_VERIFICATION (obsolete in curl 8)
        case 59: // CURLE_SSL_CIPHER
        case 80: // CURLE_SSL_SHUTDOWN_FAILED
        case 92: // CURLE_HTTP2_STREAM
            return ErrorKind::NetworkUnreachable;
        case 42: // CURLE_ABORTED_BY_CALLBACK (the SDK never aborts curl itself; any abort is a caller cancel)
            return ErrorKind::Cancelled;
        case 28: // CURLE_OPERATION_TIMEDOUT
            return ErrorKind::Timeout;
        default:
            return ErrorKind::Unknown;
    }
}

// Transport-level Error (no HTTP response): status_code is 0.
[[nodiscard]] inline auto make_transport_error(
    ErrorKind kind, std::string message, std::string method = {}, std::string url = {}) -> Error {
    Error e;
    e.message = std::move(message);
    e.kind    = kind;
    e.method  = std::move(method);
    e.url     = std::move(url);
    return e;
}

[[nodiscard]] inline auto make_curl_error(
    int curl_code, std::string message, std::string method = {}, std::string url = {}) -> Error {
    return make_transport_error(classify_curl_code(curl_code), std::move(message), std::move(method), std::move(url));
}

// Body could not be parsed / deserialised although the HTTP exchange succeeded.
[[nodiscard]] inline auto make_parse_error(
    std::string const& what, int status_code = 0, std::string body = {},
    std::string method = {}, std::string url = {}) -> Error {
    Error e;
    e.message     = "ParseError: " + what;
    e.status_code = status_code;
    e.body        = std::move(body);
    e.kind        = ErrorKind::ParseError;
    e.method      = std::move(method);
    e.url         = std::move(url);
    return e;
}

// Construct an Error from an HTTP response.
// kind from status; ags_code from body `errorCode` / `numericErrorCode` (as string);
// message from body `errorMessage`, falling back to "HTTP <status>". body is always preserved.
[[nodiscard]] inline auto make_http_error(
    int status_code, std::string const& body, std::string method = {}, std::string url = {}) -> Error {
    Error e;
    e.status_code = status_code;
    e.body        = body;
    e.kind        = classify_http_status(status_code);
    e.method      = std::move(method);
    e.url         = std::move(url);
    e.message     = "HTTP " + std::to_string(status_code);
    try {
        auto j = nlohmann::json::parse(body);
        if (j.is_object()) {
            if (j.contains("errorMessage") && j["errorMessage"].is_string()) {
                auto m = j["errorMessage"].get<std::string>();
                if (!m.empty()) e.message = std::move(m);
            }
            for (auto const* key : {"errorCode", "numericErrorCode"}) {
                if (!j.contains(key)) continue;
                auto const& v = j[key];
                if (v.is_string() && !v.get<std::string>().empty()) { e.ags_code = v.get<std::string>(); break; }
                if (v.is_number_integer()) { e.ags_code = std::to_string(v.get<long long>()); break; }
            }
        }
    } catch (...) {}
    return e;
}

// Preferred overload: carries the request method / URL stamped on the response.
[[nodiscard]] inline auto make_http_error(HttpResponse const& resp) -> Error {
    return make_http_error(resp.status_code, resp.body, resp.method, resp.url);
}

// Record the originating request on a result (response or error) if not already set.
inline auto stamp_request(HttpResult& result, HttpRequest const& req) -> void {
    if (auto* resp = std::get_if<HttpResponse>(&result)) {
        if (resp->method.empty()) resp->method = req.method;
        if (resp->url.empty())    resp->url    = req.url;
    } else if (auto* err = std::get_if<Error>(&result)) {
        if (err->method.empty()) err->method = req.method;
        if (err->url.empty())    err->url    = req.url;
    }
}

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_HTTPUTIL_HTTPERRORUTIL_H_
