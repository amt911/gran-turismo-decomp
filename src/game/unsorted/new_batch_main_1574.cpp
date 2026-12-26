// New batch main 1574 (draft only, unverified): 30 functions from tools.disasm, structured C.
// Families: a gated pair of calls on a1's word (14 functions), a pair of list calls on a0 (08A9C4C4 / 08A9C52C),
// and single functions. Every exit path sets v0 as the asm does: calls set v0 through `call`, the rest set it explicitly.
// Tail calls leave the frame first (gt::tail_call), as the asm's epilogue does in its delay slot.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1574 {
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

// The gated pair. The word at a1 is s0. first(a0, a1) answers; then 0x08A76F20(s0, answer) must be nonzero, and then
// 0x08A5BAD8(a0, word(a1)) runs and v0 = 1. Any other path gives v0 = 0.
void gated_pair(Runtime &rt, AllegrexContext &ctx, u32 first) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 s0 = word(rt, slot);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 answer = call(rt, ctx, first, {self, slot});
    if (call(rt, ctx, 0x08A76F20u, {s0, answer}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    ctx.gpr[2] = 1u;
}

// 0x08A9C4C4 / 0x08A9C52C (a0 = object): 0x08B344E0(a0 + 0x4C); p = the word at +field (a null p first calls 0x08A5BB7C with
// the string); the count (end - begin) >> 2, arithmetic, is taken before 0x08B3457C(a0 + 0x4C) and is v0.
void list_count(Runtime &rt, AllegrexContext &ctx, u32 field, u32 string) {
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x4Cu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {list});
    const u32 p = word(rt, self + field);
    if (p == 0u) call(rt, ctx, 0x08A5BB7Cu, {string});
    const u32 begin = word(rt, p + 0x14u);
    const u32 end = word(rt, p + 0x18u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    call(rt, ctx, 0x08B3457Cu, {list});
    ctx.gpr[2] = count;
}

} // namespace

// 0x08B223AC (a0 = object, a1 = value): when the word at +0x30 is set, 0x08B2235C(old, object) runs (v0 stays its answer);
// then +0x30 = value; a zero value returns, any other value is the tail call 0x08B221B4(value, object).

// 0x08931D04 / 0x08935AA4 (a0, a1): first = 0x089363FC(a0, a1); g = 0x089364AC(first, a1, code) with v1 = its second answer;
// when g and that v1 are both -1 the result is 0, else 0x08931CA0 / 0x08935640 (a0, -1, g, v1) is the result.
void first_then_combine(Runtime &rt, AllegrexContext &ctx, u32 code, u32 combine) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x089363FCu, {self, argument});
    const gt::GuestResult answer = call_guest(rt, ctx, 0x089364ACu, {first, argument, code}, {});
    const u32 g = answer.v0;
    const u32 g_second = answer.v1;
    ctx.gpr[2] = g;
    if (g == 0xFFFFFFFFu && g_second == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, combine, {self, 0xFFFFFFFFu, g, g_second});
}
} // namespace new_batch_main_1574
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1574::name, gt::ReturnKind::kind)
