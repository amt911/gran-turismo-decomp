// New batch main-913 (draft, unverified). Structured C from tools.disasm: container destructor loops
// (stride 4 and 0x10), the std::string-like copy with a byte buffer, six shared-pointer factory-shaped
// constructors, four two-base initialisers, a range insert/move pair, a float argmax over an array and
// three teardown/tail-call shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_913 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A nested call: v0 comes back as the callee left it, and so does $a1 — the original passes the callee's
// leftover $a1 on whenever it does not set one itself (start of a call: the caller's own $a1, which is what
// call_guest copies into the callee).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[5] = result.a1;
    return ctx.gpr[2];
}
// 0x08939828: builds a stack buffer of ((this->field_4->field_18 + 0x1E) & ~0xF) bytes and runs two
// calls over it: 0x089393B4(this, a1, buffer) then 0x089396F8(this, buffer, a2).
void func_08939828(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 count = word(rt, word(rt, self + 4u) + 0x18u);
    ctx.gpr[29] -= (count + 0x1Eu) & ~0xFu;
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x089393B4u, {self, ctx.gpr[5], buffer});
    call(rt, ctx, 0x089396F8u, {self, buffer, second});
}

// 0x08AE753C: walks the tree rooted at this->field_1C while the child key is negative (movz picks the
// child), compares (key >> a2) with a1 and calls 0x08AE740C(node, next) on a hit; v0 is the shift-negativity
// flag, or the call's result once a hit happened.

// 0x08AE91CC: walks the same tree while the child key is non-negative, each round ORs the callee's
// 0x160 mask into this->field_C and the half at this->field_10+0x70 into the node's half at +0x5C; v0 = 0.

// 0x0880C0AC: releases the two-word block of this->field_30 (the small 0x0880C838 stub when the argument
// holds a pointer, the zeroed pair otherwise), swaps the member at +0x208 and unlocks.

// 0x08C4F268: copies 0x10-byte elements into a2, re-allocating the byte block at +0 (0x08B6461C) for the
// count at +4 and copying it byte by byte; v0 is the final destination.

// 0x0880D564: drops the owned block at +0xE8/+0xEC (0x0896D6A4 first, then 0x0880C020 with the saved a1,
// then the virtual slot 0, then the lazily built global at 0x08D750F8/0x08D75100).

// 0x08938BEC: 0x08938DC8 fills the 0x3C-byte record at sp+0x40, which is copied over sp, its words 0x20/0x10
// land at this+4/+8; when the first one starts with 0x42445447 the base is set up (0x08938AA4 and
// 0x0893A31C(this+0x28, field_C, 3)) and this+8 is returned, otherwise -1.

// 0x08978C74: destructor: swaps in the 0x08CBB740 vtable, releases the four members at +0x1A8..+0x19C, the
// two 0x08BEDDC4 sub-objects, the 0x74 block (0x08A5BC54 with (end-start)&~3), then the three sub-objects and
// the base, and tail calls 0x08A5BC54(this, 0x210, 4).

// 0x089C677C: under the 0x08CF4E98 guard, scans the list at this+0x54 while it is not the this+0x4C
// sentinel: the node's +0x14 object decides through 0x089F0B0C(object, *a1); 0x08B5F100(node) advances.
// v0 = 1 when found, 0 otherwise.

} // namespace
} // namespace new_batch_main_913
} // namespace gt::game

GT_DECOMP(0x08939828u, gt::game::new_batch_main_913::func_08939828, gt::ReturnKind::Word);
