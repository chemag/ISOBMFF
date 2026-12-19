/*
 *  Copyright (c) Meta Platforms, Inc. and its affiliates.
 */

/*!
 * @file        STCO.cpp
 */

#include <Parser.hpp>
#include <STCO.hpp>
#include <cstdint>

namespace ISOBMFF {
class STCO::IMPL {
 public:
  IMPL();
  IMPL(const IMPL& o);
  ~IMPL();

  std::vector<uint32_t> _chunk_offset;
};

STCO::STCO() : FullBox("stco"), impl(std::make_unique<IMPL>()) {}

STCO::STCO(const STCO& o)
    : FullBox(o), impl(std::make_unique<IMPL>(*(o.impl))) {}

STCO::STCO(STCO&& o) noexcept : FullBox(std::move(o)), impl(std::move(o.impl)) {
  o.impl = nullptr;
}

STCO::~STCO() {}

STCO& STCO::operator=(STCO o) {
  FullBox::operator=(o);
  swap(*(this), o);

  return *(this);
}

void swap(STCO& o1, STCO& o2) {
  using std::swap;

  swap(static_cast<FullBox&>(o1), static_cast<FullBox&>(o2));
  swap(o1.impl, o2.impl);
}

Error STCO::ReadData(Parser& parser, BinaryStream& stream) {
  Error err;

  err = FullBox::ReadData(parser, stream);
  if (err) return err;

  // unsigned int(32) entry_count;
  uint32_t entry_count;
  err = stream.ReadBigEndianUInt32(entry_count);
  if (err) return err;

  // for (i = 1; i <= entry_count; i++) {
  //   unsigned int(32) chunk_offset;
  // }
  //
  // Read the entries one at a time, rather than reserving entry_count of
  // them up front: entry_count comes from the file, and a box that holds
  // fewer entries than it declares fails at the first missing one.
  for (uint32_t i = 0; i < entry_count; i++) {
    uint32_t chunk_offset;
    err = stream.ReadBigEndianUInt32(chunk_offset);
    if (err) {
      return Error(ErrorCode::InsufficientData,
                   "stco: entry_count is " + std::to_string(entry_count) +
                       " but the box holds only " + std::to_string(i) +
                       " chunk_offset values");
    }
    this->impl->_chunk_offset.push_back(chunk_offset);
  }
  return Error();
}

std::vector<std::pair<std::string, std::string> >
STCO::GetDisplayableProperties() const {
  auto props(FullBox::GetDisplayableProperties());

  props.push_back({"Entry Count", std::to_string(this->GetEntryCount())});
  for (size_t index = 0; index < this->GetEntryCount(); index++) {
    props.push_back(
        {"Chunk Offset", std::to_string(this->GetChunkOffset(index))});
  }

  return props;
}

size_t STCO::GetEntryCount() const { return this->impl->_chunk_offset.size(); }

uint32_t STCO::GetChunkOffset(size_t index) const {
  return this->impl->_chunk_offset[index];
}

STCO::IMPL::IMPL() {}

STCO::IMPL::IMPL(const IMPL& o) : _chunk_offset(o._chunk_offset) {}

STCO::IMPL::~IMPL() {}
}  // namespace ISOBMFF
