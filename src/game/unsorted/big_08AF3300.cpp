// 0x08AF3300 (a0 = self, a1 = a camera-like object with virtual slots 0xC / 0x8 that fill 0x40-byte matrices, a2 = point count,
// a3 = array of 3-float points, t0 = a matrix operand): fits a view of the points. Written by hand from `tools/disasm` as
// structured C. It copies the object's matrix to self + 0x20, then four times: derives an eye/target pair from the previous
// pass (0x08B4AA68 / 0x08B4AA34 vector difference / sum, 0x08B4A5E8 scale), builds a look-at matrix with 0x08B509EC, multiplies it
// (0x08B4E9CC), projects every point with 0x08B4ACE0 and keeps, per axis, the smallest and largest x/y ratio (and the
// projected point that gave it) in the frame's extent block at sp + 0x1B0; the extents and self's rectangle (+4..+0x10)
// select the axis (a1 = max-x ratio <= max-y ratio) the next pass solves along. After the fourth pass it writes the final matrix
// into self + 0x60. The frame floats sit at the original's offsets because the callees read and write them; the stack float
// argument of 0x08B509EC (its ninth) is stored at sp + 0.
// Not reached by the corpus: see the commit message.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AF3300 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-; v0, v1 and f0 land in the context as after the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v0, 0(object); lw v1, slot(v0); jalr v1`: v0 = the vtable, v1 = the slot's function before the call.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[2] = table;
    ctx.gpr[3] = word(rt, table + slot);
    call_indirect(rt, ctx, ctx.gpr[3], arguments);
}


// The operand order of a float operation decides which NaN `add.s` / `sub.s` / `div.s` hands on when both operands are
// NaN, and the multiply is the PSP's (psp_mul: inf * 0 is 0x7FC00000); each stays a call so the original's `fs op ft` order holds.
[[gnu::noinline]] float add(float first, float second) { return first + second; }
[[gnu::noinline]] float sub(float first, float second) { return first - second; }
[[gnu::noinline]] float div(float first, float second) { return first / second; }
// neg.s flips the sign bit even of a NaN; out of line so `a + -b` is not folded into `a - b`.
[[gnu::noinline]] float neg(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u); }

constexpr u32 kSub = 0x08B4AA68u;   // (out, a, b): out = a - b, three floats
constexpr u32 kAdd = 0x08B4AA34u;   // (out, a, b): out = a + b, three floats
constexpr u32 kScale = 0x08B4A5E8u; // (vector, $f12): vector *= f12
constexpr u32 kLookAt = 0x08B509ECu;
constexpr u32 kProject = 0x08B4ACE0u; // (out, matrix, point)

void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

// 0x08B509EC with the eight float registers the original loads and its ninth argument at sp + 0.
u32 look_at(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 out, u32 first, u32 second) {
    put_float(rt, frame.at(0x00u), float_at(rt, frame.at(0x70u)));
    const GuestResult result =
        call_f(rt, ctx, kLookAt, {out},
               {float_at(rt, frame.at(0x5Cu)), float_at(rt, frame.at(0x60u)), float_at(rt, frame.at(0x64u)),
                float_at(rt, first), float_at(rt, first + 4u), float_at(rt, first + 8u), float_at(rt, frame.at(0x68u)),
                float_at(rt, frame.at(0x6Cu))});
    (void)second;
    return result.v0;
}

} // namespace

} // namespace big_08AF3300
} // namespace gt::game

