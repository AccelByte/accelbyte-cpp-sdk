// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Auth/DefaultCredentialManager.h>
#include <accelbyte/SDK/Auth/InMemoryTokenStorage.h>
#include <accelbyte/SDK/Auth/NoOpTokenStorage.h>
#include <accelbyte/SDK/Auth/TokenCipher.h>
#include <accelbyte/SDK/Client/AccelByteConfig.h>
#include <accelbyte/SDK/Client/AccelByteInstance.h>
#include <accelbyte/SDK/Interfaces/DeviceIdProvider.h>

#include <chrono>
#include <map>
#include <string>
#include <thread>
#include <vector>

using namespace accelbyte;

namespace {

auto now_epoch() -> int64_t {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

struct MemoryStorage : TokenStorage {
    std::map<std::string, StoredTokenData> items{};
    int saves{0};
    int removes{0};
    auto save(std::string const& key, StoredTokenData const& data) -> void override {
        items[key] = data;
        ++saves;
    }
    auto load(std::string const& key) -> std::optional<StoredTokenData> override {
        auto it = items.find(key);
        if (it == items.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    auto remove(std::string const& key) -> void override {
        items.erase(key);
        ++removes;
    }
};

struct FixedDeviceId : DeviceIdProvider {
    std::string id{"device-42"};
    auto get_device_id() -> std::string override { return id; }
};

auto make_token(std::string const& refresh, int64_t refresh_expires_in) -> TokenData {
    TokenData t{};
    t.access_token       = "access";
    t.refresh_token      = refresh;
    t.expires_in         = 3600;
    t.refresh_expires_in = refresh_expires_in;
    t.issued_at          = now_epoch();
    return t;
}

} // namespace

// ---------------------------------------------------------------------------
// Cipher contract
// ---------------------------------------------------------------------------

TEST(TokenCipher, MatchesSpecVector) {
    // "hello" XOR "ab" (cycled) = 09 07 0d 0e 0e -> Base64 "CQcNDg4="
    EXPECT_EQ(token_cipher::encode("hello", "ab"), "CQcNDg4=");
    auto decoded = token_cipher::decode("CQcNDg4=", "ab");
    ASSERT_TRUE(decoded.has_value());
    EXPECT_EQ(*decoded, "hello");
}

TEST(TokenCipher, KeyCyclesOverPlaintext) {
    // 1-byte key: every byte XORed with the same value.
    auto encoded = token_cipher::encode(std::string(5, 'A'), "\x01");
    EXPECT_EQ(token_cipher::decode(encoded, "\x01").value(), std::string(5, 'A'));
    // 'A'(0x41)^0x01 = '@'(0x40) -> "@@@@@" -> Base64
    EXPECT_EQ(encoded, "QEBAQEA=");
}

TEST(TokenCipher, EmptyInputsAreNoOps) {
    EXPECT_EQ(token_cipher::encode("", "key"), "");
    auto decoded = token_cipher::decode("", "key");
    ASSERT_TRUE(decoded.has_value());
    EXPECT_EQ(*decoded, "");
}

TEST(TokenCipher, EmptyKeyIsPlainBase64) {
    EXPECT_EQ(token_cipher::encode("Man", ""), "TWFu");
    EXPECT_EQ(token_cipher::decode("TWFu", "").value(), "Man");
}

TEST(TokenCipher, InvalidBase64DecodesToNullopt) {
    EXPECT_FALSE(token_cipher::decode("abc", "k").has_value());        // length % 4 != 0
    EXPECT_FALSE(token_cipher::decode("ab!d", "k").has_value());       // bad char
    EXPECT_FALSE(token_cipher::decode("ab=d", "k").has_value());       // padding in the middle
    EXPECT_FALSE(token_cipher::decode("=abc", "k").has_value());       // leading padding
    EXPECT_FALSE(token_cipher::decode("ab==abcd", "k").has_value());   // padding before the end
    EXPECT_FALSE(token_cipher::decode("abc=\n", "k").has_value());
    EXPECT_FALSE(token_cipher::decode("====", "k").has_value());
}

TEST(TokenCipher, RoundTripsLongAndBinaryTokens) {
    std::string token;
    for (int i = 0; i < 1000; ++i) {
        token += static_cast<char>(i % 251);
    }
    for (auto const* key : {"d", "device-id-1234567890", "\xff\x00\x7f"}) {
        auto encoded = token_cipher::encode(token, key);
        auto decoded = token_cipher::decode(encoded, key);
        ASSERT_TRUE(decoded.has_value());
        EXPECT_EQ(*decoded, token);
    }
}

TEST(TokenCipher, WrongKeyDoesNotRoundTrip) {
    auto encoded = token_cipher::encode("secret-refresh", "device-a");
    EXPECT_NE(token_cipher::decode(encoded, "device-b").value_or(""), "secret-refresh");
}

// ---------------------------------------------------------------------------
// Credential manager persistence
// ---------------------------------------------------------------------------

TEST(CredentialManagerStorage, StoreTokenPersistsEncodedRefreshToken) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);

    auto token = make_token("refresh-abc", 7200);
    mgr.store_token(token);

    ASSERT_EQ(storage.items.count("default"), 1U);
    auto const& saved = storage.items["default"];
    EXPECT_NE(saved.encoded_refresh_token, "refresh-abc");
    EXPECT_EQ(token_cipher::decode(saved.encoded_refresh_token, "device-42").value(), "refresh-abc");
    EXPECT_EQ(saved.expires_at_unix, token.issued_at + 7200);
}

TEST(CredentialManagerStorage, LoadStoredRefreshTokenDecodes) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);
    mgr.store_token(make_token("refresh-abc", 7200));
    mgr.clear_token();   // forget the in-memory token and the persisted one
    EXPECT_FALSE(mgr.load_stored_refresh_token().has_value());

    mgr.store_token(make_token("refresh-xyz", 7200));
    auto loaded = mgr.load_stored_refresh_token();
    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(*loaded, "refresh-xyz");
}

TEST(CredentialManagerStorage, ExpiredEntryIsDroppedBeforeDecoding) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);
    StoredTokenData expired;
    expired.encoded_refresh_token = token_cipher::encode("old", "device-42");
    expired.expires_at_unix       = now_epoch() - 10;
    storage.items["default"]      = expired;

    EXPECT_FALSE(mgr.load_stored_refresh_token().has_value());
    EXPECT_EQ(storage.items.count("default"), 0U);
}

TEST(CredentialManagerStorage, CorruptEntryTriggersFreshLogin) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);
    StoredTokenData bad;
    bad.encoded_refresh_token = "not base64!";
    storage.items["default"]  = bad;
    EXPECT_FALSE(mgr.load_stored_refresh_token().has_value());
}

TEST(CredentialManagerStorage, UnknownExpiryMeansNoExpiryCheck) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);
    mgr.store_token(make_token("refresh-abc", 0));
    EXPECT_EQ(storage.items["default"].expires_at_unix, 0);
    EXPECT_EQ(mgr.load_stored_refresh_token().value_or(""), "refresh-abc");
}

TEST(CredentialManagerStorage, ClearTokenRemovesPersistedToken) {
    MemoryStorage storage;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.store_token(make_token("refresh-abc", 100));
    ASSERT_EQ(storage.items.size(), 1U);
    mgr.clear_token();
    EXPECT_TRUE(storage.items.empty());
}

TEST(CredentialManagerStorage, TokenWithoutRefreshTokenIsNotPersisted) {
    MemoryStorage storage;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.store_token(make_token("", 0));   // client credentials grant
    EXPECT_EQ(storage.saves, 0);
}

TEST(CredentialManagerStorage, DefaultIsInMemory) {
    // No storage configured: the refresh token is kept for the process, not dropped.
    DefaultCredentialManager mgr;
    mgr.store_token(make_token("refresh-abc", 100));
    EXPECT_EQ(mgr.load_stored_refresh_token().value_or(""), "refresh-abc");
    mgr.clear_token();
    EXPECT_FALSE(mgr.load_stored_refresh_token().has_value());
}

TEST(CredentialManagerStorage, NullStorageFallsBackToInMemory) {
    DefaultCredentialManager mgr{nullptr};
    mgr.store_token(make_token("refresh-abc", 100));
    EXPECT_EQ(mgr.load_stored_refresh_token().value_or(""), "refresh-abc");
}

TEST(CredentialManagerStorage, NoOpStorageRetainsNothing) {
    // NoOpTokenStorage stays available for callers that want no retention.
    NoOpTokenStorage noop;
    DefaultCredentialManager mgr{&noop};
    mgr.store_token(make_token("refresh-abc", 100));
    EXPECT_FALSE(mgr.load_stored_refresh_token().has_value());
}

TEST(CredentialManagerStorage, RefreshedTokenIsPersistedToo) {
    MemoryStorage storage;
    FixedDeviceId device;
    DefaultCredentialManager mgr;
    mgr.set_token_storage(&storage);
    mgr.set_device_id_provider(&device);
    mgr.store_token(make_token("r1", 100));
    mgr.set_refresh_fn([](std::string const&, std::function<void(TokenData const&)> ok,
                          std::function<void(std::string const&)>) {
        ok(make_token("r2", 100));
    });
    auto fresh = mgr.bearer_auth_rejected("access");
    EXPECT_EQ(fresh, "access");
    EXPECT_EQ(mgr.load_stored_refresh_token().value_or(""), "r2");
}

// ---------------------------------------------------------------------------
// Builder wiring
// ---------------------------------------------------------------------------

TEST(AccelByteConfigTokenStorage, WithTokenStorageIsWiredIntoDefaultCredentialManager) {
    auto storage_owned = std::make_unique<MemoryStorage>();
    auto* storage = storage_owned.get();
    auto device = std::make_unique<FixedDeviceId>();

    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s")
        .with_device_id_provider(std::move(device))
        .with_token_storage(std::move(storage_owned))
        .build();

    EXPECT_EQ(sdk->get_token_storage(), storage);
    sdk->get_credentials()->store_token(make_token("refresh-abc", 100));
    ASSERT_EQ(storage->items.count("default"), 1U);
    EXPECT_EQ(token_cipher::decode(storage->items["default"].encoded_refresh_token, "device-42").value(),
              "refresh-abc");
    EXPECT_EQ(sdk->get_credentials()->load_stored_refresh_token().value_or(""), "refresh-abc");
}

TEST(AccelByteConfigTokenStorage, DefaultStorageIsInMemory) {
    auto sdk = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s").build();
    ASSERT_NE(sdk->get_token_storage(), nullptr);
    EXPECT_NE(dynamic_cast<InMemoryTokenStorage*>(sdk->get_token_storage()), nullptr);
    sdk->get_credentials()->store_token(make_token("refresh-abc", 100));
    EXPECT_EQ(sdk->get_credentials()->load_stored_refresh_token().value_or(""), "refresh-abc");
}

TEST(AccelByteConfigTokenStorage, TwoDefaultInstancesDoNotShareTokens) {
    auto first = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s").build();
    auto second = AccelByteConfig{}
        .with_base_url("https://x.io").with_client_id("i").with_client_secret("s").build();
    first->get_credentials()->store_token(make_token("refresh-first", 100));
    EXPECT_FALSE(second->get_credentials()->load_stored_refresh_token().has_value());
}

// ---------------------------------------------------------------------------
// InMemoryTokenStorage
// ---------------------------------------------------------------------------

TEST(InMemoryTokenStorageTest, SaveThenLoadRoundTrips) {
    InMemoryTokenStorage storage;
    StoredTokenData data;
    data.encoded_refresh_token = "encoded";
    data.expires_at_unix       = 1234;
    storage.save("default", data);

    auto loaded = storage.load("default");
    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->encoded_refresh_token, "encoded");
    EXPECT_EQ(loaded->expires_at_unix, 1234);
}

TEST(InMemoryTokenStorageTest, LoadMissingKeyIsNullopt) {
    InMemoryTokenStorage storage;
    EXPECT_FALSE(storage.load("default").has_value());
}

TEST(InMemoryTokenStorageTest, SaveOverwritesSameKey) {
    InMemoryTokenStorage storage;
    StoredTokenData first;
    first.encoded_refresh_token = "one";
    StoredTokenData second;
    second.encoded_refresh_token = "two";
    storage.save("default", first);
    storage.save("default", second);
    EXPECT_EQ(storage.load("default")->encoded_refresh_token, "two");
}

TEST(InMemoryTokenStorageTest, RemoveDeletesOnlyThatKey) {
    InMemoryTokenStorage storage;
    StoredTokenData data;
    data.encoded_refresh_token = "encoded";
    storage.save("a", data);
    storage.save("b", data);
    storage.remove("a");
    EXPECT_FALSE(storage.load("a").has_value());
    EXPECT_TRUE(storage.load("b").has_value());
    storage.remove("missing");   // no-op, must not throw
}

TEST(InMemoryTokenStorageTest, TwoInstancesDoNotShareData) {
    InMemoryTokenStorage first;
    InMemoryTokenStorage second;
    StoredTokenData data;
    data.encoded_refresh_token = "encoded";
    first.save("default", data);
    EXPECT_FALSE(second.load("default").has_value());
}

TEST(InMemoryTokenStorageTest, ConcurrentSavesAndLoadsAreSafe) {
    InMemoryTokenStorage storage;
    constexpr int k_threads{4};
    static constexpr int k_iterations{500};
    std::vector<std::thread> workers;
    for (int t = 0; t < k_threads; ++t) {
        workers.emplace_back([&storage, t] {
            auto key = "key-" + std::to_string(t);
            for (int i = 0; i < k_iterations; ++i) {
                StoredTokenData data;
                data.encoded_refresh_token = std::to_string(i);
                storage.save(key, data);
                auto loaded = storage.load(key);
                EXPECT_TRUE(loaded.has_value());
                storage.remove(key);
            }
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }
}
