// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A554BC {

using namespace gt::game::structured;

} // namespace st_08A554BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A554BC;

// With kind == 2, takes the value at *a3 (holder) and the object *a3's +4 (pointer_slot), asks the object's virtual +0x5C to fill
// the frame, then passes the value, the frame and the object's +4 record to 0x08A565C0 and releases both; v0 = 2 otherwise.
GT_FUNCTION(0x08A57930u, adhoc_init_254118_setMember, Word, (Game &game, u32, u32 source, u32 kind, Ptr<Object_08A57930_3> holder)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A57930_3> pointer_slot = holder;
    GT_LOCAL(u32, slot, 4u);
    GT_LOCAL(u32, scratch, 0u);
    if (kind != 2u) return 2u;
    stRecord_holder_from_2(game, &slot, source);
    const Ptr<Object_08A54104_1> value = slot;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A57930_object> object = pointer_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A57930_table> table = object->method_table;
    const u32 method = table->method;
    call_pointer(game, method, {address_of(scratch), object});
    set_member(game, value, address_of(scratch), pointer_slot + 4u);
    Symbol_release(game, &scratch);
    return gt_core_holder_destroy(game, &slot);
}

// a0 = out, source, a2 = mode, a3 = extra. Mode 0: takes a holder at frame+4, a result holder at frame+8 made from its object, stores
// it in out (unless out is frame+8) and releases both. Mode 1: takes a holder at frame, calls 0x08A56824(object, extra), releases it.
GT_FUNCTION(0x08A57D74u, get_or_set_record_value, Word, (Game &game, u32 out, u32 source, u32 mode, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 0u) {
        GT_LOCAL(u32, first, 4u);
        GT_LOCAL(u32, second, 8u);
        stRecord_holder_from_2(game, &first, source);
        const Ptr<Object_08A54104_1> object = first;
        if (object == 0u) gt_core_null_object_check(game);
        build_held_value_from_object(game, pointer_cast<stArray>(&second), object);
        const u32 made = second;
        if (out != address_of(second)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &second);
        return gt_core_holder_destroy(game, &first);
    }
    if (mode != 1u) return 1u;
    stRecord_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A54104_1> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    set_record_value_2(game, object, extra);
    return gt_core_holder_destroy(game, &local_0);
}

// Allocates a 0x20-byte, 4-aligned block, builds it from a1 (0x08A58394) and registers it in a0 (0x08A76AB4) through a local holder.
GT_FUNCTION(0x08A584B8u, stRecord_new_object_for_2, Word, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A54104_1> block = allocate_memory(game, 0x20u, 4u);
    stRecord_construct_2(game, block, value);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// Copies the string object at self+0x14 (virtual +0x120) into the member holder self+0x18 and its data (destination from self+0x1C
// or the +0xC of self+0x18) into destination a1; returns destination + the size rounded up to 16.
GT_FUNCTION(0x08A58634u, load_data_from_buffer, Word, (Game &game, Ptr<Object_08A58634> self, Ptr<u8> destination)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const u32 member = self + 0x18u;
    GT_LOCAL(Object_08A5BAB8, text, 4u);
    u32 source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 length = call_virtual(game, source, 0x120u, {source}).v0;
    const Ptr<Object_08A56018> block = allocate_memory(game, 0x18u, 4u);
    Class_08CD2100_construct(game, block, 0u, length, 0u, 0u);
    local_0.f0 = block;
    gt_core_holder_copy_2(game, &text, &local_0);
    const u32 made = text.core_holder;
    if (member != address_of(text)) gt_core_holder_reset(game, member, made);
    gt_core_holder_destroy(game, &text.core_holder);
    Ptr<Object_0880D054_2> target = self->target;
    if (target == 0u) {
        const Ptr<Object_08A58634_node> node = self->node;
        if (node == 0u) gt_core_null_object_check(game);
        target = node->target;
    }
    source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 size = call_virtual(game, source, 0x120u, {source}).v0;
    gt_libc_memcpy(game, target, destination, size);
    source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 copied = call_virtual(game, source, 0x120u, {source}).v0;
    return destination + ((copied + 0xFu) & ~0xFu);
}

// a0 = self, a1 = record. For each of the count (self+0x3C) entries of self+0x38, multiplies the index by its virtual +0x120,
// adds the record's +0x1C (or the +0xC of its +0x18), resolves the result with 0x08A57B54(list, stamp, offset) into a frame
// holder, hands it to 0x08A56974 and releases it; returns 0 (also at once when the count is 0).
GT_FUNCTION(0x08A5B2D0u, stArray_process_each_element, Word, (Game &game, Ptr<stArray> self, Ptr<Object_08A5B2D0_1> record)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    if (self->count == 0u) {
        return 0u;
    }
    const Ptr<u32> list = address_of(self->holder);
    const Ptr<u32> stamp = address_of(record->f18);
    u32 index = 0u;
    do {
        const Ptr<stArray> entry = self->holder;
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 size = call_virtual(game, entry, 0x120u, {entry}).v0;
        const u32 scaled = static_cast<u32>(static_cast<s32>(index) * static_cast<s32>(size));
        ++index;
        const u32 key = record->key;
        u32 offset = key + scaled;
        if (key == 0u) {
            const Ptr<Object_08A5B2D0_owner> owner = record->f18;
            if (owner == 0u) gt_core_null_object_check(game);
            offset = owner->offset + scaled;
        }
        construct_st_record(game, address_of(local_0), list, stamp, offset);
        const Ptr<Object_08A56974> result = local_0;
        if (result == 0u) gt_core_null_object_check(game);
        call_held_object_virtual_with_self(game, result);
        gt_core_holder_destroy(game, &local_0);
    } while (index < self->count);
    return 0u;
}

// a0 = owner, a1 = record, a2 = count, a3 = output. Scales the virtual +0x120 size of owner+0x38 by the count, adds the record's
// +0x1C (or the +0xC of its +0x18), resolves that extent with 0x08A57B54(owner+0x38, record+0x18, extent) into a frame holder,
// gives it to output through 0x08A56824 and releases it.
GT_FUNCTION(0x08A5B4D8u, stArray_set_element_value, Word, (Game &game, Ptr<stArray> owner, Ptr<Object_08A5B4D8_1> record, u32 count, u32 output)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<u32> list = address_of(owner->holder);
    const Ptr<stArray> entry = owner->holder;
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 size = call_virtual(game, entry, 0x120u, {entry}).v0;
    const u32 scaled = static_cast<u32>(static_cast<s32>(size) * static_cast<s32>(count));
    const u32 key = record->f1C;
    u32 extent = key + scaled;
    if (key == 0u) {
        const Ptr<Object_08A5B4D8_node> node = record->node;
        if (node == 0u) gt_core_null_object_check(game);
        extent = node->extent + scaled;
    }
    construct_st_record(game, address_of(local_0), list, address_of(record->node), extent);
    const Ptr<Object_08A54104_1> result = local_0;
    if (result == 0u) gt_core_null_object_check(game);
    set_record_value_2(game, result, output);
    return gt_core_holder_destroy(game, &local_0);
}

// Takes the 64-bit value at a0+0x18 (low) / +0x1C (high) through 0x08B6EE4C; when its answer is <= 0 it calls 0x08B6EE80 on the
// value halved logically (plus the low bit) and 0x08B71328 on that result twice, else only 0x08B6EE80 on the value.
GT_FUNCTION(0x08A5D9D4u, hULong_to_double, DoubleWord, (Game &game, Ptr<hULong> record)) {
    GT_FRAME(0x10u);
    const u32 value_hi = record->high_word;
    const Ptr<u32> value_lo = record->low_word;
    const u32 answer = compare_signed_int64(game, value_lo, value_hi, 0u, 0u);
    const u32 carry = value_hi << 31;
    if (signed_of(answer) > 0) {
        return convert_int64_to_double(game, value_lo, value_hi);
    }
    const u32 half_lo = (value_lo >> 1) | carry;
    const u32 half_hi = value_hi >> 1;
    const u32 low = (value_lo & 1u) | half_lo;
    const u64 both = convert_int64_to_double(game, low, half_hi);
    const u32 result_lo = static_cast<u32>(both);
    const u32 result_hi = static_cast<u32>(both >> 32);
    return double_add(game, result_lo, result_hi, result_lo, result_hi);
}

// a0 = self, a2 = holder of an object whose virtual +0x4C value is wrapped by 0x08A5FA8C into a frame temporary, handed to self
// through 0x08A76ABC and released; returns self.
GT_FUNCTION(0x08A5FAECu, hUInt_converted, Word, (Game &game, Ptr<hUInt> self, u32, Ptr<Object_08A5FAEC_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5FAEC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5FAEC_table> table = object->method_table;
    const u32 method = table->method_offset;
    const u32 value = call_pointer(game, method, {object}).v0;
    hUInt_new_object_for_2(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

} // namespace gt::game

