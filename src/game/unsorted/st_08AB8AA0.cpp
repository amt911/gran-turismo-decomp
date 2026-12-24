// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8AA0 {

using namespace gt::game::structured;

// Copies the 8-byte pair at src (a1) to dst (a0) and the reversed pair to dst + 8; v0/v1 end as the second pair's low/high words.
void func_08AB9120(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 low = word(rt, src);
    const u32 high = word(rt, src + 4u);
    put(rt, dst, low);
    put(rt, dst + 4u, high);
    const u32 second_low = word(rt, src + 4u);
    const u32 second_high = word(rt, src);
    put(rt, dst + 0xCu, second_low);
    put(rt, dst + 8u, second_high);
    give_pair(ctx, second_low, second_high);
}

// Builds the pair (a1, a2) in two stack slots and passes it to 0x08AB9120 with dst = a0.
void func_08AB9144(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), argument(ctx, 1));
    put(rt, frame.at(4u), argument(ctx, 2));
    call(rt, ctx, 0x08AB9120u, {dst, frame.at(0u)});
}

// Adds delta (a1) to the field at self + 8 and subtracts it from self + 0xC; returns the new field at +0xC.
void func_08AB9168(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 plus = word(rt, self + 8u) + delta;
    const u32 minus = word(rt, self + 0xCu) - delta;
    put(rt, self + 0xCu, minus);
    put(rt, self + 8u, plus);
    give(ctx, minus);
}

// Rounds size (a1) up to 16 and, when self + 4 is null, allocates 0x08B2B4D8(0x10, size), storing the block at +4 and the size at +8.
// Returns the block, or 0 when one was already present.
void func_08AB9448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = (argument(ctx, 1) + 0xFu) & ~0xFu;
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (word(rt, self + 4u) == 0u) {
        result = call(rt, ctx, 0x08B2B4D8u, {0x10u, size});
        put(rt, self + 8u, size);
        put(rt, self + 4u, result);
    }
    give(ctx, result);
}

// Tail call 0x08B1F9B4(0x08CFF988, a0 + 8).
void func_08AB95DC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B1F9B4u, {0x08CFF988u, argument(ctx, 0) + 8u});
}

// Tail call 0x08B1F7B4(0x08CFF988, a0 + 8).
void func_08AB95EC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B1F7B4u, {0x08CFF988u, argument(ctx, 0) + 8u});
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x40 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
void func_08AB9624(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument_value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const u32 object = word(rt, node + 4u);
        if (call_virtual(rt, ctx, object, 0x40u, {object, argument_value}) != 0u) {
            give(ctx, 1u);
            return;
        }
        node = word(rt, node);
        if (node == 0u) {
            give(ctx, 0u);
            return;
        }
    }
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x30 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
void func_08AB98E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument_value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const u32 object = word(rt, node + 4u);
        if (call_virtual(rt, ctx, object, 0x30u, {object, argument_value}) != 0u) {
            give(ctx, 1u);
            return;
        }
        node = word(rt, node);
        if (node == 0u) {
            give(ctx, 0u);
            return;
        }
    }
}

// Tail call 0x08B1F9B4(0x08CFF9BC, a0 + 8).
void func_08AB9C28(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B1F9B4u, {0x08CFF9BCu, argument(ctx, 0) + 8u});
}

// Tail call 0x08B1F7B4(0x08CFF9BC, a0 + 8).
void func_08AB9C38(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B1F7B4u, {0x08CFF9BCu, argument(ctx, 0) + 8u});
}

} // namespace st_08AB8AA0
} // namespace gt::game

GT_DECOMP(0x08AB9120u, gt::game::st_08AB8AA0::func_08AB9120, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9144u, gt::game::st_08AB8AA0::func_08AB9144, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9168u, gt::game::st_08AB8AA0::func_08AB9168, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9448u, gt::game::st_08AB8AA0::func_08AB9448, gt::ReturnKind::Word);
GT_DECOMP(0x08AB95DCu, gt::game::st_08AB8AA0::func_08AB95DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB95ECu, gt::game::st_08AB8AA0::func_08AB95EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9624u, gt::game::st_08AB8AA0::func_08AB9624, gt::ReturnKind::Word);
GT_DECOMP(0x08AB98E8u, gt::game::st_08AB8AA0::func_08AB98E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9C28u, gt::game::st_08AB8AA0::func_08AB9C28, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9C38u, gt::game::st_08AB8AA0::func_08AB9C38, gt::ReturnKind::Word);
