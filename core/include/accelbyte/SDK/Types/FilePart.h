// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_FILEPART_H_
#define ACCELBYTE_SDK_TYPES_FILEPART_H_

#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

// STL
#include <cstdint>
#include <filesystem>
#include <istream>
#include <string>
#include <vector>

namespace accelbyte {

// Default ceiling for one multipart upload request (all file bytes, text values and part overhead).
inline constexpr std::uint64_t kDefaultMaxUploadBytes = 64ull * 1024 * 1024;

// One file of a multipart/form-data request (HttpRequestBuilder::with_multipart_file).
// The factories that read (from_path, from_stream) return an Error (ErrorKind::ConfigError) instead of
// throwing: when the input is unreadable or larger than max_bytes.
struct FilePart {
    std::string file_name{};     // empty: the builder uses the form field name
    std::string content_type{};  // empty: the builder picks one from the file name extension
    std::vector<std::uint8_t> data{};

    [[nodiscard]] static auto from_bytes(
        std::vector<std::uint8_t> data, std::string file_name = {}, std::string content_type = {}) -> FilePart;

    [[nodiscard]] static auto from_string(
        std::string const& data, std::string file_name = {}, std::string content_type = {}) -> FilePart;

    // Checks the file size before reading. file_name is the path's filename.
    [[nodiscard]] static auto from_path(
        std::filesystem::path const& path, std::string content_type = {},
        std::uint64_t max_bytes = kDefaultMaxUploadBytes) -> Expected<FilePart, Error>;

    // Reads until end of stream. Stops with an error as soon as more than max_bytes were seen
    // (never reads more than max_bytes + 1 bytes). Short reads are handled.
    [[nodiscard]] static auto from_stream(
        std::istream& stream, std::string file_name = {}, std::string content_type = {},
        std::uint64_t max_bytes = kDefaultMaxUploadBytes) -> Expected<FilePart, Error>;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_FILEPART_H_
