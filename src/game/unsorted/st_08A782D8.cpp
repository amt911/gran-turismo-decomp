// Structured rewrites of functions from 08A782D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A782D8 {

using namespace gt::game::structured;

// Copy-constructs the map `self` from `source`: base init, vtable and +0xC, then (when source has a header node) a new
// 0x240-byte header node with a copy of the tree under source's root and its leftmost / rightmost links and +0x14.
void func_08A782D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A5B860u, {self});
    put(rt, self + 0x10u, 0u);
    const u32 field_c = word(rt, source + 0xCu);
    const u32 source_header = word(rt, source + 0x10u);
    give(ctx, field_c);
    put(rt, self, 0x08CD3C58u);
    put(rt, self + 0xCu, field_c);
    if (source_header == 0u) return;
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    const u32 header = word(rt, source + 0x10u);
    const u32 links = node + 4u;
    put(rt, node + 8u, 0u);
    const u32 subtree = word(rt, header + 8u);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, links);
    put(rt, node + 0x10u, links);
    if (subtree != 0u) {
        const u32 copy = call(rt, ctx, 0x08C2605Cu, {node, subtree, links});
        put(rt, node + 8u, copy);
        u32 left = copy;
        for (u32 next = word(rt, left + 8u); next != 0u; next = word(rt, left + 8u)) left = next;
        put(rt, node + 0xCu, left);
        u32 right = word(rt, node + 8u);
        for (u32 next = word(rt, right + 0xCu); next != 0u; next = word(rt, right + 0xCu)) right = next;
        put(rt, node + 0x10u, right);
        const u32 field_14 = word(rt, header + 0x14u);
        put(rt, node + 0x14u, field_14);
        give(ctx, field_14);
    }
    put(rt, self + 0x10u, node);
}

// Subtracts the 64-bit value the object *ptr's vtable +0x40 returns from self[0x1C]:self[0x18], writes the difference into
// the holder `out` through 0x08A83160 (and the frame temporary), then drops the temporary.
void func_08A83474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, ptr);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 result_lo = call_virtual(rt, ctx, object, 0x40u, {object});
    const u32 result_hi = given_high(ctx);
    const u32 diff_lo = low - result_lo;
    const u32 borrow = low < diff_lo ? 1u : 0u;
    const u32 diff_hi = high - result_hi - borrow;
    call(rt, ctx, 0x08A83160u, {frame.at(0u), out, diff_lo, diff_hi});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// ORs the 64-bit value of *ptr's vtable +0x50 with self[0x1C]:self[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
void func_08A83F28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, ptr);
    const u32 low_mask = word(rt, self + 0x18u);
    const u32 high_mask = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 result_lo = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 result_hi = given_high(ctx);
    call(rt, ctx, 0x08A83160u, {frame.at(0u), out, low_mask | result_lo, high_mask | result_hi});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Pops the last element of the array at self+0x14 (end pointer at self+0x18): unless that slot is the one at self+0x20,
// the latter is reset to the popped value; the end pointer steps back and the popped slot is destroyed by tail call.
void func_08A8C174(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 0x14u;
    const u32 current = self + 0x20u;
    u32 end = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 last = word(rt, member + 4u) - 4u;
        give(ctx, current);
        if (current != last) call(rt, ctx, guest::holder_reset, {current, word(rt, last)});
        end = word(rt, member + 4u);
        put(rt, member + 4u, end - 4u);
    }
    tail_call(ctx, 0x08A5B9ECu, {end - 4u, end});
}

// Fills the record at a0 (vtable 0x08CBE0E0, +0x14 = 0, +0x18 / +0x1C = size a2, +0x20 = a3); for a size != 0 allocates a
// buffer into +0x14 and tail-calls memcpy from a1 (a1 != 0) or memset to zero (a1 = 0) on it.
void func_08A94564(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    u32 buffer = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A76ACCu, {record});
        give(ctx, 0x08CBE0E0u);
        put(rt, record, 0x08CBE0E0u);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, size);
        put(rt, record + 0x1Cu, size);
        put(rt, record + 0x20u, extra);
        if (size == 0u) return;
        buffer = call(rt, ctx, 0x08B35840u, {extra, size});
        put(rt, record + 0x14u, buffer);
    }
    if (source != 0u) {
        tail_call(ctx, 0x08B79A88u, {buffer, source, size});
    } else {
        tail_call(ctx, 0x08B36018u, {buffer, 0u, size});
    }
}

} // namespace st_08A782D8
} // namespace gt::game

GT_DECOMP(0x08A782D8u, gt::game::st_08A782D8::func_08A782D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A83474u, gt::game::st_08A782D8::func_08A83474, gt::ReturnKind::Word);
GT_DECOMP(0x08A83F28u, gt::game::st_08A782D8::func_08A83F28, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C174u, gt::game::st_08A782D8::func_08A8C174, gt::ReturnKind::Word);
GT_DECOMP(0x08A94564u, gt::game::st_08A782D8::func_08A94564, gt::ReturnKind::Word);
