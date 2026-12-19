/*******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2017 DigiDNA - www.digidna.net
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 ******************************************************************************/

/*!
 * @header      ISOBMFF.hpp
 * @copyright   (c) 2017, DigiDNA - www.digidna.net
 * @author      Jean-David Gadina - www.digidna.net
 */

#ifndef ISOBMFF_HPP
#define ISOBMFF_HPP

#include <AV01.hpp>
#include <AV1C.hpp>
#include <AV2CInBand.hpp>
#include <AV2COutOfBand.hpp>
#include <AV2SampleEntry.hpp>
#include <AVC1.hpp>
#include <AVC3.hpp>
#include <AVCC.hpp>
#include <BinaryDataStream.hpp>
#include <BinaryFileStream.hpp>
#include <BinaryStream.hpp>
#include <Box.hpp>
#include <CDSC.hpp>
#include <CO64.hpp>
#include <COLR.hpp>
#include <CTTS.hpp>
#include <Container.hpp>
#include <ContainerBox.hpp>
#include <DEC3.hpp>
#include <DIMG.hpp>
#include <DOPS.hpp>
#include <DREF.hpp>
#include <DisplayableObject.hpp>
#include <DisplayableObjectContainer.hpp>
#include <EC3.hpp>
#include <ELST.hpp>
#include <FRMA.hpp>
#include <FTYP.hpp>
#include <File.hpp>
#include <FullBox.hpp>
#include <HDLR.hpp>
#include <HEV1.hpp>
#include <HVC1.hpp>
#include <HVCC.hpp>
#include <IINF.hpp>
#include <ILOC.hpp>
#include <INFE.hpp>
#include <IPCO.hpp>
#include <IPMA.hpp>
#include <IREF.hpp>
#include <IROT.hpp>
#include <ISPE.hpp>
#include <ImageGrid.hpp>
#include <MDHD.hpp>
#include <META.hpp>
#include <MP4A.hpp>
#include <MVHD.hpp>
#include <Macros.hpp>
#include <Matrix.hpp>
#include <OPUS.hpp>
#include <PITM.hpp>
#include <PIXI.hpp>
#include <Parser.hpp>
#include <SCHM.hpp>
#include <STCO.hpp>
#include <STSC.hpp>
#include <STSD.hpp>
#include <STSS.hpp>
#include <STSZ.hpp>
#include <STTS.hpp>
#include <STZ2.hpp>
#include <SingleItemTypeReferenceBox.hpp>
#include <THMB.hpp>
#include <TKHD.hpp>
#include <URL.hpp>
#include <URN.hpp>
#include <Utils.hpp>
#include <VP09.hpp>
#include <VPCC.hpp>

#ifdef _WIN32
#include <WIN32.hpp>
#endif

#endif /* ISOBMFF_HPP */
