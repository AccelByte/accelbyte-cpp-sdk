// core/src/Http/DefaultHttpClient.cpp
// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include "accelbyte/SDK/Http/DefaultHttpClient.h"

// Third-party
#include <curl/curl.h>

// AccelByte SDK
#include "accelbyte/SDK/HttpUtil/HttpErrorUtil.h"

// STL
#include <cstdlib>
#include <string>
#include <unordered_map>

namespace accelbyte {

namespace {

constexpr long k_connect_timeout_sec{10};
constexpr long k_request_timeout_sec{60};
constexpr int  k_header_sep_offset{2};
constexpr long k_max_redirects{5};

// classify_curl_code() uses literal CURLcode values.
static_assert(CURLE_UNSUPPORTED_PROTOCOL == 1 && CURLE_URL_MALFORMAT == 3
    && CURLE_COULDNT_RESOLVE_PROXY == 5 && CURLE_COULDNT_RESOLVE_HOST == 6
    && CURLE_COULDNT_CONNECT == 7 && CURLE_OPERATION_TIMEDOUT == 28
    && CURLE_SSL_CONNECT_ERROR == 35 && CURLE_GOT_NOTHING == 52
    && CURLE_SEND_ERROR == 55 && CURLE_RECV_ERROR == 56
    && CURLE_HTTP2 == 16 && CURLE_PARTIAL_FILE == 18 && CURLE_ABORTED_BY_CALLBACK == 42
    && CURLE_SSL_CERTPROBLEM == 58 && CURLE_SSL_CIPHER == 59
    && CURLE_PEER_FAILED_VERIFICATION == 60 && CURLE_SSL_CACERT_BADFILE == 77
    && CURLE_SSL_SHUTDOWN_FAILED == 80 && CURLE_SSL_CRL_BADFILE == 82
    && CURLE_SSL_ISSUER_ERROR == 83 && CURLE_HTTP2_STREAM == 92, "CURLcode values changed");

auto write_callback(
    char* ptr,
    size_t size,
    size_t nmemb,
    std::string* out) -> size_t
{
    auto total = size * nmemb;
    out->append(ptr, ptr + total);
    return total;
}

auto header_callback(
    char* buffer,
    size_t size,
    size_t nitems,
    std::unordered_map<std::string, std::string>* headers) -> size_t
{
    auto total = size * nitems;
    std::string line(buffer, total);
    auto sep = line.find(':');
    if (sep != std::string::npos) {
        auto key   = line.substr(0, sep);
        auto value = line.substr(sep + k_header_sep_offset);
        if (!value.empty() && value.back() == '\n')
        {
            value.pop_back();
        }
        if (!value.empty() && value.back() == '\r')
        {
            value.pop_back();
        }
        (*headers)[key] = value;
    }
    return total;
}

} // namespace

// curl_global_init/cleanup must be called from the application entry point
// (main) before any threads start. DefaultHttpClient does not call them —
// the application is responsible for the global curl lifecycle.
DefaultHttpClient::~DefaultHttpClient() = default;

auto DefaultHttpClient::send(HttpRequest const& req) -> HttpResult
{
    auto curl = curl_easy_init();
    if (!curl)
        return make_transport_error(ErrorKind::Unknown, "curl_easy_init failed", req.method, req.url);

    HttpResponse resp;
    curl_easy_setopt(curl, CURLOPT_URL,            req.url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &resp.body);
    curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_callback);
    curl_easy_setopt(curl, CURLOPT_HEADERDATA,     &resp.headers);
    // Redirects: https only, at most k_max_redirects hops. CURLOPT_UNRESTRICTED_AUTH is left at its
    // default (0): curl then drops a user-set Authorization header (CURLOPT_HTTPHEADER included,
    // curl 7.58+) when a redirect leaves the original host/port/scheme, so the bearer token is not
    // forwarded cross-origin.
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS,      k_max_redirects);
    curl_easy_setopt(curl, CURLOPT_UNRESTRICTED_AUTH, 0L);
#if LIBCURL_VERSION_NUM >= 0x075500 // 7.85.0: CURLOPT_REDIR_PROTOCOLS_STR
    curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, "https");
#else
    curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS, static_cast<long>(CURLPROTO_HTTPS));
#endif

    auto req_headers = static_cast<curl_slist*>(nullptr);
    for (auto const& [key, value] : req.headers)
        req_headers = curl_slist_append(req_headers, (key + ": " + value).c_str());
    if (req_headers)
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, req_headers);

    if (req.method == "POST" || req.method == "PUT" || req.method == "PATCH") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, req.method.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS,    req.body.data());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(req.body.size()));
    } else if (req.method == "DELETE") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
        if (!req.body.empty()) {
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS,    req.body.data());
            curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(req.body.size()));
        }
    }

    if (req.connect_timeout_ms > 0)
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, static_cast<long>(req.connect_timeout_ms));
    else
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, k_connect_timeout_sec);
    if (req.timeout_ms > 0)
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, static_cast<long>(req.timeout_ms));
    else
        curl_easy_setopt(curl, CURLOPT_TIMEOUT,    k_request_timeout_sec);

    // Allow callers to point at a CA bundle when the system store is unavailable
    // (e.g., Conan-built curl on Windows, which bundles its own OpenSSL).
    // Set CURL_CA_BUNDLE=/path/to/cacert.pem in the environment to enable.
    if (auto const* ca_bundle = std::getenv("CURL_CA_BUNDLE"); ca_bundle && ca_bundle[0] != '\0')
        curl_easy_setopt(curl, CURLOPT_CAINFO, ca_bundle);

    auto res = curl_easy_perform(curl);
    if (req_headers)
        curl_slist_free_all(req_headers);

    if (res != CURLE_OK) {
        curl_easy_cleanup(curl);
        return make_curl_error(static_cast<int>(res), curl_easy_strerror(res), req.method, req.url);
    }

    auto status_code = 0L;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
    resp.status_code = static_cast<int>(status_code);
    resp.method      = req.method;
    resp.url         = req.url;
    curl_easy_cleanup(curl);

    return resp;
}

} // namespace accelbyte
