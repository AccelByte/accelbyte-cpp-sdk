// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// AccelByte SDK
#include "accelbyte/SDK/WsUtil/AwesomeFormat.h"

// STL
#include <atomic>
#include <optional>
#include <sstream>
#include <stdexcept>

namespace accelbyte::awesome_format {

auto parse(std::string_view text) -> std::optional<AwesomeMessage> {
    AwesomeMessage msg;
    std::istringstream ss{std::string(text)};
    std::string line;
    bool is_in_payload = false;

    while (std::getline(ss, line)) {
        // Strip trailing \r
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty()) {
            is_in_payload = true;
            continue;
        }

        auto colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }

        std::string key   = line.substr(0, colon);
        std::string value = line.substr(colon + 1);
        // Trim leading space from value
        if (!value.empty() && value.front() == ' ') {
            value = value.substr(1);
        }

        if (!is_in_payload) {
            if (key == "type") {
                msg.type = value;
            } else if (key == "id") {
                msg.id = std::stoll(value);
            } else if (key == "code") {
                msg.code = std::stoi(value);
            } else {
                msg.fields[key] = value;
            }
        } else {
            msg.fields[key] = value;
        }
    }

    if (msg.type.empty()) {
        return std::nullopt;
    }

    return msg;
}

auto encode(AwesomeMessage const& msg) -> std::string {
    std::ostringstream out;
    out << "type: " << msg.type << "\n";
    if (msg.id >= 0) {
        out << "id: " << msg.id << "\n";
    }
    if (msg.code != 0) {
        out << "code: " << msg.code << "\n";
    }
    for (auto const& [k, v] : msg.fields) {
        out << k << ": " << v << "\n";
    }
    return out.str();
}

auto next_id() -> int64_t {
    static std::atomic<int64_t> counter{0};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

} // namespace accelbyte::awesome_format
