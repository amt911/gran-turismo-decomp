// New batch main 1012 (drafted from tools.disasm, structured C). Draft only: nothing here has been through the
// differential gate yet. Written by hand from the asm; the shapes for the synthetic generator are in
// /home/andres/repos/gt-ops/shapes/shapes_main1012.txt.
// 0x088AA774 is the rework of a draft that mismatched (the render block base is the object's +0xDC, not the
// cleared +0x5C block: every field it wrote landed 0x80 low).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1012 {
namespace {

using namespace gt::game::hot;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(psprecomp::Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The Allegrex `ins` (bit field insert): the low `width` bits of `source` go to bit `at` of `value`.
u32 insert_bits(u32 value, u32 source, unsigned at, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << at;
    return (value & ~mask) | ((source << at) & mask);
}

// 0x088AA774 (a0 = object, a1 = a position vec3, f12-f15 = four scale values): clears the object's 0x280-byte
// render block at +0x5C, then rebuilds the block proper at +0xDC from the record at word[word[a0+0x4C]+0x14]:
// the (at most 127) 4-word points of the record relative to the position (w = 1), the record's three signed row
// counts packed into the bit field word at +0x2D8 (4 bits each at 0, 4, 8 and 12, 16; 5 bits at 20 and 25), the
// second group of rows at +0x1BC (stride 0x10, the fourth float plus 0x08BAE7C8's answer), the byte pairs at
// +0x29C, the two 4-float vectors at +0x27C / +0x28C (relative to the position, w = 1) for 0x08BAE824 at the
// block and at +0x6C, and the object's own defaults (0x80..0x88 from the position, 0x8C/0xA0/0xB4/0xBC = 1/scale,
// 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC = 1). v0 = 1, or 0 when the object has no record.

// 0x08B43014 (a0 = object, a1/a2 = two values, a3 = fp, t0-t3 = a flag, two masks, a value and a third mask):
// adds this object to the keyed table at +0x454 of itself: it walks the object's three virtual entry points (+0x90
// twice, always re-read from the vtable), reads the 16-bit pair at +0 / +0x28 of the 0x60-byte node 0x08B2CB18 hands
// it, calls 0x08B3E45C with the 0xC-byte node and 0x08B42E74 with the halves (stack argument -1), then inserts the
// 0xC-byte node under key s7: the occupancy byte at +0x400, the node word at +0 and the key at +0x200 of the table,
// with the node's +4 / +8 doubly linked to the nearest occupied slots below and above, and finally frees the
// 0x08B42204 lock. v0 = s7 (the 0x08B42204 answer), or -1 when either the first virtual or 0x08B42204 answers
// negative.

} // namespace

} // namespace new_batch_main_1012
} // namespace gt::game

#define NEW1012(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1012::name, gt::ReturnKind::kind)
