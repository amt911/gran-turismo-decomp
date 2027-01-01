// Structured rewrites of functions from 08A5102C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the header of the object `self`: clears the fields and flag bytes, sets the
// 0x400 limit at +0x1C, then calls the member at +0x30; v0 = that call's result.
GT_FUNCTION(0x08A5102Cu, func_08A5102C, Word, (Game &game, Ptr<Object_08A5102C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A5102C_flags> flags = address_of(self->flags);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f9 = 0u;
    self->fA = 0u;
    self->fB = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    flags->f0 = 0u;
    flags->f6 = 0u;
    flags->f1 = 0u;
    flags->f2 = 0u;
    flags->f3 = 0u;
    flags->f4 = 0u;
    self->f1C = 0x400u;
    self->f1E = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    // the delay slot of the call stores it
    const u32 result = RecursiveLock_reset(game, address_of(self->f30));
    put8(game, self + 0x5Du, 0u);
    put8(game, self + 0x5Cu, 0u);
    return result;
}

// Tail call of the virtual slot 0x12C of the object whose table is at *(a0).
GT_FUNCTION(0x08A527D8u, func_08A527D8, Word, (Game &game, Ptr<stType> self)) {
    const Ptr<Object_08A527D8_table> table = self->f0;
      // v0 holds the table when the callee starts
    low_word_before(game, table);
    return call_address(game, table->function_address, {self}).v0;
}

// Builds a counted value from x with the optional count (0x44-byte block when count >= 0),
// checks the pointer is not null, calls its virtual 0x124, creates a 0x18-byte object with
// Class_08CD2100_construct(object, name, 0, p, q), fills `result` with construct_st_record and releases the pointers.
GT_FUNCTION(0x08A52AB8u, make_record_object, Void, (Game &game, Ptr<u32> result, u32 x, Ptr<u8> name, u32 count, u32 p, u32 q)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A5BAB8, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAD8, local_14, 0x14u);
    local_10 = x;
    func_08A52AA8(game, address_of(local_14), address_of(local_10));
    if (signed_of(count) >= 0) {
        const Ptr<stArray> block = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, block, &local_14.core, count);
        local_4 = block;
        Holder_copy_6(game, address_of(local_C), address_of(local_4));
        if (address_of(local_14) != address_of(local_C))
            gt_core_holder_reset(game, &local_14, local_C);
        gt_core_holder_destroy(game, &local_C);
    }
    const u32 pointer = local_14.core;
    if (pointer == 0u) gt_core_null_object_check(game);
    call_virtual(game, pointer, 0x124u, {pointer});
    const Ptr<Object_08A56018> object = allocate_memory(game, 0x18u, 4u);
    Class_08CD2100_construct(game, object, name, 0u, p, q);
    local_0.f0 = object;
    gt_core_holder_copy_2(game, &local_8, &local_0);
    construct_st_record(game, result, &local_14.core, &local_8.core_holder, 0u);
    gt_core_holder_destroy(game, &local_8.core_holder);
    gt_core_holder_destroy(game, &local_14.core);
}

// When *holder is null: walks the nodes from *(self+0x44) to the sentinel self+0x3C and for
// each builds an object with construct_st_record from the node's height and the object's height and
// merges it into *holder with set_record_value_2. Otherwise asks *holder's slot 0x90, opens an
// iterator (slot 0xA8), drains it (slots +8 / +0xC) and hands each element's slots 0x84, 0x5C
// and 0x84(1) to set_member, then releases the iterator.
GT_FUNCTION(0x08A54104u, stStructure_set_value, Word, (Game &game, Ptr<stStructure> self, Ptr<Object_08A54104_1> object, Ptr<Object_08A54104_2> holder)) {
    Ptr<Object_08B5F174> result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if (holder->f0 == 0u) {
        Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->member_tree.member_list.f8);
        const Ptr<Object_08B5F174> end = self + 0x3Cu;
        if (node == end) {
            return 0u;
        }
        for (;;) {
            const Ptr<Object_08A5D460> entry = node->entry.key;
            if (entry == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A54104_height> height = word(game, entry + 0x10u);
            const u32 direct = object->f1C;
            u32 total;
            if (direct != 0u) {
                total = direct + height;
            } else {
                const Ptr<Object_08A54104_owner> owner = object->data_buffer;
                if (owner == 0u) gt_core_null_object_check(game);
                total = owner->base_address + height;
            }
            const Ptr<Object_08A5D460> member = node->entry.key;
            if (member == 0u) gt_core_null_object_check(game);
            construct_st_record(game, address_of(local_C), member + 0xCu, object + 0x18u, total);
            const Ptr<Object_08A54104_1> built = local_C;
            if (built == 0u) gt_core_null_object_check(game);
            set_record_value_2(game, built, holder);
            gt_core_holder_destroy(game, &local_C);
            const Ptr<Object_08B5F174> next = func_08B5F16C(game, node); result = next;
            if (next == end) break;
            node = next;
        }
        return result;
    }
    const u32 first = holder->f0;
    if (call_virtual(game, first, 0x90u, {first}).v0 == 0u) {
        return 0u;
    }
    const u32 start = holder->f0;
    if (start == 0u) gt_core_null_object_check(game);
    call_virtual(game, start, 0xA8u, {address_of(local_10), start});
    for (;;) {
        const Ptr<Object_08A54104_current> current = local_10;
        if (current == 0u) gt_core_null_object_check(game);
        const u32 element = current->f14;
        if (call_virtual(game, element, 8u, {element}).v0 == 0u) {
            return gt_core_holder_destroy(game, &local_10);
        }
        call_virtual(game, element, 0xCu, {element});
        const Ptr<Object_08A54104_item> item = local_10;
        if (item == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A54104_member> member = item->member;
        Holder_copy_3(game, address_of(local_14), address_of(member->f4));
        const u32 first_item = local_14;
        if (first_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, first_item, 0x84u, {address_of(local_4), first_item, 0u});
        const u32 second_item = local_4;
        if (second_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, second_item, 0x5Cu, {address_of(local_8), second_item});
        const u32 third_item = local_14;
        if (third_item == 0u) gt_core_null_object_check(game);
        call_virtual(game, third_item, 0x84u, {address_of(local_0), third_item, 1u});
        set_member(game, object, address_of(local_8), address_of(local_0));
        gt_core_holder_destroy(game, &local_0);
        Symbol_release(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
        gt_core_holder_destroy(game, &local_14);
    }
}

// Destructor: sets the vtable 0x08CB75B8, frees the member at +0x38 (destroy_structure_member_subtree(member,
// *(member+8))), sets the vtable 0x08CB7440 and tail-calls hModule_destroy_2(self).
GT_FUNCTION(0x08A55058u, stStructure_destroy_2, Word, (Game &game, Ptr<Object_08A52660> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_stStructure;
    destroy_structure_member_subtree(game, self + 0x38u, self->f40);
    self->method_table = methods_of_stType;
    frame.close();
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

// Holder_copy_6(a0, 0x08CF6ED8), then tail-calls stString_take_or_empty with the same two arguments.
GT_FUNCTION(0x08A55338u, stString_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    GT_FRAME(0x10u);
    Holder_copy_6(game, self, &g_empty_holder);
    frame.close();
    return stString_take_or_empty(game, self, argument_value);
}

// Holder_copy_6(a0, 0x08CF6ED8), then tail-calls stShort_take_or_empty with the same two arguments.
GT_FUNCTION(0x08A55A70u, stShort_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    GT_FRAME(0x10u);
    Holder_copy_6(game, self, &g_empty_holder);
    frame.close();
    return stShort_take_or_empty(game, self, argument_value);
}

// Stores the halfword returned by the virtual slot 0x38 of the object *(a2) (when not null)
// at *(a1+0x1C), or at *(*(a1+0x18)+0xC) when that word is null.
GT_FUNCTION(0x08A55B48u, stShort_set_value, Void, (Game &game, Ptr<stShort>, Ptr<Object_08A55B48_1> owner, Ptr<Object_08A55B48_2> handle)) {
    GT_FRAME(0x10u);
    Ptr<u16> dest = owner->f1C;
    if (dest == 0u) {
        const Ptr<Object_08A55B48_block> block = owner->block;
        if (block == 0u) gt_core_null_object_check(game);
        dest = block->destination;
    }
    const u32 object = handle->f0;
    if (object != 0u) {
        const u32 value = call_virtual(game, object, 0x38u, {object}).v0;
        *dest = value;
    }
}

// Buffer constructor: base Class_08CD2318_construct, vtable 0x08CD2100, +0xC data, +0x10 size, +0x14 name;
// without data it allocates `size` bytes with allocate(16, size) or gt_libc_memalign, clears them
// with gt_libc_memset and a missing name becomes 0x08B35254.
GT_FUNCTION(0x08A56018u, Class_08CD2100_construct, Void, (Game &game, Ptr<Object_08A56018> self, Ptr<u8> data, u32 size, u32 name, u32 allocate)) {
    GT_FRAME(0x20u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD2100;
    self->handler = name;
    self->fC = data;
    self->size = size;
    if (data != 0u || size == 0u) return;
    const Ptr<u8> allocated = allocate != 0u ? Ptr<u8>(call_pointer(game, allocate, {16u, size}).v0) : Ptr<u8>(static_cast<u32>(gt_libc_memalign(game, 16u, size)));
    self->fC = allocated;
    gt_libc_memset(game, self->fC, 0u, size);
    if (self->handler == 0u) self->handler = 0x08B35254u;
}

// Same buffer constructor as Class_08CD2100_construct, returning Word: v0 = 0x08CD2100 on the paths that
// do not allocate, else the result of gt_libc_memset, or 0x08B35254 when the name was null.
GT_FUNCTION(0x08A560DCu, Class_08CD2100_construct_2, Word, (Game &game, Ptr<Object_08A56018> self, Ptr<u8> data, u32 size, u32 name, u32 allocate)) {
    GT_FRAME(0x20u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD2100;
    self->handler = name;
    self->fC = data;
    self->size = size;
    if (data != 0u || size == 0u) return methods_08CD2100;
    const Ptr<u8> allocated = allocate != 0u ? Ptr<u8>(call_pointer(game, allocate, {16u, size}).v0) : Ptr<u8>(static_cast<u32>(gt_libc_memalign(game, 16u, size)));
    self->fC = allocated;
    const u32 result = gt_libc_memset(game, allocated, 0u, size);
    if (self->handler == 0u) {
        self->handler = 0x08B35254u;
        return 0x08B35254u;
    }
    return result;
}

// Tail-calls the virtual slot 0x12C of the object at *(a0+0x14) with (object, a0, a1); v0 holds
// the vtable when the callee starts.
GT_FUNCTION(0x08A5623Cu, stRecord_assign_value, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5623C_table> table = object->method_table;
    frame.close();
    low_word_before(game, table);
    return call_address(game, table->assign_method, {object, self, second}).v0;
}

} // namespace gt::game
