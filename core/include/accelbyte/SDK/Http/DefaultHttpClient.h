// core/include/accelbyte/SDK/Http/DefaultHttpClient.h
// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_HTTP_DEFAULTHTTPCLIENT_H_
#define ACCELBYTE_SDK_HTTP_DEFAULTHTTPCLIENT_H_

#include <accelbyte/SDK/Interfaces/IHttpClient.h>

namespace accelbyte {

class DefaultHttpClient : public IHttpClient {
public:
    DefaultHttpClient()  = default;
    ~DefaultHttpClient() override;

    DefaultHttpClient(DefaultHttpClient const&)                          = delete;
    DefaultHttpClient(DefaultHttpClient&&)                               = delete;
    auto operator=(DefaultHttpClient const&) -> DefaultHttpClient&      = delete;
    auto operator=(DefaultHttpClient&&)      -> DefaultHttpClient&      = delete;

    [[nodiscard]] auto send(HttpRequest const& req) -> HttpResult override;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_HTTP_DEFAULTHTTPCLIENT_H_
