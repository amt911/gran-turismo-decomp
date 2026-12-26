// memcmp from the C library statically linked into GT's executable.
//
// Runtime 0x08B36170 (ELF vaddr 0x332170). Name evidence: behaviour — compares a2 bytes of a0 and
// a1 (unrolled four per iteration, with no test for NUL, so not strncmp) and returns, in v0, the
// difference of the first pair of (unsigned) bytes that differ, or 0; 194 callers.
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// memcmp from the C library statically linked into GT's executable.
//
// Runtime 0x08B36170 (ELF vaddr 0x332170). Name evidence: behaviour — compares `count` bytes of `left` and
// `right` (unrolled four per iteration, with no test for NUL, so not strncmp) and returns the difference of
// the first pair of (unsigned) bytes that differ, or 0; 194 callers.

} // namespace

// The count is signed: count - 5 < 0 (a count of 1..4, or one with the top bit set) goes straight to the tail, which
// compares at most four bytes; otherwise four bytes per iteration while the remaining count stays >= 0. A "negative"
// count of 0xFDFFB1D2 therefore compares 4 bytes, not 4 billion (synthetic case, PR #352). Each byte pair is loaded
// before the previous pair is tested, as the asm's delay slots do.
GT_FUNCTION(0x08B36170u, gt_libc_memcmp, Word, (Game &game, u32 left, u32 right, u32 count)) {
    if (count == 0u) return 0u;
    count -= 5u;
    u32 left_even = u8_at(game, left);
    u32 right_even = 0u, left_odd = 0u, right_odd = 0u;
    if (signed_of(count) >= 0) {
        for (;;) {
            right_even = u8_at(game, right);
            if (left_odd != right_odd) return left_odd - right_odd;
            left_odd = u8_at(game, left + 1u);
            count -= 4u;
            right_odd = u8_at(game, right + 1u);
            if (left_even != right_even) return left_even - right_even;
            left_even = u8_at(game, left + 2u);
            left += 4u;
            right_even = u8_at(game, right + 2u);
            if (left_odd != right_odd) return left_odd - right_odd;
            left_odd = u8_at(game, left - 1u);
            right += 4u;
            right_odd = u8_at(game, right - 1u);
            if (left_even != right_even) return left_even - right_even;
            left_even = u8_at(game, left);
            if (signed_of(count) < 0) break;
        }
        if (left_odd != right_odd) return left_odd - right_odd;
    }
    count += 4u;
    right_even = u8_at(game, right);
    if (count == 0u) return left_even - right_even;
    left_odd = u8_at(game, left + 1u);
    count -= 1u;
    right_odd = u8_at(game, right + 1u);
    if (left_even != right_even) return left_even - right_even;
    if (count == 0u) return left_odd - right_odd;
    count -= 1u;
    left_even = u8_at(game, left + 2u);
    if (left_odd != right_odd) return left_odd - right_odd;
    right_even = u8_at(game, right + 2u);
    if (count == 0u) return left_even - right_even;
    left_odd = u8_at(game, left + 3u);
    if (left_even != right_even) return left_even - right_even;
    right_odd = u8_at(game, right + 3u);
    return left_odd - right_odd;
}

} // namespace gt::game
