// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <gtest/gtest.h>
#include <accelbyte/SDK/WsUtil/FragmentAssembler.h>
#include <accelbyte/SDK/WsUtil/JsonRpc.h>

using namespace accelbyte;

// --- Pass-through (no framing markers) ---

TEST(FragmentAssembler, UnframedSingleFramePassThrough) {
    FragmentAssembler fa;
    auto result = fa.process(R"({"type":"ping"})");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), R"({"type":"ping"})");
}

// --- Single complete framed message (CaSr...CaEd in one frame) ---

TEST(FragmentAssembler, SingleCompleteFrameStripsMarkers) {
    FragmentAssembler fa;
    std::string frame = std::string(json_rpc::frame_start)
                      + R"({"type":"chatMessage"})"
                      + std::string(json_rpc::frame_end);
    auto result = fa.process(frame);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), R"({"type":"chatMessage"})");
}

// --- Multi-frame sequence ---

TEST(FragmentAssembler, MultiFrameAssemblesOnEnd) {
    FragmentAssembler fa;

    std::string start_frame = std::string(json_rpc::frame_start) + R"({"type":)";
    std::string mid_frame   = R"("chatMessage")";
    std::string end_frame   = R"(})" + std::string(json_rpc::frame_end);

    auto r1 = fa.process(start_frame);
    EXPECT_FALSE(r1.has_value());

    auto r2 = fa.process(mid_frame);
    EXPECT_FALSE(r2.has_value());

    auto r3 = fa.process(end_frame);
    ASSERT_TRUE(r3.has_value());
    EXPECT_EQ(r3.value(), R"({"type":"chatMessage"})");
}

TEST(FragmentAssembler, AssemblerResetsAfterCompleteSequence) {
    FragmentAssembler fa;

    // First sequence
    auto r1 = fa.process(std::string(json_rpc::frame_start) + "part1");
    EXPECT_FALSE(r1.has_value());
    auto r2 = fa.process("part2" + std::string(json_rpc::frame_end));
    ASSERT_TRUE(r2.has_value());
    EXPECT_EQ(r2.value(), "part1part2");

    // Second sequence -- assembler must have reset
    auto r3 = fa.process(std::string(json_rpc::frame_start) + "new");
    EXPECT_FALSE(r3.has_value());
    auto r4 = fa.process("msg" + std::string(json_rpc::frame_end));
    ASSERT_TRUE(r4.has_value());
    EXPECT_EQ(r4.value(), "newmsg");
}
