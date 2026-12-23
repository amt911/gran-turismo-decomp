// Structured rewrites of functions from 0883627C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883627C {

using namespace gt::game::structured;

// Tail call to 0x08836124 with t0 = 0x08CF1B30 (other arguments pass through).
void func_0883627C(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836124u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B30u});
}

// Tail call to 0x08836124 with t0 = 0x08CF1B4C.
void func_08836288(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836124u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B4Cu});
}

// Tail call to 0x08836124 with t0 = 0x08CF1B68.
void func_08836294(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836124u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B68u});
}

// Tail call to 0x08836124 with t0 = 0x08CF1B84.
void func_088362A0(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836124u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B84u});
}

// Calls virtual +0x54 of the child at `offset` of the array held by `holder`; its float result stays in f0.
static void call_child_float_507(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 child = word(rt, word(rt, word(rt, holder) + 0x14u) + offset);
    if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
    call_virtual(rt, ctx, child, 0x54u, {child});
}

// Tail call to 0x088362AC with t0 = 0x08CF1B30.
void func_08836514(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x088362ACu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B30u});
}

// Tail call to 0x088362AC with t0 = 0x08CF1B4C.
void func_08836520(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x088362ACu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B4Cu});
}

// Tail call to 0x088362AC with t0 = 0x08CF1B68.
void func_0883652C(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x088362ACu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B68u});
}

// Tail call to 0x088362AC with t0 = 0x08CF1B84.
void func_08836538(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x088362ACu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B84u});
}

// Tail call to 0x08836FD4 with t0 = 0x08CF1B30.
void func_08837114(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836FD4u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B30u});
}

// Tail call to 0x08836FD4 with t0 = 0x08CF1B68.
void func_08837120(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08836FD4u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), 0x08CF1B68u});
}

// One-time initialisation: if the flag byte at 0x08CE2C20 is zero, calls 0x08930864 and 0x08930844 and sets it to 1.
// v0 holds the flag byte when it was already set, else the result of the last call.
void func_0883A45C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlag = 0x08CE2C20u;
    const u32 state = u8_at(rt, kFlag);
    give(ctx, state);
    if (state != 0u) return;
    call(rt, ctx, 0x08930864u, {});
    call(rt, ctx, 0x08930844u, {});
    put8(rt, kFlag, 1u);
}

} // namespace st_0883627C
} // namespace gt::game

GT_DECOMP(0x0883627Cu, gt::game::st_0883627C::func_0883627C, gt::ReturnKind::Word);
GT_DECOMP(0x08836288u, gt::game::st_0883627C::func_08836288, gt::ReturnKind::Word);
GT_DECOMP(0x08836294u, gt::game::st_0883627C::func_08836294, gt::ReturnKind::Word);
GT_DECOMP(0x088362A0u, gt::game::st_0883627C::func_088362A0, gt::ReturnKind::Word);
GT_DECOMP(0x08836514u, gt::game::st_0883627C::func_08836514, gt::ReturnKind::Word);
GT_DECOMP(0x08836520u, gt::game::st_0883627C::func_08836520, gt::ReturnKind::Word);
GT_DECOMP(0x0883652Cu, gt::game::st_0883627C::func_0883652C, gt::ReturnKind::Word);
GT_DECOMP(0x08836538u, gt::game::st_0883627C::func_08836538, gt::ReturnKind::Word);
GT_DECOMP(0x08837114u, gt::game::st_0883627C::func_08837114, gt::ReturnKind::Word);
GT_DECOMP(0x08837120u, gt::game::st_0883627C::func_08837120, gt::ReturnKind::Word);
GT_DECOMP(0x0883A45Cu, gt::game::st_0883627C::func_0883A45C, gt::ReturnKind::Word);
