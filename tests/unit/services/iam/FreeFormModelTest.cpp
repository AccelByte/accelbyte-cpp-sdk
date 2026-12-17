// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Free-form definitions (no properties: any JSON value) must round-trip losslessly.

// AccelByte SDK — services
#include <accelbyte/services/Iam/models/IamModels.h>

// third-party
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

using nlohmann::json;
using namespace accelbyte::iam::models;

namespace {

class IamFreeFormValueTest : public ::testing::TestWithParam<const char*> {};

TEST_P(IamFreeFormValueTest, DefaultFieldValueKeepsAnyJsonValue)
{
    json const value = json::parse(GetParam());
    json const in = {{"field", "f"}, {"value", value}};

    auto const o = in.get<ClientmodelDefaultFieldValue>();
    EXPECT_EQ(o.field, "f");
    EXPECT_EQ(o.value, value);
    EXPECT_EQ(o.value.type(), value.type());

    json const out = o;
    EXPECT_EQ(out.at("value"), value);
}

INSTANTIATE_TEST_SUITE_P(AnyValue, IamFreeFormValueTest,
    ::testing::Values("null", "[]", "{}", R"([1,"a"])", R"("text")", "5", "true"));

TEST(IamFreeFormModelTest, AliasIsRawJson)
{
    static_assert(std::is_same_v<ClientmodelDefaultFieldValueValue, json>);
}

} // namespace
