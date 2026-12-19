/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <BinaryDataStream.hpp>  // for BinaryDataStream
#include <ISOBMFF.hpp>           // for various
#include <Parser.hpp>            // for Parser

namespace ISOBMFF {

class ISOBMFFSTSCTest : public ::testing::Test {
 public:
  ISOBMFFSTSCTest() {}
  ~ISOBMFFSTSCTest() override {}
};

TEST_F(ISOBMFFSTSCTest, TestSTSCParser) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // the video track stsc in media/MOV1.MOV: chunks 1-19 hold 30
      // samples each, chunk 20 holds 42, and chunk 21 (the last one) 22
      // stsc size: 52 bytes
      // 0x00, 0x00, 0x00, 0x34,
      // stsc
      // 0x73, 0x74, 0x73, 0x63,
      // stsc content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 3
      0x00, 0x00, 0x00, 0x03,
      // entry[0]: first_chunk: 1, samples_per_chunk: 30,
      // sample_description_index: 1
      0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1e,
      0x00, 0x00, 0x00, 0x01,
      // entry[1]: first_chunk: 20, samples_per_chunk: 42,
      // sample_description_index: 1
      0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x2a,
      0x00, 0x00, 0x00, 0x01,
      // entry[2]: first_chunk: 21, samples_per_chunk: 22,
      // sample_description_index: 1
      0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x16,
      0x00, 0x00, 0x00, 0x01
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stsc");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto stsc = std::dynamic_pointer_cast<ISOBMFF::STSC>(box);
  ASSERT_NE(stsc, nullptr) << "Failed to cast to STSC";

  ASSERT_EQ(stsc->GetEntryCount(), 3);
  EXPECT_EQ(stsc->GetFirstChunk(0), 1);
  EXPECT_EQ(stsc->GetSamplesPerChunk(0), 30);
  EXPECT_EQ(stsc->GetSampleDescriptionIndex(0), 1);
  EXPECT_EQ(stsc->GetFirstChunk(1), 20);
  EXPECT_EQ(stsc->GetSamplesPerChunk(1), 42);
  EXPECT_EQ(stsc->GetSampleDescriptionIndex(1), 1);
  EXPECT_EQ(stsc->GetFirstChunk(2), 21);
  EXPECT_EQ(stsc->GetSamplesPerChunk(2), 22);
  EXPECT_EQ(stsc->GetSampleDescriptionIndex(2), 1);
}

TEST_F(ISOBMFFSTSCTest, TestSTSCParserEmpty) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // a track with no chunks (an empty track)
      // stsc size: 16 bytes
      // 0x00, 0x00, 0x00, 0x10,
      // stsc
      // 0x73, 0x74, 0x73, 0x63,
      // stsc content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 0
      0x00, 0x00, 0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stsc");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error) << error.GetMessage();
  auto stsc = std::dynamic_pointer_cast<ISOBMFF::STSC>(box);
  ASSERT_NE(stsc, nullptr) << "Failed to cast to STSC";

  EXPECT_EQ(stsc->GetEntryCount(), 0);
}

TEST_F(ISOBMFFSTSCTest, TestSTSCParserTruncated) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // entry_count says 3 entries, but the table holds only 1 entry and
      // 2 of the 3 fields of another one
      // stsc content:
      // version (1 byte) and flags (3 bytes)
      0x00, 0x00, 0x00, 0x00,
      // entry_count: 3
      0x00, 0x00, 0x00, 0x03,
      // entry[0]
      0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1e,
      0x00, 0x00, 0x00, 0x01,
      // entry[1], without sample_description_index
      0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x2a
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("stsc");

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
