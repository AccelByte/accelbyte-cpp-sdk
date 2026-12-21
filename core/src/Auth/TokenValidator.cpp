// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/TokenValidator.h>

#include <accelbyte/SDK/Auth/Bloom.h>
#include <accelbyte/SDK/Auth/Permission.h>

#include <atomic>
#include <condition_variable>
#include <exception>
#include <future>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <utility>

namespace accelbyte {

namespace {

auto make_error(std::string message) -> Error {
    Error err;
    err.message = std::move(message);
    return err;
}

auto fail(Outcome outcome, std::string message) -> unexpected_t<ValidationError> {
    return unexpected(ValidationError{outcome, std::move(message)});
}

struct RevocationState {
    BloomFilter                                  filter;
    std::unordered_map<std::string, std::int64_t> users;
};

// Caches one source with a TTL and runs at most one provider call at a time: concurrent callers share the in-flight
// call. Failures are never stored. The call runs on its own thread under the fetch timeout, so it does not depend on
// any caller; the in-flight slot is always cleared when the call finishes or times out, even if the provider never
// returns (its thread is then left to finish on its own and its late result is dropped).
template <typename T>
class Cell {
public:
    using Fetch = std::function<Expected<T, Error>()>;

    struct Params {
        std::chrono::seconds                  ttl;
        std::chrono::seconds                  stale_grace;
        std::chrono::milliseconds             fetch_timeout;
        TokenValidatorOptions::Clock const*   now;
        IDebugger*                            log;
        std::string                           what;
    };

    auto get(Params const& p, Fetch const& fetch) -> Expected<T, std::string> {
        std::unique_lock<std::mutex> lock{mutex_};
        if (has_ && (*p.now)() - fetched_at_ < p.ttl) {
            return value_;
        }

        std::shared_ptr<Flight> flight = inflight_;
        ++joined_;
        if (!flight) {
            flight    = std::make_shared<Flight>();
            inflight_ = flight;
            lock.unlock();
            // Whatever happens, the flight must finish, or its waiters would wait for ever.
            Expected<T, Error> result = [&]() -> Expected<T, Error> {
                try {
                    return run(p, fetch);
                } catch (std::exception const& e) {
                    return unexpected(make_error(std::string{"provider call failed: "} + e.what()));
                } catch (...) {
                    return unexpected(make_error("provider call failed"));
                }
            }();
            lock.lock();
            if (result.has_value()) {
                value_      = result.value();
                has_        = true;
                fetched_at_ = (*p.now)();
                flight->ok  = true;
            } else {
                flight->error = result.error().message;
            }
            inflight_.reset();
            flight->done = true;
            flight_done_.notify_all();
        } else {
            flight_done_.wait(lock, [&flight]() { return flight->done; });
        }

        if (flight->ok) {
            return value_;
        }
        // The refresh failed: serve the stale value while age < ttl + stale_grace.
        auto const age = (*p.now)() - fetched_at_;
        if (has_ && age < p.ttl + p.stale_grace) {
            if (p.log != nullptr) {
                p.log->warn("refresh failed; serving stale cached value",
                    {LogField{"source", p.what},
                        LogField{"ageSeconds", std::to_string(std::chrono::duration_cast<std::chrono::seconds>(age).count())},
                        LogField{"error", flight->error}});
            }
            return value_;
        }
        return unexpected(flight->error);
    }

    // Callers that went past the cache (test observability).
    [[nodiscard]] auto joined() const -> std::size_t { return joined_.load(); }

private:
    struct Flight {
        bool        done{false};
        bool        ok{false};
        std::string error{};
    };

    // Runs the provider call on a detached thread and waits for it at most fetch_timeout.
    static auto run(Params const& p, Fetch const& fetch) -> Expected<T, Error> {
        auto promise = std::make_shared<std::promise<Expected<T, Error>>>();
        auto future  = promise->get_future();
        try {
            std::thread{[promise, fetch]() {
                try {
                    promise->set_value(fetch());
                } catch (std::exception const& e) {
                    promise->set_value(unexpected(make_error(std::string{"provider threw: "} + e.what())));
                } catch (...) {
                    promise->set_value(unexpected(make_error("provider threw")));
                }
            }}.detach();
        } catch (std::exception const& e) {
            return unexpected(make_error(std::string{"cannot start the provider call: "} + e.what()));
        }
        if (future.wait_for(p.fetch_timeout) != std::future_status::ready) {
            return unexpected(make_error("provider fetch timed out after "
                + std::to_string(p.fetch_timeout.count()) + " ms"));
        }
        return future.get();
    }

    std::mutex                          mutex_{};
    std::condition_variable             flight_done_{};
    T                                   value_{};
    bool                                has_{false};
    std::chrono::steady_clock::time_point fetched_at_{};
    std::shared_ptr<Flight>             inflight_{};
    std::atomic<std::size_t>            joined_{0};
};

template <typename T>
auto positive_or(T value, T fallback) -> T {
    return value.count() > 0 ? value : fallback;
}

} // namespace

auto outcome_name(Outcome outcome) -> std::string_view {
    switch (outcome) {
        case Outcome::Ok:                      return "Ok";
        case Outcome::Unauthenticated:         return "Unauthenticated";
        case Outcome::NamespaceMismatch:       return "NamespaceMismatch";
        case Outcome::InsufficientPermissions: return "InsufficientPermissions";
        case Outcome::TokenRevoked:            return "TokenRevoked";
        case Outcome::UserRevoked:             return "UserRevoked";
        case Outcome::Unavailable:             return "Unavailable";
    }
    return "Unauthenticated";
}

auto outcome_of(Expected<Claims, ValidationError> const& result) -> Outcome {
    return result.has_value() ? Outcome::Ok : result.error().outcome;
}

struct TokenValidator::Impl {
    Impl(JwtValidator jwt_in, Providers providers_in, TokenValidatorOptions options_in, std::shared_ptr<IDebugger> log_in)
        : jwt{std::move(jwt_in)}
        , providers{std::move(providers_in)}
        , options{std::move(options_in)}
        , log{std::move(log_in)}
    {
        options.revocation_ttl        = positive_or(options.revocation_ttl, std::chrono::seconds{300});
        options.role_permission_ttl   = positive_or(options.role_permission_ttl, std::chrono::seconds{3600});
        options.namespace_context_ttl = positive_or(options.namespace_context_ttl, std::chrono::seconds{3600});
        options.stale_grace           = positive_or(options.stale_grace, std::chrono::seconds{600});
        options.fetch_timeout         = positive_or(options.fetch_timeout, std::chrono::milliseconds{30000});
        if (!options.now) {
            options.now = []() { return std::chrono::steady_clock::now(); };
        }
    }

    JwtValidator                                    jwt;
    Providers                                       providers;
    TokenValidatorOptions                           options;
    std::shared_ptr<IDebugger>                      log;
    Cell<std::shared_ptr<RevocationState const>>    revocation{};
    std::mutex                                      cells_mutex{};
    std::map<std::string, std::unique_ptr<Cell<std::vector<Permission>>>> roles{};
    std::map<std::string, std::unique_ptr<Cell<NamespaceContext>>>        namespace_contexts{};

    template <typename T>
    auto params(std::chrono::seconds ttl, std::string what) const -> typename Cell<T>::Params {
        return typename Cell<T>::Params{ttl, options.stale_grace, options.fetch_timeout, &options.now, log.get(), std::move(what)};
    }

    void warn(std::string const& message, std::vector<LogField> const& fields) const {
        if (log) {
            log->warn(message, fields);
        }
    }

    auto validate(std::string const& token, ValidateOptions const& call) -> Expected<Claims, ValidationError>;
    auto check_revocation(ProviderContext const& context, std::string const& token, Claims const& claims)
        -> std::optional<ValidationError>;
    auto check_permission(ProviderContext const& context, Claims const& claims, ValidateOptions const& call)
        -> std::optional<ValidationError>;
    auto role_permissions(ProviderContext const& context, std::string const& namespace_name, std::string const& role_id)
        -> Expected<std::vector<Permission>, std::string>;
    auto namespace_context(ProviderContext const& context, std::string const& namespace_name)
        -> Expected<NamespaceContext, std::string>;
};

auto TokenValidator::Impl::validate(std::string const& token, ValidateOptions const& call)
    -> Expected<Claims, ValidationError> {
    ProviderContext const context{call.additional_headers};

    auto verified = jwt.validate_claims(token);
    if (verified.has_error()) {
        return fail(Outcome::Unauthenticated, verified.error().message());
    }
    Claims const& claims = verified.value();

    if (!options.expected_issuer.empty() && claims.issuer != options.expected_issuer) {
        return fail(Outcome::Unauthenticated, "issuer does not match the expected issuer");
    }
    if (!options.expected_audience.empty()) {
        bool found = false;
        for (auto const& aud : claims.audience) {
            if (aud == options.expected_audience) {
                found = true;
                break;
            }
        }
        if (!found) {
            return fail(Outcome::Unauthenticated, "audience does not contain '" + options.expected_audience + "'");
        }
    }

    if (options.require_permissions_claim && !claims.has_permissions_claim) {
        return fail(Outcome::Unauthenticated, "token is not an access token (no permissions claim)");
    }

    if (auto revoked = check_revocation(context, token, claims); revoked.has_value()) {
        return unexpected(std::move(*revoked));
    }

    if (!claims.extend_namespace.empty() && !call.namespace_name.empty() && claims.extend_namespace != call.namespace_name) {
        return fail(Outcome::NamespaceMismatch, "token extend_namespace '" + claims.extend_namespace
            + "' differs from server namespace '" + call.namespace_name + "'");
    }

    if (call.permission.has_value() && !call.permission->resource.empty()) {
        if (auto denied = check_permission(context, claims, call); denied.has_value()) {
            return unexpected(std::move(*denied));
        }
    }
    return claims;
}

auto TokenValidator::Impl::check_revocation(ProviderContext const& context, std::string const& token, Claims const& claims)
    -> std::optional<ValidationError> {
    auto const revocation_provider = providers.revocation;
    auto state = revocation.get(params<std::shared_ptr<RevocationState const>>(options.revocation_ttl, "revocation list"),
        [revocation_provider, context]() -> Expected<std::shared_ptr<RevocationState const>, Error> {
            if (!revocation_provider) {
                return unexpected(make_error("no revocation list provider configured"));
            }
            auto list = revocation_provider->get(context);
            if (list.has_error()) {
                return unexpected(list.error());
            }
            auto filter = BloomFilter::create(list.value().filter.m, list.value().filter.k, list.value().filter.bits);
            if (filter.has_error()) {
                return unexpected(filter.error());
            }
            std::unordered_map<std::string, std::int64_t> users;
            for (auto const& user : list.value().revoked_users) {
                auto const it = users.find(user.id);
                if (it == users.end() || user.revoked_at > it->second) {
                    users[user.id] = user.revoked_at;
                }
            }
            return std::make_shared<RevocationState const>(RevocationState{std::move(filter.value()), std::move(users)});
        });
    if (state.has_error()) {
        if (options.failure_policy == FailurePolicy::FailOpen) {
            warn("revocation list unavailable; failing open (token not checked for revocation)",
                {LogField{"error", state.error()}});
            return std::nullopt;
        }
        return ValidationError{Outcome::Unavailable, "revocation list: " + state.error()};
    }
    if (state.value()->filter.might_contain(token)) {
        return ValidationError{Outcome::TokenRevoked, "token is revoked"};
    }
    if (!claims.subject.empty()) {
        auto const it = state.value()->users.find(claims.subject);
        if (it != state.value()->users.end() && it->second >= claims.issued_at) {
            return ValidationError{Outcome::UserRevoked, "user is revoked"};
        }
    }
    return std::nullopt;
}

auto TokenValidator::Impl::role_permissions(
    ProviderContext const& context, std::string const& namespace_name, std::string const& role_id)
    -> Expected<std::vector<Permission>, std::string> {
    bool const  global = namespace_name == "*";
    std::string key    = global ? "role:" + role_id : "override:" + namespace_name + ":" + role_id;
    Cell<std::vector<Permission>>* cell = nullptr;
    {
        std::lock_guard<std::mutex> lock{cells_mutex};
        auto& slot = roles[key];
        if (!slot) {
            slot = std::make_unique<Cell<std::vector<Permission>>>();
        }
        cell = slot.get();
    }
    auto const roles_provider = providers.roles;
    return cell->get(params<std::vector<Permission>>(options.role_permission_ttl, "role " + key),
        [roles_provider, context, global, namespace_name, role_id]() -> Expected<std::vector<Permission>, Error> {
            if (!roles_provider) {
                return unexpected(make_error("no role permission provider configured"));
            }
            return global ? roles_provider->get_role(context, role_id)
                          : roles_provider->get_role_override(context, namespace_name, role_id);
        });
}

auto TokenValidator::Impl::namespace_context(ProviderContext const& context, std::string const& namespace_name)
    -> Expected<NamespaceContext, std::string> {
    Cell<NamespaceContext>* cell = nullptr;
    {
        std::lock_guard<std::mutex> lock{cells_mutex};
        auto& slot = namespace_contexts[namespace_name];
        if (!slot) {
            slot = std::make_unique<Cell<NamespaceContext>>();
        }
        cell = slot.get();
    }
    auto const contexts_provider = providers.namespace_contexts;
    return cell->get(params<NamespaceContext>(options.namespace_context_ttl, "namespace context " + namespace_name),
        [contexts_provider, context, namespace_name]() -> Expected<NamespaceContext, Error> {
            if (!contexts_provider) {
                return unexpected(make_error("no namespace context provider configured"));
            }
            return contexts_provider->get(context, namespace_name);
        });
}

auto TokenValidator::Impl::check_permission(ProviderContext const& context, Claims const& claims, ValidateOptions const& call)
    -> std::optional<ValidationError> {
    if (claims.namespace_name.empty()) {
        return ValidationError{Outcome::InsufficientPermissions, "token namespace is empty"};
    }
    std::string const wanted = replace_resource(call.permission->resource, call.namespace_name, call.user_id);
    std::int64_t const action = call.permission->action;
    // The userId option is the only source for {userId} in the requested resource; an unresolved placeholder must
    // never match (not even a grant holding the same text).
    if (wanted.find("{userId}") != std::string::npos) {
        return ValidationError{Outcome::InsufficientPermissions,
            "requested resource " + wanted + " still contains {userId}; no userId option given"};
    }
    bool const fail_open = options.failure_policy == FailurePolicy::FailOpen;

    std::map<std::string, NamespaceContext> contexts;
    auto nc = namespace_context(context, claims.namespace_name);
    if (nc.has_error()) {
        if (!fail_open) {
            return ValidationError{Outcome::Unavailable, "namespace context '" + claims.namespace_name + "': " + nc.error()};
        }
        // As in Go v1 a failed context lookup fails the whole permission check; fail-open never grants.
        warn("namespace context unavailable; permission denied (fail-open never grants)",
            {LogField{"namespace", claims.namespace_name}, LogField{"error", nc.error()}});
        return ValidationError{Outcome::InsufficientPermissions,
            "namespace context '" + claims.namespace_name + "': " + nc.error()};
    }
    contexts[claims.namespace_name] = nc.value();

    if (match_permissions(claims.permissions, wanted, action, contexts)) {
        return std::nullopt;
    }

    bool        unavailable = false;
    std::string last_error;
    auto collect = [&](std::vector<Permission>& all, std::string const& lookup_namespace, std::string const& role_id,
                       std::string const& fill_namespace) {
        auto perms = role_permissions(context, lookup_namespace, role_id);
        if (perms.has_error()) {
            unavailable = true;
            last_error  = perms.error();
            warn("role permissions unavailable; role contributes no grant",
                {LogField{"role", role_id}, LogField{"error", perms.error()}});
            return;
        }
        for (auto const& p : perms.value()) {
            all.push_back(Permission{replace_resource(p.resource, fill_namespace, claims.subject), p.action});
        }
    };

    // Entries need a subject (client-credentials tokens have none).
    if (!claims.subject.empty() && !claims.namespace_roles.empty()) {
        std::vector<Permission> all;
        for (auto const& nr : claims.namespace_roles) {
            std::string lookup = nr.namespace_name;
            if (!lookup.empty() && lookup.back() == '-') {
                lookup.pop_back();
            }
            collect(all, lookup, nr.role_id, nr.namespace_name);
        }
        if (match_permissions(all, wanted, action, contexts)) {
            return std::nullopt;
        }
    }

    if (!claims.roles.empty()) {
        std::vector<Permission> all;
        for (auto const& id : claims.roles) {
            collect(all, claims.namespace_name, id, claims.namespace_name);
        }
        if (match_permissions(all, wanted, action, contexts)) {
            return std::nullopt;
        }
    }

    if (unavailable && !fail_open) {
        return ValidationError{Outcome::Unavailable, "role permissions: " + last_error};
    }
    return ValidationError{Outcome::InsufficientPermissions,
        "permission " + wanted + " (action " + std::to_string(action) + ") not granted"};
}

TokenValidator::TokenValidator(
    JwtValidator jwt, Providers providers, TokenValidatorOptions options, std::shared_ptr<IDebugger> log)
    : impl_{std::make_unique<Impl>(std::move(jwt), std::move(providers), std::move(options), std::move(log))}
{
}

TokenValidator::TokenValidator(TokenValidator&&) noexcept                    = default;
auto TokenValidator::operator=(TokenValidator&&) noexcept -> TokenValidator& = default;
TokenValidator::~TokenValidator()                                            = default;

auto TokenValidator::validate(std::string const& token, ValidateOptions const& options) const
    -> Expected<Claims, ValidationError> {
    try {
        return impl_->validate(token, options);
    } catch (std::exception const& e) {
        return fail(Outcome::Unavailable, std::string{"unexpected failure while validating the token: "} + e.what());
    } catch (...) {
        return fail(Outcome::Unavailable, "unexpected failure while validating the token");
    }
}

auto TokenValidator::revocation_joined_for_testing() const -> std::size_t {
    return impl_->revocation.joined();
}

} // namespace accelbyte
