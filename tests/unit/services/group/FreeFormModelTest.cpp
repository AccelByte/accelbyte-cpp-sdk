// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Free-form definitions (no properties: any JSON value) must round-trip losslessly.

// AccelByte SDK — services
#include <accelbyte/services/Group/models/GroupModels.h>

// third-party
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

using nlohmann::json;
using namespace accelbyte::group::models;

namespace {

class FreeFormValueTest : public ::testing::TestWithParam<const char*> {};

TEST_P(FreeFormValueTest, RoundTripsAnyJsonValue)
{
    json const in = json::parse(GetParam());

    ModelsGroupRuleResponseV1GroupCustomRule v = in.get<ModelsGroupRuleResponseV1GroupCustomRule>();
    EXPECT_EQ(v, in);

    json out = v;
    EXPECT_EQ(out, in);
    EXPECT_EQ(out.type(), in.type());
}

INSTANTIATE_TEST_SUITE_P(AnyValue, FreeFormValueTest,
    ::testing::Values("null", "[]", "{}", R"([1,"a"])", R"("text")", "5", "true"));

TEST(FreeFormModelTest, AliasIsRawJson)
{
    static_assert(std::is_same_v<ModelsGroupRuleGroupCustomRule, json>);
    static_assert(std::is_same_v<ModelsGroupRuleResponseV1GroupCustomRule, json>);
}

TEST(FreeFormModelTest, OwningModelDecodesEmptyArray)
{
    json const j = json::parse(R"({"groupCustomRule":[],"groupPredefinedRules":[]})");
    auto const rule = j.get<ModelsGroupRuleResponse>();
    EXPECT_TRUE(rule.group_custom_rule.is_array());
    EXPECT_TRUE(rule.group_custom_rule.empty());
}

TEST(FreeFormModelTest, OwningModelDecodesJsonEncodedString)
{
    json const j = json::parse(R"({"groupCustomRule":"{\"sdkTestRule\":\"sdk-test-rule\"}","groupPredefinedRules":[]})");
    auto const rule = j.get<ModelsGroupRuleResponse>();
    ASSERT_TRUE(rule.group_custom_rule.is_string());
    EXPECT_EQ(rule.group_custom_rule.get<std::string>(), R"({"sdkTestRule":"sdk-test-rule"})");
}

TEST(FreeFormModelTest, OwningModelNullStaysNull)
{
    json const j = json::parse(R"({"groupCustomRule":null,"groupPredefinedRules":[]})");
    auto const rule = j.get<ModelsGroupRuleResponse>();
    EXPECT_TRUE(rule.group_custom_rule.is_null());
    EXPECT_TRUE(json(rule).at("groupCustomRule").is_null());
}

TEST(FreeFormModelTest, RequestBodyCarriesAnyValue)
{
    ModelsGroupRule rule;
    rule.group_custom_rule = json::parse(R"({"a":[1,2]})");
    json const out = rule;
    EXPECT_EQ(out.at("groupCustomRule"), json::parse(R"({"a":[1,2]})"));

    rule.group_custom_rule = "text";
    EXPECT_EQ(json(rule).at("groupCustomRule"), json("text"));
}

TEST(FreeFormModelTest, FullGroupResponseDecodes)
{
    auto parse = [](char const* custom_rule) {
        json j = {
            {"configurationCode", "cfg"}, {"groupId", "g1"}, {"groupName", "n"},
            {"groupRules", {{"groupPredefinedRules", json::array()}}},
        };
        j["groupRules"]["groupCustomRule"] = json::parse(custom_rule);
        return j.get<ModelsGroupResponse>();
    };

    auto const a = parse("[]");
    EXPECT_EQ(a.group_id, "g1");
    EXPECT_TRUE(a.group_rules.group_custom_rule.is_array());

    auto const b = parse(R"("{\"sdkTestRule\":\"sdk-test-rule\"}")");
    EXPECT_EQ(b.group_rules.group_custom_rule.get<std::string>(), R"({"sdkTestRule":"sdk-test-rule"})");

    auto const c = parse("null");
    EXPECT_TRUE(c.group_rules.group_custom_rule.is_null());
}

} // namespace
