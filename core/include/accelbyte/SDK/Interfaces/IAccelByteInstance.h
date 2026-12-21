// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_IACCELBYTEINSTANCE_H_
#define ACCELBYTE_SDK_INTERFACES_IACCELBYTEINSTANCE_H_

// AccelByte SDK
#include "accelbyte/SDK/HttpUtil/HttpRequestBuilder.h"
#include "accelbyte/SDK/Interfaces/DeviceIdProvider.h"
#include "accelbyte/SDK/Interfaces/ICacheManager.h"
#include "accelbyte/SDK/Interfaces/IConfigProvider.h"
#include "accelbyte/SDK/Interfaces/ICredentialManager.h"
#include "accelbyte/SDK/Interfaces/IDebugger.h"
#include "accelbyte/SDK/Interfaces/IHttpClient.h"
#include "accelbyte/SDK/Interfaces/IScheduler.h"
#include "accelbyte/SDK/Interfaces/ServerTimeClock.h"

namespace accelbyte {

class IAccelByteInstance {
public:
    virtual ~IAccelByteInstance() = default;

    [[nodiscard]] virtual auto get_http_client() const -> IHttpClient* = 0;
    [[nodiscard]] virtual auto get_credentials() const -> ICredentialManager* = 0;
    [[nodiscard]] virtual auto get_config() const -> IConfigProvider* = 0;
    [[nodiscard]] virtual auto get_debugger() const -> IDebugger* = 0;
    [[nodiscard]] virtual auto get_cache() const -> ICacheManager* = 0;
    [[nodiscard]] virtual auto get_scheduler() const -> IScheduler* = 0;
    [[nodiscard]] virtual auto get_device_id_provider() const -> DeviceIdProvider* = 0;
    [[nodiscard]] virtual auto get_server_time_clock() const -> ServerTimeClock* = 0;
    [[nodiscard]] virtual auto raw() -> HttpRequestBuilder = 0;

    template<typename TService>
    [[nodiscard]] auto get() -> TService
    {
        return TService{this};
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_IACCELBYTEINSTANCE_H_
