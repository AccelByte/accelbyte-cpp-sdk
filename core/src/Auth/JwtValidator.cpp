// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/JwtValidator.h>

#include "Base64Url.h"

#include <mbedtls/rsa.h>
#include <mbedtls/sha256.h>
#include <nlohmann/json.hpp>

#include <chrono>
#include <cstdint>
#include <limits>
#include <optional>

namespace accelbyte {

namespace {

constexpr int64_t kMaxIatSkewSeconds = 10;
constexpr std::size_t kMinRsaModulusBytes = 256;  // 2048 bits

// A JSON integer claim in the int64 range. Floats and out-of-range unsigned values are rejected (a double cast
// outside the range is undefined behaviour, an unsigned above 2^63 would wrap).
auto read_int64_claim(nlohmann::json const& value) -> std::optional<int64_t> {
    if (value.is_number_unsigned()) {
        auto const u = value.get<std::uint64_t>();
        if (u > static_cast<std::uint64_t>(std::numeric_limits<int64_t>::max())) {
            return std::nullopt;
        }
        return static_cast<int64_t>(u);
    }
    if (value.is_number_integer()) {
        return value.get<int64_t>();
    }
    return std::nullopt;
}

// Bytes of the modulus without leading zero bytes.
auto modulus_bytes(std::string const& n) -> std::size_t {
    std::size_t skip = 0;
    while (skip < n.size() && n[skip] == '\0') {
        ++skip;
    }
    return n.size() - skip;
}

auto base64url_decode(std::string const& in) -> std::optional<std::string> {
    return detail::base64url_decode(in);
}

// Unpadded base64url with the URL-safe alphabet, the canonical spelling.
auto base64url_encode(std::string const& in) -> std::string {
    static constexpr char kAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    std::string           out;
    out.reserve((in.size() * 4 + 2) / 3);
    std::uint32_t acc  = 0;
    int           bits = 0;
    for (unsigned char c : in) {
        acc = ((acc << 8) | c) & 0xFFFFU;
        bits += 8;
        while (bits >= 6) {
            bits -= 6;
            out.push_back(kAlphabet[(acc >> bits) & 0x3F]);
        }
    }
    if (bits > 0) {
        out.push_back(kAlphabet[(acc << (6 - bits)) & 0x3F]);
    }
    return out;
}

auto fail(JwtFailureKind kind, std::string detail) -> unexpected_t<JwtFailure> {
    return unexpected(JwtFailure{kind, std::move(detail)});
}

// SHA-256 + PKCS#1 v1.5 verification with the key's modulus and exponent.
auto verify_rs256(JsonWebKey const& key, std::string const& signing_input, std::string const& signature) -> bool {
    auto n = base64url_decode(key.n);
    auto e = base64url_decode(key.e);
    if (!n || !e || n->empty() || e->empty()) {
        return false;
    }
    mbedtls_rsa_context rsa;
    mbedtls_rsa_init(&rsa);
    bool ok = false;
    do {
        if (mbedtls_rsa_import_raw(&rsa,
                reinterpret_cast<unsigned char const*>(n->data()), n->size(), nullptr, 0, nullptr, 0, nullptr, 0,
                reinterpret_cast<unsigned char const*>(e->data()), e->size()) != 0) {
            break;
        }
        if (mbedtls_rsa_complete(&rsa) != 0 || mbedtls_rsa_check_pubkey(&rsa) != 0) {
            break;
        }
        if (signature.size() != mbedtls_rsa_get_len(&rsa)) {
            break;
        }
        unsigned char hash[32];
        if (mbedtls_sha256(reinterpret_cast<unsigned char const*>(signing_input.data()), signing_input.size(), hash, 0) != 0) {
            break;
        }
        ok = mbedtls_rsa_pkcs1_verify(&rsa, MBEDTLS_MD_SHA256, sizeof(hash), hash,
                 reinterpret_cast<unsigned char const*>(signature.data())) == 0;
    } while (false);
    mbedtls_rsa_free(&rsa);
    return ok;
}

auto split3(std::string const& token) -> std::optional<std::array<std::string, 3>> {
    std::array<std::string, 3> parts;
    std::size_t                start = 0;
    for (int i = 0; i < 3; ++i) {
        auto dot = token.find('.', start);
        if (i < 2) {
            if (dot == std::string::npos) {
                return std::nullopt;
            }
            parts[static_cast<std::size_t>(i)] = token.substr(start, dot - start);
            start = dot + 1;
        } else {
            if (dot != std::string::npos) {
                return std::nullopt;
            }
            parts[2] = token.substr(start);
        }
    }
    return parts;
}

} // namespace

auto JwtFailure::message() const -> std::string {
    char const* name = "MalformedJwt";
    switch (kind) {
        case JwtFailureKind::MalformedJwt:       name = "MalformedJwt"; break;
        case JwtFailureKind::AlgorithmMismatch:  name = "AlgorithmMismatch"; break;
        case JwtFailureKind::SignatureMismatch:  name = "SignatureMismatch"; break;
        case JwtFailureKind::TokenExpired:       name = "TokenExpired"; break;
        case JwtFailureKind::ClockSkewViolation: name = "ClockSkewViolation"; break;
        case JwtFailureKind::KeyUnavailable:     name = "KeyUnavailable"; break;
    }
    return std::string{"access token failed JWT validation: "} + name + (detail.empty() ? "" : " (" + detail + ")");
}

auto parse_jwks(std::string const& json) -> std::vector<JsonWebKey> {
    std::vector<JsonWebKey> keys;
    auto doc = nlohmann::json::parse(json, nullptr, false);
    if (doc.is_discarded() || !doc.contains("keys") || !doc.at("keys").is_array()) {
        return keys;
    }
    for (auto const& k : doc.at("keys")) {
        auto str = [&](char const* name) -> std::string {
            return k.contains(name) && k.at(name).is_string() ? k.at(name).get<std::string>() : std::string{};
        };
        if (str("kty") != "RSA" || str("use") != "sig" || str("kid").empty()) {
            continue;
        }
        auto const n = base64url_decode(str("n"));
        if (!n || modulus_bytes(*n) < kMinRsaModulusBytes) {
            continue;  // a key under 2048 bits is never loaded
        }
        keys.push_back(JsonWebKey{str("kid"), str("n"), str("e")});
    }
    return keys;
}

JwksCache::JwksCache(std::chrono::seconds miss_interval, MonotonicClock now)
    : miss_interval_{miss_interval}
    , now_{std::move(now)}
{
    if (!now_) {
        now_ = []() { return std::chrono::steady_clock::now(); };
    }
}

auto JwksCache::key_count() const -> std::size_t {
    std::lock_guard<std::mutex> lock{mutex_};
    return keys_.size();
}

auto JwksCache::find(std::string const& kid, JwksFetcher const& fetch) -> Expected<JsonWebKey, Error> {
    auto not_found = [&kid]() {
        Error err;
        err.message = "no JWKS key for the token key id";  // the kid is attacker-controlled: never echoed
        return unexpected(std::move(err));
    };
    if (kid.size() > kMaxKidLength) {
        Error err;
        err.message = "JWKS key id too long (" + std::to_string(kid.size()) + " chars)";
        return unexpected(std::move(err));
    }

    std::unique_lock<std::mutex> lock{mutex_};
    if (auto const hit = keys_.find(kid); hit != keys_.end()) {
        return hit->second;
    }

    if (inflight_) {
        // A fetch is running: wait for it, then re-read the key set it produced.
        auto const flight = inflight_;
        flight_done_.wait(lock, [&flight]() { return flight->done; });
        if (flight->error.has_value()) {
            return unexpected(*flight->error);
        }
        if (auto const hit = keys_.find(kid); hit != keys_.end()) {
            return hit->second;
        }
        return not_found();
    }

    // We are the fetcher. On a loaded cache this is a kid miss: at most one refetch per interval.
    bool                                   took_window = false;
    bool                                   prev_taken  = window_taken_;
    std::chrono::steady_clock::time_point  prev_time   = last_miss_fetch_;
    if (loaded_) {
        auto const now = now_();
        if (window_taken_ && now - last_miss_fetch_ < miss_interval_) {
            return not_found();
        }
        window_taken_     = true;
        last_miss_fetch_  = now;
        took_window       = true;
    }
    auto flight = std::make_shared<Flight>();
    inflight_   = flight;
    lock.unlock();

    Expected<std::vector<JsonWebKey>, Error> fetched = [&]() -> Expected<std::vector<JsonWebKey>, Error> {
        try {
            return fetch();
        } catch (std::exception const& e) {
            Error err;
            err.message = std::string{"JWKS fetch threw: "} + e.what();
            return unexpected(std::move(err));
        } catch (...) {
            Error err;
            err.message = "JWKS fetch threw";
            return unexpected(std::move(err));
        }
    }();

    lock.lock();
    inflight_.reset();
    if (fetched.has_error()) {
        if (took_window) {
            // A failed refetch (transient outage) must not block a valid new kid for the whole interval.
            window_taken_    = prev_taken;
            last_miss_fetch_ = prev_time;
        }
        flight->error = fetched.error();
        flight->done  = true;
        flight_done_.notify_all();
        return unexpected(fetched.error());
    }
    if (fetched.value().empty()) {
        // A 2xx answer without a single usable key is an outage, not a new key set: keep what we have.
        Error err;
        err.message = "JWKS answer holds no usable key";
        if (took_window) {
            window_taken_    = prev_taken;
            last_miss_fetch_ = prev_time;
        }
        flight->error = err;
        flight->done  = true;
        flight_done_.notify_all();
        return unexpected(std::move(err));
    }
    keys_.clear();
    for (auto const& key : fetched.value()) {
        keys_[key.kid] = key;
    }
    loaded_       = true;
    flight->done  = true;
    flight_done_.notify_all();
    if (auto const hit = keys_.find(kid); hit != keys_.end()) {
        return hit->second;
    }
    return not_found();
}

auto JwksCache::for_base_url(std::string const& base_url) -> std::shared_ptr<JwksCache> {
    static std::mutex                                     registry_mutex;
    static std::map<std::string, std::shared_ptr<JwksCache>> registry;
    std::lock_guard<std::mutex> lock{registry_mutex};
    auto& slot = registry[base_url];
    if (!slot) {
        slot = std::make_shared<JwksCache>();
    }
    return slot;
}

JwtValidator::JwtValidator(std::shared_ptr<JwksCache> cache, JwksFetcher fetch, Clock now)
    : cache_{std::move(cache)}
    , fetch_{std::move(fetch)}
    , now_{std::move(now)}
{
    if (!now_) {
        now_ = []() -> int64_t {
            return std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
        };
    }
}

auto JwtValidator::verify(std::string const& token) const -> Expected<Verified, JwtFailure> {
    auto parts = split3(token);
    if (!parts) {
        return fail(JwtFailureKind::MalformedJwt, "expected 3 dot-separated parts");
    }

    auto header_json = base64url_decode((*parts)[0]);
    auto header      = header_json ? nlohmann::json::parse(*header_json, nullptr, false) : nlohmann::json{};
    if (!header_json || header.is_discarded() || !header.is_object()) {
        return fail(JwtFailureKind::MalformedJwt, "undecodable header");
    }
    auto alg = header.contains("alg") && header.at("alg").is_string() ? header.at("alg").get<std::string>() : std::string{};
    if (alg != "RS256") {
        return fail(JwtFailureKind::AlgorithmMismatch, alg.empty() ? "no alg" : "unsupported alg");
    }
    auto kid = header.contains("kid") && header.at("kid").is_string() ? header.at("kid").get<std::string>() : std::string{};
    if (kid.empty()) {
        return fail(JwtFailureKind::MalformedJwt, "missing kid");
    }

    auto key = cache_->find(kid, fetch_);
    if (key.has_error()) {
        return fail(JwtFailureKind::KeyUnavailable, key.error().message);
    }
    // The lenient decoder ignores spare bits, padding and the alphabet mix, so one signature has several spellings, all
    // verifying. Revocation hashes the raw token text: accept only the canonical spelling.
    auto signature = base64url_decode((*parts)[2]);
    if (!signature || base64url_encode(*signature) != (*parts)[2] || !verify_rs256(key.value(), (*parts)[0] + "." + (*parts)[1], *signature)) {
        return fail(JwtFailureKind::SignatureMismatch, "");
    }

    auto payload_json = base64url_decode((*parts)[1]);
    auto payload      = payload_json ? nlohmann::json::parse(*payload_json, nullptr, false) : nlohmann::json{};
    if (!payload_json || payload.is_discarded() || !payload.is_object()) {
        return fail(JwtFailureKind::MalformedJwt, "undecodable payload");
    }
    if (!payload.contains("exp") || !payload.at("exp").is_number()) {
        return fail(JwtFailureKind::MalformedJwt, "Missing exp claim");
    }
    auto const exp_value = read_int64_claim(payload.at("exp"));
    if (!exp_value) {
        return fail(JwtFailureKind::MalformedJwt, "exp is not an integer in range");
    }
    Verified verified;
    verified.payload_json = *payload_json;
    JwtClaims& claims     = verified.claims;
    claims.exp = *exp_value;
    auto const now = now_();
    if (claims.exp <= now) {
        return fail(JwtFailureKind::TokenExpired, "exp=" + std::to_string(claims.exp));
    }
    if (payload.contains("iat") && payload.at("iat").is_number()) {
        claims.iat = read_int64_claim(payload.at("iat"));
        if (!claims.iat) {
            return fail(JwtFailureKind::MalformedJwt, "iat is not an integer in range");
        }
        if (*claims.iat > now + kMaxIatSkewSeconds) {
            return fail(JwtFailureKind::ClockSkewViolation, "iat=" + std::to_string(*claims.iat));
        }
    }
    return verified;
}

auto JwtValidator::validate(std::string const& token) const -> Expected<JwtClaims, JwtFailure> {
    auto verified = verify(token);
    if (verified.has_error()) {
        return unexpected(verified.error());
    }
    return verified.value().claims;
}

auto JwtValidator::validate_claims(std::string const& token) const -> Expected<Claims, JwtFailure> {
    auto verified = verify(token);
    if (verified.has_error()) {
        return unexpected(verified.error());
    }
    auto claims = parse_claims_json(verified.value().payload_json);
    if (claims.has_error()) {
        return fail(JwtFailureKind::MalformedJwt, claims.error().message);
    }
    return claims.value();
}

} // namespace accelbyte
