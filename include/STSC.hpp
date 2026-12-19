/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

/*!
 * @header      STSC.hpp
 */

#ifndef ISOBMFF_STSC_HPP
#define ISOBMFF_STSC_HPP

#include <FullBox.hpp>
#include <Macros.hpp>
#include <algorithm>
#include <memory>
#include <string>

namespace ISOBMFF {
// SampleToChunkBox ("stsc"), ISO/IEC 14496-12:2026, section 8.7.4.2. Groups
// the chunks of a track into runs of chunks that hold the same number of
// samples and use the same sample description. Each entry gives the first
// chunk of a run (1-based), its samples_per_chunk, and its
// sample_description_index. A run extends until the first_chunk of the next
// entry, and the last run extends to the last chunk of the track (the
// entry_count of the "stco" or "co64" box).
class ISOBMFF_EXPORT STSC : public FullBox {
 public:
  STSC();
  STSC(const STSC& o);
  STSC(STSC&& o) noexcept;
  virtual ~STSC() override;

  STSC& operator=(STSC o);

  Error ReadData(Parser& parser, BinaryStream& stream) override;
  std::vector<std::pair<std::string, std::string> > GetDisplayableProperties()
      const override;

  // the number of entries (entry_count)
  size_t GetEntryCount() const;
  uint32_t GetFirstChunk(size_t index) const;
  uint32_t GetSamplesPerChunk(size_t index) const;
  uint32_t GetSampleDescriptionIndex(size_t index) const;

  ISOBMFF_EXPORT friend void swap(STSC& o1, STSC& o2);

 private:
  class IMPL;

  std::unique_ptr<IMPL> impl;
};
}  // namespace ISOBMFF

#endif /* ISOBMFF_STSC_HPP */
