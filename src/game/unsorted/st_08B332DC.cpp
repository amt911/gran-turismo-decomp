// Structured rewrites of functions from 08B332DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B332DC {

using namespace gt::game::structured;

// Takes the lock 0x08D691D8 with 0x08B34D40, copies its words +0x10/+0x14 to the pair at `out` (a0), then tail-calls
// 0x08B34D80 with the lock.
void func_08B332DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    constexpr u32 lock = 0x08D691D8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34D40u, {lock});
        const u32 low = word(rt, lock + 0x10u);
        const u32 high = word(rt, lock + 0x14u);
        put(rt, out, low);
        put(rt, out + 4u, high);
    }
    tail_call(ctx, 0x08B34D80u, {lock});
}

// Sets the state at 0x08D69214 for `phase` (a0 = 0 or 1) when priority (a1) is 0xFFFF: tail-calls 0x08B34DA0 for phase 0
// and 0x08B34DA8 for phase 1. Otherwise returns 0xFFFF.
void func_08B338EC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B34DA8u, {0x08D69214u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B34DA0u, {0x08D69214u});
}

// Calls 0x08B33898 on `object` (a0) under the lock 0x08D69214 (0x08B34D40 / 0x08B34D80): returns 1 when the lookup
// result is non-negative, else 0.
void func_08B33A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34D40u, {0x08D69214u});
    const u32 found = call(rt, ctx, 0x08B33898u, {object});
    call(rt, ctx, 0x08B34D80u, {0x08D69214u});
    give(ctx, (~found) >> 31);
}

// Runs the setup sequence on a fresh frame (0x08B34DA8, 0x08B34D40, 0x08B34D80, 0x08B34DA0), storing the negated
// word at 0x08D69270 into 0x08CE0DA0 before 0x08B34D80.
void func_08B34228(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34DA8u, {frame.at(0u)});
    call(rt, ctx, 0x08B34D40u, {frame.at(0u)});
    const u32 negated = 0u - word(rt, 0x08D69270u);
    put(rt, 0x08CE0DA0u, negated);
    call(rt, ctx, 0x08B34D80u, {frame.at(0u)});
    call(rt, ctx, 0x08B34DA0u, {frame.at(0u)});
}

// Applies `mode` (a1): 1 runs the setup sequence (bumping the counter at 0x08D69270 into 0x08CE0DA0), 2 or a negative
// mode calls 0x08B34228; then calls every handler in the list at 0x08D77404 (handler at +8 of the entry, mode, value
// at +0xC). Returns 0.
void func_08B34270(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        if (mode == 1u) {
            call(rt, ctx, 0x08B34DA8u, {frame.at(0u)});
            call(rt, ctx, 0x08B34D40u, {frame.at(0u)});
            const u32 count = word(rt, 0x08D69270u) + 1u;
            put(rt, 0x08CE0DA0u, count);
            put(rt, 0x08D69270u, count);
            call(rt, ctx, 0x08B34D80u, {frame.at(0u), 0x08CE0000u});
            call(rt, ctx, 0x08B34DA0u, {frame.at(0u)});
        } else if (mode == 2u || signed_of(mode) < 0) {
            call(rt, ctx, 0x08B34228u);
        }
        u32 node = word(rt, 0x08D77404u);
        while (node != 0u) {
            const u32 entry = word(rt, node + 4u);
            const u32 handler = word(rt, entry + 8u);
            if (handler != 0u) call_pointer(rt, ctx, handler, {mode, word(rt, entry + 0xCu)});
            node = word(rt, node);
        }
    }
    give(ctx, 0u);
}

// Sets the state at 0x08D69278 for `phase` (a0 = 0 or 1) when priority (a1) is 0xFFFF: tail-calls 0x08B28DC4 for phase 0
// and 0x08B28DCC for phase 1. Otherwise returns 0xFFFF.
void func_08B3553C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DCCu, {0x08D69278u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08D69278u});
}

// Allocates the low 32 bits of the signed product a0 * a1 with 0x08B35DA0 and, when the block is not null, clears it
// with 0x08B36018. Returns the block.
void func_08B35DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = first * second;
    const u32 block = call(rt, ctx, guest::malloc, {size});
    if (block != 0u) call(rt, ctx, guest::memset, {block, 0u, size});
    give(ctx, block);
}

// Clears the hash table `table` (a0: bucket array at +4, count at +8, element count at +0xC): for each bucket below
// the count, marks every node's +0 as 0x08CDA8F8, drops a reference on its owner (+4; at zero calls the owner's
// virtual +4) and releases the node with 0x08B64654. Frees a non-null bucket array with 0x08B61FC0 and zeroes +4/+8/+0xC.
void func_08B379E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 sentinel = 0x08CDA8F8u;
    const u32 table = argument(ctx, 0);
    u32 buckets = word(rt, table + 4u);
    s32 count = signed_of(word(rt, table + 8u));
    if (count > 0) {
        for (s32 index = 0; index < count; ++index) {
            u32 node = word(rt, buckets + static_cast<u32>(index) * 8u);
            while (node != 0u) {
                const u32 owner = word(rt, node + 4u);
                put(rt, node, sentinel);
                const u32 next = word(rt, node + 0xCu);
                if (owner != 0u) {
                    const u32 remaining = word(rt, owner + 4u) - 1u;
                    put(rt, owner + 4u, remaining);
                    if (remaining == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
                }
                call(rt, ctx, 0x08B64654u, {node});
                node = next;
            }
            count = signed_of(word(rt, table + 8u));
            buckets = word(rt, table + 4u);
        }
    }
    if (buckets != 0u) call(rt, ctx, 0x08B61FC0u, {buckets});
    put(rt, table + 0xCu, 0u);
    put(rt, table + 4u, 0u);
    put(rt, table + 8u, 0u);
}

// Reads one character with 0x08B38A14 (-1 at end). If it is a digit, reads the digit run through 0x08B38938 into a
// stack buffer, converts it with 0x08B77BFC and stores the word at `out` (a1). Then calls 0x08B388FC(self) (a0 = self).
// Returns 1 when a character was read, 0 at the end.
void func_08B38A84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 buffer = frame.at(0u);
        const s32 first = signed_of(call(rt, ctx, 0x08B38A14u));
        if (first != -1) {
            if (static_cast<u32>(first - 0x30) < 10u) {
                u32 cursor = buffer;
                s32 digit = first;
                for (;;) {
                    put8(rt, cursor, static_cast<u32>(digit));
                    ++cursor;
                    digit = signed_of(call(rt, ctx, 0x08B38938u, {self}));
                    if (digit == -1 || static_cast<u32>(digit - 0x30) >= 10u) break;
                }
                put8(rt, cursor, 0u);
                const u32 value = call(rt, ctx, 0x08B77BFCu, {buffer});
                put(rt, out, value);
            }
            call(rt, ctx, 0x08B388FCu, {self});
            result = 1u;
        }
    }
    give(ctx, result);
}

} // namespace st_08B332DC
} // namespace gt::game

GT_DECOMP(0x08B332DCu, gt::game::st_08B332DC::func_08B332DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B338ECu, gt::game::st_08B332DC::func_08B338EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33A7Cu, gt::game::st_08B332DC::func_08B33A7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B34228u, gt::game::st_08B332DC::func_08B34228, gt::ReturnKind::Word);
GT_DECOMP(0x08B34270u, gt::game::st_08B332DC::func_08B34270, gt::ReturnKind::Word);
GT_DECOMP(0x08B3553Cu, gt::game::st_08B332DC::func_08B3553C, gt::ReturnKind::Word);
GT_DECOMP(0x08B35DDCu, gt::game::st_08B332DC::func_08B35DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B379E0u, gt::game::st_08B332DC::func_08B379E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B38A84u, gt::game::st_08B332DC::func_08B38A84, gt::ReturnKind::Word);
