// The space where the plain form of include/gt/memory.hpp puts the addresses that have no memory.
#ifdef GT_PLAIN_MEMORY
#include "gt/memory.hpp"

#include <stdexcept>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>
#endif

namespace gt::detail {

u8 *reserve_nowhere() {  // addresses only: it takes no memory, and a read or a write there is a fault
#ifdef _WIN32
    void *space = VirtualAlloc(nullptr, kNowhereBytes, MEM_RESERVE, PAGE_NOACCESS);
    if (space == nullptr) throw std::runtime_error("no address space for the pointers without memory");
#else
    void *space = mmap(nullptr, kNowhereBytes, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (space == MAP_FAILED) throw std::runtime_error("no address space for the pointers without memory");
#endif
    return static_cast<u8 *>(space);
}

}  // namespace gt::detail
#endif
