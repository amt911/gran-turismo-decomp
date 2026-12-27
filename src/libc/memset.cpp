// memset from the C library statically linked into GT's executable.
//
// Runtime 0x08B36018 (ELF vaddr 0x332018). Name evidence: behaviour — a0 = destination, the low byte
// of a1 is replicated across a word, a2 = byte count, returns the destination in v0 — plus the
// classic unrolled word loop with a computed jump into its store run for the tail (see
// docs/FACTS.md).
//
// Behaviour (reproduced, including its quirk):
//   - count < 9: exactly `count` bytes are written.
//   - count >= 9: the value is replicated to a word; an unaligned head is stored with swr, the body
//     with word stores (64- and 16-byte blocks, then single words), and the tail with
//     `swl value, 0(dest + count)`. A correct memset would use dest + count - 1: with little-endian
//     swl semantics this stores from the start of that last word up to and INCLUDING dest + count,
//     so whenever dest + count is not word-aligned GT's memset writes one byte past the buffer.
//     The recompiled original does exactly that; the differential harness caught the difference.
//   - 128 bytes or more (after the head) to an address with bit 26 set (VRAM): once 64-byte aligned, the branch
//     around the block loop still runs `count &= 63` in its delay slot, so the whole 64-byte blocks are never
//     written and the rest goes right after the aligned head.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// memset from the C library statically linked into GT's executable.
//
// Runtime 0x08B36018 (ELF vaddr 0x332018). Name evidence: behaviour — dest = destination, the low byte
// of value is replicated across a word, count = byte count, returns the destination in v0 — plus the
// classic unrolled word loop with a computed jump into its store run for the tail (see
// docs/FACTS.md).
//
// Behaviour (reproduced, including its quirk):
//   - count < 9: exactly `count` bytes are written.
//   - count >= 9: the value is replicated to a word; an unaligned head is stored with swr, the body
//     with word stores (64- and 16-byte blocks, then single words), and the tail with
//     `swl value, 0(dest + count)`. A correct memset would use dest + count - 1: with little-endian
//     swl semantics this stores from the start of that last word up to and INCLUDING dest + count,
//     so whenever dest + count is not word-aligned GT's memset writes one byte past the buffer.
//     The recompiled original does exactly that; the differential harness caught the difference.
//   - 128 bytes or more (after the head) to an address with bit 26 set (VRAM): once 64-byte aligned, the branch
//     around the block loop still runs `count &= 63` in its delay slot, so the whole 64-byte blocks are never
//     written and the rest goes right after the aligned head.
GT_FUNCTION(0x08B36018u, gt_libc_memset, Word, (Game &game, Ptr<u8> dest, u32 value, u32 count)) {
    const u32 fill = value & 0xFFu;
    u32 remaining = count;
    if (remaining >= 9u) {
        const u32 head = (0u - dest) & 3u;
        const u32 rest = remaining - head;
        const u32 aligned = dest + head;
        const u32 lead = (0u - aligned) & 63u;
        if (rest >= 128u && (((aligned + lead) >> 26u) & 1u) != 0u) remaining -= (rest - lead) & ~63u;
    }
    for (u32 index = 0u; index < remaining; ++index) dest[index] = fill;
    // Quirk of the original tail store (see above): one extra byte at dest + count.
    if (count >= 9u && ((dest + remaining) & 3u) != 0u) dest[remaining] = fill;
    return dest;
}

} // namespace gt::game
