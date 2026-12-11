/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Meta Platforms, Inc.
 * SPDX-FileCopyrightText: Copyright (c) 2017 DigiDNA - www.digidna.net
 * SPDX-License-Identifier: MIT
 */

/*!
 * @header      VP09.hpp
 */

#ifndef ISOBMFF_VP09_HPP
#define ISOBMFF_VP09_HPP

#include <Container.hpp>
#include <FullBox.hpp>
#include <Macros.hpp>
#include <algorithm>
#include <cstdint>
#include <memory>

namespace ISOBMFF {
// VP9 sample entry ("vp09"), as defined in "VP Codec ISO Media File Format
// Binding" v1.0, section 2.1: a VisualSampleEntry (ISO/IEC 14496-12), with
// the same layout as the av01 and avc1 sample entries. Its child boxes are
// the vpcC codec configuration box, plus the optional colr, pasp, btrt,
// fiel, etc.
class ISOBMFF_EXPORT VP09 : public FullBox, public Container {
 public:
  VP09();
  VP09(const VP09& o);
  VP09(VP09&& o) noexcept;
  virtual ~VP09() override;

  VP09& operator=(VP09 o);

  Error ReadData(Parser& parser, BinaryStream& stream) override;
  void WriteDescription(std::ostream& os,
                        std::size_t indentLevel) const override;

  std::vector<std::pair<std::string, std::string> > GetDisplayableProperties()
      const override;

  uint16_t GetDataReferenceIndex() const;
  uint16_t GetWidth() const;
  uint16_t GetHeight() const;
  // horizresolution and vertresolution (16.16 fixed point, typically 72.0):
  // the resolution of the image, in pixels per inch
  uint32_t GetHorizResolutionRaw() const;
  double GetHorizResolution() const;
  uint32_t GetVertResolutionRaw() const;
  double GetVertResolution() const;
  uint16_t GetFrameCount() const;
  std::string GetCompressorName() const;
  uint16_t GetDepth() const;

  void SetDataReferenceIndex(uint16_t value);
  void SetWidth(uint16_t value);
  void SetHeight(uint16_t value);
  void SetHorizResolutionRaw(uint32_t value);
  void SetHorizResolution(double value);
  void SetVertResolutionRaw(uint32_t value);
  void SetVertResolution(double value);
  void SetFrameCount(uint16_t value);
  void SetCompressorName(std::string value);
  void SetDepth(uint16_t value);

  void AddBox(std::shared_ptr<Box> box) override;
  std::vector<std::shared_ptr<Box> > GetBoxes() const override;

  ISOBMFF_EXPORT friend void swap(VP09& o1, VP09& o2);

 private:
  class IMPL;

  std::unique_ptr<IMPL> impl;
};
}  // namespace ISOBMFF

#endif /* ISOBMFF_VP09_HPP */
