// Structured rewrites of functions from 08A782D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copy-constructs the map `self` from `source`: base init, vtable and +0xC, then (when source has a header node) a new
// 0x240-byte header node with a copy of the tree under source's root and its leftmost / rightmost links and +0x14.
GT_FUNCTION(0x08A782D8u, func_08A782D8, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A5B860(game, self);
    put(game, self + 0x10u, 0u);
    const u32 field_c = word(game, source + 0xCu);
    const u32 source_header = word(game, source + 0x10u);
    put(game, self, 0x08CD3C58u);
    put(game, self + 0xCu, field_c);
    if (source_header == 0u) return;
    const u32 node = func_08A5BC20(game, 0x240u, 4u);
    const u32 header = word(game, source + 0x10u);
    const u32 links = node + 4u;
    put(game, node + 8u, 0u);
    const u32 subtree = word(game, header + 8u);
    put(game, node + 0x14u, 0u);
    put(game, node + 4u, 0u);
    put(game, node + 0xCu, links);
    put(game, node + 0x10u, links);
    if (subtree != 0u) {
        const u32 copy = func_08C2605C(game, node, subtree, links);
        put(game, node + 8u, copy);
        u32 left = copy;
        for (u32 next = word(game, left + 8u); next != 0u; next = word(game, left + 8u)) left = next;
        put(game, node + 0xCu, left);
        u32 right = word(game, node + 8u);
        for (u32 next = word(game, right + 0xCu); next != 0u; next = word(game, right + 0xCu)) right = next;
        put(game, node + 0x10u, right);
        const u32 field_14 = word(game, header + 0x14u);
        put(game, node + 0x14u, field_14);
    }
    put(game, self + 0x10u, node);
}

// Subtracts the 64-bit value the object *ptr's vtable +0x40 returns from self[0x1C]:self[0x18], writes the difference into
// the holder `out` through 0x08A83160 (and the frame temporary), then drops the temporary.
GT_FUNCTION(0x08A83474u, func_08A83474, Word, (Game &game, u32 self, u32 out, u32, u32 ptr)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, ptr);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    const u32 diff_lo = low - result_lo;
    const u32 borrow = low < diff_lo ? 1u : 0u;
    const u32 diff_hi = high - result_hi - borrow;
    func_08A83160(game, frame.at(0u), out, diff_lo, diff_hi);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// ORs the 64-bit value of *ptr's vtable +0x50 with self[0x1C]:self[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
GT_FUNCTION(0x08A83F28u, func_08A83F28, Word, (Game &game, u32 self, u32 out, u32, u32 ptr)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, ptr);
    const u32 low_mask = word(game, self + 0x18u);
    const u32 high_mask = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    func_08A83160(game, frame.at(0u), out, low_mask | result_lo, high_mask | result_hi);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Pops the last element of the array at self+0x14 (end pointer at self+0x18): unless that slot is the one at self+0x20,
// the latter is reset to the popped value; the end pointer steps back and the popped slot is destroyed by tail call.
GT_FUNCTION(0x08A8C174u, func_08A8C174, Void, (Game &game, u32 self)) {
    const u32 member = self + 0x14u;
    const u32 current = self + 0x20u;
    u32 end = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 last = word(game, member + 4u) - 4u;
        if (current != last) gt_core_holder_reset(game, current, word(game, last));
        end = word(game, member + 4u);
        put(game, member + 4u, end - 4u);
    }
    gt_core_holder_destroy(game, end - 4u);
}

// Fills the record at a0 (vtable 0x08CBE0E0, +0x14 = 0, +0x18 / +0x1C = size a2, +0x20 = a3); for a size != 0 allocates a
// buffer into +0x14 and tail-calls memcpy from a1 (a1 != 0) or memset to zero (a1 = 0) on it.
GT_FUNCTION(0x08A94564u, func_08A94564, Void, (Game &game, u32 record, u32 source, u32 size, u32 extra)) {
    u32 buffer = 0u;
    {
        Frame frame(game, 0x20u);
        func_08A76ACC(game, record);
        put(game, record, 0x08CBE0E0u);
        put(game, record + 0x14u, 0u);
        put(game, record + 0x18u, size);
        put(game, record + 0x1Cu, size);
        put(game, record + 0x20u, extra);
        if (size == 0u) return;
        buffer = static_cast<u32>(gt_libc_memalign(game, extra, size));
        put(game, record + 0x14u, buffer);
    }
    if (source != 0u) {
        gt_libc_memcpy(game, buffer, source, size);
    } else {
        gt_libc_memset(game, buffer, 0u, size);
    }
}

} // namespace gt::game
