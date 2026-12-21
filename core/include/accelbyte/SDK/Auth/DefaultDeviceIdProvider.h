// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_DEFAULTDEVICEIDPROVIDER_H_
#define ACCELBYTE_SDK_AUTH_DEFAULTDEVICEIDPROVIDER_H_

// AccelByte SDK
#include "accelbyte/SDK/Interfaces/DeviceIdProvider.h"
#include "accelbyte/SDK/Auth/detail/HmacSha1.h"

// OS-specific
#if defined(_WIN32)
#include <winsock2.h>
#include <iphlpapi.h>
#else
#include <ifaddrs.h>
#include <net/if.h>
#include <sys/socket.h>
#if defined(__linux__)
#include <netpacket/packet.h>
#elif defined(__APPLE__)
#include <net/if_dl.h>
#endif
#endif

// STL
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace accelbyte {

// Swappable-Interfaces section 10. Resolution order, first non-empty wins:
//   1. engine device id: not applicable to this port
//   2. persisted id at persist_path (~/.accelbyte/device_id)
//   3. HMAC-SHA1(lowest MAC, key = hmac_key), lower-case hex; persisted at level 2
//   4. random GUID; persisted at level 2
// The raw MAC address is never persisted, logged or returned.
class DefaultDeviceIdProvider : public DeviceIdProvider {
public:
    // persist_path: empty means default_persist_path().
    // hmac_key: the publisher namespace (the caller falls back to the namespace).
    //           Empty means one zero byte, as the spec requires.
    explicit DefaultDeviceIdProvider(std::string persist_path = {}, std::string hmac_key = {})
        : persist_path_{persist_path.empty() ? default_persist_path() : std::move(persist_path)}
        , hmac_key_{hmac_key.empty() ? std::string(1, '\0') : std::move(hmac_key)}
    {
    }

    auto get_device_id() -> std::string override
    {
        std::call_once(init_flag_, [this] { cached_id_ = resolve(); });
        return cached_id_;
    }

private:
    std::string      persist_path_;
    std::string      hmac_key_;
    std::once_flag   init_flag_{};
    std::string      cached_id_{};

    auto resolve() -> std::string
    {
        auto persisted = load_persisted();
        if (!persisted.empty()) {
            return persisted;
        }

        // The MAC string is only an input to the HMAC. It is not stored or returned.
        auto mac = lowest_mac_hex();
        auto id  = mac.empty() ? generate_uuid() : detail::hmac_sha1_hex(mac, hmac_key_);
        persist(id);
        return id;
    }

    auto load_persisted() const -> std::string
    {
        std::ifstream f{persist_path_};
        if (!f.is_open()) {
            return {};
        }
        std::string id;
        std::getline(f, id);
        auto const first = id.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return {};
        }
        auto const last = id.find_last_not_of(" \t\r\n");
        return id.substr(first, last - first + 1);
    }

    static auto default_persist_path() -> std::string
    {
        char const* home = std::getenv("USERPROFILE");
        if (home == nullptr || *home == '\0') {
            home = std::getenv("HOME");
        }
        if (home == nullptr || *home == '\0') {
            return "device_id.txt";
        }
        return (std::filesystem::path{home} / ".accelbyte" / "device_id").string();
    }

    auto persist(std::string const& id) const -> void
    {
        auto parent = std::filesystem::path{persist_path_}.parent_path();
        if (!parent.empty()) {
            std::error_code ec;
            std::filesystem::create_directories(parent, ec);
        }
        std::ofstream f{persist_path_};
        if (f.is_open()) {
            f << id;
        }
    }

    // Lowest hardware address among the non-loopback interfaces that are up,
    // as lower-case hex without separators. Empty if none is found.
    static auto lowest_mac_hex() -> std::string
    {
#if defined(_WIN32)
        ULONG const flags = GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER;
        ULONG size = 15000;   // Microsoft's recommended initial buffer size
        std::vector<unsigned char> buf(size);
        auto* adapters = reinterpret_cast<PIP_ADAPTER_ADDRESSES>(buf.data());
        ULONG res = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, adapters, &size);
        if (res == ERROR_BUFFER_OVERFLOW) {
            buf.resize(size);
            adapters = reinterpret_cast<PIP_ADAPTER_ADDRESSES>(buf.data());
            res = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, adapters, &size);
        }
        if (res != NO_ERROR) {
            return {};
        }
        std::string lowest;
        for (auto* adapter = adapters; adapter != nullptr; adapter = adapter->Next) {
            if (adapter->IfType == IF_TYPE_SOFTWARE_LOOPBACK
                || adapter->OperStatus != IfOperStatusUp
                || adapter->PhysicalAddressLength == 0) {
                continue;
            }
            auto const hex = detail::to_lower_hex(std::string(
                reinterpret_cast<char const*>(adapter->PhysicalAddress),
                static_cast<std::size_t>(adapter->PhysicalAddressLength)));
            if (lowest.empty() || hex < lowest) {
                lowest = hex;
            }
        }
        return lowest;
#else
        struct ifaddrs* head{nullptr};
        if (getifaddrs(&head) != 0) {
            return {};
        }
        std::string lowest;
        for (auto* ifa = head; ifa != nullptr; ifa = ifa->ifa_next) {
            if (ifa->ifa_addr == nullptr
                || (ifa->ifa_flags & IFF_LOOPBACK) != 0
                || (ifa->ifa_flags & IFF_UP) == 0) {
                continue;
            }
            auto const bytes = link_layer_address(ifa->ifa_addr);
            if (bytes.empty()) {
                continue;
            }
            auto const hex = detail::to_lower_hex(bytes);
            if (lowest.empty() || hex < lowest) {
                lowest = hex;
            }
        }
        freeifaddrs(head);
        return lowest;
#endif
    }

#if !defined(_WIN32)
    // Raw hardware address bytes of a link-layer sockaddr, empty for other families.
    static auto link_layer_address(struct sockaddr const* addr) -> std::string
    {
#if defined(__linux__)
        if (addr->sa_family != AF_PACKET) {
            return {};
        }
        auto const* ll = reinterpret_cast<struct sockaddr_ll const*>(addr);
        return std::string(reinterpret_cast<char const*>(ll->sll_addr), static_cast<std::size_t>(ll->sll_halen));
#elif defined(__APPLE__)
        if (addr->sa_family != AF_LINK) {
            return {};
        }
        auto const* dl = reinterpret_cast<struct sockaddr_dl const*>(addr);
        return std::string(reinterpret_cast<char const*>(LLADDR(dl)), static_cast<std::size_t>(dl->sdl_alen));
#else
        (void)addr;
        return {};
#endif
    }
#endif

    static auto generate_uuid() -> std::string
    {
        std::random_device rd;
        std::mt19937_64 gen{(static_cast<uint64_t>(rd()) << 32) | rd()};
        std::uniform_int_distribution<uint64_t> dist;
        uint64_t hi = dist(gen); // groups 1-3 (time_low + time_mid + time_hi_and_version)
        uint64_t lo = dist(gen); // groups 4-5 (clock_seq + node)

        // Set version 4 in bits 12-15 of the third group (bits 76-79 of the UUID)
        hi = (hi & 0xffffffffffff0fffULL) | 0x0000000000004000ULL;
        // Set variant 10xx in the top 2 bits of group 4 (top 2 bits of lo)
        lo = (lo & 0x3fffffffffffffffULL) | 0x8000000000000000ULL;

        std::ostringstream ss;
        ss << std::hex << std::setfill('0')
           << std::setw(8)  << (hi >> 32)         << '-'
           << std::setw(4)  << ((hi >> 16) & 0xffff) << '-'
           << std::setw(4)  << (hi & 0xffff)       << '-'
           << std::setw(4)  << (lo >> 48)           << '-'
           << std::setw(12) << (lo & 0x0000ffffffffffffULL);
        return ss.str();
    }
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_DEFAULTDEVICEIDPROVIDER_H_
