// Structured rewrites of functions from 08C3A0A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two member function pointers of self (+0x14/+0x18, then +0x1C/+0x20) starting at *holder (a2) to build a text, and
// stores it in `text` (a1). t0 and `text` are the arguments of 0x08AA2920, whose result goes to the second member.
GT_FUNCTION(0x08C3A0A8u, Class_08CD5DE8_call_chained_text_method, Word, (Game &game, Ptr<Object_08C3A0A8> self, u32 text, Ptr<Object_08C3A0A8_2> holder, u32, u32 parameter_source)) {
    GT_FRAME(0x30u);
    const u32 parameter = get_held_uint(game, parameter_source);

    const u32 member = self->member;
    const u32 object = holder->f0;
    const u32 slot = self->slot;
    const Ptr<Object_08C3A0A8_adjusted> adjusted = object + static_cast<u32>(signed_of(member) >> 1);
    u32 target = slot;
    if ((member & 1u) != 0u) {
        const Ptr<Object_08C3A0A8_entry> entry = adjusted->entry_base + slot;
        target = entry->target;
        low_word_before(game, entry);
    }
    const u32 first = call_address(game, target, {adjusted, member, slot, target}).v0;

    const u32 next_member = self->next_member;
    const Ptr<Object_08C3A0A8_next_adjusted> next_adjusted = first + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_slot = self->next_slot;
        next_target = word(game, next_adjusted->method_table + next_slot);
    } else {
        next_target = self->next_slot;
    }
    GT_LOCAL(u32, built, 0u);
    GT_LOCAL(u32, shaped, 4u);
    call_pointer(game, next_target, {address_of(built), next_adjusted, parameter});

    assign_converted_holder_2(game, address_of(shaped), address_of(built));
    if (text != address_of(shaped)) gt_core_holder_reset(game, text, shaped);
    gt_core_holder_destroy(game, &shaped);
    return gt_core_holder_destroy(game, &built);
}

// Destructor of the object at a0: clears the list at +0x14 and frees its storage, then destroys the base parts and the
// object itself (0x20 bytes).
GT_FUNCTION(0x08C3BDF8u, Class_08CD5E80_destroy_and_free, Void, (Game &game, Ptr<Object_08AB70A4> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C3BDF8_list> list = self + 0x14u;
    self->method_table = methods_08CD5E80;
    const u32 list_end = list->end;
    destroy_holders_3(game, list->begin, list_end, frame.at(0u));
    const Ptr<u32> begin = list->begin;
    if (begin != 0u) free_memory(game, begin);
    self->method_table = methods_08CD5E30;
    gt_core_holder_destroy(game, address_of(self->member_holder));
    func_08A5BB5C(game, address_of(self->method_table));
    free_memory(game, self);
}

// Destructor of the object at a0: drops its reference on the string at +0x14 (unless it is the shared empty one), then
// destroys the base parts and the object itself (0x18 bytes).
GT_FUNCTION(0x08C3BE94u, Class_08CD5E58_destroy_and_free, Void, (Game &game, Ptr<Object_08AB6F7C_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08838DA8_1> text = self->text;
    const u32 header = text - 0xCu;
    self->method_table = methods_08CD5E58;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    self->method_table = methods_08CD5E30;
    gt_core_holder_destroy(game, address_of(self->member_holder));
    func_08A5BB5C(game, address_of(self->method_table));
    free_memory(game, self);
}

// Destructor of the object at a0 that keeps its memory: drops its reference on the string at +0x14 (unless it is the shared
// empty one), then destroys the base parts.
GT_FUNCTION(0x08C3BFB8u, Class_08CD5E58_destroy, Word, (Game &game, Ptr<Object_08AB6F7C_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08838DA8_1> text = self->text;
    const u32 header = text - 0xCu;
    self->method_table = methods_08CD5E58;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    self->method_table = methods_08CD5E30;
    gt_core_holder_destroy(game, address_of(self->member_holder));
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Address of entry `index` (a1) in the area described by a0: base (+4) and entry size (+0xC) rounded up to 128 bytes. 0 when
// the index is negative or the address is not below base + size (+8).
GT_FUNCTION(0x08C3C3C8u, Class_08CD60A8_get_block_address, Word, (Game &game, Ptr<Object_08C3C1B4> area, u32 index)) {
    if (signed_of(index) < 0) {
        return 0u;
    }
    const u32 base = area->base_address;
    const u32 entry_size = area->entry_size;
    const u32 size = area->area_size;
    const u32 address = ((base + 0x7Fu) & ~0x7Fu) + index * ((entry_size + 0x7Fu) & ~0x7Fu);
    return address < base + size ? address : 0u;
}

// Constructor of the object at a0 (vtable 0x08CD6350): the base constructor 0x08B24954 with matrix, a size of 8 and a2.
GT_FUNCTION(0x08C3C4E0u, Class_08CD6350_construct, Void, (Game &game, Ptr<u32> self, u32 matrix, u32 a2)) {
    GT_FRAME(0x10u);
    Class_08CD9620_construct_3(game, pointer_cast<Object_08B24954>(self), matrix, 8u, a2);
    *self = methods_08CD6350;
}

// Constructor of the object at a0 (vtable 0x08CD6708): the base constructor 0x08B24954 with matrix, a size of 0x1000 and a2.
GT_FUNCTION(0x08C3CC64u, Class_08CD6708_construct, Void, (Game &game, Ptr<u32> self, u32 matrix, u32 a2)) {
    GT_FRAME(0x10u);
    Class_08CD9620_construct_3(game, pointer_cast<Object_08B24954>(self), matrix, 0x1000u, a2);
    *self = methods_08CD6708;
}

// Slot number of the address a1 in the pool a0 (+4 first slot, +8 area size, +0xC slot size, both rounded up to 4), or -1
// when it is outside the area or not at the start of a slot.
GT_FUNCTION(0x08C3E24Cu, Class_08CD6FA8_get_slot_index, Word, (Game &game, Ptr<Object_08AD6334> pool, u32 address)) {
    const u32 start = pool->pool_start;
    const u32 first = (start + 3u) & ~3u;
    u32 number = 0xFFFFFFFFu;
    if (address >= first && address < start + pool->size) {
        const u32 offset = address - first;
        const u32 slot_size = (pool->slot_size + 3u) & ~3u;
        if (slot_size != 0u && offset % slot_size == 0u) number = offset / slot_size;
    }
    return number;
}

// Calls the first virtual function of the object of every 8-byte entry in [a0, a1) with a2, and returns a2.
GT_FUNCTION(0x08C3EB78u, call_each_entry_object, Word, (Game &game, Ptr<Object_08C3EB78> first, u32 end, Ptr<Object_08AF1068_1> parameter)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08C3EB78> entry = first; entry != end; ++entry) {
        const u32 object = entry->f0;
        call_virtual(game, object, 0u, {object, parameter});
    }
    return parameter;
}

// Partial sort of the 8-byte pairs (value, float key) by key: 0x08C3E840 makes a heap of [a0, a1), each pair of [a1, a2) with
// a smaller key than the top replaces it (0x08C3E6F0 sifts), and 0x08C3ED78 finishes on [a0, a1).
GT_FUNCTION(0x08C3EE20u, partial_sort_float_keys, Void, (Game &game, Ptr<Object_08C3E840> base, Ptr<Object_08C3E840_1> middle, Ptr<Object_08C3E840_1> end)) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(Object_08C3E6F0_3, local_0, 0u);
        make_float_key_heap(game, base, middle);
        if (middle < end) {
            const u32 count = static_cast<u32>(signed_of(middle - base) >> 3);
            for (Ptr<Object_08C3E840_1> entry = middle; entry < end; ++entry) {
                const float key = entry->key;
                if (key < base->key) {
                    const u32 value = entry->f0;
                    local_0.key = key;
                    const u32 top_value = base->f0;
                    local_0.payload = value;
                    const u32 top_key = bits(base->key);
                    entry->f0 = top_value;
                    bits(entry->key) = top_key;
                    sift_down_heap_float_key(game, pointer_cast<Object_08C3E628>(base), 0u, count, &local_0);
                }
            }
        }
          // the failed `entry < end` test
    }
    sort_heap_float_key(game, base, middle);
}

// Destructor step of the object at a0 (vtable 0x08CD7000): hands the word at +4 to the first virtual function of the object
// at +8, if there is one, clears both and goes on to 0x08AF20E8.
GT_FUNCTION(0x08C3F180u, Class_08CD7000_destroy_2, Word, (Game &game, Ptr<Object_08AF11A0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7000;
        const u32 owner = self->owner;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, self->draw_data});
            self->owner = 0u;
            self->draw_data = 0u;
        }
    }
    return func_08AF20E8(game, address_of(self->method_table));
}

// Destructor of the object at a0: releases the contents at +4/+8 (0x08B8E4D0), frees the storage at +4 and runs the base
// destructor 0x08B64654.
GT_FUNCTION(0x08C3F524u, Class_08CD70F8_destroy_and_free, Void, (Game &game, Ptr<Object_08869D1C_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<u32> begin = self->begin;
    const u32 end = self->end;
    self->method_table = methods_08CD70F8;
    func_08B8E4D0(game, begin, end);
    const Ptr<u32> storage = self->begin;
    if (storage != 0u) gt_libc_free(game, storage);
    self->method_table = methods_08CD7118;
    operator_delete(game, self);
}

} // namespace gt::game
