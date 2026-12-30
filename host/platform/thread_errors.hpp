// What the console answers when it cannot do what a thread asks. PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
#pragma once

#include "gt/memory.hpp"

namespace gt::threads {

constexpr s32 kWrongInterrupt = static_cast<s32>(0x80020064u);
constexpr s32 kInterruptTaken = static_cast<s32>(0x80020067u);
constexpr s32 kNoInterrupt = static_cast<s32>(0x80020068u);
constexpr s32 kWrongSize = static_cast<s32>(0x800200D2u);
constexpr s32 kWrongAddress = static_cast<s32>(0x800200D3u);
constexpr s32 kNoRoom = static_cast<s32>(0x80020190u);
constexpr s32 kWrongPriority = static_cast<s32>(0x80020193u);
constexpr s32 kSmallStack = static_cast<s32>(0x80020194u);
constexpr s32 kWrongThread = static_cast<s32>(0x80020197u);
constexpr s32 kNoThread = static_cast<s32>(0x80020198u);
constexpr s32 kNoSemaphore = static_cast<s32>(0x80020199u);
constexpr s32 kNoEventFlag = static_cast<s32>(0x8002019Au);
constexpr s32 kNoCallback = static_cast<s32>(0x800201A1u);
constexpr s32 kStopped = static_cast<s32>(0x800201A2u);
constexpr s32 kAlreadySuspended = static_cast<s32>(0x800201A3u);
constexpr s32 kNotStopped = static_cast<s32>(0x800201A4u);
constexpr s32 kNotSuspended = static_cast<s32>(0x800201A5u);
constexpr s32 kDeleted = static_cast<s32>(0x800201A7u);  // what it waited for
constexpr s32 kTerminated = static_cast<s32>(0x800201ACu);
constexpr s32 kWrongCount = static_cast<s32>(0x800201B0u);
constexpr s32 kWrongMode = static_cast<s32>(0x800201B1u);
constexpr s32 kNoMutex = static_cast<s32>(0x800201C3u);
constexpr s32 kMutexTaken = static_cast<s32>(0x800201C4u);
constexpr s32 kNotTaken = static_cast<s32>(0x800201C7u);  // a mutex, so many times

}  // namespace gt::threads
