// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_LOGINQUEUETICKET_H_
#define ACCELBYTE_SDK_TYPES_LOGINQUEUETICKET_H_

// Thirdparties
#include <nlohmann/json.hpp>

// STL
#include <string>

namespace accelbyte {

struct LoginQueueTicket {
    std::string ticket_id;
    int position{};
    int player_polling_time_in_seconds{};
    int estimated_waiting_time_in_seconds{};
    std::string ns;
    std::string reconnect_expired_at;
};

inline void from_json(nlohmann::json const& j, LoginQueueTicket& t)
{
    if (j.contains("ticketId") && j["ticketId"].is_string()) {
        t.ticket_id = j["ticketId"].get<std::string>();
    }
    if (j.contains("position") && j["position"].is_number()) {
        t.position = j["position"].get<int>();
    }
    if (j.contains("playerPollingTimeInSeconds") && j["playerPollingTimeInSeconds"].is_number()) {
        t.player_polling_time_in_seconds = j["playerPollingTimeInSeconds"].get<int>();
    }
    if (j.contains("estimatedWaitingTimeInSeconds") && j["estimatedWaitingTimeInSeconds"].is_number()) {
        t.estimated_waiting_time_in_seconds = j["estimatedWaitingTimeInSeconds"].get<int>();
    }
    if (j.contains("namespace") && j["namespace"].is_string()) {
        t.ns = j["namespace"].get<std::string>();
    }
    if (j.contains("reconnectExpiredAt") && j["reconnectExpiredAt"].is_string()) {
        t.reconnect_expired_at = j["reconnectExpiredAt"].get<std::string>();
    }
}

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_LOGINQUEUETICKET_H_
