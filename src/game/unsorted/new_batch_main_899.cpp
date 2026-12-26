// Main-session batch 899 (draft-only; unverified). Structured C from tools.disasm: the record publishers (allocate, build,
// assign through the owner), the base/member constructors of the same class family, and the two object queries whose answer
// is either the word or the byte the 0x22-slot lookup wrote. Shapes for the synthetic cases: shapes_main899.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_899 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The publisher shape: allocate `size` bytes (08A5BC20(size, 4)), build the record into it (constructor takes the fresh
// block and the caller's a1), park the block in the frame's first word and hand it to the owner's insert (a0 = the
// caller's a0, a1 = &block); v0 is that last call's answer.
u32 build_and_assign(Runtime &rt, AllegrexContext &ctx, u32 size, u32 constructor, u32 insert, bool narrow_argument) {
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = ctx.gpr[4];
    const u32 argument = narrow_argument ? (ctx.gpr[5] & 0xFFu) : ctx.gpr[5];
    const u32 object = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, constructor, {object, argument});
    put(rt, frame.at(0u), object);
    return call(rt, ctx, insert, {owner, frame.at(0u)});
}

// Records the caller's a2 (slot +0x10), a3 (+0x8) and t0 (+0xC) on the object the parent initialised, then answers the
// second vtable word.

// Reads the pair at +0x10 / +0x14 into a 0x22-byte lookup, then either the answer's word or its byte at +0x14, or -1.
u32 query_pair(Runtime &rt, AllegrexContext &ctx, bool byte_result) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 first = call(rt, ctx, 0x089363FCu, {self, argument, ctx.gpr[6], ctx.gpr[7]});
    const u32 key = call(rt, ctx, 0x08936578u, {first, argument, word(rt, self + 0x10u), word(rt, self + 0x14u)});
    const u32 second = call(rt, ctx, 0x089363FCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    const u32 found = call(rt, ctx, 0x08936544u, {second, key, 0x22u, frame.at(0u)});
    if (found == 0u) return 0xFFFFFFFFu;
    return byte_result ? rt.memory().load8(frame.at(0x14u)) : word(rt, frame.at(0u));
}

void func_08931A7C(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = query_pair(rt, ctx, false); }
void func_089321E8(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = query_pair(rt, ctx, true); }

// Constructor: the parent takes this/a1/a2/a3; the vtable at +0, the caller's a3 byte at +0x1C, a1 at +0x14 and a2 at
// +0x18.

// Constructor: the parent takes this/a1/a2/a3; the vtable at +0, a1 at +0x14, a2 at +0x18 and the a3 byte at +0x1C.

// Constructor: the parent takes this/a1/a2/a3; the vtable at +0, a2 at +0x18, a3 at +0x1C, the low half of t0 at +0x20
// and a zero half at +0x22.

// Indexes the table at +0xC0 by 760 * a1, asks 088FE518 about the word at +0x14, then hands the entry, the +0x618 word,
// the answer and a zero in a3 (f12 = 0) to 088E9054 as a tail call.

} // namespace
} // namespace new_batch_main_899
} // namespace gt::game

#define NEW899(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_899::name, gt::ReturnKind::kind)
NEW899(0x08931A7Cu, func_08931A7C, Word);
NEW899(0x089321E8u, func_089321E8, Word);
