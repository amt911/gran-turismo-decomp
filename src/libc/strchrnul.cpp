// strchrnul-style search from the C library statically linked into GT's executable.
//
// Runtime 0x08B35ED0 (ELF vaddr 0x331ED0). Name evidence: behaviour — returns, in v0, the address
// of the first byte of the string in a0 equal to the low byte of a1, or of the terminating NUL if
// there is none (never NULL, unlike strchr).
//
// Quirk (reproduced): the search reads whole aligned words; the bytes before an unaligned start are
// replaced by (c ^ 0xFF) so they never match. For c == 0xFF that replacement is 0, which looks like
// the terminator: with an unaligned string the original returns the aligned word's first address,
// before the string.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// strchrnul-style search from the C library statically linked into GT's executable.
//
// Runtime 0x08B35ED0 (ELF vaddr 0x331ED0). Name evidence: behaviour — returns, in v0, the address
// of the first byte of the string in a0 equal to the low byte of a1, or of the terminating NUL if
// there is none (never NULL, unlike strchr).
//
// Quirk (reproduced): the search reads whole aligned words; the bytes before an unaligned start are
// replaced by (c ^ 0xFF) so they never match. For c == 0xFF that replacement is 0, which looks like
// the terminator: with an unaligned string the original returns the aligned word's first address,
// before the string. The high word is the word read from that aligned block.
GT_FUNCTION(0x08B35ED0u, gt_libc_strchrnul, DoubleWord, (Game &game, u32 string, u32 wanted)) {
    const u32 wanted_byte = wanted & 0xFFu;
    const u32 offset = string & 3u;
    Ptr<u32> block = string & ~3u;
    u32 value = *block;
    if (offset != 0u) {
        const u32 fill = wanted_byte ^ 0xFFu;
        for (u32 byte = 0u; byte < offset; ++byte) {
            const u32 shift = byte * 8u;
            value = (value & ~(0xFFu << shift)) | (fill << shift);
        }
    }
    for (;;) {
        for (u32 byte = 0u; byte < 4u; ++byte) {
            const u32 current = (value >> (byte * 8u)) & 0xFFu;
            if (current == 0u || current == wanted_byte) return pair(block + byte, value);
        }
        ++block;
        value = *block;
    }
}

} // namespace gt::game
