// memmove from the C library statically linked into GT's executable.
//
// Runtime 0x08B79BAC (ELF vaddr 0x375BAC), 76 callers. Name evidence: behaviour — copies a2 bytes from
// a1 to a0 backwards when the destination starts inside the source (a1 < a0 < a1 + a2), forwards
// otherwise; it follows memcpy in the library.
//
// Quirk (reproduced, caught by the differential harness): the backward path returns a0 + a2, not
// a0 — the original keeps the destination END in its return register ($10) and never rewinds it.
// The forward path returns a0.
// A count of -3..-1 between differently aligned pointers copies nothing: the unaligned path divides it by 4 (signed)
// and tests the remainder with `blez`. Backwards that leaves a0 + a2 in v0.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// memmove from the C library statically linked into GT's executable.
//
// Runtime 0x08B79BAC (ELF vaddr 0x375BAC), 76 callers. Name evidence: behaviour — copies `count` bytes from
// `source` to `dest` backwards when the destination starts inside the source (source < dest < source + count),
// forwards otherwise; it follows memcpy in the library.
//
// Quirk (reproduced, caught by the differential harness): the backward path returns dest + count, not
// dest — the original keeps the destination END in its return register ($10) and never rewinds it.
// The forward path returns dest.
// A count of -3..-1 between differently aligned pointers copies nothing: the unaligned path divides it by 4 (signed)
// and tests the remainder with `blez`. Backwards that leaves dest + count in v0.
GT_FUNCTION(0x08B79BACu, gt_libc_memmove, Word, (Game &game, u32 dest, u32 source, u32 count)) {
    const bool nothing = count >= 0xFFFFFFFDu && ((source ^ dest) & 3u) != 0u;
    if (source < dest && dest < source + count) {
        if (nothing) return dest + count;
        for (u32 i = count; i-- > 0u;) put8(game, dest + i, u8_at(game, source + i));
        return dest + count;
    }
    if (nothing) return dest;
    for (u32 i = 0u; i < count; ++i) put8(game, dest + i, u8_at(game, source + i));
    return dest;
}

} // namespace gt::game
