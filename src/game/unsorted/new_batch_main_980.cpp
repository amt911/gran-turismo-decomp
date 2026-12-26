// Main-session batch 980: functions the earlier seeds drafted and the gate refused (a register or a memory word differed,
// or the run faulted), re-read from tools.disasm and fixed where the old draft diverged. Structured C, hand-written.
// Shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main980.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_980 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_at(Runtime &rt, u32 a) { return rt.memory().load16(a); }
u32 fbits(float f) { return std::bit_cast<u32>(f); }
float ffrom(u32 bits) { return std::bit_cast<float>(bits); }

// 0x088BDA50: the object's period (virtual slot +0x14), the phase wrapped back into [0, period) by repeated subtraction,
// then a 2-word container built over `self` (slot 6) is walked: the first element whose +0x14 float exceeds the wrapped
// phase gives the insertion point, and the larger of the two neighbours' answers is the result (float, $f0 on every path).

// 0x0890F664: two counts (the object's slot +8 and a helper over a1), the smaller one bounds a walk over the object's
// slot +0xC children; each child answers through slots +0x24 / +0x10 / +0x14 / +0x18 and the results go into a1 + 0x80.

// 0x08B05DC4: four sub-objects at +0, +0xC, +0x18, +0x24 get their element at index a1+6 / a2+2 (a2 is also stored at
// +0x30). Each one either shifts in place (index inside the block count, stride 112 / 24 / 4 / 2) or grows through the
// append helpers, and the halves at sp+2 / sp+4 / sp+0 are the empties handed to the append paths.

// 0x089A9E58: a ribbon edge. With a positive radius the perpendicular of the segment a1[0..3] (half the radius scaled by
// the length) offsets both control points into a 4-point left strip while the 4 right points are the cap pairs at a2;
// a non-positive radius makes the 2-point variant from a1 only. Either way the strips go to the object's slot +0x10C.

// 0x088EFA1C: fills this+0x24 with the 0x92-byte block from a2 (or the fixed table at 0x08CDD650 when a2 is null), sets
// the kind bytes at +0xC8..+0xCB, refreshes the pair at +0xB6 (from +0x20) and copies the byte at +0xB7 to +0xC9. Then two
// 24-byte records are built on the stack around the result of 0x08BB8784 (a double word) and 0x08BB8838 is handed the
// iterators of the table at +0xCC.

// 0x08A12C54: constructor. Base at 0x089C1614, vtable 0x08CD0418, sub-objects at +0x10 / +0x5C / +0xA0 / +0x140 /
// +0x178 / +0x200 / +0x240, the zeroed tables at +0x78 / +0x8C / +0x1CC / +0x1E0 and the 1.0 pair at +0x1B0.

// 0x089C8818: merges the two counted blocks held by a1 / a2 into the caller's a0 and returns it. Either block's record
// header (at -0xC) is consulted; the result goes through 0x08B8D96C / 0x08B36170 into the 0x0C..0x2F pair of stack
// records, then 0x08AA43CC / 0x08AA58D4 / 0x08B855E0 manage the temporaries, which are released last.

} // namespace
} // namespace new_batch_main_980
} // namespace gt::game

#define NEW980(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_980::name, gt::ReturnKind::kind)

