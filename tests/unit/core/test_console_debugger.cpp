// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/Logging/ConsoleDebugger.h>

using namespace accelbyte;

TEST(ConsoleDebugger, DefaultLevelIsWarn) {
    ConsoleDebugger debugger;
    EXPECT_EQ(debugger.get_level(), LogLevel::Warn);
}

TEST(ConsoleDebugger, DefaultSuppressesTraceDebugInfo) {
    ConsoleDebugger debugger;
    testing::internal::CaptureStdout();
    debugger.trace("t");
    debugger.debug("d");
    debugger.info("i");
    EXPECT_TRUE(testing::internal::GetCapturedStdout().empty());
}

TEST(ConsoleDebugger, DefaultLogsWarnAndError) {
    ConsoleDebugger debugger;
    testing::internal::CaptureStdout();
    debugger.warn("w");
    debugger.error("e");
    auto out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("[WARN] w"), std::string::npos);
    EXPECT_NE(out.find("[ERROR] e"), std::string::npos);
}
