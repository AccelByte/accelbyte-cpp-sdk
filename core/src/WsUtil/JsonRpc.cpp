// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// AccelByte SDK
#include "accelbyte/SDK/WsUtil/JsonRpc.h"

// Third-party
#include <nlohmann/json.hpp>

// STL
#include <atomic>
#include <optional>
#include <stdexcept>

namespace accelbyte::json_rpc {

auto parse(std::string_view text) -> std::optional<JsonRpcEnvelope> {
    // Strip CaSr / CaEd framing markers
    std::string raw{text};
    auto strip = [&](char const* marker) {
        auto pos = raw.find(marker);
        if (pos != std::string::npos) {
            raw.erase(pos, std::string(marker).size());
        }
    };
    strip(frame_start);
    strip(frame_end);

    // Trim leading whitespace
    while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\n' || raw.front() == '\r')) {
        raw.erase(raw.begin());
    }
    // Trim trailing whitespace
    while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\n' || raw.back() == '\r')) {
        raw.pop_back();
    }

    nlohmann::json j;
    try {
        j = nlohmann::json::parse(raw);
    } catch (...) {
        return std::nullopt;
    }

    JsonRpcEnvelope env;

    // Normalise id to string (wire may be number or string)
    if (j.contains("id") && !j["id"].is_null()) {
        if (j["id"].is_string()) {
            env.id = j["id"].get<std::string>();
        } else {
            env.id = std::to_string(j["id"].get<int64_t>());
        }
    }

    if (j.contains("method") && j["method"].is_string()) {
        env.method = j["method"].get<std::string>();
    }

    if (j.contains("params")) {
        env.params = j["params"].dump();
    }
    if (j.contains("result")) {
        env.result = j["result"].dump();
    }
    if (j.contains("error")) {
        env.error = j["error"].dump();
    }

    return env;
}

auto encode(JsonRpcEnvelope const& env) -> std::string {
    nlohmann::json j;
    j["jsonrpc"] = "2.0";
    j["id"]      = env.id;
    j["method"]  = env.method;

    // params field â€” attempt to parse as JSON, fall back to string literal
    if (!env.params.empty()) {
        try {
            j["params"] = nlohmann::json::parse(env.params);
        } catch (...) {
            j["params"] = env.params;
        }
    }

    return j.dump();
}

auto new_id() -> std::string {
    static std::atomic<int64_t> counter{0};
    return std::to_string(counter.fetch_add(1, std::memory_order_relaxed));
}

} // namespace accelbyte::json_rpc
