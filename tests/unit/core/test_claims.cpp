// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/Claims.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

#include <map>
#include <string>

using namespace accelbyte;

namespace {

using token_fixtures::b64url;

auto parse_payload(std::string const& json) -> Expected<Claims, Error> {
    return parse_access_token("a." + b64url(json) + ".c");
}

} // namespace

TEST(Claims, MalformedTokensAreErrorsAndNeverThrow) {
    std::map<std::string, std::string> cases{
        {"empty", token_fixtures::jwt("empty_string")},
        {"two_parts", token_fixtures::jwt("malformed_two_parts")},
        {"four_parts", "a.b.c.d"},
        {"non_base64", "a.!!!.c"},
        {"non_json_payload", "a." + b64url("not json") + ".c"},
        {"json_null", "a." + b64url("null") + ".c"},
        {"json_array", "a." + b64url("[1]") + ".c"},
        {"trailing_garbage", "a." + b64url("{} x") + ".c"},
        {"wrong_type_permissions", "a." + b64url(R"({"permissions":"x"})") + ".c"},
        {"boolean_exp", "a." + b64url(R"({"exp":true})") + ".c"},
        {"boolean_iat", "a." + b64url(R"({"iat":false})") + ".c"},
        {"string_exp", "a." + b64url(R"({"exp":"1"})") + ".c"},
        {"boolean_action", "a." + b64url(R"({"permissions":[{"Resource":"A","Action":true}]})") + ".c"},
        {"string_action", "a." + b64url(R"({"permissions":[{"Resource":"A","Action":"2"}]})") + ".c"},
        {"float_action", "a." + b64url(R"({"permissions":[{"Resource":"A","Action":6.0}]})") + ".c"},
        {"action_above_int64", "a." + b64url(R"({"permissions":[{"Resource":"A","Action":9223372036854775808}]})") + ".c"},
        {"exp_above_int64", "a." + b64url(R"({"exp":18446744073709551615})") + ".c"},
        {"iat_huge_float", "a." + b64url(R"({"iat":1e300})") + ".c"},
        {"aud_number", "a." + b64url(R"({"aud":5})") + ".c"},
        {"aud_mixed_list", "a." + b64url(R"({"aud":["x",1]})") + ".c"},
        {"roles_not_strings", "a." + b64url(R"({"roles":[1]})") + ".c"},
        {"namespace_number", "a." + b64url(R"({"namespace":1})") + ".c"},
        {"permission_entry_not_object", "a." + b64url(R"({"permissions":[1]})") + ".c"},
        {"deeply_nested", "a." + b64url(std::string(5000, '[')) + ".c"},
        {"deeply_nested_object_value", "a." + b64url("{\"x\":" + std::string(5000, '[') + "}") + ".c"},
    };
    for (auto const& [name, token] : cases) {
        auto const r = parse_access_token(token);
        EXPECT_TRUE(r.has_error()) << name;
    }
}

TEST(Claims, FieldsOfTheFixtureTokens) {
    auto r = parse_access_token(token_fixtures::jwt("namespace_role_grant"));
    ASSERT_TRUE(r.has_value());
    auto const& c = r.value();
    EXPECT_EQ(c.namespace_name, "testns");
    EXPECT_EQ(c.subject, "user-0001");
    EXPECT_EQ(c.expires_at, 4102444800LL);
    EXPECT_EQ(c.issued_at, 1700000000LL);
    EXPECT_EQ(c.client_id, "client-0001");
    EXPECT_EQ(c.issuer, "https://iam.test.example");
    ASSERT_EQ(c.audience.size(), 1u);
    EXPECT_EQ(c.audience[0], "testns");
    ASSERT_EQ(c.namespace_roles.size(), 1u);
    EXPECT_EQ(c.namespace_roles[0].role_id, "role-ns-1");
    EXPECT_EQ(c.namespace_roles[0].namespace_name, "testns");

    auto wildcard = parse_access_token(token_fixtures::jwt("wildcard_grant"));
    ASSERT_TRUE(wildcard.has_value());
    ASSERT_EQ(wildcard.value().permissions.size(), 1u);
    EXPECT_EQ(wildcard.value().permissions[0].resource, "ADMIN:NAMESPACE:*:USER:*");
    EXPECT_EQ(wildcard.value().permissions[0].action, 6);

    auto valid = parse_access_token(token_fixtures::jwt("valid"));
    ASSERT_TRUE(valid.has_value());
    EXPECT_EQ(valid.value().parent_namespace, "testpub");

    auto ext = parse_access_token(token_fixtures::jwt("extend_namespace_mismatch"));
    ASSERT_TRUE(ext.has_value());
    EXPECT_EQ(ext.value().extend_namespace, "othergame");
}

TEST(Claims, KeysAreMatchedCaseInsensitivelyExactCaseFirst) {
    auto r = parse_payload(R"({"NAMESPACE":"ns","Sub":"u","Extend_Namespace":"e","permissions":[{"resource":"R","ACTION":2}],
        "Namespace_Roles":[{"ROLEID":"r","Namespace":"*"}]})");
    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r.value().namespace_name, "ns");
    EXPECT_EQ(r.value().subject, "u");
    EXPECT_EQ(r.value().extend_namespace, "e");
    ASSERT_EQ(r.value().permissions.size(), 1u);
    EXPECT_EQ(r.value().permissions[0].resource, "R");
    EXPECT_EQ(r.value().permissions[0].action, 2);
    ASSERT_EQ(r.value().namespace_roles.size(), 1u);
    EXPECT_EQ(r.value().namespace_roles[0].role_id, "r");

    auto both = parse_payload(R"({"namespace":"exact","NAMESPACE":"folded"})");
    ASSERT_TRUE(both.has_value());
    EXPECT_EQ(both.value().namespace_name, "exact");
}

TEST(Claims, AudienceIsAStringOrAListOfStrings) {
    EXPECT_EQ(parse_payload(R"({"aud":"x"})").value().audience, std::vector<std::string>{"x"});
    EXPECT_EQ(parse_payload(R"({"aud":["x","y"]})").value().audience, (std::vector<std::string>{"x", "y"}));
    EXPECT_TRUE(parse_payload("{}").value().audience.empty());
}

TEST(Claims, AbsentAndNullClaimsAreEmpty) {
    auto r = parse_payload(R"({"sub":null,"roles":null,"permissions":null})");
    ASSERT_TRUE(r.has_value());
    EXPECT_TRUE(r.value().subject.empty());
    EXPECT_TRUE(r.value().roles.empty());
    EXPECT_TRUE(r.value().permissions.empty());
    EXPECT_EQ(r.value().issued_at, 0);
}

TEST(Claims, Int64NumbersAreExactAndTimesMayBeFloats) {
    auto r = parse_payload(R"({"exp":4102444800,"iat":1700000000.9})");
    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r.value().expires_at, 4102444800LL);
    EXPECT_EQ(r.value().issued_at, 1700000000LL);

    auto edge = parse_payload(R"({"exp":9223372036854775807,"iat":-9223372036854775808})");
    ASSERT_TRUE(edge.has_value());
    EXPECT_EQ(edge.value().expires_at, 9223372036854775807LL);
    EXPECT_EQ(edge.value().issued_at, (-9223372036854775807LL - 1));
}
