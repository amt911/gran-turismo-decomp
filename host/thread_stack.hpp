// How much of a thread's stack nobody has written to yet.
#pragma once

#include "psprecomp/guest_memory.hpp"

#include <cstdint>

namespace gt {

// Counted from the bottom, as the PSP does (PPSSPP v1.20.4, Core/HLE/sceKernelThread.cpp, sceKernelGetThreadStackFreeSize):
// the first 16 bytes are the system's (the thread's number is there), and a new stack is all one value, here 0. A function
// that wrote zeros at the deepest place counts as if it had not been there.
inline std::uint32_t untouched_stack(const psprecomp::GuestMemory &memory, std::uint32_t bottom, std::uint32_t top) {
    std::uint32_t at = bottom + 0x10u;
    while (at < top && memory.load8(at) == 0u) ++at;
    return (at - bottom - 0x10u) & ~3u;
}

} // namespace gt
