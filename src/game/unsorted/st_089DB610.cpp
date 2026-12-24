// Structured rewrites of functions from 089DB610 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DB610 {

using namespace gt::game::structured;

// Compares the two nodes `*arg` and `*(self + 0x134)` (size words 0xC below each) with 0x08B36170 over the smaller size.
// Unless they match as non-empty with `self + 0x13C` set (or both empty), stores one in `self + 0x134` and runs 0x089DB454.
void func_089DB610(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kSentinel = 0x08D74FD0u;
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 cell = self + 0x134u;
    const u32 left = word(rt, arg);
    const u32 right = word(rt, cell);
    const u32 left_size = word(rt, left - 0xCu);
    put(rt, frame.at(8u), left_size);
    const u32 right_size = word(rt, right - 0xCu);
    put(rt, frame.at(0xCu), right_size);
    const u32 smaller = right_size < left_size ? frame.at(0xCu) : frame.at(8u);
    give(ctx, frame.at(8u));
    const u32 compared = call(rt, ctx, 0x08B36170u, {left, right, word(rt, smaller), smaller});
    if (compared == 0u && left_size == right_size) {
        const u32 size_now = word(rt, right - 0xCu);
        if (size_now == 0u) {
            give(ctx, size_now);
            return;
        }
        const u32 field_13c = word(rt, self + 0x13Cu);
        if (field_13c != 0u) {
            give(ctx, field_13c);
            return;
        }
    }
    const u32 size_now = word(rt, left - 0xCu);
    if (size_now != 0u) {
        give(ctx, size_now);
        call(rt, ctx, 0x08B855E0u, {cell, arg});
    } else {
        put(rt, frame.at(4u), kSentinel + 0xCu);
        give(ctx, kSentinel + 0xCu);
        call(rt, ctx, 0x08BEEF60u, {frame.at(4u), cell});
        const u32 stored = word(rt, frame.at(4u));
        const u32 node = stored - 0xCu;
        if (node != kSentinel) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {stored - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
            }
        }
    }
    call(rt, ctx, 0x089DB454u, {self, 1u});
}

// With `flag` set, runs the object's virtual +0x108 on (object, self + 0x160), then ends in 0x089E0768(self, object, flag, 0, 0)
// with the floats at self + 0x150 / 0x154; otherwise ends in 0x08A07B70(self, object, flag).
void func_089E0D60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    if (flag == 0u) {
        tail_call(ctx, 0x08A07B70u, {self, object, flag});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, object, 0x108u, {object, self + 0x160u, flag});
    }
    // A call, not tail_call: the callee takes two float arguments.
    const float first = float_at(rt, self + 0x150u);
    const float second = float_at(rt, self + 0x154u);
    call(rt, ctx, 0x089E0768u, {self, object, flag, 0u, 0u}, {first, second});
}

} // namespace st_089DB610
} // namespace gt::game

GT_DECOMP(0x089DB610u, gt::game::st_089DB610::func_089DB610, gt::ReturnKind::Word);
GT_DECOMP(0x089E0D60u, gt::game::st_089DB610::func_089E0D60, gt::ReturnKind::Word);
