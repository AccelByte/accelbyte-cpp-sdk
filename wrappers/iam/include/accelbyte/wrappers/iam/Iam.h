// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#ifndef ACCELBYTE_WRAPPERS_IAM_IAM_H_
#define ACCELBYTE_WRAPPERS_IAM_IAM_H_

// wrappers
#include <accelbyte/wrappers/iam/OAuth2Wrapper.h>

// AccelByte SDK
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::wrappers {

/// Easy-path accessor for the IAM service.
///
/// Hands out an OAuth2Wrapper (see oauth2()) and owns the optional automatic token-refresh
/// wiring on the credential manager.
///
/// @warning Lifetime: the `IAccelByteInstance*` passed to the constructor must outlive this object
///          AND all futures it returns. This matches the existing core contract on
///          AccelByteInstance (see AccelByteInstance.h line 23). No shared ownership is assumed;
///          the SDK ownership model is unique_ptr, not shared_ptr.
/// @warning The refresh closure installed by wire_auto_refresh() captures a raw pointer to the
///          instance and will be invoked by the credential manager at arbitrary later times.
///          Call unwire_auto_refresh() (or destroy this object) before destroying the
///          AccelByteInstance. The destructor does this automatically, but only if the Iam object
///          outlives the instance destruction.
/// @warning In-flight futures returned by oauth2().login_*() / logout() are NOT cancelled by the
///          destructor. The caller must `.get()` them or let them complete before destroying the
///          AccelByteInstance.
///
/// One-shot login (no automatic refresh):
/// @code
/// sdk->get<wrappers::Iam>().oauth2().login_with_password(email, pass).get()
/// // login itself wires a refresh fn; it is cleared when the future returns
/// // if the caller does not retain an Iam instance.
/// @endcode
///
/// Long-lived session with explicit refresh control:
/// @code
/// wrappers::Iam iam{sdk.get()};
/// iam.wire_auto_refresh();
/// iam.oauth2().login_with_password(email, pass).get();
/// // refresh fires automatically while iam is alive; unwired on iam destruction
/// @endcode
///
/// Hard way (full control, no wrapper):
/// @code
/// sdk->get<iam::Oauth2Resource>().grant_token(req).get()
/// @endcode
class Iam {
public:
    /// Creates the accessor over an SDK instance.
    /// @param sdk Instance to use; must outlive this object and all futures it returns.
    explicit Iam(IAccelByteInstance* sdk);
    /// Not copyable.
    Iam(Iam const&)            = delete;
    /// Not movable.
    Iam(Iam&&)                 = delete;
    /// Not copy-assignable.
    auto operator=(Iam const&) -> Iam& = delete;
    /// Not move-assignable.
    auto operator=(Iam&&)      -> Iam& = delete;
    /// Removes the automatic refresh callback if wire_auto_refresh() was invoked.
    /// Does not cancel in-flight futures.
    ~Iam();

    /// Installs an automatic token-refresh callback on the credential manager.
    ///
    /// Call once after construction to enable background token refresh.
    /// @note The callback is removed when this Iam instance is destroyed.
    /// @note Calling more than once is a no-op.
    auto wire_auto_refresh() -> void;

    /// Removes the automatic refresh callback installed by wire_auto_refresh().
    ///
    /// @note Called automatically by the destructor if wire_auto_refresh() was invoked.
    auto unwire_auto_refresh() -> void;

    /// Returns an OAuth2Wrapper over the same SDK instance.
    /// @return A new OAuth2Wrapper. Login state is shared by every OAuth2Wrapper (and Iam)
    ///         created over the same instance.
    [[nodiscard]] auto oauth2() -> OAuth2Wrapper;

private:
    IAccelByteInstance* sdk{nullptr};
    bool is_refresh_wired{false};
};

} // namespace accelbyte::wrappers

#endif // !ACCELBYTE_WRAPPERS_IAM_IAM_H_
