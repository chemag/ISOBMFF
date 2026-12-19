# add executable
#add_executable(main main.cpp)

add_library(isobmff
    AV01.cpp
    AV1C.cpp
    AV2CInBand.cpp
    AV2COutOfBand.cpp
    AV2SampleEntry.cpp
    AVC1.cpp
    AVC3.cpp
    AVCC-NALUnit.cpp
    AVCC.cpp
    BinaryDataStream.cpp
    BinaryFileStream.cpp
    BinaryStream.cpp
    Box.cpp
    CDSC.cpp
    CO64.cpp
    COLR.cpp
    config.h.in
    Container.cpp
    ContainerBox.cpp
    CTTS.cpp
    DEC3.cpp
    EC3.cpp
    DIMG.cpp
    DOPS.cpp
    DisplayableObject.cpp
    ELST.cpp
    DisplayableObjectContainer.cpp
    DREF.cpp
    File.cpp
    FRMA.cpp
    FTYP.cpp
    FullBox.cpp
    HDLR.cpp
    HEV1.cpp
    HVC1.cpp
    HVCC-Array-NALUnit.cpp
    HVCC-Array.cpp
    HVCC.cpp
    IINF.cpp
    ILOC-Item-Extent.cpp
    ILOC-Item.cpp
    ILOC.cpp
    ImageGrid.cpp
    INFE.cpp
    IPCO.cpp
    IPMA-Entry-Association.cpp
    IPMA-Entry.cpp
    IPMA.cpp
    IREF.cpp
    IROT.cpp
    ISPE.cpp
    Matrix.cpp
    MDHD.cpp
    META.cpp
    MP4A.cpp
    MVHD.cpp
    OPUS.cpp
    Parser.cpp
    PITM.cpp
    PIXI-Channel.cpp
    PIXI.cpp
    SCHM.cpp
    SingleItemTypeReferenceBox.cpp
    STCO.cpp
    STSC.cpp
    STSD.cpp
    STSS.cpp
    STSZ.cpp
    STTS.cpp
    STZ2.cpp
    THMB.cpp
    TKHD.cpp
    URL.cpp
    URN.cpp
    Utils.cpp
    VP09.cpp
    VPCC.cpp
    WIN32.cpp

)

target_include_directories(isobmff PUBLIC ../include)

# Enable position-independent code so this static library can be linked into shared libraries
set_target_properties(isobmff PROPERTIES POSITION_INDEPENDENT_CODE ON)
if (WIN32)
  target_link_libraries(isobmff PUBLIC wsock32 ws2_32)
  # This is a static library: Without ISOBMFF_LIB_BUILD, Macros.hpp declares
  # the public classes __declspec(dllimport), and linking against them fails.
  target_compile_definitions(isobmff PUBLIC ISOBMFF_LIB_BUILD)
endif()

# https://cmake.org/cmake/help/latest/guide/tutorial/index.html#adding-a-version-number-and-configured-header-file
configure_file(config.h.in config.h)

# this allows the 'config.h' file to be used throughout the program
target_include_directories(isobmff PUBLIC "${CMAKE_CURRENT_BINARY_DIR}")
