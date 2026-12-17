// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_SDK_TYPES_EXPECTED_H_
#define ACCELBYTE_SDK_TYPES_EXPECTED_H_

#include <cassert>
#include <variant>
#include <utility>

namespace accelbyte {

// Tag type for constructing Expected in the error state.
template<typename E>
struct unexpected_t {
    E value;
    explicit unexpected_t(E v) : value(std::move(v)) {}
};

template<typename E>
[[nodiscard]] auto unexpected(E e) -> unexpected_t<E> {
    return unexpected_t<E>{std::move(e)};
}

// Expected<T, E> — holds either a value (T) or an error (E), never both, never neither.
// Default construction is deleted — every Expected must be constructed from a value or
// unexpected(E). This enforces the two-state invariant at compile time.
//
// std::monostate is used as the uninitialized sentinel in the variant to prevent the
// impossible state where both T and E are active simultaneously, but it is never
// observable to callers — construction from monostate is private and unused.
template<typename T, typename E>
class Expected {
public:
    // Construct in value state.
    Expected(T value) : storage_(std::in_place_index<1>, std::move(value)) {}   // NOLINT(google-explicit-constructor)

    // Construct in error state.
    Expected(unexpected_t<E> err) : storage_(std::in_place_index<2>, std::move(err.value)) {}  // NOLINT(google-explicit-constructor)

    Expected(Expected const&)                    = default;
    Expected(Expected&&)                         = default;
    auto operator=(Expected const&) -> Expected& = default;
    auto operator=(Expected&&)      -> Expected& = default;
    ~Expected()                                  = default;

    Expected() = delete;

    // True when holding a value.
    [[nodiscard]] explicit operator bool() const noexcept {
        return std::holds_alternative<T>(storage_);
    }

    [[nodiscard]] auto has_value() const noexcept -> bool {
        return std::holds_alternative<T>(storage_);
    }

    [[nodiscard]] auto has_error() const noexcept -> bool {
        return std::holds_alternative<E>(storage_);
    }

    // Access value — asserts in debug if in error state.
    [[nodiscard]] auto value() & -> T& {
        assert(has_value() && "Expected::value() called on error state");
        return std::get<T>(storage_);
    }

    [[nodiscard]] auto value() const& -> T const& {
        assert(has_value() && "Expected::value() called on error state");
        return std::get<T>(storage_);
    }

    [[nodiscard]] auto value() && -> T {
        assert(has_value() && "Expected::value() called on error state");
        return std::get<T>(std::move(storage_));
    }

    // Access error — asserts in debug if in value state.
    [[nodiscard]] auto error() & -> E& {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(storage_);
    }

    [[nodiscard]] auto error() const& -> E const& {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(storage_);
    }

    [[nodiscard]] auto error() && -> E {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(std::move(storage_));
    }

private:
    // Index 0: monostate (compile-time guard — never constructed externally)
    // Index 1: T (value state)
    // Index 2: E (error state)
    std::variant<std::monostate, T, E> storage_;
};

// Partial specialization for void-returning operations.
// No value() method — success is indicated by operator bool() / has_value() alone.
// Uses a private success_t tag in slot 1 to avoid duplicate monostate entries
// (std::holds_alternative<monostate> would be ambiguous with two monostate slots).
template<typename E>
class Expected<void, E> {
private:
    struct success_t {};

public:
    Expected() : storage_(std::in_place_index<1>, success_t{}) {}

    Expected(unexpected_t<E> err) : storage_(std::in_place_index<2>, std::move(err.value)) {}  // NOLINT(google-explicit-constructor)

    Expected(Expected const&)                    = default;
    Expected(Expected&&)                         = default;
    auto operator=(Expected const&) -> Expected& = default;
    auto operator=(Expected&&)      -> Expected& = default;
    ~Expected()                                  = default;

    [[nodiscard]] explicit operator bool() const noexcept {
        return std::holds_alternative<success_t>(storage_);
    }

    [[nodiscard]] auto has_value() const noexcept -> bool {
        return std::holds_alternative<success_t>(storage_);
    }

    [[nodiscard]] auto has_error() const noexcept -> bool {
        return std::holds_alternative<E>(storage_);
    }

    [[nodiscard]] auto error() & -> E& {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(storage_);
    }

    [[nodiscard]] auto error() const& -> E const& {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(storage_);
    }

    [[nodiscard]] auto error() && -> E {
        assert(has_error() && "Expected::error() called on value state");
        return std::get<E>(std::move(storage_));
    }

private:
    // Index 0: monostate (compile-time guard — never constructed externally)
    // Index 1: success_t (value/success state — distinct tag, avoids duplicate monostate)
    // Index 2: E (error state)
    std::variant<std::monostate, success_t, E> storage_;
};

} // namespace accelbyte

#endif // !ACCELBYTE_SDK_TYPES_EXPECTED_H_
