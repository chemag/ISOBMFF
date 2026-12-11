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

class ISOBMFFVP09Test : public ::testing::Test {
 public:
  ISOBMFFVP09Test() {}
  ~ISOBMFFVP09Test() override {}
};

TEST_F(ISOBMFFVP09Test, TestVP09Parser) {
  // fuzzer::conv: data
  const std::vector<uint8_t>& buffer = {
      // clang-format off
      // following example input is from an ffmpeg-generated (libvpx-vp9)
      // .mp4 file (vp09 box size: 171 bytes, box header not included):
      // ffmpeg -f lavfi -i testsrc=size=176x144:rate=30 -frames:v 10
      //     -c:v libvpx-vp9 -pix_fmt yuv420p -b:v 100k -cpu-used 4
      //     -color_primaries bt709 -color_trc bt709 -colorspace bt709
      //     -color_range tv -f mp4 vp9_p0.mp4
      // reserved (6 bytes), data_reference_index = 1
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
      // pre_defined, reserved, pre_defined (16 bytes)
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      // width = 176, height = 144
      0x00, 0xb0, 0x00, 0x90,
      // horizresolution, vertresolution = 72 dpi
      0x00, 0x48, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00,
      // reserved, frame_count = 1
      0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
      // compressorname: "Lavc63.28.100 libvpx-vp9"
      0x18, 0x4c, 0x61, 0x76, 0x63, 0x36, 0x33, 0x2e,
      0x32, 0x38, 0x2e, 0x31, 0x30, 0x30, 0x20, 0x6c,
      0x69, 0x62, 0x76, 0x70, 0x78, 0x2d, 0x76, 0x70,
      0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      // depth = 24, pre_defined = -1
      0x00, 0x18, 0xff, 0xff,
      // vpcC (20 bytes)
      0x00, 0x00, 0x00, 0x14, 0x76, 0x70, 0x63, 0x43,
      0x01, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x82, 0x01,
      0x01, 0x01, 0x00, 0x00,
      // fiel (10 bytes)
      0x00, 0x00, 0x00, 0x0a, 0x66, 0x69, 0x65, 0x6c,
      0x01, 0x00,
      // colr (19 bytes)
      0x00, 0x00, 0x00, 0x13, 0x63, 0x6f, 0x6c, 0x72,
      0x6e, 0x63, 0x6c, 0x78, 0x00, 0x01, 0x00, 0x01,
      0x00, 0x01, 0x00,
      // pasp (16 bytes)
      0x00, 0x00, 0x00, 0x10, 0x70, 0x61, 0x73, 0x70,
      0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01,
      // btrt (20 bytes)
      0x00, 0x00, 0x00, 0x14, 0x62, 0x74, 0x72, 0x74,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x86, 0xa0,
      0x00, 0x00, 0x00, 0x00
      // clang-format on
  };

  // fuzzer::conv: begin
  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vp09");

  ISOBMFF::Error error;
  if (box != nullptr) {
    error = box->ReadData(parser, stream);
  }
  if (error) {
    fprintf(stderr, "Parse error: %s\n", error.GetMessage().c_str());
  }
  // fuzzer::conv: end

  EXPECT_FALSE(error);

  // Validate VP09 box
  auto vp09 = std::dynamic_pointer_cast<ISOBMFF::VP09>(box);
  ASSERT_NE(vp09, nullptr) << "Failed to cast to VP09";

  EXPECT_EQ(vp09->GetDataReferenceIndex(), 1);
  EXPECT_EQ(vp09->GetWidth(), 176);
  EXPECT_EQ(vp09->GetHeight(), 144);
  EXPECT_EQ(vp09->GetHorizResolutionRaw(), 0x00480000u);
  EXPECT_DOUBLE_EQ(vp09->GetHorizResolution(), 72.0);
  EXPECT_EQ(vp09->GetVertResolutionRaw(), 0x00480000u);
  EXPECT_DOUBLE_EQ(vp09->GetVertResolution(), 72.0);
  EXPECT_EQ(vp09->GetFrameCount(), 1);
  EXPECT_EQ(vp09->GetDepth(), 24);

  // the child boxes
  EXPECT_EQ(vp09->GetBoxes().size(), 5);

  // the vpcC child box is parsed as a VPCC
  auto vpcc = vp09->GetTypedBox<ISOBMFF::VPCC>("vpcC");
  ASSERT_NE(vpcc, nullptr) << "Failed to find the vpcC box";
  EXPECT_EQ(vpcc->GetVersion(), 1);
  EXPECT_EQ(vpcc->GetProfile(), 0);
  EXPECT_EQ(vpcc->GetLevel(), 10);
  EXPECT_EQ(vpcc->GetBitDepth(), 8);
  EXPECT_EQ(vpcc->GetChromaSubsampling(), 1);
  EXPECT_EQ(vpcc->GetVideoFullRangeFlag(), 0);
  EXPECT_EQ(vpcc->GetColourPrimaries(), 1);
  EXPECT_EQ(vpcc->GetTransferCharacteristics(), 1);
  EXPECT_EQ(vpcc->GetMatrixCoefficients(), 1);

  // the colr child box is parsed as a COLR
  auto colr = vp09->GetTypedBox<ISOBMFF::COLR>("colr");
  ASSERT_NE(colr, nullptr) << "Failed to find the colr box";
  EXPECT_EQ(colr->GetColourType(), "nclx");
}

TEST_F(ISOBMFFVP09Test, TestVP09ParserTruncated) {
  // the vp09 box above, cut in the middle of the visual sample entry
  const std::vector<uint8_t>& buffer = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0xb0, 0x00, 0x90};

  ISOBMFF::BinaryDataStream stream(buffer);
  ISOBMFF::Parser parser;
  std::shared_ptr<ISOBMFF::Box> box = parser.CreateBox("vp09");
  ASSERT_NE(box, nullptr);
  ISOBMFF::Error error = box->ReadData(parser, stream);
  EXPECT_TRUE(error);
}
}  // namespace ISOBMFF
