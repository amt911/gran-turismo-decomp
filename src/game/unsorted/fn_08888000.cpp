// Functions from 08888000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The number of 8-byte elements in bucket `a0+0x54` (0 for a negative one).
GT_FUNCTION(0x08888280u, count_current_group_items, Word, (Game &game, Ptr<Object_0888712C> self)) {
    const u32 index = self->container.f8;
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 begin = self->slot_element_lists[index].begin;
        count = static_cast<u32>(static_cast<s32>(self->slot_element_lists[index].end - begin) >> 3);
    }
    return count;
}

GT_FUNCTION(0x088882B8u, func_088882B8, Word, (Game &game, Ptr<Object_0888712C> self)) {
    return count_current_group_items(game, self);
}

// invoke_group_item_method with other constants:
GT_FUNCTION(0x088882C0u, invoke_group_item_alternate_method, Word, (Game &game, Ptr<Object_088870C0> self, u32 index)) {
    const u32 group = self->group;
    if (static_cast<s32>(group) < 0) return 0u;
    const Ptr<Object_088882C0_record> record = self + (group << 4) - (group << 2) + 0x20u;
    const Ptr<Object_088882C0_begin> begin = record->begin;
    const u32 end = record->end;
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const Ptr<Object_088882C0_object> object = begin[index].f0;
    if (object == 0u) return 0u;
    const Ptr<Object_088882C0_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

GT_FUNCTION(0x0888832Cu, Class_08CC18E0_construct, Void, (Game &game, Ptr<Object_088870B8> self, Ptr<Object_0888832C_1> first_object, Ptr<Object_0888832C_2> second_object, u32 value)) {
    const Ptr<Object_08B8EA8C> member = address_of(self->element_list);
    self->method_table = methods_08CC18E0;
    for (const u32 offset : {4u, 8u}) put(game, self + offset, 0u);
    for (const u32 offset : {4u, 8u}) put(game, member + offset, 0u);
    self->factory = first_object;
    self->f24 = value;
    self->maker = second_object;
    self->f18 = 0u;
    self->child_block.f0 = 0u;
    reserve_vector_capacity(game, member, 0x10u);
}

// Sets the vtable 0x08CC18E0, clears the members, stores `first_object` at +0x14, `value` at +0x24 and `second_object` at +0x20,
// then calls reserve_vector_capacity(self + 8, 16) (tail call).
GT_FUNCTION(0x08888370u, Class_08CC18E0_construct_2, Void, (Game &game, Ptr<Object_088870B8> self, Ptr<Object_0888832C_1> first_object, Ptr<Object_0888832C_2> second_object, u32 value)) {
    self->method_table = methods_08CC18E0;
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    self->factory = first_object;
    self->f24 = value;
    self->maker = second_object;
    self->f18 = 0u;
    self->child_block.f0 = 0u;
    reserve_vector_capacity(game, address_of(self->element_list), 16u);
}

// Class_08CC1918_construct_2 with other constants:
GT_FUNCTION(0x088883B4u, Class_08CC1918_construct, Word, (Game &game, Ptr<Object_0888712C> self, u32 first_object, u32 second_object, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CC18E0_construct(game, pointer_cast<Object_088870B8>(self), first_object, second_object, value);
        const Ptr<Object_08BA7D2C> vectors = address_of(self->slot_element_lists[0u]);
        self->method_table = methods_08CC1918;
        for (u32 index = 0; index < 3u; ++index) {
            const Ptr<Object_08BA7D2C> vector = vectors + 0xCu * index;
            vector->begin = 0u;
            vector->end = 0u;
            vector->capacity = 0u;
        }
        func_08B1C2BC(game, address_of(self->container));
        reserve_elements(game, vectors, 0x10u);
        reserve_elements(game, self + 0x34u, 0x10u);
    }
    return reserve_elements(game, self + 0x40u, 0x10u);
}

GT_FUNCTION(0x0888843Cu, Class_08CC1918_construct_2, Word, (Game &game, Ptr<Object_0888712C> self, u32 first_object, u32 second_object, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CC18E0_construct(game, pointer_cast<Object_088870B8>(self), first_object, second_object, value);
        const Ptr<Object_08BA7D2C> vectors = address_of(self->slot_element_lists[0u]);
        self->method_table = methods_08CC1918;
        for (u32 index = 0; index < 3u; ++index) {
            const Ptr<Object_08BA7D2C> vector = vectors + 0xCu * index;
            vector->begin = 0u;
            vector->end = 0u;
            vector->capacity = 0u;
        }
        func_08B1C2BC(game, address_of(self->container));
        reserve_elements(game, vectors, 0x10u);
        reserve_elements(game, self + 0x34u, 0x10u);
    }
    return reserve_elements(game, self + 0x40u, 0x10u);
}

GT_FUNCTION(0x088884C4u, func_088884C4, Word, (Game &game, Ptr<Object_088884C4> self, u32 index)) {
    return self->base + index * 8u;
}

GT_FUNCTION(0x088884D4u, func_088884D4, Word, (Game &game, Ptr<Object_088884D4> self)) {
    const u32 value = self->begin;
    return static_cast<u32>(static_cast<s32>(self->end - value) >> 3);
}

GT_FUNCTION(0x088884E8u, func_088884E8, Word, (Game &game, u32 self)) {
    return func_088884D4(game, self);
}

GT_FUNCTION(0x088884F0u, func_088884F0, Word, (Game &game, Ptr<Object_088884F0> self)) {
    return func_088884D4(game, pointer_cast<Object_088884D4>(self));
}

// Asks each child in turn until one answers zero; always returns 0.
GT_FUNCTION(0x088884F8u, call_children_until_zero, Word, (Game &game, Ptr<Object_088884F8> self)) {
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(func_088884D4(game, pointer_cast<Object_088884D4>(self)));
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088884F8_child> child = self->children[index].f0;
        if (child == 0u) continue;
        const u32 method = child->method_table->f20;
        if (call_pointer(game, method, {child}).v0 == 0u) break;
    }
    return 0u;
}

GT_FUNCTION(0x08888578u, invoke_group_item_method_2, Word, (Game &game, Ptr<Object_08888578> self, u32 index)) {
    const u32 group = self->group;
    if (static_cast<s32>(group) < 0) return 0u;
    const Ptr<Object_08888578_record> record = self + (group << 4) - (group << 2) + 0x10u;
    const Ptr<Object_08888578_begin> begin = record->begin;
    const u32 end = record->end;
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const Ptr<Object_08888578_object> object = begin[index].f0;
    if (object == 0u) return 0u;
    const Ptr<Object_08888578_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

// Class_08CC1950_get_item_ref(out, a, b) -> out: *out takes the {word, counted pointer} func_088884C4(a, b) returns (the count word +0x4 of the pointer is
// incremented).
GT_FUNCTION(0x088885E4u, Class_08CC1950_get_item_ref, Word, (Game &game, Ptr<Object_088884F0> out, u32 object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088885E4_source> source = func_088884C4(game, object, index);
    out->method_table = source->method_table;
    const Ptr<Object_088885E4_counted> counted = source->counter;
    out->counted_object = counted;
    if (counted != 0u) counted->reference_count += 1u;
    return out;
}

// Class_08CC1918_get_current_group_item with other constants:
GT_FUNCTION(0x08888640u, Class_08CC19B0_get_current_group_item, Word, (Game &game, Ptr<Object_08888640> out, Ptr<Object_08888640_1> self, u32 index)) {
    const u32 bank = self->bank;
    const Ptr<Object_08888640_pair_value> pair_value = self->bank_tables[bank].f0 + index * 8u;
    out->method_table = pair_value->method_table;
    const Ptr<Object_08888640_counter> counter = pair_value->counter;
    out->counter = counter;
    if (counter != 0u) counter->reference_count += 1u;
    return out;
}

// get_item_ref(out, a, b) -> out: a copy of the shared pointer func_088884C4(a, b) returns (its
// reference count, at +4 of the control block, is incremented).
GT_FUNCTION(0x08888694u, get_item_ref, Word, (Game &game, Ptr<Object_08888694> out, u32 object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08888694_found> found = func_088884C4(game, object, index);
    out->f0 = found->f0;
    const Ptr<Object_08888694_control> control = found->control;
    out->control = control;
    if (control != 0u) control->reference_count += 1u;
    return out;
}

// 0x0888879C (a0 = a holder): release the object the holder's first word points at (its virtual at vtable +8), then
// the object at the holder's second word: its counter at +4 is decremented, and when it was 1 the object's virtual at
// vtable +8 runs, its counter at +8 is decremented, and when that was 1 the work continues in the tail call at
// vtable +0xC (v0 = the vtable word, as the original's `jr $t9` leaves it).
GT_FUNCTION(0x0888879Cu, release_object_and_block_3, Void, (Game &game, Ptr<Object_0888879C> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0888879C_first> first = holder->f0;
    if (first != 0u) {
        const u32 answer = first->method_table->f8;
        call_pointer(game, answer, {first});
    }
    const Ptr<Object_0888879C_second> second = holder->f4;
    if (second == 0u) return;
    const u32 old = second->f4;
    second->f4 = old - 1u;
    if (old != 1u) return;
    const u32 answer_2 = second->method_table->f8;
    call_pointer(game, answer_2, {second});
    const u32 old_second = second->f8;
    second->f8 = old_second - 1u;
    if (old_second != 1u) return;
    const Ptr<Object_0888879C_vtable> vtable = second->method_table;
    frame.close();
    call_address(game, vtable->release_method, {second});
}

// Builds an array of `count` 20-byte entries from self's slot 0x30 results and passes it to rank_records_by_view_distance, then lets each
// entry's object consume query items using the selected index's value.
GT_FUNCTION(0x08888D58u, draw_entries_by_view_distance, Word, (Game &game, u32 self, u32 out, u32 query, u32 source)) {
    Frame frame(game, 0x70u);
    const u32 fp = frame.at(0u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu},
                                                     {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu},
                                                     {30u, 0x60u}, {31u, 0x64u}});
    put(game, fp + 0x24u, out);
    const u32 count = call_virtual(game, self, 0x2Cu, {self}).v0;
    if (static_cast<s32>(count) <= 0) return count;
    const u32 index = call_virtual(game, source, 0x64u, {source}).v0;
    if (static_cast<s32>(index) < 0 || static_cast<s32>(index) >= static_cast<s32>(count)) {
        put(game, fp + 0x20u, 4u);
    } else {
        u32 flag = 0u;
        const u32 item = call_virtual(game, query, 0x1Cu, {query, index}).v0;
        if (item != 0u) {
            call_virtual(game, item, 0x50u, {item, fp});
            flag = u8_at(game, fp);
        }
        const u32 value = call_virtual(game, source, 0x60u, {source}).v0;
        put(game, fp + 0x20u, value);
        if (flag != 0u) put(game, fp + 0x20u, value == 1u ? 0u : value);
    }
    Frame array_frame(game, (count * 20u + 0x22u) & ~0xFu);
    const u32 array = array_frame.at(0u);
    u32 entry = array;
    for (u32 i = 0u; i != count; ++i, entry += 0x14u) {
        call_virtual(game, self, 0x30u, {fp, self, i});
        const u32 object = word(game, fp);
        u32 part0 = 0u;
        u32 part1 = 0u;
        u32 part2 = 0u;
        u32 part3 = 0u;
        if (object != 0u) {
            call_virtual(game, object, 0x2Cu, {object, fp + 8u});
            part0 = word(game, fp + 8u);
            part1 = word(game, fp + 0xCu);
            part2 = word(game, fp + 0x10u);
            part3 = word(game, fp + 0x14u);
        }
        const u32 control = word(game, fp + 4u);
        Ptr<Object_08888D58_entry>(entry)->f0 = part0;
        Ptr<Object_08888D58_entry>(entry)->f4 = part1;
        Ptr<Object_08888D58_entry>(entry)->f8 = part2;
        Ptr<Object_08888D58_entry>(entry)->fC = part3;
        release_block(game, control);
    }
    rank_records_by_view_distance(game, word(game, word(game, fp + 0x24u)), array, count);
    entry = array;
    u32 result = 0u;
    for (u32 i = 0u; i != count; ++i, entry += 0x14u) {
        call_virtual(game, self, 0x30u, {fp, self, i});
        const u32 object = word(game, fp);
        result = 0u;
        if (object != 0u) {
            const u32 item = call_virtual(game, query, 0x1Cu, {query, i}).v0;
            if (item != 0u) {
                const u32 second = call_virtual(game, query, 0x18u, {query, i}).v0;
                u32 enabled = 0u;
                if (call_virtual(game, second, 0xCu, {second}).v0 != 0u) {
                    enabled = call_virtual(game, second, 0x10u, {second}).v0 != 0u ? 1u : 0u;
                }
                const Ptr<Object_08888D58_result_object> result_object = word(game, fp);
                const u32 tail = static_cast<u32>(Ptr<Object_08888D58_entry_v2>(entry)->f11);
                const u32 destination = word(game, fp + 0x24u);
                const u32 value = word(game, fp + 0x20u);
                const u32 same = i == index ? 1u : 0u;
                const Ptr<Object_08888D58_table> table = result_object->method_table;
                const u32 target = table->target;
                low_word_before(game, table);
                high_word_before(game, target);
                result = call_address(game, target, {result_object, destination, item, enabled, same, tail, value}).v0;
            }
        }
        const u32 control = word(game, fp + 4u);
        if (control != 0u) {
            if (count_down(game, control + 4u)) {
                result = call_virtual(game, control, 8u, {control}).v0;
                if (count_down(game, control + 8u)) {
                    result = call_virtual(game, control, 0xCu, {control}).v0;
                } else {
                    result = 1u;
                }
            } else {
                result = 1u;
            }
        }
    }
    return result;
}

// Resizes the vector of 8-byte {object, shared pointer} entries at self + 0xC to source's count (slot 8) and refreshes each
// entry from source and list->+0 (16-byte elements), making new objects through self->+0x18. With no source or an empty
// list the vector is cleared.
GT_FUNCTION(0x08889244u, Class_08CC1950_refresh_entries_from_source, Void, (Game &game, Ptr<Object_088884F0> self, Ptr<Object_08889244_1> list, u32 source)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08B8EA8C> entries = address_of(self->entries);
    bool empty = true;
    if (source != 0u) {
        const Ptr<Object_08889244_vector> vector = list->vector;
        empty = static_cast<u32>(signed_of(vector->end - vector->begin) >> 4) == 0u;
    }
    if (empty) {
        const Ptr<Object_08BA9498_2> last = pointer_cast<Object_08BA9498_2>(self->entries.end);
        const Ptr<Object_08BA9498_1> first = entries->begin;
        erase_vector_range(game, entries, first, last);
        return;
    }
    const u32 wanted = call_virtual(game, source, 8u, {source}).v0;
    const Ptr<Object_08BA9498_1> begin = entries->begin;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    if (wanted < static_cast<u32>(signed_of(entries->end - begin) >> 3)) {
        const Ptr<Object_08BA9498_2> last = pointer_cast<Object_08BA9498_2>(self->entries.end);
        erase_vector_range(game, entries, begin + (wanted << 3), last);
    } else {
        const Ptr<Object_08BA7AC8_1> last = entries->end;
        const Ptr<Object_08BA9498_1> first = entries->begin;
        const u32 size = static_cast<u32>(signed_of(last - first) >> 3);
        insert_vector_copies_2(game, entries, last, wanted - size, frame.at(0u));
    }
    release_object_and_block_3(game, frame.at(0u));
    if (signed_of(wanted) <= 0) return;
    u32 index = 0u;
    do {
        const u32 current = index++;
        const Ptr<Object_08BA9498_1> base = entries->begin;
        const Ptr<Object_08BA9498_1> entry = base + current * 8u;
        u32 item = call_virtual(game, source, 0x1Cu, {source, current, base}).v0;
        const u32 holder = call_virtual(game, source, 0x18u, {source, current}).v0;
        s32 element = -1;
        if (holder != 0u) element = signed_of(call_virtual(game, holder, 8u, {holder}).v0);
        bool kept = false;
        if (entry->f0 != 0u) {
            if (item == 0u || call_virtual(game, item, 0x24u, {item}).v0 != 0u) {
                const u32 shared = entry->shared;
                entry->f0 = 0u;
                entry->shared = 0u;
                release_block(game, shared);
                continue;
            }
            kept = entry->f0 != 0u;
        }
        if (!kept) {
            if (item == 0u || element < 0) continue;
            const Ptr<Object_08889244_vector> vector = list->vector;
            const u32 first = vector->begin;
            const s32 count = signed_of(vector->end - first) >> 4;
            if (element >= count) continue;
            const u32 maker = self->maker_id;
            call_virtual(game, maker, 8u, {frame.at(8u), maker, item, first + (static_cast<u32>(element) << 4), vector + 0xCu});
            const u32 made = word(game, frame.at(8u));
            const u32 old_block = entry->shared;
            u32 block = word(game, frame.at(0xCu));
            entry->f0 = made;
            put(game, frame.at(0x10u), entry + 4u);
            if (block != old_block) {
                retain_block(game, block);
                const u32 previous = word(game, word(game, frame.at(0x10u)));
                release_block(game, previous);
                put(game, word(game, frame.at(0x10u)), block);
                block = word(game, frame.at(0xCu));
            }
            release_block(game, block);
            if (entry->f0 == 0u) continue;
        }
        if (item != 0u) {
            const u32 target = entry->f0;
            call_virtual(game, target, 0x1Cu, {target, list, item});
        }
    } while (wanted != index);
}

// count_current_group_items with other constants:
GT_FUNCTION(0x08889994u, count_current_group_items_2, Word, (Game &game, Ptr<Object_08888640> self)) {
    const u32 index = self->slots.f8;
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 begin = self->slot_item_lists[index].begin;
        count = static_cast<u32>(static_cast<s32>(self->slot_item_lists[index].end - begin) >> 3);
    }
    return count;
}

GT_FUNCTION(0x088899CCu, func_088899CC, Word, (Game &game, Ptr<Object_08888640> self)) {
    return count_current_group_items_2(game, self);
}

// construct_container_in_large_object(this, x): vtables 0x08CC1950 (+0x0) and 0x08CC198C (+0x8), members cleared, +0x18 = x, then reserve_vector_capacity_2(this
// + 0xC, 16) (tail call).
GT_FUNCTION(0x08889A14u, construct_container_in_large_object, Void, (Game &game, Ptr<Object_088884F0> self, u32 value)) {
    self->method_table = methods_08CC1950;
    self->secondary_method_table = methods_08CC198C;
    for (const u32 offset : {4u, 12u, 16u, 20u}) put(game, self + offset, 0u);
    self->maker_id = value;
    reserve_vector_capacity_2(game, address_of(self->entries), 16u);
}

// func_08889AE8 with other constants:
GT_FUNCTION(0x08889A54u, func_08889A54, Word, (Game &game, Ptr<Object_08888640> self, u32 owner)) {
    {
        GT_FRAME(0x10u);
        construct_container_base(game, pointer_cast<Object_088884F0>(self), owner);
        self->method_table = methods_08CC19B0;
        self->second_method_table = methods_08CC19EC;
        for (u32 n = 0; n < 3u; ++n) {
            const Ptr<Object_08BA9710> cell = address_of(self->slot_item_lists[n]);
            cell->begin = 0u;
            cell->end = 0u;
            cell->capacity = 0u;
        }
        func_08B1C2BC(game, address_of(self->slots));
        reserve_elements_2(game, self + 0x1Cu, 0x10u);
        reserve_elements_2(game, self + 0x28u, 0x10u);
    }
    return reserve_elements_2(game, self + 0x34u, 0x10u);
}

// 08889AE8: stores two vtables, zeroes three 12-byte records, then three calls on the sub-objects and a tail call to 08BA9CC4.
GT_FUNCTION(0x08889AE8u, func_08889AE8, Word, (Game &game, Ptr<Object_08888640> self, u32 owner)) {
    {
        GT_FRAME(0x10u);
        construct_container_base(game, pointer_cast<Object_088884F0>(self), owner);
        self->method_table = methods_08CC19B0;
        self->second_method_table = methods_08CC19EC;
        for (u32 n = 0; n < 3u; ++n) {
            const Ptr<Object_08BA9710> cell = address_of(self->slot_item_lists[n]);
            cell->begin = 0u;
            cell->end = 0u;
            cell->capacity = 0u;
        }
        func_08B1C2BC(game, address_of(self->slots));
        reserve_elements_2(game, self + 0x1Cu, 0x10u);
        reserve_elements_2(game, self + 0x28u, 0x10u);
    }
    return reserve_elements_2(game, self + 0x34u, 0x10u);
}

GT_FUNCTION(0x08889B7Cu, func_08889B7C, Word, (Game &game, Ptr<Object_08889B7C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08889B84u, func_08889B84, Word, (Game &game, Ptr<Object_08889B84> self, u32 value)) {
    const Ptr<Object_08889B84_result> inner = self->f0;
    inner->f110 = value;
    return self->f0;
}

GT_FUNCTION(0x08889B90u, func_08889B90, Word, (Game &game, Ptr<Object_08889B90> self, u32 value)) {
    const Ptr<Object_08889B90_result> inner = self->f0;
    inner->f114 = value;
    return self->f0;
}

GT_FUNCTION(0x08889B9Cu, func_08889B9C, Word, (Game &game, Ptr<Object_08889B9C> self, u32 value)) {
    const Ptr<Object_08889B9C_result> inner = self->f0;
    inner->f118 = value;
    return self->f0;
}

GT_FUNCTION(0x08889BA8u, func_08889BA8, Word, (Game &game, Ptr<Object_08889BA8> self, u32 value)) {
    const Ptr<Object_08889BA8_result> inner = self->f0;
    inner->f11C = value;
    return self->f0;
}

GT_FUNCTION(0x08889BC0u, func_08889BC0, Word, (Game &game, Ptr<Object_08889BC0> self, u32 value)) {
    return func_08889BB4(game, address_of(self->f0->f8), value);
}

// Updates a model's transform value, name and child links, then passes the event to its parts.
GT_FUNCTION(0x08889BCCu, update_model_from_event, Void, (Game &game, Ptr<Object_08889BCC> handle, Ptr<Object_088881C8_1> event)) {
    Ptr<Object_088F9528> last = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08889BCC_object> target = handle->f0;
        target->f10C = event->f20;
        store_accepted_value(game, address_of(handle->f0->selection), event->f10);
        Ptr<Object_08889BCC_object> object = handle->f0;
        const s32 selected = static_cast<s32>(object->selection.accepted_value);
        Ptr<Object_08889BCC_slot> slot = 0u;
        if (selected >= 0) slot = address_of(object->slots[selected]);
        object->slot = slot;
        if (slot != 0u) {
            for (s32 i = 0;; ++i) {
                const Ptr<Object_08889BCC_begin> begin = slot->begin;
                const u32 end = slot->end;
                const Ptr<Object_08889BCC_begin> element = begin + static_cast<u32>(i) * 0xACu;
                const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
                if (!(i < static_cast<s32>(count))) break;
                element->self_pointer = element;
            }
        }
        object = handle->f0;
        Ptr<Object_088881C8> part = object->part;
        if (part != 0u) {
            forward_event_to_slot_items(game, part, event);
            object = handle->f0;
        }
        part = object->f114;
        if (part != 0u) {
            forward_event_to_slot_objects(game, part, event);
            object = handle->f0;
        }
        last = object->last;
    }
    if (last != 0u) { func_088F9528(game, last, event); return; }
}

// call_method_on_all_nodes(this) -> call_method_on_each(&{*(object +0), 0}, &{0, 1}, &{32, ...}) with locals filled from the object's first words.
GT_FUNCTION(0x08889CF0u, call_method_on_all_nodes, Word, (Game &game, Ptr<Object_08889CF0> self)) {
    const Ptr<Object_08889CF0_object> object = self->f0;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BAA56C_2, local_0, 0u);
    put(game, frame.at(20u), 0u);
    put(game, frame.at(16u), object->f0);
    local_0.adjust = 1u;
    put(game, frame.at(12u), object->f4);
    local_0.function_word = 32u;
    put(game, frame.at(8u), 0u);
    return call_method_on_each(game, frame.at(16u), frame.at(8u), &local_0);
}

GT_FUNCTION(0x08889D40u, func_08889D40, Word, (Game &game, Ptr<Object_08889D40> self)) {
    return call_method_on_all_nodes(game, address_of(self->f0->f8));
}

GT_FUNCTION(0x08889D84u, func_08889D84, Word, (Game &game, Ptr<Object_08889D84> self, u32 node)) {
    return append_list_node(game, address_of(self->f0->f8), node);
}

GT_FUNCTION(0x08889F58u, func_08889F58, Word, (Game &game, Ptr<Object_08889F58> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member_slot_twenty_eight(game, address_of(self->f0->f8), out, target);
}

// Forwards to 08889F64 on the object's first word plus 8.
GT_FUNCTION(0x0888A048u, func_0888A048, Word, (Game &game, Ptr<Object_0888A048> self, Ptr<Object_08889D90_1> out)) {
    const Ptr<Object_08867D0C_1> inner = self->inner;
    return bind_member_slot_twenty_four(game, address_of(inner->f8), out, inner);
}

// Builds a request on the frame from the two words of `self->f0` and the pair at 0x08C89A6C; construct_node_request fills a
// 20-byte result from it, whose five words are copied, and for_each_node_2 gets the two slots and that copy.
// The return value is the last call's.
GT_FUNCTION(0x0888A058u, build_request_for_each_node, Word, (Game &game, Ptr<Object_08889BB4> self, u32 first, u32 area, u32 last)) {
    constexpr u32 kPair = &g_node_request_pair;
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08BAA488_4, local_0, 0u);
    GT_LOCAL(Object_08BAA850_3, local_18, 0x18u);
    GT_LOCAL(Object_08BAA488, local_40, 0x40u);
    GT_LOCAL(Object_08BAA850, local_60, 0x60u);
    const Ptr<Object_08BBB988> head = pointer_cast<Object_08BBB988>(self->f0);
    const u32 pair_second = word(game, kPair + 4u);
    const Ptr<Object_08889D4C_1> head_first = head->head;
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), head_first);
    const Ptr<Object_08889D4C_1> head_second = word(game, head + 4u);
    const u32 pair_first = word(game, kPair);
    local_0.pair_second = pair_second;
    put(game, frame.at(0xCu), head_second);
    local_0.pair_first = pair_first;
    put(game, frame.at(8u), 0u);
    construct_node_request(game, &local_40, first, area, last, &local_0);
    const u32 word_first = local_40.f0;
    const u32 word_second = local_40.f4;
    local_18.f0 = word_first;
    const u32 word_third = local_40.f8;
    local_18.f4 = word_second;
    local_18.f8 = word_third;
    const u32 word_fourth = local_40.pair_first;
    const u32 word_fifth = local_40.pair_second;
    local_18.fC = word_fourth;
    local_18.f10 = word_fifth;
    return for_each_node_2(game, &local_60, frame.at(0x10u), frame.at(8u), &local_18);
}

GT_FUNCTION(0x0888A0E8u, func_0888A0E8, Word, (Game &game, Ptr<Object_0888A0E8> self, u32 first, u32 second, u32 third)) {
    return build_request_for_each_node(game, address_of(self->f0->f8), first, second, third);
}

// dispatch_object_to_handler(this, a, object, b): when the object is spatial (virtual +0x78), a probe from it
// (construct_spatial_probe_record with the origin 0x08C89A74 and this's +0x0 position) is transformed (for_each_node_3) into
// locals; then this's handler (+0x10 of +0x0) takes (a, object, b) through its virtual +0x8.
GT_FUNCTION(0x0888A0F4u, dispatch_object_to_handler, Word, (Game &game, Ptr<Object_08889BB4> self, u32 a, Ptr<Object_08867D0C_1> object, u32 b)) {
    {
        GT_FRAME(0xA0u);
        GT_LOCAL(Object_08BAA464_4, local_0, 0u);
        if (call_pointer(game, object->method_table->f78, {object, a}).v0 != 0u) {
            const Ptr<Object_0888A0F4_origin> origin = &g_dispatch_origin;
            const Ptr<Object_0888A0F4_position> position = pointer_cast<Object_0888A0F4_position>(self->f0);
            put(game, frame.at(20u), 0u);
            put(game, frame.at(16u), position->f0);
            local_0.pair_first = origin->f0;
            put(game, frame.at(12u), position->f4);
            local_0.pair_second = origin->f4;
            put(game, frame.at(8u), 0u);
            (void)construct_spatial_probe_record(game, frame.at(64u), a, object, b, &local_0);
            for (u32 i = 0u; i < 20u; i += 4u) put(game, frame.at(24u + i), word(game, frame.at(64u + i)));
            (void)for_each_node_3(game, frame.at(96u), frame.at(16u), frame.at(8u), frame.at(24u));
            for (u32 i = 0u; i < 20u; i += 4u) put(game, frame.at(44u + i), word(game, frame.at(96u + i)));
        }
    }
    const Ptr<Object_0888A0F4_result> handler = word(game, self->f0 + 16u);
    if (handler == 0u) return handler;
    const Ptr<Object_0888A0F4_table> table = handler->table;
    low_word_before(game, table);
    return call_address(game, table->callback, {handler, a, object, b}).v0;
}

// call_other_method_on_all_nodes(this) -> call_method_on_each(&{the first word, 0}, &{0, the second word}, &{28, 1}, *this) for
// the object *this.
GT_FUNCTION(0x0888A24Cu, call_other_method_on_all_nodes, Word, (Game &game, Ptr<Object_08889BB4> self)) {
    const Ptr<Object_08BBB988> object = pointer_cast<Object_08BBB988>(self->f0);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BAA56C_2, local_0, 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), object->head);
    local_0.adjust = 1u;
    put(game, frame.at(0xCu), word(game, object + 0x4u));
    local_0.function_word = 28u;
    put(game, frame.at(0x8u), 0u);
    return call_method_on_each(game, frame.at(0x10u), frame.at(0x8u), &local_0);
}

GT_FUNCTION(0x0888A29Cu, func_0888A29C, Word, (Game &game, Ptr<Object_0888A29C> self)) {
    return call_other_method_on_all_nodes(game, address_of(self->f0->f8));
}

GT_FUNCTION(0x0888A2A8u, load_records_from_source, Void, (Game &game, Ptr<Object_0888A2A8> self, Ptr<Object_08867D0C_1> source)) {
    constexpr u32 kRecordInverse = 0x2FA0BE83u;
    constexpr u32 kTemplateVtable = methods_08CC3528;
    constexpr u32 kRecordVtable = methods_08CC1AA8;
    constexpr u32 kRecordSize = 0xACu;
    GT_FRAME(0x180u);
    const Ptr<Object_08BAAD9C> vector = address_of(self->records);
    if (source == 0u) {
        const Ptr<Object_08BAA4E0> begin = vector->begin;
        const Ptr<Object_08BAAD78_1> end = pointer_cast<Object_08BAAD78_1>(vector->end);
        const u32 size = (static_cast<u32>(static_cast<s32>(end - begin) >> 2) * kRecordInverse);
        put(game, frame.at(0x150u), kTemplateVtable);
        put(game, frame.at(0x154u), 0u);
        if (size != 0u) erase_record_range_set_vtables(game, vector, begin, end);
        else insert_n_records(game, vector, pointer_cast<Object_08BAA4E0_1>(end), 0u, frame.at(0xACu));
        put(game, frame.at(0x150u), kRecordVtable);
    }
    fill_settings_from_source(game, self, source);
    const u32 count = call_pointer(game, source->method_table->f8, {source}).v0;
    const Ptr<Object_08BAA4E0> begin = vector->begin;
    const Ptr<Object_08BAAD78_1> end = pointer_cast<Object_08BAAD78_1>(vector->end);
    const u32 size = (static_cast<u32>(static_cast<s32>(end - begin) >> 2) * kRecordInverse);
    put(game, frame.at(0xA4u), kTemplateVtable);
    put(game, frame.at(0xA8u), 0u);
    if (count < size) erase_record_range_set_vtables(game, vector, begin + count * kRecordSize, end);
    else insert_n_records(game, vector, pointer_cast<Object_08BAA4E0_1>(end), count - size, frame.at(0u));
    put(game, frame.at(0xA4u), kRecordVtable);
    u32 offset = 0u;
    for (s32 index = 0;; ++index) {
        const Ptr<Object_08BAA4E0> first = vector->begin;
        const Ptr<Object_088CD9C8> record = first + offset;
        offset += kRecordSize;
        if (!(index < static_cast<s32>((static_cast<u32>(static_cast<s32>(vector->end - first) >> 2) * kRecordInverse)))) break;
        const Ptr<Object_088CD9C8_1> object = call_pointer(game, source->method_table->f18, {source, static_cast<u32>(index)}).v0;
        if (object == 0u) continue;
        const u32 value = call_pointer(game, source->method_table->f3C, {source}).v0;
        copy_source_values_to_record(game, record, object, value);
    }
}

// 0x0888A490 (a0 = holder, a1 = source, a2 = object): bind_member_slot_twenty(*holder + 8); when the object and its virtual +0x68 and
// the source's word at +0x10 are all non-zero, update_second_word_if_given_2(*holder + 0x100, that word) and load_records_from_source(*holder + 0x10 +
// index * 0x50, object) (a1 is still the object: the asm copies s0 into a1 before it loads the index into s0 from
// *holder + 0x104), then the frame is popped for a tail call of
// set_bit_3(*holder + 0x100, index). Any of the three zero ends the function right there.
GT_FUNCTION(0x0888A490u, load_slot_records, Word, (Game &game, Ptr<Object_0888A490> holder, Ptr<Object_08889D90_1> source, Ptr<Object_08867D0C_1> object)) {
    u32 index;
    {
        GT_FRAME(0x10u);
        u32 result = bind_member_slot_twenty(game, address_of(holder->base->f8), source, object);
        if (object == 0u) return result;
        if ((result = call_virtual(game, object, 0x68u, {object}).v0) == 0u) return result;
        const Ptr<Object_08B1BE48> value = source->f10;
        if (value == 0u) return value;
        update_second_word_if_given_2(game, address_of(holder->base->index), value);
        const Ptr<Object_0888A490_base> base = holder->base;
        index = base->index.f4;
        const Ptr<Object_0888A2A8> slot = base + ((index << 6u) + (index << 4u)) + 0x10u;
        load_records_from_source(game, slot, object);
    }
    return set_bit_3(game, address_of(holder->base->index), index);
}

// Allocates an object of 0x20 bytes, sets its words (+0x1C = -1, +0x18 = -1), stores it at self and sets the flag
// logic of the vtable at 0x08D75E84 as mUsbPspCommPSP_construct_2 does.
GT_FUNCTION(0x0888A554u, create_default_object_pair, Word, (Game &game, Ptr<Object_0888A554> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_0888A554_object> object = static_cast<u32>(operator_new(game, 0x20u));
    object->f1C = 0xFFFFFFFFu;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->f10 = 0u;
    object->f18 = 0xFFFFFFFFu;
    self->f0 = object;
    const u32 flag = static_cast<u32>(g_default_object_pair_is_ready);
    const Ptr<u32> slot = &g_default_object_pair;
    if (flag != 0u) {
        result = flag;
    } else {
        const u32 registered = static_cast<u32>(cxa_guard_acquire(game, &g_default_object_pair_is_ready)); result = registered;
        if (registered != 0u) {
            *slot = methods_08CC1B48;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_default_object_pair_is_ready)));
        }
    }
    self->slot = slot;
    return result;
}

// Templates of their families (pending members; the other members are the batch 164 rows below).
GT_FUNCTION(0x0888A86Cu, func_0888A86C, Void, (Game &game, Ptr<u8> dest)) {
    gt_libc_memset(game, dest, 0u, 0xA8u);
}

// copy_record_2(dst, src) -> dst (a leaf): copies a record field by field: 16 bytes at +0 (unaligned), the bytes +0x10,
// +0x11, +0x12, +0x13, the halfword +0x14, the words +0x18 to +0x24, and the two 16-word arrays at +0x28 and +0x68.
GT_FUNCTION(0x0888A878u, copy_record_2, Void, (Game &game, Ptr<Object_0888A878> dst, Ptr<Object_0888A878> src)) {
    for (u32 offset = 0u; offset < 0x10u; ++offset) dst->name[offset] = src->name[offset];
    dst->f10 = src->f10;
    dst->f11 = src->f11;
    dst->key_low = src->key_low;
    dst->key_high = src->key_high;
    dst->position = u16(src->position);
    dst->level = src->level;
    dst->flagged = src->flagged;
    dst->link = src->link;
    dst->link2 = src->link2;
    for (u32 index = 0u; index < 16u; ++index) {
        const u32 first = src->time_gaps[index];
        const u32 second = src->scaled_time_gaps[index];
        dst->time_gaps[index] = first;
        dst->scaled_time_gaps[index] = second;
    }
}

GT_FUNCTION(0x0888A93Cu, is_same_string, Word, (Game &game, Ptr<u8> left_string, Ptr<u8> right_string)) {
    GT_FRAME(0x10u);
    return gt_libc_strcmp(game, left_string, right_string) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x0888A998u, is_value_different, Word, (Game &game, Ptr<Object_08861538_1> self, u32 compared_value)) {
    const u32 answer = self->descending;
    u32 value = 0xFFFFFFFFu;
    if (answer == 0u) {  value = 0x481907FFu; }
    return (value ^ compared_value) != 0u ? 1u : 0u;
}

// reset_all_entries(this): func_0888A86C on 20 records of 168 bytes from this, 4 from +0xD78, 4 from +0x1018, 4 from +0x12B8, byte +0x1C34 = 0, then
// initialize_entry_table_2(this, 0) (tail call).
GT_FUNCTION(0x0888AC24u, reset_all_entries, Void, (Game &game, Ptr<Object_0888A9B8> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 20u; ++k) (void)func_0888A86C(game, address_of(self->entries[k].f0));
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, address_of(self->nodes[k].name[0u]));
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, address_of(self->nodes[k + 4u].name[0u]));
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, address_of(self->nodes[k + 8u].name[0u]));
        self->f1C34 = 0u;
    }
    initialize_entry_table_2(game, self, 0u);
}

// reset_all_entries_2(this = a0): 20, 4, 3 and 4 members of 0xA8 bytes each from +0, +0xD78, +0x1018 and +0x12B8 go
// through 0x0888A86C, the byte at +0x1C34 is cleared, and the object tail-calls 0x0888AB4C with (this, 0).
GT_FUNCTION(0x0888ACDCu, reset_all_entries_2, Word, (Game &game, Ptr<Object_0888A9B8> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 index = 0u; index < 20u; ++index) (void)func_0888A86C(game, address_of(self->entries[index].f0));
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, address_of(self->nodes[index].name[0u]));
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, address_of(self->nodes[index + 4u].name[0u]));
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, address_of(self->nodes[index + 8u].name[0u]));
        self->f1C34 = 0u;
    }
    return initialize_entry_table_2(game, self, 0u);
}

// 0x0888AD94: records slot a1 of the 168-byte table at a0+0x12B8 from the object a2. When a2's flag byte at +0x12 is
// clear the slot count is its byte at +0x13 (and fewer than 2 skips everything); each entry compares the table's +0x28
// value against the object's, and a mismatch of the ordering flag at a0+0x1C35 copies the object's links. Then 16 words
// at +0x28 are summed into the 64-bit total at +0x20 (+0x24) and the record's 16-byte head is copied with the count,
// mark and index bytes rewritten. v0 ends as the object's byte at +0x10 (1 on the early skip).
GT_FUNCTION(0x0888AD94u, merge_record_into_slot, Void, (Game &game, Ptr<Object_08861538_1> self, u32 index, Ptr<Object_0888A878> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 flagged = object->flagged;
    if (flagged == 0u && object->position < 2) {
        return;
    }
    const Ptr<Object_0888AD94_record> record = address_of(self->slot_records[index]);
    const u32 slot = object->level;
    local_0 = slot;
    const s32 entries = flagged != 0u ? 0x10 : static_cast<s32>(slot);
    if (entries > 0) {
        for (s32 i = 0; i != entries; ++i) {
            const u32 mine = record->f28[i];
            const u32 other = object->time_gaps[i];
            const bool take = is_value_different(game, self, mine) == 0u ||
                              (other != mine && u32(self->descending) != (other < mine ? 1u : 0u));
            if (take) {
                const u32 link = object->link;
                const u32 link2 = object->link2;
                record->f28[i] = other;
                record->scaled_time_gaps[i] = object->scaled_time_gaps[i];
                record->link = link;
                record->link2 = link2;
            }
        }
    }
    record->f20 = 0u;
    record->f24 = 0u;
    for (u32 i = 0; i < 16u; ++i) {
        const u32 value = record->f28[i];
        if (is_value_different(game, self, value) == 0u) break;
        // the total is read again after the call
        const u32 low = record->f20;
        const u32 high = record->f24;
        const u32 next = low + value;
        record->f20 = next;
        record->f24 = high + (next < low ? 1u : 0u);
    }
    for (u32 i = 0; i < 16u; ++i) record->name[i] = object->name[i];
    record->f11 = 1u;
    record->f12 = 1u;
    record->f13 = local_0;  // from the frame, after the calls
    record->f10 = object->f10;
    record->f14 = 0u;
}

// insert_into_ranked_list(self, record): 0 when the byte record->+0x12 is clear. self holds a list of up to 20 entry indices at
// +0xD20 (count at +0xD70, spare index at +0xD6C) over 168-byte entries at self; each entry has a 64-bit key at +0x20.
// is_same_string(entry, record) picks the position of the first matching entry; that entry (or a new one at the end, or the
// spare when the list is full) is returned 0 early when its key equals the record's key or when the key order disagrees
// with the byte self->+0x1C35. Otherwise copy_record_2(entry, record) runs and the entry index is moved towards the front
// while the previous entries' keys order wrongly (stopping with 1 on an equal key or the right order). Returns 0 or 1.
GT_FUNCTION(0x0888AF70u, insert_into_ranked_list, Void, (Game &game, Ptr<Object_08861538_1> self, Ptr<Object_0888A878> record)) {
    GT_FRAME(0x20u);
    if (record->flagged == 0u) {
        return;
    }
    const u32 count = self->count;
    const Ptr<u32> list = address_of(self->fD20);
    u32 position = 0u;
    u32 entry_index = 0u;
    bool matched = false;
    if (signed_of(count) > 0) {
        for (position = 0u; position != count;) {
            const u32 index = list[position];
            if (is_same_string(game, address_of(self->entries[index].name[0u]), address_of(record->name[0u])) != 0u) {
                matched = position != 0xFFFFFFFFu;
                break;
            }
            ++position;
        }
        if (position == count) matched = false;
    }
    // Whether the entry's key orders after the record's key the way the order byte wants (false: return 0).
    const auto accepts = [&](u32 index) {
        // The record's key is read after the calls: they can change it.
        const u32 key_low = record->key_low;
        const u32 key_high = record->key_high;
        const u32 low = self->entries[index].key_low;
        const u32 high = self->entries[index].key_high;
        const u32 order = self->descending;
        if (low == key_low && high == key_high) return false;
        const bool before = high > key_high || (high == key_high && low > key_low);
        return order != (before ? 1u : 0u);
    };
    if (matched) {
        entry_index = list[position];
        if (!accepts(entry_index)) {
            return;
        }
    } else if (signed_of(count) < 20) {
        entry_index = list[count];
        position = count;
        self->count = count + 1u;
    } else {
        entry_index = self->entry_index;
        if (!accepts(entry_index)) {
            return;
        }
        position = 0x13u;
        self->count = 0x14u;
    }
    copy_record_2(game, address_of(self->entries[entry_index]), record);
    if (signed_of(position) <= 0) {
        return;
    }
    const u32 order = self->descending;
    u32 slot = list + position * 4u - 4u;
    for (u32 step = 1u;; ++step) {
        const u32 previous = *Ptr<u32>{slot};
        const Ptr<Object_0888A878> entry = address_of(self->entries[previous]);
        const u32 key_high = record->key_high;
        const u32 key_low = record->key_low;
        const u32 high = entry->key_high;
        const u32 low = entry->key_low;
        if (low == key_low && high == key_high) {
            return;
        }
        const bool less = key_high < high || (key_high == high && key_low < low);
        if (order == (less ? 1u : 0u)) {
            return;
        }
        *Ptr<u32>{slot} = entry_index;
        Ptr<u32>{slot}[1u] = previous;
        slot -= 4u;
        if (position == step) {
              // 0x0888B1A4, the delay slot of the order test
            return;
        }
    }
}

// func_08B77BFC with other constants:
GT_FUNCTION(0x0888B1ECu, func_0888B1EC, Word, (Game &game, Ptr<u8> dest)) {
    return gt_libc_memset(game, dest, 0u, 168u);
}

GT_FUNCTION(0x0888B1F8u, func_0888B1F8, Void, (Game &game, Ptr<Object_0888B1F8> self)) {
    self->method_table = pointer_cast<Object_0888D088_table>(methods_08CC1C48);
    operator_delete(game, self);
}

// clear_six_words(this): +0x34, +0x1C, +0x20, +0x24, +0x28, +0x2C = 0.
GT_FUNCTION(0x0888B208u, clear_six_words, Void, (Game &game, Ptr<Object_0888B208> self)) {
    for (const u32 offset : {52u, 28u, 32u, 36u, 40u, 44u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x0888B224u, Class_08CC1B78_post_message_one, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 1u);
        return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), slot);
    }
}

// post_message_eighteen(this, a, b, key{x, y}) -> invoke_object_callback(the object +0x18, &{18, _, a, b, x or 0, y}) unless b is 0x481907FF.
GT_FUNCTION(0x0888B24Cu, post_message_eighteen, Void, (Game &game, Ptr<Object_0888B1F8> self, u32 a, Ptr<Object_0888A878> b, Ptr<Object_0888B24C_3> key)) {
    const u32 y = key->y;
    u32 x = key->x;
    if (y != 0u) x = 0u;
    GT_FRAME(0xB0u);
    put(game, frame.at(0u), 18u);
    put(game, frame.at(8u), a);
    put(game, frame.at(16u), x);
    put(game, frame.at(12u), b);
    put(game, frame.at(20u), y);
    if (b == 0x481907FFu) return;
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// Class_08CC1B78_post_loaded_record_message(self, first, second, third): operator_new(0x30) allocates a record, Class_08CC1FF0_construct builds it,
// load_from_buffer(record, third) fills it, and invoke_object_callback(self->+0x18, {0x1E, first, second, record}) queues it; then
// release_held_object_2(record) and operator_delete(record) release it.
GT_FUNCTION(0x0888B2D4u, Class_08CC1B78_post_loaded_record_message, Void, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0xB0u);
    const Ptr<Object_08866510_4> record = static_cast<u32>(operator_new(game, 0x30u));
    Class_08CC1FF0_construct(game, record);
    load_from_buffer(game, record, third);
    put(game, frame.at(0u), 0x1Eu);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), record);
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
    if (record != 0u) {
        release_held_object_2(game, record);
        operator_delete(game, record);
    }
}

// 0x0888B360 (a0 = object, a1..a3): fills a 0x20-byte stack record (0x1F, a1, a2, flags_word & 0xFF) and passes it to
// 0x088936A4 with the word at +0x18; when the object's handler word at +0x28 is set, calls it with a1, a2, flags_word & 0xFF and
// the word at +0x30 as the fourth argument.
GT_FUNCTION(0x0888B360u, Class_08CC1B78_post_message_and_call_handler, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second, u32 flags_word)) {
    const u32 flags = flags_word & 0xFFu;
    GT_FRAME(0xC0u);
    put(game, frame.at(0), 0x1Fu);
    put(game, frame.at(8), first);
    put(game, frame.at(0xC), second);
    put(game, frame.at(0x10), flags);
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0));
    const u32 handler = self->message_handler;
      // the result without a handler: 0
    if (handler == 0u) return handler;
    return call_pointer(game, handler, {first, second, flags, self->callback_context}).v0;
}

// Class_08CC1B78_run_callback_and_notify_entries(this): the function pointer +0x20 (with the word +0x30) when set, then for each of the func_088D9F80(the object +0x4) entries
// get_slot_selected_object(object, i): its virtual +0x10(entry, 1) and virtual +0x1C(entry, 0).
GT_FUNCTION(0x0888B3E0u, Class_08CC1B78_run_callback_and_notify_entries, Void, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0x20u);
    const u32 callback = self->notify_callback;
    if (callback != 0u) (void)call_address(game, callback, {self->callback_context});
    const u32 count = func_088D9F80(game, self->entry_list);
    if (static_cast<s32>(count) <= 0) return;
    u32 i = 0u;
    do {
        const Ptr<Object_0888B3E0_entry> entry = get_slot_selected_object(game, self->entry_list, i);
        ++i;
        if (entry != 0u) {
            (void)call_slot(game, entry, 16u, {entry, 1u});
            (void)call_pointer(game, entry->f0->f1C, {entry, 0u});
        }
    } while (i != count);
}

GT_FUNCTION(0x0888B488u, Class_08CC1B78_post_message_twenty_five, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 0x19u);
        return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), slot);
    }
}

// Class_08CC1B78_post_message_ten(self, _, first, second) -> invoke_object_callback(the object +0x18, &{10, _, first, second}).
GT_FUNCTION(0x0888B4B0u, Class_08CC1B78_post_message_ten, Word, (Game &game, Ptr<Object_0888B1F8> self, u32, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0u), 10u);
    put(game, frame.at(8u), first);
    put(game, frame.at(12u), second);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

GT_FUNCTION(0x0888B638u, func_0888B638, Void, (Game &)) {
}

// 0x0888B670: a call with self = the member at +0x18 and a1 = a 0xB0-byte frame whose first words are 0x10 and the old a1.
GT_FUNCTION(0x0888B670u, Class_08CC1B78_post_message_sixteen, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 second)) {
    const Ptr<Object_08865F04_4> member = self->callback_target;
    GT_FRAME(0xB0u);
    put(game, frame.at(8), second);
    put(game, frame.at(0), 0x10u);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(member), frame.at(0));
}

GT_FUNCTION(0x0888B69Cu, Class_08CC1B78_post_message_seventeen, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 message_argument)) {
    GT_FRAME(0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot + 8u, message_argument);
        put(game, slot, 0x11u);
        return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), slot);
    }
}

// Builds a message record on the stack from the packed bytes at a2 and posts it.
GT_FUNCTION(0x0888B6C8u, Class_08CC1B78_post_unpacked_bytes_message, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 argument_value, Ptr<Object_0888B6C8_2> packed)) {
    const u32 half3 = static_cast<u32>(packed->f6);
    const u32 byte1 = static_cast<u32>(packed->f1);
    const u32 byte2 = static_cast<u32>(packed->f2);
    const u32 byte3 = static_cast<u32>(packed->f3);
    const u32 half2 = static_cast<u32>(packed->f4);
    GT_FRAME(0xB0u);
    put(game, frame.at(8u), argument_value);
    put(game, frame.at(0u), 0x24u);
    put(game, frame.at(0xCu), byte1);
    put(game, frame.at(0x10u), byte2);
    put(game, frame.at(0x14u), byte3);
    put(game, frame.at(0x18u), half2);
    put(game, frame.at(0x1Cu), half3);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

GT_FUNCTION(0x0888B71Cu, Class_08CC1B78_post_message_thirty_four, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 message_argument)) {
    GT_FRAME(0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot + 8u, message_argument);
        put(game, slot, 0x22u);
        return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), slot);
    }
}

// 0x0888B748 (a0 = a registry with its key table at +4 and its reporter at +0x18, a1 = a key): get_slot_selected_object(key
// table, key) names the entry and get_slot_subobject's +0x54 is its kind. When the entry's byte +8 is set,
// get_entry_control_type(key table, key) finds nothing, is_mask_bit_set_2(key table) is non-null and the kind is 5, a kind
// 0x23 descriptor carrying the key at +8 goes to invoke_object_callback at the reporter. Then the entry is looked up again
// and its virtual +0x1C is called with (entry, 0).
GT_FUNCTION(0x0888B748u, Class_08CC1B78_post_message_and_notify_entry, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key)) {
    GT_FRAME(0xB0u);
    const Ptr<Object_0888B748_entry> entry = get_slot_selected_object(game, self->entry_list, key);
    const u32 kind = Ptr<Object_0888B748_given>(get_slot_subobject(game, self->entry_list, key))->f54;
    if (entry->f8 != 0u) {
        if (get_entry_control_type(game, self->entry_list, key) == 0u &&
            is_mask_bit_set_2(game, self->entry_list, key) != 0u && kind == 5u) {
            put(game, frame.at(0u), 0x23u);
            put(game, frame.at(8u), key);
            invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
        }
    }
    const Ptr<Object_0888B748_found> found = get_slot_selected_object(game, self->entry_list, key);
    return call_pointer(game, found->f0->f1C, {found, 0u}).v0;
}

GT_FUNCTION(0x0888B800u, Class_08CC1B78_post_message_thirty_nine, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    GT_FRAME(0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 0x27u);
        return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), slot);
    }
}

// A record on the stack gets 0x1C, `first` at +8 and `second` at +0xC; invoke_object_callback(self->f18, &record) runs and its result is
// the return value.
GT_FUNCTION(0x0888B85Cu, Class_08CC1B78_post_message_twenty_eight, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0x0u), 0x1Cu);
    put(game, frame.at(0x8u), first);
    put(game, frame.at(0xCu), second);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// In state 2, forwards to the object at +0x14.
GT_FUNCTION(0x0888B960u, Class_08CC1B78_forward_when_state_two, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    const u32 state = self->state;
    if (state == 2u) return func_08892988(game, self->f14);
    return 2u;
}

} // namespace gt::game
