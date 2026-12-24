// Structured rewrites of functions from 08B379E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B379E0 {

using namespace gt::game::structured;

// Clears the hash table `table` (a0: bucket array at +4, count at +8): for each bucket below the count, marks every
// node's +0 as 0x08CDA8F8, drops a reference on its owner (+4; at zero calls the owner's virtual +4) and releases the
// node with 0x08B64654. Frees a non-null bucket array with 0x08B61FC0 and zeroes +0xC/+4/+8. v0: the 0x08B61FC0 result,
// or the left-over of the loop (index * 8), or entry v0 when the count is not positive.
void func_08B379E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 sentinel = 0x08CDA8F8u;
    const u32 table = argument(ctx, 0);
    const s32 count = s32_at(rt, table + 8u);
    if (count > 0) {
        u32 buckets = word(rt, table + 4u);
        for (u32 index = 0; static_cast<s32>(index) < count; ++index) {
            const u32 node = word(rt, buckets + index * 8u);
            if (node == 0u) continue;
            u32 current = node;
            while (current != 0u) {
                const u32 owner = word(rt, current + 4u);
                put(rt, current, sentinel);
                const u32 next = word(rt, current + 0xCu);
                if (owner != 0u) {
                    const u32 remaining = word(rt, owner + 4u) - 1u;
                    put(rt, owner + 4u, remaining);
                    if (remaining == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
                }
                call(rt, ctx, 0x08B64654u, {current});
                current = next;
                buckets = word(rt, table + 4u);
            }
        }
        give(ctx, word(rt, table + 8u));
    }
    const u32 buckets = word(rt, table + 4u);
    if (buckets != 0u) call(rt, ctx, 0x08B61FC0u, {buckets});
    put(rt, table + 0xCu, 0u);
    put(rt, table + 4u, 0u);
    put(rt, table + 8u, 0u);
}

// Empties the entry array at self+4 (self+0x10 entries): every non-null node and its +0xC chain get the tag
// 0x08CDA8F8 at +0, their owner at +4 is released (virtual slot 4 when its count reaches zero) and the node is freed
// by 0x08B64654. The array is then freed by 0x08B61FC0 and both fields are cleared. v0: the 0x08B61FC0 result, or the
// left-over of the loop (index * 4), or entry v0 when the count is not positive.
void func_08B3846C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 sentinel = 0x08CDA8F8u;
    const u32 self = argument(ctx, 0);
    const s32 count = s32_at(rt, self + 0x10u);
    if (count > 0) {
        u32 entries = word(rt, self + 4u);
        u32 index = 0;
        for (; static_cast<s32>(index) < count; ++index) {
            const u32 head = word(rt, entries + index * 4u);
            if (head == 0u) continue;
            u32 current = head;
            while (current != 0u) {
                const u32 owner = word(rt, current + 4u);
                const u32 next = word(rt, current + 0xCu);
                put(rt, current, sentinel);
                if (owner != 0u) {
                    const u32 uses = word(rt, owner + 4u) - 1u;
                    put(rt, owner + 4u, uses);
                    if (uses == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
                }
                call(rt, ctx, 0x08B64654u, {current});
                current = next;
            }
            entries = word(rt, self + 4u);
        }
        give(ctx, static_cast<u32>(index) * 4u);  // the `sll $v0, $s4, 2` at the loop exit
    }
    const u32 entries = word(rt, self + 4u);
    if (entries != 0u) call(rt, ctx, 0x08B61FC0u, {entries});
    put(rt, self + 0x10u, 0u);
    put(rt, self + 4u, 0u);
}

// Appends one float command to the display list at state + 0x5C: top byte (a + b) << 24 with bits 8..31 of f12;
// v0 is the command with its top byte cleared (the shifted float bits before `ins`).
void func_08B577F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 float_bits = bits_of(float_argument(ctx, 0));
    const u32 shifted = float_bits >> 8;
    const u32 command = with_bit_field((a + b) << 24, shifted, 0u, 24u);
    const u32 cursor = word(rt, state + 0x5Cu);
    put(rt, cursor, command);
    put(rt, state + 0x5Cu, cursor + 4u);
    give(ctx, shifted);
}

} // namespace st_08B379E0
} // namespace gt::game

GT_DECOMP(0x08B379E0u, gt::game::st_08B379E0::func_08B379E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B3846Cu, gt::game::st_08B379E0::func_08B3846C, gt::ReturnKind::Word);
GT_DECOMP(0x08B577F8u, gt::game::st_08B379E0::func_08B577F8, gt::ReturnKind::Word);
