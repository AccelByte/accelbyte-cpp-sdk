// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_WSUTIL_FRAGMENTASSEMBLER_H_
#define ACCELBYTE_SDK_WSUTIL_FRAGMENTASSEMBLER_H_

// AccelByte SDK
#include "accelbyte/SDK/WsUtil/JsonRpc.h"

// STL
#include <optional>
#include <string>
#include <string_view>

namespace accelbyte {

// Reassembles multi-frame Chat v2 WS messages delimited by CaSr/CaEd.
// Not thread-safe -- intended for single read-loop caller.
class FragmentAssembler {
public:
    // Returns complete message string when a full CaSr...CaEd sequence is assembled.
    // Returns nullopt while accumulating fragments.
    [[nodiscard]] auto process(std::string const& fragment) -> std::optional<std::string> {
        std::string_view const start{json_rpc::frame_start};
        std::string_view const end{json_rpc::frame_end};

        bool has_start = fragment.find(start) != std::string_view::npos;
        bool has_end   = fragment.find(end)   != std::string_view::npos;

        if (has_start && has_end) {
            // Single complete frame -- strip markers and return
            std::string result{fragment};
            auto spos = result.find(std::string(start));
            if (spos != std::string::npos) {
                result.erase(spos, start.size());
            }
            auto epos = result.find(std::string(end));
            if (epos != std::string::npos) {
                result.erase(epos, end.size());
            }
            cache_.clear();
            return result;
        }

        if (!has_start && !has_end) {
            // No markers -- unframed pass-through (legacy / server response without envelope)
            if (cache_.empty()) {
                return std::string{fragment};
            }
            // Accumulating
            cache_ += fragment;
            return std::nullopt;
        }

        if (has_start && !has_end) {
            // Start of multi-frame sequence
            cache_ = std::string{fragment};
            // Remove the start marker from cache
            auto spos = cache_.find(std::string(start));
            if (spos != std::string::npos) {
                cache_.erase(spos, start.size());
            }
            return std::nullopt;
        }

        // has_end && !has_start -- end of multi-frame sequence
        std::string tail{fragment};
        auto epos = tail.find(std::string(end));
        if (epos != std::string::npos) {
            tail.erase(epos, end.size());
        }
        std::string result = cache_ + tail;
        cache_.clear();
        return result;
    }

private:
    std::string cache_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_WSUTIL_FRAGMENTASSEMBLER_H_
