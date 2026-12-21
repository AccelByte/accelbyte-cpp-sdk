// core/include/accelbyte/SDK/Interfaces/IHttpClient.h
// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_IHTTPCLIENT_H_
#define ACCELBYTE_SDK_INTERFACES_IHTTPCLIENT_H_

#include <accelbyte/SDK/Types/HttpRequest.h>
#include <accelbyte/SDK/Types/HttpResult.h>

namespace accelbyte {

class IHttpClient {
public:
    virtual ~IHttpClient() = default;

    IHttpClient(IHttpClient const&)                        = delete;
    IHttpClient(IHttpClient&&)                             = delete;
    auto operator=(IHttpClient const&) -> IHttpClient&    = delete;
    auto operator=(IHttpClient&&)      -> IHttpClient&    = delete;

    [[nodiscard]] virtual auto send(HttpRequest const& req) -> HttpResult = 0;

protected:
    IHttpClient() = default;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_IHTTPCLIENT_H_
