// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#pragma once
#include <gmock/gmock.h>
#include <accelbyte/SDK/Interfaces/ICredentialManager.h>
#include <optional>
#include <string>

namespace accelbyte::tests {

class MockCredentialManager : public accelbyte::ICredentialManager {
public:
    MOCK_METHOD(std::string, get_valid_token, (), (override));
    MOCK_METHOD(void, store_token, (accelbyte::TokenData const& token), (override));
    MOCK_METHOD(void, clear_token, (), (override));
    MOCK_METHOD(void, set_refresh_fn, (accelbyte::RefreshFunc fn), (override));
    MOCK_METHOD(void, add_token_listener, (std::string const& id, accelbyte::TokenUpdateListener fn), (override));
    MOCK_METHOD(void, remove_token_listener, (std::string const& id), (override));
    MOCK_METHOD(std::optional<std::string>, load_stored_refresh_token, (), (override));
    MOCK_METHOD(std::optional<accelbyte::TokenData>, get_current_token, (), (override));
};

} // namespace accelbyte::tests
