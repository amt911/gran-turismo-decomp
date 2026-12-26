// Main-session batch 1611: 30 thunk-shaped functions and 2 object initialisers. No old draft was named for these, and fix_info.txt has
// no gate detail for them, so they are drafted from the asm alone (tools.disasm).
// Thunk (28): the prologue saves s0/s1/ra; the first call gets a0 = this (unchanged) and a1 = 0x08CF6ED8, the tail call goes to the
// target with a0 = this and a1 = the original a1. v0 is whatever the tail target returns.
// Initialiser (2): 0x08A76ACC(this, a1), then word +0x14 = a1 and the vtable word at +0 (0x08CBEA58 or 0x08CB8578); v0 = vtable.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1611 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The thunk: the first call's result is dropped; the frame is popped before the tail call, as the asm does.
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 helper, u32 tail) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, helper, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {object, argument});
}

// The initialiser: the store of the argument at +0x14 comes before the vtable store at +0, as in the asm; v0 = the vtable.
void init_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object, value});
    put(rt, object + 0x14u, value);
    put(rt, object, vtable);
    ctx.gpr[2] = vtable;
}

} // namespace
} // namespace new_batch_main_1611
} // namespace gt::game

#define NEW1611(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1611::name, gt::ReturnKind::kind)
