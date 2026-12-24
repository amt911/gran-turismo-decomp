// Structured rewrites of functions from 08BF2F18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF2F18 {

using namespace gt::game::structured;

namespace {

// Runs the pointer-to-member at +0x14/+0x18 of `binding` (function or vtable offset; this adjustment * 2 | virtual flag)
// on `object`; returns what the member returns.
static u32 run_first_member_r516(Runtime &rt, AllegrexContext &ctx, u32 binding, u32 object) {
    const u32 adjust = word(rt, binding + 0x18u);
    const u32 function = word(rt, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(rt, word(rt, self) + function);
    return call_pointer(rt, ctx, target, {self, object, function});
}

// Calls the first member on `object` (a1), then tail-calls the second one (+0x24/+0x28) on its result with `extra` (a2).
static void chain_members_r516(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    u32 self = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 result = run_first_member_r516(rt, ctx, binding, object);
        const u32 adjust = word(rt, binding + 0x28u);
        self = result + static_cast<u32>(signed_of(adjust) >> 1);
        if ((adjust & 1u) != 0u) {
            const u32 offset = word(rt, binding + 0x24u);
            const u32 entry = word(rt, self) + offset;
            target = word(rt, entry);
            give(ctx, entry);
        } else {
            target = word(rt, binding + 0x24u);
            give(ctx, 0u);
        }
    }
    tail_call(ctx, target, {self, extra});
}

} // namespace

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
void func_08BF2F18(Runtime &rt, AllegrexContext &ctx) {
    chain_members_r516(rt, ctx);
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
void func_08BF34C0(Runtime &rt, AllegrexContext &ctx) {
    chain_members_r516(rt, ctx);
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
void func_08BF6A54(Runtime &rt, AllegrexContext &ctx) {
    chain_members_r516(rt, ctx);
}

// Chains three bound members of a0 (+0x14, +0x1C) starting on the object *a2; 0x08BF7C30 builds a holder from the
// last result on the stack, which is then stored into a1 and destroyed.
void func_08BF833C(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, binding + 0x18u);
    const u32 object = word(rt, source);
    const u32 function = word(rt, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(rt, word(rt, self) + function);
    const u32 result = call_pointer(rt, ctx, target, {self, function, object, adjust});
    const u32 next_adjust = word(rt, binding + 0x20u);
    const u32 next_self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, binding + 0x1Cu);
        next_target = word(rt, word(rt, next_self) + offset);
    } else {
        next_target = word(rt, binding + 0x1Cu);
    }
    const u32 value = call_pointer(rt, ctx, next_target, {next_self, result});
    call(rt, ctx, 0x08BF7C30u, {frame.at(0u), value});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
void func_08BF86E8(Runtime &rt, AllegrexContext &ctx) {
    chain_members_r516(rt, ctx);
}

// Calls the member at +0x14 of a0 on the object *a2, then the one at +0x1C, which returns a holder on the stack; a
// second holder made from it by 0x08BF7CA0 is stored into a1 and both are destroyed.
void func_08BF8780(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, binding + 0x18u);
    const u32 object = word(rt, source);
    const u32 function = word(rt, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(rt, word(rt, self) + function);
    const u32 result = call_pointer(rt, ctx, target, {self, function, object, adjust});
    const u32 next_adjust = word(rt, binding + 0x20u);
    const u32 next_self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, binding + 0x1Cu);
        next_target = word(rt, word(rt, next_self) + offset);
    } else {
        next_target = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, next_target, {frame.at(0u), next_self});
    call(rt, ctx, 0x08BF7CA0u, {frame.at(4u), frame.at(0u)});
    if (destination != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace st_08BF2F18
} // namespace gt::game

GT_DECOMP(0x08BF2F18u, gt::game::st_08BF2F18::func_08BF2F18, gt::ReturnKind::Word);
GT_DECOMP(0x08BF34C0u, gt::game::st_08BF2F18::func_08BF34C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BF6A54u, gt::game::st_08BF2F18::func_08BF6A54, gt::ReturnKind::Word);
GT_DECOMP(0x08BF833Cu, gt::game::st_08BF2F18::func_08BF833C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF86E8u, gt::game::st_08BF2F18::func_08BF86E8, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8780u, gt::game::st_08BF2F18::func_08BF8780, gt::ReturnKind::Word);
