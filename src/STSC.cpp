/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

/*!
 * @file        STSC.cpp
 */

#include <Parser.hpp>
#include <STSC.hpp>
#include <cstdint>

namespace ISOBMFF {
class STSC::IMPL {
 public:
  struct Entry {
    uint32_t first_chunk;
    uint32_t samples_per_chunk;
    uint32_t sample_description_index;
  };

  IMPL();
  IMPL(const IMPL& o);
  ~IMPL();

  std::vector<Entry> _entries;
};

STSC::STSC() : FullBox("stsc"), impl(std::make_unique<IMPL>()) {}

STSC::STSC(const STSC& o)
    : FullBox(o), impl(std::make_unique<IMPL>(*(o.impl))) {}

STSC::STSC(STSC&& o) noexcept : FullBox(std::move(o)), impl(std::move(o.impl)) {
  o.impl = nullptr;
}

STSC::~STSC() {}

STSC& STSC::operator=(STSC o) {
  FullBox::operator=(o);
  swap(*(this), o);

  return *(this);
}

void swap(STSC& o1, STSC& o2) {
  using std::swap;

  swap(static_cast<FullBox&>(o1), static_cast<FullBox&>(o2));
  swap(o1.impl, o2.impl);
}

Error STSC::ReadData(Parser& parser, BinaryStream& stream) {
  Error err;

  err = FullBox::ReadData(parser, stream);
  if (err) return err;

  // unsigned int(32) entry_count;
  uint32_t entry_count;
  err = stream.ReadBigEndianUInt32(entry_count);
  if (err) return err;

  // for (i = 1; i <= entry_count; i++) {
  //   unsigned int(32) first_chunk;
  //   unsigned int(32) samples_per_chunk;
  //   unsigned int(32) sample_description_index;
  // }
  //
  // Read the entries one at a time, rather than reserving entry_count of
  // them up front: entry_count comes from the file, and a box that holds
  // fewer entries than it declares fails at the first missing one.
  for (uint32_t i = 0; i < entry_count; i++) {
    IMPL::Entry entry;
    err = stream.ReadBigEndianUInt32(entry.first_chunk);
    if (!err) err = stream.ReadBigEndianUInt32(entry.samples_per_chunk);
    if (!err) err = stream.ReadBigEndianUInt32(entry.sample_description_index);
    if (err) {
      return Error(ErrorCode::InsufficientData,
                   "stsc: entry_count is " + std::to_string(entry_count) +
                       " but the box holds only " + std::to_string(i) +
                       " entries");
    }
    this->impl->_entries.push_back(entry);
  }
  return Error();
}

std::vector<std::pair<std::string, std::string> >
STSC::GetDisplayableProperties() const {
  auto props(FullBox::GetDisplayableProperties());

  props.push_back({"Entry Count", std::to_string(this->GetEntryCount())});
  for (size_t index = 0; index < this->GetEntryCount(); index++) {
    props.push_back(
        {"First Chunk", std::to_string(this->GetFirstChunk(index))});
    props.push_back(
        {"Samples Per Chunk", std::to_string(this->GetSamplesPerChunk(index))});
    props.push_back({"Sample Description Index",
                     std::to_string(this->GetSampleDescriptionIndex(index))});
  }

  return props;
}

size_t STSC::GetEntryCount() const { return this->impl->_entries.size(); }

uint32_t STSC::GetFirstChunk(size_t index) const {
  return this->impl->_entries[index].first_chunk;
}

uint32_t STSC::GetSamplesPerChunk(size_t index) const {
  return this->impl->_entries[index].samples_per_chunk;
}

uint32_t STSC::GetSampleDescriptionIndex(size_t index) const {
  return this->impl->_entries[index].sample_description_index;
}

STSC::IMPL::IMPL() {}

STSC::IMPL::IMPL(const IMPL& o) : _entries(o._entries) {}

STSC::IMPL::~IMPL() {}
}  // namespace ISOBMFF
