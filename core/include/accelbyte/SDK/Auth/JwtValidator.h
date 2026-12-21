// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_AUTH_JWTVALIDATOR_H_
#define ACCELBYTE_SDK_AUTH_JWTVALIDATOR_H_

#include <accelbyte/SDK/Auth/Claims.h>
#include <accelbyte/SDK/Types/Error.h>
#include <accelbyte/SDK/Types/Expected.h>

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace accelbyte {

// Client-side RS256 validation of a freshly granted access token (Porting Guide section 19). The login
// wrappers run it before the token is stored; token refresh never does.

enum class JwtFailureKind {
    MalformedJwt,       // not 3 parts, undecodable header or payload, no kid, no exp
    AlgorithmMismatch,  // alg is not RS256 (checked before any RSA work)
    SignatureMismatch,  // signature does not verify against the JWKS key
    TokenExpired,       // exp is not in the future
    ClockSkewViolation, // iat is more than 10 s in the future
    KeyUnavailable,     // JWKS could not be fetched, or has no key for the kid
};

struct JwtFailure {
    JwtFailureKind kind{JwtFailureKind::MalformedJwt};
    std::string    detail{};

    [[nodiscard]] auto message() const -> std::string;
};

struct JwtClaims {
    int64_t                exp{0};
    std::optional<int64_t> iat{};
};

// One RSA signing key of the JWKS (kty=RSA, use=sig, kid present). n and e are Base64URL.
struct JsonWebKey {
    std::string kid{};
    std::string n{};
    std::string e{};
};

using JwksFetcher = std::function<Expected<std::vector<JsonWebKey>, Error>()>;

// Keys of a JWKS endpoint, kept for the life of the process (no TTL).
//
// The token's kid is read before its signature is verified, so it is attacker-controlled. Lookup rules:
//   - A kid longer than kMaxKidLength is rejected without a fetch.
//   - The first lookup of a cold cache fetches. After that, a kid miss triggers a refetch at most once per miss
//     interval (30 s by default); a rotated key therefore resolves within that interval. A failed refetch does not
//     use up the window.
//   - Concurrent lookups share one in-flight fetch: a miss that arrives while a fetch runs waits for it and re-reads
//     the key set; a key that is already cached never waits.
//   - Unknown kids are not remembered, so memory does not grow with forged kids.
class JwksCache {
public:
    using MonotonicClock = std::function<std::chrono::steady_clock::time_point()>;

    static constexpr std::size_t kMaxKidLength = 256;

    // miss_interval: the minimum time between two kid-miss-triggered refetches. now: injectable clock for tests.
    explicit JwksCache(std::chrono::seconds miss_interval = std::chrono::seconds{30}, MonotonicClock now = {});
    JwksCache(JwksCache const&)                  = delete;
    JwksCache(JwksCache&&)                       = delete;
    auto operator=(JwksCache const&) -> JwksCache& = delete;
    auto operator=(JwksCache&&)      -> JwksCache& = delete;
    ~JwksCache()                                 = default;

    [[nodiscard]] auto find(std::string const& kid, JwksFetcher const& fetch)
        -> Expected<JsonWebKey, Error>;

    // Number of cached keys (diagnostics and tests).
    [[nodiscard]] auto key_count() const -> std::size_t;

    // The process-wide cache of one IAM base URL.
    [[nodiscard]] static auto for_base_url(std::string const& base_url) -> std::shared_ptr<JwksCache>;

private:
    // One running fetch; waiters hold a reference and read the outcome once `done`.
    struct Flight {
        bool                 done{false};
        std::optional<Error> error{};
    };

    std::chrono::seconds                 miss_interval_;
    MonotonicClock                       now_;
    mutable std::mutex                   mutex_{};
    std::condition_variable              flight_done_{};
    std::map<std::string, JsonWebKey>    keys_{};
    bool                                 loaded_{false};           // a fetch succeeded at least once
    bool                                 window_taken_{false};     // a kid-miss refetch happened
    std::chrono::steady_clock::time_point last_miss_fetch_{};
    std::shared_ptr<Flight>              inflight_{};
};

// Parses a JWKS document; keeps entries with kty=RSA, use=sig and a kid. `alg` is never filtered on.
[[nodiscard]] auto parse_jwks(std::string const& json) -> std::vector<JsonWebKey>;

class JwtValidator {
public:
    using Clock = std::function<int64_t()>; // seconds since the Unix epoch

    explicit JwtValidator(std::shared_ptr<JwksCache> cache, JwksFetcher fetch, Clock now = {});

    // Steps of the spec, in order: format, header, alg, kid, signature, payload, exp present, exp in the
    // future, iat skew.
    [[nodiscard]] auto validate(std::string const& token) const -> Expected<JwtClaims, JwtFailure>;

    // The same verification, returning every claim of the payload (the token validator needs them). A payload that
    // verifies but cannot be decoded into Claims (a wrongly typed claim) is MalformedJwt.
    [[nodiscard]] auto validate_claims(std::string const& token) const -> Expected<Claims, JwtFailure>;

private:
    struct Verified {
        JwtClaims   claims{};
        std::string payload_json{};
    };
    [[nodiscard]] auto verify(std::string const& token) const -> Expected<Verified, JwtFailure>;

    std::shared_ptr<JwksCache> cache_{};
    JwksFetcher                fetch_{};
    Clock                      now_{};
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_AUTH_JWTVALIDATOR_H_
