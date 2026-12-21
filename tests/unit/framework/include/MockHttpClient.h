// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#pragma once
#include <gmock/gmock.h>
#include <accelbyte/SDK/Interfaces/IHttpClient.h>
#include <accelbyte/SDK/Types/HttpResponse.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Error.h>
#include <string>

namespace accelbyte::tests {

class MockHttpClient : public accelbyte::IHttpClient {
public:
    MOCK_METHOD(accelbyte::HttpResult, send, (accelbyte::HttpRequest const& req), (override));

    auto respond_with(int status_code, std::string const& body) -> void {
        using namespace testing;
        ON_CALL(*this, send(_))
            .WillByDefault([status_code, body](accelbyte::HttpRequest const&) -> accelbyte::HttpResult {
                accelbyte::HttpResponse resp{};
                resp.status_code = status_code;
                resp.body        = body;
                return resp;
            });
    }

    auto respond_with_error(accelbyte::Error const& err) -> void {
        using namespace testing;
        ON_CALL(*this, send(_))
            .WillByDefault([err](accelbyte::HttpRequest const&) -> accelbyte::HttpResult {
                return err;
            });
    }
};

} // namespace accelbyte::tests
