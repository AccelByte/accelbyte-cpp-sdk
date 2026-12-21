// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Permission.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

using namespace accelbyte;

namespace {

auto string_or_empty(nlohmann::json const& j) -> std::string {
    return j.is_null() ? std::string{} : j.get<std::string>();
}

} // namespace

TEST(Permission, EveryFixtureCaseMatchesItsExpectedVerdict) {
    for (auto const& c : token_fixtures::fixtures().at("permissionCases")) {
        auto const name = c.at("name").get<std::string>();
        // grantedResource is used as in a token claim (no substitution); the wanted side is substituted first.
        auto const wanted = replace_resource(
            c.at("wantedResource").get<std::string>(), string_or_empty(c.at("namespace")), string_or_empty(c.at("userId")));
        std::map<std::string, NamespaceContext> contexts;
        if (!c.at("namespaceContext").is_null()) {
            auto const& nc = c.at("namespaceContext");
            contexts[c.at("tokenNamespace").get<std::string>()] = NamespaceContext{
                nc.at("namespace").get<std::string>(), nc.at("type").get<std::string>(),
                nc.at("publisherNamespace").get<std::string>(), nc.at("studioNamespace").get<std::string>()};
        }
        std::vector<Permission> const granted{
            Permission{c.at("grantedResource").get<std::string>(), c.at("grantedAction").get<std::int64_t>()}};
        EXPECT_EQ(match_permissions(granted, wanted, c.at("wantedAction").get<std::int64_t>(), contexts),
            c.at("expected").get<bool>())
            << name;
    }
}

TEST(Permission, ActionMustBeFullyGrantedAndNonZero) {
    std::vector<Permission> const read_only{Permission{"A:B", kActionRead}};
    EXPECT_TRUE(match_permissions(read_only, "A:B", kActionRead, {}));
    EXPECT_FALSE(match_permissions(read_only, "A:B", kActionRead | kActionUpdate, {}));
    EXPECT_FALSE(match_permissions(read_only, "A:B", 0, {}));
    // Also for a lone "*" resource, which v1 Go accepted for any action.
    std::vector<Permission> const star_read{Permission{"*", kActionRead}};
    EXPECT_TRUE(match_permissions(star_read, "A:B", kActionRead, {}));
    EXPECT_FALSE(match_permissions(star_read, "A:B", kActionRead | kActionDelete, {}));
    EXPECT_FALSE(match_permissions(star_read, "A:B", kActionCreate, {}));
}

TEST(Permission, ReplaceResourceLeavesAPlaceholderWhenTheValueIsEmpty) {
    EXPECT_EQ(replace_resource("A:{namespace}:{userId}", "ns", "u"), "A:ns:u");
    EXPECT_EQ(replace_resource("A:{namespace}:{userId}", "", "u"), "A:{namespace}:u");
    EXPECT_EQ(replace_resource("A:{namespace}:{userId}", "ns", ""), "A:ns:{userId}");
    EXPECT_EQ(replace_resource("{namespace}{namespace}", "n", ""), "nn");
}

TEST(Permission, NoGrantsNeverMatch) {
    EXPECT_FALSE(match_permissions({}, "A", kActionRead, {}));
}
