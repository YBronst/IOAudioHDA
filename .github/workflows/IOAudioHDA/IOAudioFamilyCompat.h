//
//  IOAudioFamilyCompat.h
//  IOAudioHDA
//
//  Force-included when building the embedded IOAudioFamily sources.
//  Maps allocation APIs that newer kernels added (macOS 12+) to IOMalloc /
//  IOMallocZero / IOFree, which every kernel from macOS 11 exports.
//
//  Copyright (c) 2026 chris1111. All rights reserved.
//

#ifndef IOAudioHDA_IOAudioFamilyCompat_h
#define IOAudioHDA_IOAudioFamilyCompat_h

#ifndef __ASSERT_MACROS_DEFINE_VERSIONS_WITHOUT_UNDERSCORES
#define __ASSERT_MACROS_DEFINE_VERSIONS_WITHOUT_UNDERSCORES 1
#endif
#include <IOKit/IOLib.h>
#include <AssertMacros.h>

#ifndef IOMallocType
#define IOMallocType(type)          ((type *)IOMallocZero(sizeof(type)))
#endif
#ifndef IOFreeType
#define IOFreeType(ptr, type)       IOFree((ptr), sizeof(type))
#endif
#ifndef IOMallocData
#define IOMallocData(size)          IOMalloc(size)
#endif
#ifndef IOMallocZeroData
#define IOMallocZeroData(size)      IOMallocZero(size)
#endif
#ifndef IOFreeData
#define IOFreeData(ptr, size)       IOFree((ptr), (size))
#endif
#ifndef IONewData
#define IONewData(type, count)      IONew(type, count)
#endif
#ifndef IODeleteData
#define IODeleteData(ptr, type, count) IODelete(ptr, type, count)
#endif


// The embedded IOAudioFamily must not register class names that Apple's IOAudioFamily also
// registers: the kernel refuses duplicate class names, so Apple's family (and AppleUSBAudio,
// which needs it) would fail to load. Every embedded class gets an IOAudioHDA_ prefix.
#define IOAudioClientBufferSet         IOAudioHDA_IOAudioClientBufferSet
#define IOAudioControl                 IOAudioHDA_IOAudioControl
#define IOAudioControlUserClient       IOAudioHDA_IOAudioControlUserClient
#define IOAudioDevice                  IOAudioHDA_IOAudioDevice
#define IOAudioEngine                  IOAudioHDA_IOAudioEngine
#define IOAudioEngineEntry             IOAudioHDA_IOAudioEngineEntry
#define IOAudioEngineUserClient        IOAudioHDA_IOAudioEngineUserClient
#define IOAudioLevelControl            IOAudioHDA_IOAudioLevelControl
#define IOAudioPort                    IOAudioHDA_IOAudioPort
#define IOAudioSelectorControl         IOAudioHDA_IOAudioSelectorControl
#define IOAudioStream                  IOAudioHDA_IOAudioStream
#define IOAudioTimeIntervalFilter      IOAudioHDA_IOAudioTimeIntervalFilter
#define IOAudioTimeIntervalFilterFIR   IOAudioHDA_IOAudioTimeIntervalFilterFIR
#define IOAudioTimeIntervalFilterIIR   IOAudioHDA_IOAudioTimeIntervalFilterIIR
#define IOAudioTimerEvent              IOAudioHDA_IOAudioTimerEvent
#define IOAudioToggleControl           IOAudioHDA_IOAudioToggleControl

#endif
