// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_INTERFACES_DEVICEIDPROVIDER_H_
#define ACCELBYTE_SDK_INTERFACES_DEVICEIDPROVIDER_H_

// STL
#include <string>

namespace accelbyte {

class DeviceIdProvider {
public:
    virtual ~DeviceIdProvider() = default;
    [[nodiscard]] virtual auto get_device_id() -> std::string = 0;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_INTERFACES_DEVICEIDPROVIDER_H_
