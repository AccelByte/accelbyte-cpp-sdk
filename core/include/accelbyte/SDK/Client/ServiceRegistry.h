// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_CLIENT_SERVICEREGISTRY_H_
#define ACCELBYTE_SDK_CLIENT_SERVICEREGISTRY_H_

// STL
#include <any>
#include <memory>
#include <typeindex>
#include <unordered_map>

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/IDebugger.h"

namespace accelbyte {

// ServiceRegistry holds opt-in SDK services registered at build time via AccelByteConfig.
// Services are stored by type. Accessing an unregistered service logs a warning and
// returns nullptr -- no crash, no silent data loss.
class ServiceRegistry {
public:
    template<typename T>
    auto register_service(std::unique_ptr<T> service) -> void;

    template<typename T>
    [[nodiscard]] auto get(IDebugger* log) const -> T*;

    template<typename T>
    [[nodiscard]] auto has() const -> bool;

private:
    std::unordered_map<std::type_index, std::any> map_{};
};

template<typename T>
auto ServiceRegistry::register_service(std::unique_ptr<T> service) -> void
{
    map_[std::type_index(typeid(T))] = std::move(service);
}

template<typename T>
auto ServiceRegistry::get(IDebugger* log) const -> T*
{
    auto it = map_.find(std::type_index(typeid(T)));
    if (it == map_.end()) {
        if (log) {
            log->warn(
                "Service not registered -- add the corresponding With*Service() call to your builder",
                {{"service", typeid(T).name()}});
        }
        return nullptr;
    }
    return static_cast<T*>(
        std::any_cast<std::unique_ptr<T>&>(const_cast<std::any&>(it->second)).get());
}

template<typename T>
auto ServiceRegistry::has() const -> bool
{
    return map_.find(std::type_index(typeid(T))) != map_.end();
}

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_CLIENT_SERVICEREGISTRY_H_
