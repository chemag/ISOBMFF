/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Meta Platforms, Inc.
 * SPDX-FileCopyrightText: Copyright (c) 2017 DigiDNA - www.digidna.net
 * SPDX-License-Identifier: MIT
 */

/*!
 * @file        VP09.cpp
 */

#include <ContainerBox.hpp>
#include <FixedPoint.hpp>
#include <VP09.hpp>

namespace ISOBMFF {
class VP09::IMPL {
 public:
  IMPL();
  IMPL(const IMPL& o);
  ~IMPL();

  uint16_t _data_reference_index;
  uint16_t _width;
  uint16_t _height;
  uint32_t _horizresolution;
  uint32_t _vertresolution;
  uint16_t _frame_count;
  std::string _compressorname;
  uint16_t _depth;

  std::vector<std::shared_ptr<Box> > _boxes;
};

VP09::VP09() : FullBox("vp09"), impl(std::make_unique<IMPL>()) {}

VP09::VP09(const VP09& o)
    : FullBox(o), impl(std::make_unique<IMPL>(*(o.impl))) {}

VP09::VP09(VP09&& o) noexcept : FullBox(std::move(o)), impl(std::move(o.impl)) {
  o.impl = nullptr;
}

VP09::~VP09() {}

VP09& VP09::operator=(VP09 o) {
  FullBox::operator=(o);
  swap(*(this), o);

  return *(this);
}

void swap(VP09& o1, VP09& o2) {
  using std::swap;

  swap(static_cast<FullBox&>(o1), static_cast<FullBox&>(o2));
  swap(o1.impl, o2.impl);
}

Error VP09::ReadData(Parser& parser, BinaryStream& stream) {
  ContainerBox container("????");
  Error err;

  uint8_t temp8;
  uint16_t temp16;
  uint32_t temp32;

  err = stream.ReadUInt8(temp8);
  if (err) return err;
  err = stream.ReadUInt8(temp8);
  if (err) return err;
  err = stream.ReadUInt8(temp8);
  if (err) return err;
  err = stream.ReadUInt8(temp8);
  if (err) return err;
  err = stream.ReadUInt8(temp8);
  if (err) return err;
  err = stream.ReadUInt8(temp8);
  if (err) return err;

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  this->SetDataReferenceIndex(temp16);

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;
  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;
  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  this->SetWidth(temp16);

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  this->SetHeight(temp16);

  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;
  this->SetHorizResolutionRaw(temp32);

  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;
  this->SetVertResolutionRaw(temp32);

  err = stream.ReadBigEndianUInt32(temp32);
  if (err) return err;

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  this->SetFrameCount(temp16);

  std::string tempStr;
  err = stream.ReadString(tempStr, 32);
  if (err) return err;
  this->SetCompressorName(tempStr);

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;
  this->SetDepth(temp16);

  err = stream.ReadBigEndianUInt16(temp16);
  if (err) return err;

  err = container.ReadData(parser, stream);
  if (err) return err;

  this->impl->_boxes = container.GetBoxes();

  return Error();
}

std::vector<std::pair<std::string, std::string> >
VP09::GetDisplayableProperties() const {
  auto props(FullBox::GetDisplayableProperties());

  props.push_back(
      {"Data Reference Index", std::to_string(this->GetDataReferenceIndex())});
  props.push_back({"Width", std::to_string(this->GetWidth())});
  props.push_back({"Height", std::to_string(this->GetHeight())});
  props.push_back({"Horizontal Resolution (raw)",
                   std::to_string(this->GetHorizResolutionRaw())});
  props.push_back(
      {"Horizontal Resolution", std::to_string(this->GetHorizResolution())});
  props.push_back({"Vertical Resolution (raw)",
                   std::to_string(this->GetVertResolutionRaw())});
  props.push_back(
      {"Vertical Resolution", std::to_string(this->GetVertResolution())});
  props.push_back({"Frame Count", std::to_string(this->GetFrameCount())});
  props.push_back({"Compressor Name", this->GetCompressorName()});
  props.push_back({"Depth", std::to_string(this->GetDepth())});

  return props;
}

void VP09::WriteDescription(std::ostream& os, std::size_t indentLevel) const {
  FullBox::WriteDescription(os, indentLevel);
  Container::WriteBoxes(os, indentLevel);
}

uint16_t VP09::GetDataReferenceIndex() const {
  return this->impl->_data_reference_index;
}

uint16_t VP09::GetWidth() const { return this->impl->_width; }

uint16_t VP09::GetHeight() const { return this->impl->_height; }

uint32_t VP09::GetHorizResolutionRaw() const {
  return this->impl->_horizresolution;
}

uint32_t VP09::GetVertResolutionRaw() const {
  return this->impl->_vertresolution;
}

uint16_t VP09::GetFrameCount() const { return this->impl->_frame_count; }

std::string VP09::GetCompressorName() const {
  return this->impl->_compressorname;
}

uint16_t VP09::GetDepth() const { return this->impl->_depth; }

void VP09::SetDataReferenceIndex(uint16_t value) {
  this->impl->_data_reference_index = value;
}

void VP09::SetWidth(uint16_t value) { this->impl->_width = value; }

void VP09::SetHeight(uint16_t value) { this->impl->_height = value; }

void VP09::SetHorizResolutionRaw(uint32_t value) {
  this->impl->_horizresolution = value;
}

void VP09::SetVertResolutionRaw(uint32_t value) {
  this->impl->_vertresolution = value;
}

void VP09::SetFrameCount(uint16_t value) { this->impl->_frame_count = value; }

void VP09::SetCompressorName(std::string value) {
  this->impl->_compressorname = value;
}

void VP09::SetDepth(uint16_t value) { this->impl->_depth = value; }

void VP09::AddBox(std::shared_ptr<Box> box) {
  if (box != nullptr) {
    this->impl->_boxes.push_back(box);
  }
}

std::vector<std::shared_ptr<Box> > VP09::GetBoxes() const {
  return this->impl->_boxes;
}

double VP09::GetHorizResolution() const {
  return FixedPoint::ToDouble(this->impl->_horizresolution, 16);
}

double VP09::GetVertResolution() const {
  return FixedPoint::ToDouble(this->impl->_vertresolution, 16);
}

void VP09::SetHorizResolution(double value) {
  this->impl->_horizresolution = FixedPoint::FromDouble<uint32_t>(value, 16);
}

void VP09::SetVertResolution(double value) {
  this->impl->_vertresolution = FixedPoint::FromDouble<uint32_t>(value, 16);
}

VP09::IMPL::IMPL()
    : _data_reference_index(0),
      _width(0),
      _height(0),
      _horizresolution(0),
      _vertresolution(0),
      _frame_count(0),
      _compressorname(""),
      _depth(0) {}

VP09::IMPL::IMPL(const IMPL& o)
    : _data_reference_index(o._data_reference_index),
      _width(o._width),
      _height(o._height),
      _horizresolution(o._horizresolution),
      _vertresolution(o._vertresolution),
      _frame_count(o._frame_count),
      _compressorname(o._compressorname),
      _depth(o._depth),
      _boxes(o._boxes) {}

VP09::IMPL::~IMPL() {}
}  // namespace ISOBMFF
