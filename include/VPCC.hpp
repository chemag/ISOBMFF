/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Meta Platforms, Inc.
 * SPDX-License-Identifier: MIT
 */

/*!
 * @header      VPCC.hpp
 */

#ifndef ISOBMFF_VPCC_HPP
#define ISOBMFF_VPCC_HPP

#include <FullBox.hpp>
#include <Macros.hpp>
#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ISOBMFF {
// VPCodecConfigurationBox ("vpcC"), as defined in "VP Codec ISO Media File
// Format Binding" v1.0, section 2.2. This is a FullBox (version 1, flags 0).
// Its payload is a VPCodecConfigurationRecord: 6 bytes of fields, then
// codecIntializationDataSize (16 bits) and that many bytes of
// codecIntializationData (which must be empty for VP8 and VP9).
//
// Version 0 of the box comes from drafts of the binding that predate v1.0.
// Its layout is not in the binding, so it is parsed with the version 1
// layout: GetVersion() tells the two apart.
class ISOBMFF_EXPORT VPCC : public FullBox {
 public:
  VPCC();
  VPCC(const VPCC& o);
  VPCC(VPCC&& o) noexcept;
  virtual ~VPCC() override;

  VPCC& operator=(VPCC o);

  Error ReadData(Parser& parser, BinaryStream& stream) override;
  std::vector<std::pair<std::string, std::string> > GetDisplayableProperties()
      const override;

  uint8_t GetProfile() const;
  uint8_t GetLevel() const;
  uint8_t GetBitDepth() const;
  uint8_t GetChromaSubsampling() const;
  uint8_t GetVideoFullRangeFlag() const;
  uint8_t GetColourPrimaries() const;
  uint8_t GetTransferCharacteristics() const;
  uint8_t GetMatrixCoefficients() const;
  uint16_t GetCodecInitializationDataSize() const;
  std::vector<uint8_t> GetCodecInitializationData() const;

  void SetProfile(uint8_t value);
  void SetLevel(uint8_t value);
  void SetBitDepth(uint8_t value);
  void SetChromaSubsampling(uint8_t value);
  void SetVideoFullRangeFlag(uint8_t value);
  void SetColourPrimaries(uint8_t value);
  void SetTransferCharacteristics(uint8_t value);
  void SetMatrixCoefficients(uint8_t value);
  void SetCodecInitializationDataSize(uint16_t value);
  void SetCodecInitializationData(const std::vector<uint8_t>& value);

  ISOBMFF_EXPORT friend void swap(VPCC& o1, VPCC& o2);

 private:
  class IMPL;

  std::unique_ptr<IMPL> impl;
};
}  // namespace ISOBMFF

#endif /* ISOBMFF_VPCC_HPP */
