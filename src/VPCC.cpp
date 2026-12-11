/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Meta Platforms, Inc.
 * SPDX-License-Identifier: MIT
 */

/*!
 * @file        VPCC.cpp
 */

#include <Parser.hpp>
#include <VPCC.hpp>
#include <iomanip>
#include <sstream>

namespace ISOBMFF {
class VPCC::IMPL {
 public:
  IMPL();
  IMPL(const IMPL& o);
  ~IMPL();

  uint8_t _profile;
  uint8_t _level;
  uint8_t _bit_depth;
  uint8_t _chroma_subsampling;
  uint8_t _video_full_range_flag;
  uint8_t _colour_primaries;
  uint8_t _transfer_characteristics;
  uint8_t _matrix_coefficients;
  uint16_t _codec_initialization_data_size;
  std::vector<uint8_t> _codec_initialization_data;
};

VPCC::VPCC() : FullBox("vpcC"), impl(std::make_unique<IMPL>()) {}

VPCC::VPCC(const VPCC& o)
    : FullBox(o), impl(std::make_unique<IMPL>(*(o.impl))) {}

VPCC::VPCC(VPCC&& o) noexcept : FullBox(std::move(o)), impl(std::move(o.impl)) {
  o.impl = nullptr;
}

VPCC::~VPCC() {}

VPCC& VPCC::operator=(VPCC o) {
  FullBox::operator=(o);
  swap(*(this), o);

  return *(this);
}

void swap(VPCC& o1, VPCC& o2) {
  using std::swap;

  swap(static_cast<FullBox&>(o1), static_cast<FullBox&>(o2));
  swap(o1.impl, o2.impl);
}

Error VPCC::ReadData(Parser& parser, BinaryStream& stream) {
  Error err;
  uint8_t u8;
  uint16_t u16;

  // FullBox('vpcC', version = 1, 0)
  err = FullBox::ReadData(parser, stream);
  if (err) return err;

  // VPCodecConfigurationRecord
  // unsigned int(8) profile;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetProfile(u8);

  // unsigned int(8) level;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetLevel(u8);

  // unsigned int(4) bitDepth;
  // unsigned int(3) chromaSubsampling;
  // unsigned int(1) videoFullRangeFlag;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetBitDepth((u8 >> 4) & 0x0f);
  this->SetChromaSubsampling((u8 >> 1) & 0x07);
  this->SetVideoFullRangeFlag(u8 & 0x01);

  // unsigned int(8) colourPrimaries;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetColourPrimaries(u8);

  // unsigned int(8) transferCharacteristics;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetTransferCharacteristics(u8);

  // unsigned int(8) matrixCoefficients;
  err = stream.ReadUInt8(u8);
  if (err) return err;
  this->SetMatrixCoefficients(u8);

  // unsigned int(16) codecIntializationDataSize;
  err = stream.ReadBigEndianUInt16(u16);
  if (err) return err;
  this->SetCodecInitializationDataSize(u16);

  // unsigned int(8)[] codecIntializationData;
  std::vector<uint8_t> codec_initialization_data;
  err = stream.Read(codec_initialization_data, u16);
  if (err) return err;
  this->SetCodecInitializationData(codec_initialization_data);

  return Error();
}

std::vector<std::pair<std::string, std::string> >
VPCC::GetDisplayableProperties() const {
  auto props(FullBox::GetDisplayableProperties());

  props.push_back({"Profile", std::to_string(this->GetProfile())});
  props.push_back({"Level", std::to_string(this->GetLevel())});
  props.push_back({"Bit Depth", std::to_string(this->GetBitDepth())});
  props.push_back(
      {"Chroma Subsampling", std::to_string(this->GetChromaSubsampling())});
  props.push_back(
      {"Video Full Range Flag", std::to_string(this->GetVideoFullRangeFlag())});
  props.push_back(
      {"Colour Primaries", std::to_string(this->GetColourPrimaries())});
  props.push_back({"Transfer Characteristics",
                   std::to_string(this->GetTransferCharacteristics())});
  props.push_back(
      {"Matrix Coefficients", std::to_string(this->GetMatrixCoefficients())});
  props.push_back({"Codec Initialization Data Size",
                   std::to_string(this->GetCodecInitializationDataSize())});
  std::vector<uint8_t> codec_initialization_data =
      this->GetCodecInitializationData();
  if (!codec_initialization_data.empty()) {
    std::stringstream ss;
    for (size_t i = 0; i < codec_initialization_data.size(); i++) {
      ss << (i ? " " : "") << std::hex << std::uppercase << std::setfill('0')
         << std::setw(2) << static_cast<uint32_t>(codec_initialization_data[i]);
    }
    props.push_back({"Codec Initialization Data", ss.str()});
  }

  return props;
}

uint8_t VPCC::GetProfile() const { return this->impl->_profile; }

uint8_t VPCC::GetLevel() const { return this->impl->_level; }

uint8_t VPCC::GetBitDepth() const { return this->impl->_bit_depth; }

uint8_t VPCC::GetChromaSubsampling() const {
  return this->impl->_chroma_subsampling;
}

uint8_t VPCC::GetVideoFullRangeFlag() const {
  return this->impl->_video_full_range_flag;
}

uint8_t VPCC::GetColourPrimaries() const {
  return this->impl->_colour_primaries;
}

uint8_t VPCC::GetTransferCharacteristics() const {
  return this->impl->_transfer_characteristics;
}

uint8_t VPCC::GetMatrixCoefficients() const {
  return this->impl->_matrix_coefficients;
}

uint16_t VPCC::GetCodecInitializationDataSize() const {
  return this->impl->_codec_initialization_data_size;
}

std::vector<uint8_t> VPCC::GetCodecInitializationData() const {
  return this->impl->_codec_initialization_data;
}

void VPCC::SetProfile(uint8_t value) { this->impl->_profile = value; }

void VPCC::SetLevel(uint8_t value) { this->impl->_level = value; }

void VPCC::SetBitDepth(uint8_t value) { this->impl->_bit_depth = value; }

void VPCC::SetChromaSubsampling(uint8_t value) {
  this->impl->_chroma_subsampling = value;
}

void VPCC::SetVideoFullRangeFlag(uint8_t value) {
  this->impl->_video_full_range_flag = value;
}

void VPCC::SetColourPrimaries(uint8_t value) {
  this->impl->_colour_primaries = value;
}

void VPCC::SetTransferCharacteristics(uint8_t value) {
  this->impl->_transfer_characteristics = value;
}

void VPCC::SetMatrixCoefficients(uint8_t value) {
  this->impl->_matrix_coefficients = value;
}

void VPCC::SetCodecInitializationDataSize(uint16_t value) {
  this->impl->_codec_initialization_data_size = value;
}

void VPCC::SetCodecInitializationData(const std::vector<uint8_t>& value) {
  this->impl->_codec_initialization_data = value;
}

VPCC::IMPL::IMPL()
    : _profile(0),
      _level(0),
      _bit_depth(0),
      _chroma_subsampling(0),
      _video_full_range_flag(0),
      _colour_primaries(0),
      _transfer_characteristics(0),
      _matrix_coefficients(0),
      _codec_initialization_data_size(0) {}

VPCC::IMPL::IMPL(const IMPL& o)
    : _profile(o._profile),
      _level(o._level),
      _bit_depth(o._bit_depth),
      _chroma_subsampling(o._chroma_subsampling),
      _video_full_range_flag(o._video_full_range_flag),
      _colour_primaries(o._colour_primaries),
      _transfer_characteristics(o._transfer_characteristics),
      _matrix_coefficients(o._matrix_coefficients),
      _codec_initialization_data_size(o._codec_initialization_data_size),
      _codec_initialization_data(o._codec_initialization_data) {}

VPCC::IMPL::~IMPL() {}
}  // namespace ISOBMFF
