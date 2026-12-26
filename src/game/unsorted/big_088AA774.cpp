// Big function 0x088AA774 (a0 = object, a1 = a position vector, f12..f15 = four scale values). Draft from the equivalence
// fuzzer, re-read against the asm.
//
// Rebuilds the object's render block from the data record at word[word[a0 + 0x4C] + 0x14] (v0 = 0 when either is null).
// The 0x280-byte block at object + 0x5C is cleared; then, with base = object + 0xDC (the original addresses the rest of the
// block from it), the points of the record (count = signed byte at +0, 0x18 bytes each from +4) are written at base + 0x10 * i
// relative to the position (w = 1), the point count and the row counts are packed into the bit field at base + 0x1FC (count at
// bits 0, 4 and 8; the (+1) row count at 12 and 16; the (+2) pair count at 20 and 25), the rows (record + 0x184 + 0x10 * i;
// the fourth float plus 0x08BAE7C8's answer) go to base + 0xE0 + 0x10 * i, the byte pairs (+0x244) to base + 0x1C0, the two
// 4-float vectors to base + 0x1A0 / 0x1B0 for 0x08BAE824, and the object's defaults follow (0x80..0x88 from the position,
// 0xB4, 0xBC, 0x8C, 0xA0 = 1 / f15, 1 / f12, 1 / f13, 1 / f14; 0xC0 / 0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte
// 0x2DC = 1). v0 = 1. 0x08BAE7C8 is handed the address of the stack slot that holds the position pointer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088AA774 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ins: replaces `size` bits of `target` at `position` with the low bits of `value`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

} // namespace

} // namespace big_088AA774
} // namespace gt::game

