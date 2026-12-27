// strlen from the C library statically linked into GT's executable.
//
// Runtime 0x08B35F60 (ELF vaddr 0x331F60). Name evidence: behaviour — a0 = string, returns in v0
// the number of bytes before the first NUL; 146 callers.
//
// The original reads whole aligned words (bytes before an unaligned start are forced non-zero) and
// tests each byte; it writes nothing, so a byte loop gives the same result.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// strlen from the C library statically linked into GT's executable.
//
// Runtime 0x08B35F60 (ELF vaddr 0x331F60). Name evidence: behaviour — a0 = string, returns in v0
// the number of bytes before the first NUL; 146 callers.
//
// The original reads whole aligned words (bytes before an unaligned start are forced non-zero) and
// tests each byte; it writes nothing, so a byte loop gives the same result.
GT_FUNCTION(0x08B35F60u, gt_libc_strlen, Word, (Game &game, Ptr<u8> string)) {
    u32 length = 0;
    while (string[length] != 0u) ++length;
    return length;
}

} // namespace gt::game
