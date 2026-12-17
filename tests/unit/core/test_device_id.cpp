// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Auth/DefaultDeviceIdProvider.h>
#include <accelbyte/SDK/Auth/detail/HmacSha1.h>

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

using namespace accelbyte;
namespace fs = std::filesystem;

namespace {

struct TempDir {
    fs::path path;
    explicit TempDir(std::string const& tag) {
        path = fs::temp_directory_path() / ("ab_device_id_" + tag + "_" + std::to_string(std::rand()));
        fs::create_directories(path);
    }
    ~TempDir() {
        std::error_code ec;
        fs::remove_all(path, ec);
    }
    TempDir(TempDir const&) = delete;
    auto operator=(TempDir const&) -> TempDir& = delete;

    [[nodiscard]] auto file() const -> std::string { return (path / "device_id").string(); }
};

auto read_file(std::string const& file) -> std::string {
    std::ifstream in{file};
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

auto is_lower_hex(std::string const& value) -> bool {
    if (value.empty()) {
        return false;
    }
    for (char c : value) {
        auto u = static_cast<unsigned char>(c);
        bool digit = std::isdigit(u) != 0;
        bool lower = (c >= 'a' && c <= 'f');
        if (!digit && !lower) {
            return false;
        }
    }
    return true;
}

} // namespace

// ---------------------------------------------------------------------------
// HMAC-SHA1 / SHA-1 primitives
// ---------------------------------------------------------------------------

TEST(HmacSha1, KnownVector) {
    EXPECT_EQ(detail::hmac_sha1_hex("The quick brown fox jumps over the lazy dog", "key"),
              "de7c9b85b8b78aa6bc8a7a36f70a90701c9db4d9");
}

TEST(HmacSha1, Sha1OfEmptyStringVector) {
    EXPECT_EQ(detail::to_lower_hex(detail::sha1_raw("")),
              "da39a3ee5e6b4b0d3255bfef95601890afd80709");
}

TEST(HmacSha1, OutputIsLowerHexOf40Chars) {
    auto out = detail::hmac_sha1_hex("a1b2c3d4e5f6", "publisher");
    EXPECT_EQ(out.size(), 40U);
    EXPECT_TRUE(is_lower_hex(out));
}

TEST(HmacSha1, KeyChangesOutput) {
    EXPECT_NE(detail::hmac_sha1_hex("a1b2c3d4e5f6", "ns-a"),
              detail::hmac_sha1_hex("a1b2c3d4e5f6", "ns-b"));
}

// ---------------------------------------------------------------------------
// DefaultDeviceIdProvider resolution order
// ---------------------------------------------------------------------------

TEST(DefaultDeviceIdProvider, PersistedIdWinsOverMac) {
    TempDir dir{"persisted"};
    {
        std::ofstream out{dir.file()};
        out << "persisted-id";
    }
    DefaultDeviceIdProvider provider{dir.file(), "publisher-ns"};
    EXPECT_EQ(provider.get_device_id(), "persisted-id");
}

TEST(DefaultDeviceIdProvider, PersistedIdIsTrimmed) {
    TempDir dir{"trimmed"};
    {
        std::ofstream out{dir.file()};
        out << "  persisted-id \r\n";
    }
    DefaultDeviceIdProvider provider{dir.file(), "publisher-ns"};
    EXPECT_EQ(provider.get_device_id(), "persisted-id");
}

TEST(DefaultDeviceIdProvider, BlankPersistedFileIsIgnored) {
    TempDir dir{"blank"};
    {
        std::ofstream out{dir.file()};
        out << "   \n";
    }
    DefaultDeviceIdProvider provider{dir.file(), "publisher-ns"};
    auto id = provider.get_device_id();
    EXPECT_FALSE(id.empty());
    EXPECT_NE(id, "   ");
}

TEST(DefaultDeviceIdProvider, DerivedIdIsPersistedAndNotRawMac) {
    TempDir dir{"derived"};
    DefaultDeviceIdProvider provider{dir.file(), "publisher-ns"};
    auto id = provider.get_device_id();

    // Never a raw 12-hex MAC. Either an HMAC-SHA1 (40 hex) or a random GUID (36 chars).
    EXPECT_NE(id.size(), 12U);
    bool is_hmac = id.size() == 40U && is_lower_hex(id);
    bool is_guid = id.size() == 36U && id[8] == '-' && id[13] == '-' && id[18] == '-' && id[23] == '-';
    EXPECT_TRUE(is_hmac || is_guid) << "unexpected device id: " << id;

    // Persisted at the level 2 path, so the next run returns the same id.
    EXPECT_EQ(read_file(dir.file()), id);
    DefaultDeviceIdProvider again{dir.file(), "publisher-ns"};
    EXPECT_EQ(again.get_device_id(), id);
}

TEST(DefaultDeviceIdProvider, SameInstanceCachesId) {
    TempDir dir{"cached"};
    DefaultDeviceIdProvider provider{dir.file(), ""};
    auto first = provider.get_device_id();
    EXPECT_EQ(provider.get_device_id(), first);
}
