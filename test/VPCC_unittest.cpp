/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Meta Platforms, Inc.
 * SPDX-License-Identifier: MIT
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <BinaryDataStream.hpp>  // for BinaryDataStream
#include <ISOBMFF.hpp>           // for various
#include <Parser.hpp>            // for Parser

namespace ISOBMFF {

class ISOBMFFVPCCTest : public ::testing::Test {
 public:
  ISOBMFFVPCCTest() {}
  ~ISOBMFFVPCCTest() override {}
};

TEST_F(ISOBMFFVPCCTest, TestVPCCParser) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // following example input is from an ffmpeg-generated (libvpx-vp9)
      // .mp4 file (vpcC box size: 20 bytes, box header not included):
      // ffmpeg -f lavfi -i testsrc=size=176x144:rate=30 -frames:v 10
      //     -c:v libvpx-vp9 -pix_fmt yuv420p -b:v 100k -cpu-used 4
      //     -color_primaries bt709 -color_trc bt709 -colorspace bt709
      //     -color_range tv -f mp4 vp9_p0.mp4
      // version = 1, flags = 0
      0x01, 0x00, 0x00, 0x00,
      // profile = 0, level = 10
      0x00, 0x0a,
      // bitDepth = 8, chromaSubsampling = 1 (4:2:0 colocated with luma),
      // videoFullRangeFlag = 0
      0x82,
      // colourPrimaries = 1, transferCharacteristics = 1,
      // matrixCoefficients = 1 (BT.709)
      0x01, 0x01, 0x01,
      // codecIntializationDataSize = 0
      0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vpcC");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error);

  // Validate VPCC box
  auto vpcc = std::dynamic_pointer_cast<ISOBMFF::VPCC>(box);
  ASSERT_NE(vpcc, nullptr) << "Failed to cast to VPCC";

  EXPECT_EQ(vpcc->GetVersion(), 1);
  EXPECT_EQ(vpcc->GetFlags(), 0u);
  EXPECT_EQ(vpcc->GetProfile(), 0);
  EXPECT_EQ(vpcc->GetLevel(), 10);
  EXPECT_EQ(vpcc->GetBitDepth(), 8);
  EXPECT_EQ(vpcc->GetChromaSubsampling(), 1);
  EXPECT_EQ(vpcc->GetVideoFullRangeFlag(), 0);
  EXPECT_EQ(vpcc->GetColourPrimaries(), 1);
  EXPECT_EQ(vpcc->GetTransferCharacteristics(), 1);
  EXPECT_EQ(vpcc->GetMatrixCoefficients(), 1);
  EXPECT_EQ(vpcc->GetCodecInitializationDataSize(), 0);
  EXPECT_TRUE(vpcc->GetCodecInitializationData().empty());
}

TEST_F(ISOBMFFVPCCTest, TestVPCCParserProfile2HDR) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // following example input is from an ffmpeg-generated (libvpx-vp9)
      // .mp4 file (vpcC box size: 20 bytes, box header not included):
      // ffmpeg -f lavfi -i testsrc=size=176x144:rate=30 -frames:v 10
      //     -c:v libvpx-vp9 -pix_fmt yuv420p10le -b:v 100k -cpu-used 4
      //     -color_primaries bt2020 -color_trc smpte2084
      //     -colorspace bt2020nc -color_range pc -f mp4 vp9_p2.mp4
      // version = 1, flags = 0
      0x01, 0x00, 0x00, 0x00,
      // profile = 2, level = 10
      0x02, 0x0a,
      // bitDepth = 10, chromaSubsampling = 1, videoFullRangeFlag = 1
      0xa3,
      // colourPrimaries = 9 (BT.2020), transferCharacteristics = 16 (PQ),
      // matrixCoefficients = 9 (BT.2020 non-constant luminance)
      0x09, 0x10, 0x09,
      // codecIntializationDataSize = 0
      0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vpcC");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error);

  auto vpcc = std::dynamic_pointer_cast<ISOBMFF::VPCC>(box);
  ASSERT_NE(vpcc, nullptr) << "Failed to cast to VPCC";

  EXPECT_EQ(vpcc->GetProfile(), 2);
  EXPECT_EQ(vpcc->GetLevel(), 10);
  EXPECT_EQ(vpcc->GetBitDepth(), 10);
  EXPECT_EQ(vpcc->GetChromaSubsampling(), 1);
  EXPECT_EQ(vpcc->GetVideoFullRangeFlag(), 1);
  EXPECT_EQ(vpcc->GetColourPrimaries(), 9);
  EXPECT_EQ(vpcc->GetTransferCharacteristics(), 16);
  EXPECT_EQ(vpcc->GetMatrixCoefficients(), 9);
  EXPECT_EQ(vpcc->GetCodecInitializationDataSize(), 0);
}

TEST_F(ISOBMFFVPCCTest, TestVPCCParserVersion0InitData) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // hand-crafted: a version 0 box (parsed with the version 1 layout),
      // profile = 1, level = 31, bitDepth = 8, chromaSubsampling = 3
      // (4:4:4), and 3 bytes of codecIntializationData
      0x00, 0x00, 0x00, 0x00,
      0x01, 0x1f, 0x86, 0x02, 0x02, 0x02,
      0x00, 0x03, 0xaa, 0xbb, 0xcc
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vpcC");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error);

  auto vpcc = std::dynamic_pointer_cast<ISOBMFF::VPCC>(box);
  ASSERT_NE(vpcc, nullptr) << "Failed to cast to VPCC";

  EXPECT_EQ(vpcc->GetVersion(), 0);
  EXPECT_EQ(vpcc->GetProfile(), 1);
  EXPECT_EQ(vpcc->GetLevel(), 31);
  EXPECT_EQ(vpcc->GetBitDepth(), 8);
  EXPECT_EQ(vpcc->GetChromaSubsampling(), 3);
  EXPECT_EQ(vpcc->GetVideoFullRangeFlag(), 0);
  EXPECT_EQ(vpcc->GetCodecInitializationDataSize(), 3);
  EXPECT_THAT(vpcc->GetCodecInitializationData(),
              ::testing::ElementsAre(0xaa, 0xbb, 0xcc));
}

TEST_F(ISOBMFFVPCCTest, TestVPCCParserTruncated) {
  // codecIntializationDataSize = 3, but only 1 byte of data
  const std::vector<uint8_t>& buffer = {0x01, 0x00, 0x00, 0x00, 0x00,
                                        0x0a, 0x82, 0x01, 0x01, 0x01,
                                        0x00, 0x03, 0xaa};

  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vpcC");
  ASSERT_NE(box, nullptr);
  ISOBMFF::Error error = box->ReadData(parser, stream);
  EXPECT_TRUE(error);

  // a record cut in the middle of the fields
  const std::vector<uint8_t>& buffer_short = {0x01, 0x00, 0x00, 0x00,
                                              0x00, 0x0a, 0x82};
  ISOBMFF::BinaryDataStream stream_short(buffer_short);
  box = parser.CreateBox("vpcC");
  ASSERT_NE(box, nullptr);
  error = box->ReadData(parser, stream_short);
  EXPECT_TRUE(error);
}
}  // namespace ISOBMFF
