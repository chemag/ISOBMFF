/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

/*!
 * @header      CO64.hpp
 */

#ifndef ISOBMFF_CO64_HPP
#define ISOBMFF_CO64_HPP

#include <FullBox.hpp>
#include <Macros.hpp>
#include <algorithm>
#include <memory>
#include <string>

namespace ISOBMFF {
// ChunkLargeOffsetBox ("co64"), ISO/IEC 14496-12:2026, section 8.7.5.2. The
// 64-bit variant of the "stco" box (STCO): gives the position of every chunk
// of the track as a 64-bit offset from the start of the file (not of the
// mdat box).
class ISOBMFF_EXPORT CO64 : public FullBox {
 public:
  CO64();
  CO64(const CO64& o);
  CO64(CO64&& o) noexcept;
  virtual ~CO64() override;

  CO64& operator=(CO64 o);

  Error ReadData(Parser& parser, BinaryStream& stream) override;
  std::vector<std::pair<std::string, std::string> > GetDisplayableProperties()
      const override;

  // the number of chunk_offset values (entry_count)
  size_t GetEntryCount() const;
  uint64_t GetChunkOffset(size_t index) const;

  ISOBMFF_EXPORT friend void swap(CO64& o1, CO64& o2);

 private:
  class IMPL;

  std::unique_ptr<IMPL> impl;
};
}  // namespace ISOBMFF

#endif /* ISOBMFF_CO64_HPP */
