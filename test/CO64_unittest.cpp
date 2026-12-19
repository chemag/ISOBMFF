/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <BinaryDataStream.hpp>  // for BinaryDataStream
#include <ISOBMFF.hpp>           // for various
#include <Parser.hpp>            // for Parser

namespace ISOBMFF {

class ISOBMFFCO64Test : public ::testing::Test {
 public:
  ISOBMFFCO64Test() {}
  ~ISOBMFFCO64Test() override {}
};

TEST_F(ISOBMFFCO64Test, TestCO64Parser) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // a hand-crafted co64 with 4 chunks: 2 below the 4 GiB boundary, and
      // 2 above it, which stco cannot represent
      // co64 size: 48 bytes
      // 0x00, 0x00, 0x00, 0x30,
      // co64
      // 0x63, 0x6f, 0x36, 0x34,
      // co64 content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 4
      0x00, 0x00, 0x00, 0x04,
      // chunk_offset[0]: 25187
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x62, 0x63,
      // chunk_offset[1]: 4294967040 (0xffffff00)
      0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00,
      // chunk_offset[2]: 4294967552 (0x100000100)
      0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00,
      // chunk_offset[3]: 4886718345 (0x123456789)
      0x00, 0x00, 0x00, 0x01, 0x23, 0x45, 0x67, 0x89
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("co64");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto co64 = std::dynamic_pointer_cast<ISOBMFF::CO64>(box);
  ASSERT_NE(co64, nullptr) << "Failed to cast to CO64";

  ASSERT_EQ(co64->GetEntryCount(), 4);
  EXPECT_EQ(co64->GetChunkOffset(0), 25187);
  EXPECT_EQ(co64->GetChunkOffset(1), 4294967040ULL);
  EXPECT_EQ(co64->GetChunkOffset(2), 4294967552ULL);
  EXPECT_EQ(co64->GetChunkOffset(3), 4886718345ULL);
}

TEST_F(ISOBMFFCO64Test, TestCO64ParserEmpty) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // a track with no chunks (an empty track)
      // co64 size: 16 bytes
      // 0x00, 0x00, 0x00, 0x10,
      // co64
      // 0x63, 0x6f, 0x36, 0x34,
      // co64 content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 0
      0x00, 0x00, 0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("co64");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto co64 = std::dynamic_pointer_cast<ISOBMFF::CO64>(box);
  ASSERT_NE(co64, nullptr) << "Failed to cast to CO64";

  EXPECT_EQ(co64->GetEntryCount(), 0);
}

TEST_F(ISOBMFFCO64Test, TestCO64ParserTruncated) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // entry_count says 4 chunks, but the table holds only 1 entry and
      // half of another one
      // co64 content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 4
      0x00, 0x00, 0x00, 0x04,
      // chunk_offset[0]
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x62, 0x63,
      // the first 4 bytes of chunk_offset[1]
      0x00, 0x00, 0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("co64");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  // a table that does not back entry_count is an error
  EXPECT_TRUE(error);
  EXPECT_EQ(error.GetCode(), ISOBMFF::ErrorCode::InsufficientData);
}
}  // namespace ISOBMFF
