/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

/*!
 * @header      STCO.hpp
 */

#ifndef ISOBMFF_STCO_HPP
#define ISOBMFF_STCO_HPP

#include <FullBox.hpp>
#include <Macros.hpp>
#include <algorithm>
#include <memory>
#include <string>

namespace ISOBMFF {
// ChunkOffsetBox ("stco"), ISO/IEC 14496-12:2026, section 8.7.5.2. Gives the
// position of every chunk of the track as a 32-bit offset from the start of
// the file (not of the mdat box). Files that need 64-bit offsets use the
// "co64" box (CO64) instead.
class ISOBMFF_EXPORT STCO : public FullBox {
 public:
  STCO();
  STCO(const STCO& o);
  STCO(STCO&& o) noexcept;
  virtual ~STCO() override;

  STCO& operator=(STCO o);

  Error ReadData(Parser& parser, BinaryStream& stream) override;
  std::vector<std::pair<std::string, std::string> > GetDisplayableProperties()
      const override;

  // the number of chunk_offset values (entry_count)
  size_t GetEntryCount() const;
  uint32_t GetChunkOffset(size_t index) const;

  ISOBMFF_EXPORT friend void swap(STCO& o1, STCO& o2);

 private:
  class IMPL;

  std::unique_ptr<IMPL> impl;
};
}  // namespace ISOBMFF

#endif /* ISOBMFF_STCO_HPP */
