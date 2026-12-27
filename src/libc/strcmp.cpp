// strcmp from the C library statically linked into GT's executable.
//
// Runtime 0x08B35FD8 (ELF vaddr 0x331FD8). Name evidence: behaviour — compares the NUL-terminated
// strings in a0 and a1 two bytes per iteration and returns, in v0, the difference of the first pair
// of (unsigned) bytes that differ, or of the terminating NULs; 130 callers.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// strcmp from the C library statically linked into GT's executable.
//
// Runtime 0x08B35FD8 (ELF vaddr 0x331FD8). Name evidence: behaviour — compares the NUL-terminated
// strings in a0 and a1 two bytes per iteration and returns, in v0, the difference of the first pair
// of (unsigned) bytes that differ, or of the terminating NULs; 130 callers.
GT_FUNCTION(0x08B35FD8u, gt_libc_strcmp, Word, (Game &game, Ptr<u8> left, Ptr<u8> right)) {
    for (u32 index = 0u;; ++index) {
        const u32 first = left[index];
        const u32 second = right[index];
        if (first != second || first == 0u) return first - second;
    }
}

} // namespace gt::game
