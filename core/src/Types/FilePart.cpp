// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Types/FilePart.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>

// STL
#include <algorithm>
#include <fstream>
#include <limits>
#include <system_error>
#include <utility>

namespace {

constexpr std::size_t k_read_chunk_bytes{8192};

[[nodiscard]] auto too_large(std::uint64_t const max_bytes) -> accelbyte::Error {
    return accelbyte::make_transport_error(accelbyte::ErrorKind::ConfigError,
        "ConfigError: upload exceeds the limit of " + std::to_string(max_bytes) + " bytes");
}

} // namespace

namespace accelbyte {

auto FilePart::from_bytes(std::vector<std::uint8_t> data, std::string file_name, std::string content_type) -> FilePart {
    FilePart part;
    part.file_name    = std::move(file_name);
    part.content_type = std::move(content_type);
    part.data         = std::move(data);
    return part;
}

auto FilePart::from_string(std::string const& data, std::string file_name, std::string content_type) -> FilePart {
    return from_bytes(std::vector<std::uint8_t>(data.begin(), data.end()), std::move(file_name), std::move(content_type));
}

auto FilePart::from_stream(
    std::istream& stream, std::string file_name, std::string content_type, std::uint64_t const max_bytes)
    -> Expected<FilePart, Error>
{
    if (max_bytes == 0 || max_bytes == std::numeric_limits<std::uint64_t>::max()) {
        return unexpected(make_transport_error(ErrorKind::ConfigError,
            "ConfigError: max_bytes must be between 1 and UINT64_MAX - 1"));
    }
    auto* const buf = stream.rdbuf();
    if (buf == nullptr) {
        return unexpected(make_transport_error(ErrorKind::ConfigError, "ConfigError: stream has no buffer"));
    }
    auto const io_error = [] {
        return unexpected(make_transport_error(ErrorKind::ConfigError, "ConfigError: stream read failed"));
    };
    // A stream that is already bad (or failed without reaching its end) is not a clean empty input.
    if (stream.bad() || (stream.fail() && !stream.eof())) {
        return io_error();
    }
    std::vector<std::uint8_t> data;
    std::vector<char> chunk(k_read_chunk_bytes);
    std::uint64_t total{0};
    while (true) {
        // Never ask for more than one byte past the limit (max_bytes < UINT64_MAX, so no wrap).
        auto const room = max_bytes + 1 - total;
        auto const want = static_cast<std::streamsize>(std::min<std::uint64_t>(chunk.size(), room));
        std::streamsize got{0};
        try {
            // sgetn (not istream::read): a short read is not an end of stream; only 0 bytes is.
            got = buf->sgetn(chunk.data(), want);
        } catch (...) {
            stream.setstate(std::ios::badbit);
            return io_error();
        }
        if (got <= 0) {
            break;
        }
        total += static_cast<std::uint64_t>(got);
        if (total > max_bytes) {
            return unexpected(too_large(max_bytes));
        }
        data.insert(data.end(), chunk.begin(), chunk.begin() + got);
    }
    // Zero bytes must mean end of stream; a buffer that still has data (or throws) is an I/O error.
    try {
        if (buf->sgetc() != std::char_traits<char>::eof()) {
            return io_error();
        }
    } catch (...) {
        stream.setstate(std::ios::badbit);
        return io_error();
    }
    return from_bytes(std::move(data), std::move(file_name), std::move(content_type));
}

auto FilePart::from_path(std::filesystem::path const& path, std::string content_type, std::uint64_t const max_bytes)
    -> Expected<FilePart, Error>
{
    std::error_code ec;
    auto const size = std::filesystem::file_size(path, ec);
    if (ec) {
        return unexpected(make_transport_error(ErrorKind::ConfigError,
            "ConfigError: cannot read file size: " + ec.message()));
    }
    if (size > max_bytes) {
        return unexpected(too_large(max_bytes));
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return unexpected(make_transport_error(ErrorKind::ConfigError, "ConfigError: cannot open file"));
    }
    auto part = from_stream(in, path.filename().string(), std::move(content_type), max_bytes);
    if (part.has_value() && part.value().data.size() != size) {
        return unexpected(make_transport_error(ErrorKind::ConfigError,
            "ConfigError: file changed or read short (expected " + std::to_string(size) + " bytes, read "
                + std::to_string(part.value().data.size()) + ")"));
    }
    return part;
}

} // namespace accelbyte
