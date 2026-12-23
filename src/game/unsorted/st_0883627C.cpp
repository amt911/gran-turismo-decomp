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

// result (a0), count (a2), source (a3), values (t0). With a positive count reads the four float children of the
// source's array into values+0xC..+0x18 (0 for a missing fourth); otherwise creates four float holders and assigns
// them to the array's children and to result.
void func_088362AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    const u32 values = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0x10u);
    if (count > 0) {
        call(rt, ctx, 0x08A98674u, {holder, source});
        call_child_float_507(rt, ctx, holder, 0u);
        put_float(rt, values + 0xCu, float_of(given(ctx)));  // f0 as returned
        call_child_float_507(rt, ctx, holder, 4u);
        put_float(rt, values + 0x10u, float_of(given(ctx)));  // f0 as returned
        call_child_float_507(rt, ctx, holder, 8u);
        put_float(rt, values + 0x14u, float_of(given(ctx)));  // f0 as returned
        const u32 array = word(rt, holder);
        if (array == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B7F0u});
        const u32 first = word(rt, array + 0x14u);
        const u32 last = word(rt, array + 0x18u);
        u32 fourth = 0u;
        if (static_cast<u32>(static_cast<s32>(last - first) >> 2) >= 4u) {
            call_child_float_507(rt, ctx, holder, 0xCu);
            fourth = given(ctx);
        }
        put(rt, values + 0x18u, fourth);
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {holder, 4u});
    const auto assign = [&](u32 target, u32 temporary) {
        if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    };
    const auto make = [&](u32 temporary, float value) {
        call(rt, ctx, guest::new_float_object, {temporary}, {value});
    };
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0xCu);
        const u32 target = word(rt, array + 0x14u);
        make(frame.at(0xCu), value);
        assign(target, frame.at(0xCu));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x10u);
        const u32 target = word(rt, array + 0x14u) + 4u;
        make(frame.at(0x8u), value);
        assign(target, frame.at(0x8u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x14u);
        const u32 target = word(rt, array + 0x14u) + 8u;
        make(frame.at(0x4u), value);
        assign(target, frame.at(0x4u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x18u);
        const u32 target = word(rt, array + 0x14u) + 0xCu;
        make(frame.at(0x0u), value);
        assign(target, frame.at(0x0u));
    }
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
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
GT_DECOMP(0x088362ACu, gt::game::st_0883627C::func_088362AC, gt::ReturnKind::Void);
GT_DECOMP(0x08836514u, gt::game::st_0883627C::func_08836514, gt::ReturnKind::Word);
GT_DECOMP(0x08836520u, gt::game::st_0883627C::func_08836520, gt::ReturnKind::Word);
GT_DECOMP(0x0883652Cu, gt::game::st_0883627C::func_0883652C, gt::ReturnKind::Word);
GT_DECOMP(0x08836538u, gt::game::st_0883627C::func_08836538, gt::ReturnKind::Word);
GT_DECOMP(0x08837114u, gt::game::st_0883627C::func_08837114, gt::ReturnKind::Word);
GT_DECOMP(0x08837120u, gt::game::st_0883627C::func_08837120, gt::ReturnKind::Word);
GT_DECOMP(0x0883A45Cu, gt::game::st_0883627C::func_0883A45C, gt::ReturnKind::Word);
