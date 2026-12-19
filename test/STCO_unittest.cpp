/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <BinaryDataStream.hpp>  // for BinaryDataStream
#include <ISOBMFF.hpp>           // for various
#include <Parser.hpp>            // for Parser

namespace ISOBMFF {

class ISOBMFFSTCOTest : public ::testing::Test {
 public:
  ISOBMFFSTCOTest() {}
  ~ISOBMFFSTCOTest() override {}
};

TEST_F(ISOBMFFSTCOTest, TestSTCOParser) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // the first 5 entries of the video track stco in media/MOV1.MOV,
      // with entry_count set to 5
      // stco size: 36 bytes
      // 0x00, 0x00, 0x00, 0x24,
      // stco
      // 0x73, 0x74, 0x63, 0x6f,
      // stco content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 5
      0x00, 0x00, 0x00, 0x05,
      // chunk_offset[0..4]
      0x00, 0x00, 0x62, 0x63, 0x00, 0x10, 0x23, 0x95,
      0x00, 0x1a, 0xed, 0x96, 0x00, 0x26, 0x27, 0x7c,
      0x00, 0x30, 0xc3, 0x7a
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stco");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto stco = std::dynamic_pointer_cast<ISOBMFF::STCO>(box);
  ASSERT_NE(stco, nullptr) << "Failed to cast to STCO";

  ASSERT_EQ(stco->GetEntryCount(), 5);
  EXPECT_EQ(stco->GetChunkOffset(0), 25187);
  EXPECT_EQ(stco->GetChunkOffset(1), 1057685);
  EXPECT_EQ(stco->GetChunkOffset(2), 1764758);
  EXPECT_EQ(stco->GetChunkOffset(3), 2500476);
  EXPECT_EQ(stco->GetChunkOffset(4), 3195770);
}

TEST_F(ISOBMFFSTCOTest, TestSTCOParserEmpty) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // a track with no chunks (an empty track)
      // stco size: 16 bytes
      // 0x00, 0x00, 0x00, 0x10,
      // stco
      // 0x73, 0x74, 0x63, 0x6f,
      // stco content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 0
      0x00, 0x00, 0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stco");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto stco = std::dynamic_pointer_cast<ISOBMFF::STCO>(box);
  ASSERT_NE(stco, nullptr) << "Failed to cast to STCO";

  EXPECT_EQ(stco->GetEntryCount(), 0);
}

TEST_F(ISOBMFFSTCOTest, TestSTCOParserTruncated) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // entry_count says 5 chunks, but the table holds only 3 entries
      // stco content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 5
      0x00, 0x00, 0x00, 0x05,
      // chunk_offset[0..2]
      0x00, 0x00, 0x62, 0x63, 0x00, 0x10, 0x23, 0x95,
      0x00, 0x1a, 0xed, 0x96
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stco");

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
