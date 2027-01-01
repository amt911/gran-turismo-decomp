// Structured rewrites of functions from 08A782D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08A782D8u, hObject_construct_2, Void, (Game &game, Ptr<Object_0881C378> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct_3(game, self);
    self->f10 = 0u;
    const Ptr<Object_089BA6E8_2> field_c = source->fC;
    const Ptr<Object_08A782D8_header> source_header = source->header;
    self->method_table = methods_of_hObject;
    self->class_object = field_c;
    if (source_header == 0u) return;
    const Ptr<Object_089BA6E8_2> node = allocate_memory(game, 0x240u, 4u);
    const Ptr<Object_08A782D8_header> header = source->header;
    const Ptr<Object_08B5F174> links = node + 4u;
    node->member_list.f4 = 0u;
    const u32 subtree = header->subtree;
    node->member_list.key = 0u;
    node->member_list.f0 = 0u;
    node->member_list.f8 = pointer_cast<Object_08B93AE8_result>(links);
    node->member_list.fC = pointer_cast<Object_08B93AE8_result>(links);
    if (subtree != 0u) {
        const Ptr<Object_08B5F174> copy = clone_subtree(game, node, subtree, links);
        node->member_list.f4 = copy;
        Ptr<Object_08B5F174> left = copy;
        for (Ptr<Object_08B5F174> next = left->leftmost.leftmost; next != 0u; next = left->leftmost.leftmost) left = next;
        node->member_list.f8 = pointer_cast<Object_08B93AE8_result>(left);
        Ptr<Object_08B5F174> right = node->member_list.f4;
        for (Ptr<Object_08B5F174> next = right->rightmost.f0; next != 0u; next = right->rightmost.f0) right = next;
        node->member_list.fC = pointer_cast<Object_08B93AE8_result>(right);
        const Ptr<Object_089BA6E8_2> field_14 = header->f14;
        node->member_list.key = field_14;
    }
    self->f10 = node;
}

// Subtracts the 64-bit value the object *ptr's vtable +0x40 returns from self[0x1C]:self[0x18], writes the difference into
// the holder `out` through 0x08A83160 (and the frame temporary), then drops the temporary.
GT_FUNCTION(0x08A83474u, subtract_long, Word, (Game &game, Ptr<Object_08A83474> self, u32 out, u32, Ptr<Object_08A83474_3> ptr)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = ptr->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    const u32 diff_lo = low - result_lo;
    const u32 borrow = low < diff_lo ? 1u : 0u;
    const u32 diff_hi = high - result_hi - borrow;
    new_long_holder_from_words(game, &local_0, out, diff_lo, diff_hi);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// ORs the 64-bit value of *ptr's vtable +0x50 with self[0x1C]:self[0x18], passes the two words to 0x08A83160 over the
// frame temporary, then resets the holder `out` and drops the temporary.
GT_FUNCTION(0x08A83F28u, bitwise_or_long, Word, (Game &game, Ptr<Object_08A83F28> self, u32 out, u32, Ptr<Object_08A83F28_3> ptr)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = ptr->f0;
    const u32 low_mask = self->low_mask;
    const u32 high_mask = self->high_mask;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    new_long_holder_from_words(game, &local_0, out, low_mask | result_lo, high_mask | result_hi);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Pops the last element of the array at self+0x14 (end pointer at self+0x18): unless that slot is the one at self+0x20,
// the latter is reset to the popped value; the end pointer steps back and the popped slot is destroyed by tail call.
GT_FUNCTION(0x08A8C174u, pop_back_2, Void, (Game &game, Ptr<Object_08A192D4_1> self)) {
    const Ptr<Object_08AAE4E4_1> member = address_of(self->f14);
    const Ptr<Object_08A8D308_2> current = address_of(self->path);
    Ptr<u32> end = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A8C174_last> last = member->end - 4u;
        if (current != last) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(current), last->f0);
        end = member->end;
        member->end = end - 4u;
    }
    gt_core_holder_destroy(game, end - 4u);
}

// Fills the record at a0 (vtable 0x08CBE0E0, +0x14 = 0, +0x18 / +0x1C = size a2, +0x20 = a3); for a size != 0 allocates a
// buffer into +0x14 and tail-calls memcpy from a1 (a1 != 0) or memset to zero (a1 = 0) on it.
GT_FUNCTION(0x08A94564u, hByteData_construct, Void, (Game &game, Ptr<hByteData> record, Ptr<u8> source, u32 size, u32 extra)) {
    Ptr<Object_0880D054_2> buffer = 0u;
    {
        GT_FRAME(0x20u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(record));
        record->method_table = pointer_cast<Object_08A93794_answer>(methods_of_hByteData);
        record->buffer = 0u;
        record->capacity = size;
        record->size = size;
        record->align = extra;
        if (size == 0u) return;
        buffer = static_cast<u32>(gt_libc_memalign(game, extra, size));
        record->buffer = buffer;
    }
    if (source != 0u) {
        gt_libc_memcpy(game, buffer, source, size);
    } else {
        gt_libc_memset(game, address_of(buffer->buffer[0u]), 0u, size);
    }
}

} // namespace gt::game
