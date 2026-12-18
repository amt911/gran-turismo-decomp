// 0x088D13E0 (holder = a0, param1 = a1, context = a2, object = a3): a per-object state machine; the state is the word at
// holder + 0x54 (jump table 0x08C89E94, seven entries). The scene object comes from 0x088DCD28(context, param1); its virtual
// slot 0x8C gives the index count and 0x94 tells per index whether it is inside; the list object at context + 0x14C answers
// slot 0x2C with the object whose slots 0x34 / 0x3C / 0x40 write the three raw angles at sp + 0 / 4 / 8. Repaired from the
// 2026-12-16 draft against the asm (frame slots re-read after the conversion calls); no register spills.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088D13E0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee returned, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order)
// and the float arguments in f12-f15: what the callee is not given stays as the caller had it.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
// A virtual call as the compiler writes it: `lw v1, 0(object); lw v0, slot(v1)` and `jalr v0` with a0 = object
// unless the caller passed another set (the original's v1 / v0 hold the vtable and the target at the call).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments, floats);
}

// 0x088D13E0 (holder = a0, param1 = a1, context = a2, object = a3): a per-object state machine. scene =
// func_088DCD28(context), count = scene's slot 0x8C, list = context->+0x14C's slot 0x2C; list's slots 0x34 / 0x3C /
// 0x40 fill three words at sp + 0, +4, +8 which func_088FB0C8 turns into angles; scene's slot 0x94 decides `inside`
// (how many indices answer non-zero) and the two func_088FB100 results at f22 / f21. The switch on holder->+0x54
// (table 0x08C89E94, 7 entries: 0x088D1570, 0x088D1720, 0x088D168C, 0x088D16FC, 0x088D1708, 0x088D172C twice;
// anything above 6 takes case 0 with v0 = 0): state 1 -> 2, state 3 -> 4, state 4 -> 2 when func_088D0F38 fails,
// states 5/6 -> 0; case 2 runs func_088D0F38 then func_088FB144 and ends at 5 / 6; case 0 (with `inside` non-zero)
// runs two func_088FB144 checks, and when every index was inside compares the two func_088FB100 angles, then
// func_088D390C(sp + 0xC, sp + 0x18) and func_088D2DE0 measure holder->+0 to set state 1 when the scene's slot 0x3C
// moved by more than 0x3FB2B8C3 and |f22| < |f21|. v0 keeps the register the asm leaves on every exit (the last
// call's result, the constant a case stores, or the jump table's entry address).
void func_088D13E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 param1 = ctx.gpr[5];
    const u32 context = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x80u);

    const u32 scene = call_set(rt, ctx, 0x088DCD28u, {context, param1}).v0;
    const u32 count = call_virtual(rt, ctx, scene, 0x8Cu, {scene}).v0;
    const u32 inner = word(rt, context + 0x14Cu);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    const u32 list = call_virtual(rt, ctx, inner, 0x2Cu, {inner}).v0;
    put(rt, frame.at(0x30u), word(rt, context + 0x61Cu));

    u32 inside = 0u;
    for (s32 index = 0; index < static_cast<s32>(count); ++index)
        inside += call_virtual(rt, ctx, scene, 0x94u, {scene, static_cast<u32>(index)}).v0 != 0u ? 1u : 0u;

    call_virtual(rt, ctx, list, 0x34u, {list, frame.at(0u)});
    call_virtual(rt, ctx, list, 0x3Cu, {list, frame.at(4u)});
    call_virtual(rt, ctx, list, 0x40u, {list, frame.at(8u)});

    // Each converted angle is stored into its frame slot in the delay slot of the next call; every later use
    // reads the slot again, after the calls in between (a callee can have changed it).
    const float raw0 = float_at(rt, frame.at(0u));
    const float conv0 = call_set(rt, ctx, 0x088FB0C8u, {object}, {raw0}).f0;
    const float raw1 = float_at(rt, frame.at(4u));
    put_float(rt, frame.at(0u), conv0);
    const float conv1 = call_set(rt, ctx, 0x088FB0C8u, {object}, {raw1}).f0;
    const float raw2 = float_at(rt, frame.at(8u));
    put_float(rt, frame.at(4u), conv1);
    const float conv2 = call_set(rt, ctx, 0x088FB0C8u, {object}, {raw2}).f0;
    put_float(rt, frame.at(8u), conv2);
    const float first_angle =
        call_set(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, frame.at(0u)), float_at(rt, holder)}).f0;
    const float second_angle =
        call_set(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, frame.at(8u)), float_at(rt, holder)}).f0;

    const u32 state = word(rt, holder + 0x54u);
    const bool from_table = state < 7u;
    // The jump table's entry address is what v0 holds when a case starts.
    ctx.gpr[2] = from_table ? 0x08C89E94u + state * 4u : 0u;

    if (from_table && state == 1u) {
        ctx.gpr[2] = 2u;
        put(rt, holder + 0x54u, 2u);
        return;
    }
    if (from_table && state == 2u) {
        const GuestResult cond = call_set(rt, ctx, 0x088D0F38u, {holder, param1, context});
        if (cond.v0 != 0u) {
            ctx.gpr[2] = 3u;
            put(rt, holder + 0x54u, 3u);
        }
        const GuestResult check = call_set(rt, ctx, 0x088FB144u, {object},
                                           {float_at(rt, frame.at(8u)), float_at(rt, holder + 4u), float_at(rt, holder)});
        if (check.v0 != 0u) {
            ctx.gpr[2] = 5u;
            put(rt, holder + 0x54u, 5u);
            return;
        }
        ctx.gpr[2] = 5u;
        if (inside != 0u) return;
        put(rt, holder + 0x54u, 5u);
        if (std::fabs(first_angle) < std::fabs(second_angle)) {
            ctx.gpr[2] = 6u;
            put(rt, holder + 0x54u, 6u);
        }
        return;
    }
    if (from_table && state == 3u) {
        ctx.gpr[2] = 4u;
        put(rt, holder + 0x54u, 4u);
        return;
    }
    if (from_table && state == 4u) {
        if (call_set(rt, ctx, 0x088D0F38u, {holder, param1, context}).v0 != 0u) return;
        ctx.gpr[2] = 2u;
        put(rt, holder + 0x54u, 2u);
        return;
    }
    if (from_table && (state == 5u || state == 6u)) {
        put(rt, holder + 0x54u, 0u);
        return;
    }

    // Case 0 (state 0, or a state above 6 which the asm sends here with v0 = 0).
    if (inside == 0u) return;
    GuestResult check = call_set(rt, ctx, 0x088FB144u, {object},
                                 {float_at(rt, frame.at(0u)), float_at(rt, holder + 4u), float_at(rt, holder)});
    ctx.gpr[2] = 1u; // the delay slot of the branch on the result
    if (static_cast<s32>(check.v0) > 0) {
        put(rt, holder + 0x54u, 1u);
        return;
    }
    check = call_set(rt, ctx, 0x088FB144u, {object},
                     {float_at(rt, frame.at(4u)), float_at(rt, holder + 4u), float_at(rt, holder)});
    ctx.gpr[2] = 1u;
    if (static_cast<s32>(check.v0) < 0) {
        put(rt, holder + 0x54u, 1u);
        return;
    }
    if (count == inside) {
        const float near =
            call_set(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, frame.at(4u)), float_at(rt, frame.at(0u))}).f0;
        const float far =
            call_set(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, holder), float_at(rt, frame.at(0u))}).f0;
        if (far < near) {
            ctx.gpr[2] = 1u; // delay slot of the branch on 0 < far
            if (0.0f < far) {
                put(rt, holder + 0x54u, 1u);
                return;
            }
        }
    }

    if (static_cast<s32>(inside) <= 0) return;
    call_set(rt, ctx, 0x088D390Cu, {word(rt, frame.at(0x30u)), frame.at(0xCu), frame.at(0x18u), 6u},
             {float_at(rt, holder), 0.0f});
    const GuestResult table = call_virtual(rt, ctx, scene, 0x3Cu, {scene});
    ctx.gpr[5] = table.a1; // a1 as the callee left it: func_088D2DE0 gets no a1 from the asm
    const float span = float_at(rt, table.v0 + 4u) - float_at(rt, frame.at(0x1Cu));
    const GuestResult measure = call_set(rt, ctx, 0x088D2DE0u, {word(rt, frame.at(0x30u))}, {span});
    ctx.gpr[2] = measure.v0;
    if (!(std::fabs(first_angle) < std::fabs(second_angle))) return;
    ctx.gpr[2] = 1u;
    if (std::bit_cast<float>(0x3FB2B8C3u) < std::fabs(measure.f0)) put(rt, holder + 0x54u, 1u);
}

} // namespace
} // namespace big_088D13E0
} // namespace gt::game

GT_DECOMP(0x088D13E0u, gt::game::big_088D13E0::func_088D13E0, gt::ReturnKind::Word);
