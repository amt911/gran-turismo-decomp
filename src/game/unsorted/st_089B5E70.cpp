// Structured rewrites of functions from 089B5E70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B5E70 {

using namespace gt::game::structured;

// Moves the object's list (+0x138) by `step` and, with a cursor (+0x124, byte +0x158), searches the next position (restoring the old head
// if none) and scrolls (+0x168..+0x174) to keep the node in the window [+0x160, +0x164]. Returns whether it moved, or the plain list step.
void func_089B5E70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = object + 0x138u;
    if (word(rt, object + 0x124u) == 0u || u8_at(rt, object + 0x158u) == 0u) {
        call(rt, ctx, 0x08B2068Cu, {list, step});
        return;
    }
    const u32 old_head = word(rt, list);
    u32 moved = 0u;
    if (call(rt, ctx, 0x08B2068Cu, {list, step}) != 0u) {
        const u32 head = word(rt, list);
        const u32 position = signed_of(step) > 0 ? call(rt, ctx, 0x089B5BD8u, {object, head})
                                                 : call(rt, ctx, 0x089B5B3Cu, {object, head});
        if (signed_of(position) >= 0) {
            call(rt, ctx, 0x08B207A4u, {list, position});
            moved = 1u;
        } else {
            call(rt, ctx, 0x08B207A4u, {list, old_head});
        }
    }
    const u32 node = call(rt, ctx, 0x089B5E10u, {object});
    if (node != 0u) {
        // Each rectangle is four floats: the second is its top, the fourth its height.
        call(rt, ctx, 0x08969B98u, {node, frame.at(0x0u), frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
        const float top = float_at(rt, frame.at(0x4u));
        if (top < float_at(rt, object + 0x160u)) {
            call(rt, ctx, 0x08969B98u,
                 {word(rt, object + 0x120u), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
            const float other = float_at(rt, frame.at(0x14u));
            put(rt, object + 0x16Cu, 0u);
            put_float(rt, object + 0x170u, other);
            const float node_top = float_at(rt, frame.at(0x4u));
            const float window_start = float_at(rt, object + 0x160u);
            put(rt, object + 0x168u, 0u);
            put_float(rt, object + 0x174u, (window_start - node_top) + other);
        } else if (float_at(rt, object + 0x164u) < top + float_at(rt, frame.at(0xCu))) {
            call(rt, ctx, 0x08969B98u,
                 {word(rt, object + 0x120u), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
            const float height = float_at(rt, frame.at(0xCu));
            const float other = float_at(rt, frame.at(0x14u));
            const float node_top = float_at(rt, frame.at(0x4u));
            put_float(rt, object + 0x170u, other);
            put(rt, object + 0x16Cu, 0u);
            const float window_end = float_at(rt, object + 0x164u);
            put(rt, object + 0x168u, 0u);
            put_float(rt, object + 0x174u, other - ((node_top + height) - window_end));
        }
    }
    give(ctx, moved);
}

// Hands the object to 0x08A0E050 unless the word at +0x14 of what 0x08BFE51C returns is set.
void func_089B72F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BFE51Cu, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {object});
}

// With the word at +0x124 set, runs 0x089B7574 or, when the byte at +0x158 is set, 0x089B80AC and returns 2; else goes to 0x0896F9DC.
void func_089B82A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, object + 0x124u) != 0u) {
            const u32 handler = u8_at(rt, object + 0x158u) != 0u ? 0x089B80ACu : 0x089B7574u;
            call(rt, ctx, handler, {object, argument(ctx, 1), 0u});
            give(ctx, 2u);
            return;
        }
    }
    give(ctx, 0u);  // the zero word at +0x124
    tail_call(ctx, 0x0896F9DCu, {object});
}

// Calls 0x089B837C on the object held by the global at 0x08CF4C00.
void func_089B8574(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B837Cu, {word(rt, 0x08CF4C00u)});
}

// 0x089B88A4 with (1, 0xFFFF).
void func_089B88E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B88A4u, {1u, 0xFFFFu});
}

// 0x089B88A4 with (0, 0xFFFF).
void func_089B88F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B88A4u, {0u, 0xFFFFu});
}

// Forwards its three arguments to 0x089B8DA0 with a null fourth one.
void func_089B8EDC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B8DA0u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), 0u});
}

// 0x089B93AC with (1, 0xFFFF).
void func_089B94A0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B93ACu, {1u, 0xFFFFu});
}

// Calls 0x089B99E4 on the object held by the global at 0x08CF4C7C.
void func_089B9B3C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B99E4u, {word(rt, 0x08CF4C7Cu)});
}

// Hands the object to 0x089BCC58 unless the word at +0x14 of what 0x08BFE5F4 returns is set.
void func_089B9C7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BFE5F4u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089BCC58u, {object});
}

// 0x089B9F24 with (1, 0xFFFF).
void func_089B9F74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B9F24u, {1u, 0xFFFFu});
}

// Calls 0x089B9F80 on the object held by the global at 0x08CF4CB8.
void func_089BA0A0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B9F80u, {word(rt, 0x08CF4CB8u)});
}

} // namespace st_089B5E70
} // namespace gt::game

GT_DECOMP(0x089B5E70u, gt::game::st_089B5E70::func_089B5E70, gt::ReturnKind::Word);
GT_DECOMP(0x089B72F4u, gt::game::st_089B5E70::func_089B72F4, gt::ReturnKind::Word);
GT_DECOMP(0x089B82A0u, gt::game::st_089B5E70::func_089B82A0, gt::ReturnKind::Word);
GT_DECOMP(0x089B8574u, gt::game::st_089B5E70::func_089B8574, gt::ReturnKind::Word);
GT_DECOMP(0x089B88E8u, gt::game::st_089B5E70::func_089B88E8, gt::ReturnKind::Word);
GT_DECOMP(0x089B88F4u, gt::game::st_089B5E70::func_089B88F4, gt::ReturnKind::Word);
GT_DECOMP(0x089B8EDCu, gt::game::st_089B5E70::func_089B8EDC, gt::ReturnKind::Word);
GT_DECOMP(0x089B94A0u, gt::game::st_089B5E70::func_089B94A0, gt::ReturnKind::Word);
GT_DECOMP(0x089B9B3Cu, gt::game::st_089B5E70::func_089B9B3C, gt::ReturnKind::Word);
GT_DECOMP(0x089B9C7Cu, gt::game::st_089B5E70::func_089B9C7C, gt::ReturnKind::Word);
GT_DECOMP(0x089B9F74u, gt::game::st_089B5E70::func_089B9F74, gt::ReturnKind::Word);
GT_DECOMP(0x089BA0A0u, gt::game::st_089B5E70::func_089BA0A0, gt::ReturnKind::Word);
