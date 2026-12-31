// Functions from 08820000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// From level 3 on, builds a list of random (row, amount) texts, rows taken from the range given by values[0] and values[1]
// (slot 0x54), as many as values[2] says (slot 0x3C), and assigns the list to result.
GT_FUNCTION(0x08820794u, make_random_car_list_in_range, Void, (Game &game, u32 result, u32 level, Ptr<u32> values)) {
    if (static_cast<s32>(level) < 3) return;
    GT_FRAME(0x50u);
    const auto value_at = [&](u32 index) {
        const u32 object = values[index];
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const u32 low_object = value_at(0u);
    const float low_value = call_virtual(game, low_object, 0x54u, {low_object}).f0;
    const u32 high_object = value_at(1u);
    const float high_value = call_virtual(game, high_object, 0x54u, {high_object}).f0;
    Ptr<Object_08820794_low> low = find_table_index_by_value(game, low_value);
    if (static_cast<s32>(low->lower_bound + 1u) < static_cast<s32>(g_entry_array_count)) ++low;
    const Ptr<Object_08820794_high> high = find_table_index_by_value(game, high_value);
    if (low == 0u || high == 0u) return;
    const u32 count_object = value_at(2u);
    const u32 count = call_virtual(game, count_object, 0x3Cu, {count_object}).v0;
    GT_LOCAL(u32, list, 4u);
    ArrayObject_make(game, &list, count);
    const float span = static_cast<float>(static_cast<s32>(high->upper_bound - low->lower_bound + 1u));
    GT_LOCAL(u32, text, 0u);
    for (u32 i = 0u; static_cast<s32>(count) > 0 && i != count; ++i) {
        const u32 pick = truncated_word(get_random_scaled_float(game, span));
        const Ptr<Object_08820794_row> row = (pick + low->lower_bound) * 16u + g_entry_array;
        const u32 limit = count_entries_for_database_id(game, row->f0, row->f4);
        // Called by address: the formatter is handed whatever this call leaves in a1.
        const GuestResult random = call_address(game, 0x08B1ECFCu, {}, {static_cast<float>(static_cast<s32>(limit))});
        const u32 amount = truncated_word(random.f0);
        const u32 first = row->f0;
        const u32 second = row->f4;
        const u32 entry = word(game, list + 0x14u) + i * 4u;
        func_0884CC18(game, &text, random.a1, first, second, amount);
        if (entry != address_of(text)) gt_core_holder_reset(game, entry, text);
        gt_core_holder_destroy(game, &text);
    }
    if (result != address_of(list)) gt_core_holder_reset(game, result, list);
    gt_core_holder_destroy(game, &list);
}

GT_FUNCTION(0x08820A54u, set_first_event_callback, Void, (Game &game, u32 event_callback)) {
    {
        GT_FRAME(0x10u);
        {
            u32 value = event_callback;
            gt_libc_page_heap_heap_lock(game, &g_event_callback_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = g_first_event_callback;
            if (old != 0u) gt_core_object_release_weak(game, old);
            g_first_event_callback = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_event_callback_mutex);
}

GT_FUNCTION(0x08820B68u, set_second_event_callback, Word, (Game &game, u32 event_callback)) {
    {
        GT_FRAME(0x10u);
        {
            u32 value = event_callback;
            gt_libc_page_heap_heap_lock(game, &g_event_callback_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = g_second_event_callback;
            if (old != 0u) gt_core_object_release_weak(game, old);
            g_second_event_callback = value;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_event_callback_mutex));
}

// adhoc_init_01CC98_clearEventCallback(): set_event_callback(func_08B0979C(), 0, 0); set_first_event_callback(0); then a tail jump to set_second_event_callback(0).
GT_FUNCTION(0x08820BD4u, adhoc_init_01CC98_clearEventCallback, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 object = func_08B0979C(game);
    set_event_callback(game, object, 0u, 0u);
    set_first_event_callback(game, 0u);
    frame.close();
    return set_second_event_callback(game, 0u);
}

// register_two_methods(this): register_named_method(the object *this, 0x08C99394, 0x08820C0C) and then (tail call) (the object, 0x08C993A8,
// 0x08820BD4); gt_core_null_object_check(message) when the object is null.
GT_FUNCTION(0x08820C98u, register_two_methods, Word, (Game &game, Ptr<Object_088175B8> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08808D54> object = self->owner;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)register_named_method(game, object, text_08C99394, 0x08820C0Cu);
    }
    const Ptr<Object_08808D54> object = self->owner;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    return register_named_method(game, object, text_08C993A8, 0x08820BD4u);
}

// 0x088212F8 (a0 and a1 = two keys): build each key in its own stack slot (0x088547C4 then 0x08854678, released with
// 0x08A5B9EC), turn both into sortable values with 0x088A7608 and answer the signed "first before second".
GT_FUNCTION(0x088212F8u, is_power_less, Word, (Game &game, Ptr<Object_0881BF5C_2> first_argument, Ptr<Object_0881BF5C_2> second_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_slot, 4u);
    mCarParameter_holder_from(game, &first_slot, first_argument);
    Ptr<Object_0881B068> holder = first_slot;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 first = func_08854678(game, holder);
    gt_core_holder_destroy(game, &first_slot);
    GT_LOCAL(u32, second_slot, 0u);
    mCarParameter_holder_from(game, &second_slot, second_argument);
    holder = second_slot;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 second = func_08854678(game, holder);
    gt_core_holder_destroy(game, &second_slot);
    const u32 first_key = CarParameter_power_scratch(game, first);
    const u32 second_key = CarParameter_power_scratch(game, second);
    return static_cast<s32>(first_key) < static_cast<s32>(second_key) ? 1u : 0u;
}

GT_FUNCTION(0x088214CCu, adhoc_init_01D3BC_getGtbVersion, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_088A364C(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08821514u, adhoc_init_01D3BC_isDevelopVersion, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), 0u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08821558 (a0 = a pointer to the object pointer, a1 = a value, flag = a byte selector): a frame pair is filled
// with a tag (0x08CBE7B0 when flag, else 0x08CBE7E0) and a1, handed to the object's sort_with_comparator, and retagged
// 0x08CBE7C8; a null object is reported through gt_core_null_object_check(0x08C99660) and used. v0 = 0x08CBE7C8.
GT_FUNCTION(0x08821558u, sort_with_selected_comparator, Void, (Game &game, Ptr<Object_08821558> self, u32 value, u32 flag)) {
    const u32 which = flag & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08A997D0> object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if (which != 0u) {
        put(game, frame.at(8u), methods_08CBE7B0);
        put(game, frame.at(0xCu), value);
        sort_with_comparator(game, object, frame.at(8u));
        put(game, frame.at(8u), methods_08CBE7C8);
    } else {
        put(game, frame.at(0u), methods_08CBE7E0);
        put(game, frame.at(4u), value);
        sort_with_comparator(game, object, frame.at(0u));
        put(game, frame.at(0u), methods_08CBE7C8);
    }
}

// 0x0882160C (a0 = an object, a1 = how many, a2 = a holder; nothing): with a positive count, builds a value at
// frame+4 (0x08A98674) and a string at frame+0 (0x08A983E8), then formats it (0x08821558) with the tag 0x08821ADC
// and a flag that is 1 for a count of exactly one and otherwise a virtual +0x3C predicate on the holder's object
// (asserted with 0x08C995EC), releasing both frame slots afterwards.
GT_FUNCTION(0x0882160Cu, adhoc_init_01D3BC_sortLabelList, Void, (Game &game, u32, u32 count, Ptr<Object_0882160C_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08821558, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, slot, 4u);
    hArray_holder_from(game, &slot, address_of(holder->array_holder));
    func_08A983E8(game, pointer_cast<u32>(&local_0), address_of(slot));
    u32 flag;
    if (count == 1u) {
        flag = 1u;
    } else {
        const Ptr<Object_0882160C_object> object = holder->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0882160C_vtable> vtable = object->method_table;
        flag = call_pointer(game, vtable->method_pointer, {object, address_of(slot), holder}).v0 != 0u ? 1u : 0u;
    }
    sort_with_selected_comparator(game, &local_0, 0x08821ADCu, flag);
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_0));
    gt_core_holder_destroy(game, &slot);
}

// adhoc_init_01D3BC_sortCarCodeListByName(count, args): builds a sorted table from a script list and hands it to a result. For each element of
// the list hArray_holder_from(args) the element's 64-bit key (slot 0x84 then 0x50) is printed into a 128-byte buffer
// (copy_car_short_name) and parsed into half-words (assign_from_utf8); the table entry (0x18 bytes: the key and that half-word
// vector, copied twice by value through copy_halfwords as the original does) is assigned in place (assign_halfword_vector). The
// table is sorted (introsort_records_by_string with depth 2 x floor(log2 n), then final_insertion_sort_records), copied (uninitialized_copy_records) and given to
// func_08A983E8's result by fill_array_with_long_objects with a flag: count 1, or args[1]->slot 0x3C. Each temporary vector is
// destroyed (func_08B8A644 / destroy_record_range) and freed (free_memory) where the original does it. Count <= 0 does nothing.
GT_FUNCTION(0x08821C4Cu, adhoc_init_01D3BC_sortCarCodeListByName, Void, (Game &game, u32, u32 count, Ptr<Object_0881E0AC_3> args)) {
    GT_FRAME(0x140u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    put(game, at(0x100u), count);
    put(game, at(0x104u), args);
    if (signed_of(count) <= 0) return;
    const auto checked = [&](Ptr<Object_0881B068> object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    // a vector {begin, end, capacity} at `slot`: destroy its range, then free its storage (elements of 2 or 8 bytes)
    const auto drop = [&](Ptr<Object_08821C4C_slot_drop> slot, u32 destroy, u32 tag, u32 shift) {
        call_address(game, destroy, {slot->f0, slot->f4, tag});
        const u32 begin = slot->f0;
        if (begin != 0u)
            free_memory(game, begin);
    };
    // a copy of the vector at `from` into `to` (elements of `mask`-aligned size) through `copier`; the range is read
    // once for the size and again after the allocation for the copy
    const auto copy_vector = [&](Ptr<Object_08821C4C_to_copy_vector> to, Ptr<Object_08821C4C_from_copy_vector> from, u32 mask, u32 copier, u32 tag) {
        const u32 bytes = (from->f4 - from->f0) & ~mask;
        to->f0 = 0u;
        to->f4 = 0u;
        to->f8 = 0u;
        const u32 block = allocate_memory(game, bytes, 4u);
        to->f8 = block + bytes;
        to->f0 = block;
        to->f4 = block;
        to->f4 = call_pointer(game, copier, {from->f0, from->f4, block, tag}).v0;
    };
    const Ptr<u32> list_ref = at(0x14u);
    hArray_holder_from(game, list_ref, args);
    const Ptr<Object_08821C4C_list> list = pointer_cast<Object_08821C4C_list>(checked(*list_ref, text_08C99660));
    const u32 n = static_cast<u32>(signed_of(list->end - list->begin) >> 2);
    const Ptr<Object_08821C4C_table> table = at(0x30u);
    const u32 table_bytes = n * 24u;
    table->f0 = 0u;
    table->f4 = 0u;
    table->f8 = 0u;
    const Ptr<Object_08B8B33C_1> block = allocate_memory(game, table_bytes, 4u);
    table->f8 = block + table_bytes;
    put(game, at(0x48u), 0u);
    put(game, at(0x4Cu), 0u);
    table->f0 = block;
    table->f4 = block;
    put(game, at(0x50u), 0u);
    put(game, at(0x54u), 0u);
    put(game, at(0x58u), 0u);
    uninitialized_fill_records(game, pointer_cast<Object_08B8AA60>(block), n, at(0x48u));
    drop(at(0x50u), 0x08B8A644u, at(8u), 1u);
    table->f4 = n * 24u + table->f0;
    const Ptr<Object_08821C4C_text> text = at(0x78u);
    for (u32 i = 0u;; ++i) {
        const Ptr<Object_08B8B33C_1> begin = table->f0;
        const u32 entries = static_cast<u32>(signed_of(table->f4 - begin) >> 3) * 0xAAAAAAABu;
        if (!(i < entries)) break;
        const u32 source = checked(*list_ref, text_08C99660);
        call_virtual(game, source, 0x84u, {at(0x10u), source, i});
        const u32 element = checked(word(game, at(0x10u)), text_08C995EC);
        const GuestResult both = call_virtual(game, element, 0x50u, {element});
        const u32 key_low = both.v0;
        const u32 key_high = both.v1;
        gt_core_holder_destroy(game, at(0x10u));
        text->f0 = g_08C87F3C;
        gt_libc_memset(game, address_of(text->f1), 0u, 0x7Fu);
        copy_car_short_name(game, key_low, key_high, address_of(text->f0), 0x80u);
        const Ptr<Object_088219F8> parsed = at(0x3Cu);
        parsed->begin = 0u;
        parsed->end = 0u;
        parsed->f8 = 0u;
        assign_from_utf8(game, parsed, pointer_cast<s8>(text));
        const Ptr<Object_08B8B33C_1> entry = i * 24u + table->f0;
        copy_vector(at(0x24u), pointer_cast<Object_08821C4C_from_copy_vector>(parsed), 1u, 0x08B8A654u, at(7u));
        put(game, at(0x60u), key_low);
        put(game, at(0x64u), key_high);
        copy_vector(at(0x68u), at(0x24u), 1u, 0x08B8A654u, at(6u));
        entry->high_value = word(game, at(0x64u));
        entry->low_value = word(game, at(0x60u));
        assign_halfword_vector(game, address_of(entry->name), at(0x68u));
        drop(at(0x68u), 0x08B8A644u, at(5u), 1u);
        drop(at(0x24u), 0x08B8A644u, at(4u), 1u);
        drop(pointer_cast<Object_08821C4C_slot_drop>(parsed), 0x08B8A644u, at(3u), 1u);
    }
    const Ptr<Object_08B8B33C_1> first = table->f0;
    const Ptr<Object_08B8B33C_1> last = table->f4;
    if (last != first) {
        u32 entries = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
        u32 depth = 0u;
        if (entries != 1u) {
            do {
                entries = static_cast<u32>(signed_of(entries) >> 1);
                ++depth;
            } while (entries != 1u);
            depth <<= 1;
        }
        introsort_records_by_string(game, first, pointer_cast<Object_08B8B4A4_1>(last), depth);
        final_insertion_sort_records(game, pointer_cast<Object_08B8B0BC>(first), last);
    }
    u32 flag = 1u;
    if (word(game, at(0x100u)) != 1u) {
        const u32 option = checked(word(game, word(game, at(0x104u)) + 4u), text_08C995EC);
        flag = call_virtual(game, option, 0x3Cu, {option}).v0 != 0u ? 1u : 0u;
    }
    const Ptr<u32> result = at(0xCu);
    func_08A983E8(game, result, list_ref);
    copy_vector(at(0x18u), pointer_cast<Object_08821C4C_from_copy_vector>(table), 7u, 0x08B8AF08u, at(2u));
    fill_array_with_long_objects(game, result, at(0x18u), flag);
    drop(at(0x18u), 0x08B8A9E0u, at(1u), 3u);
    gt_core_holder_destroy(game, result);
    drop(pointer_cast<Object_08821C4C_slot_drop>(table), 0x08B8A9E0u, at(0u), 3u);
    gt_core_holder_destroy(game, list_ref);
}

GT_FUNCTION(0x0882214Cu, func_0882214C, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), g_float_structure_class);
    func_08A53224(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08822184u, func_08822184, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), g_seven_member_structure_class);
    func_08A53224(game, self, frame.at(0u));
    return self;
}

// create_race_display_report(this) -> this, after func_08A53224(this, &(the word at 0x08CE2B14)) with the word copied to a frame.
GT_FUNCTION(0x088221BCu, create_race_display_report, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const u32 value = g_race_display_report_class;
    put(game, frame.at(0u), value);
    func_08A53224(game, self, frame.at(0u));
}

GT_FUNCTION(0x088221F4u, create_race_display_state, Void, (Game &game, u32 loaded)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = loaded;
        put(game, slot, g_race_display_state_class);
        func_08A53224(game, self, slot);
    }
}

// Defines a script class: builds its 0x5C-byte class object at frame +0xE8 from the symbol 0x08C9997C, adds its
// 19 attributes (typed, plain value, or boxed) through define_member, releases each value and name, then registers
// the class on the holder through define_holder_by_name, keeps it at 0x08CE2B10 and releases the handle.
GT_FUNCTION(0x08823BBCu, define_structure_with_attributes, Void, (Game &game, Ptr<Object_08823BBC> holder)) {
    enum class Kind { kTyped, kValue, kBoxed };
    struct Attribute {
        Kind kind;
        u32 name_slot;
        u32 name;
        u32 value_slot;   // what define_member receives
        u32 inner_slot;   // typed: the type symbol; boxed: the plain value inside
        u32 object_slot;  // the new object's pointer, handed to Holder_copy_6
        u32 type;
        u32 vtable;
        u32 flags;
    };
    static constexpr Attribute kAttributes[] = {
        {Kind::kTyped, 0xE4u, text_08C99994, 0xE0u, 0x38u, 0x3Cu, text_08C99748, methods_of_stShort, 0x0u},
        {Kind::kTyped, 0xDCu, text_08C999A0, 0xD8u, 0x30u, 0x34u, text_08C9977C, methods_of_stByte, 0x2u},
        {Kind::kTyped, 0xD4u, text_08C999AC, 0xD0u, 0x28u, 0x2Cu, text_08C9977C, methods_of_stByte, 0x3u},
        {Kind::kTyped, 0xCCu, text_08C999C0, 0xC8u, 0x20u, 0x24u, text_08C9977C, methods_of_stByte, 0x140u},
        {Kind::kTyped, 0xC4u, text_08C999C8, 0xC0u, 0x18u, 0x1Cu, text_08C9977C, methods_of_stByte, 0x145u},
        {Kind::kValue, 0xBCu, text_08C999DC, 0xB8u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8Cu},
        {Kind::kValue, 0xB4u, text_08C999F0, 0xB0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x90u},
        {Kind::kValue, 0xACu, text_08C99A08, 0xA8u, 0x0u, 0x0u, 0x0u, 0x0u, 0x94u},
        {Kind::kValue, 0xA4u, text_08C99A1C, 0xA0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x98u},
        {Kind::kValue, 0x9Cu, text_08C99A34, 0x98u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9Cu},
        {Kind::kValue, 0x94u, text_08C99A48, 0x90u, 0x0u, 0x0u, 0x0u, 0x0u, 0xA0u},
        {Kind::kValue, 0x8Cu, text_08C99A5C, 0x88u, 0x0u, 0x0u, 0x0u, 0x0u, 0xA4u},
        {Kind::kValue, 0x84u, text_08C99A70, 0x80u, 0x0u, 0x0u, 0x0u, 0x0u, 0xA8u},
        {Kind::kValue, 0x7Cu, text_08C99A84, 0x78u, 0x0u, 0x0u, 0x0u, 0x0u, 0xACu},
        {Kind::kValue, 0x74u, text_08C99A98, 0x70u, 0x0u, 0x0u, 0x0u, 0x0u, 0xB4u},
        {Kind::kTyped, 0x6Cu, text_08C99AAC, 0x68u, 0x10u, 0x14u, text_08C99730, methods_of_stFloat, 0xB0u},
        {Kind::kTyped, 0x64u, text_08C99AC8, 0x60u, 0x8u, 0xCu, text_08C99748, methods_of_stShort, 0x108u},
        {Kind::kBoxed, 0x5Cu, text_08C99AD8, 0x58u, 0x54u, 0x4u, 0x0u, 0x0u, 0xB8u},
        {Kind::kBoxed, 0x50u, text_08C99AEC, 0x4Cu, 0x48u, 0x0u, 0x0u, 0x0u, 0xE0u},
    };
    GT_FRAME(0x120u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const Ptr<u32> handle = sp(0xE8u);
    Symbol_from_text(game, sp(0x40u), text_08C9997C);
    const Ptr<stStructure> made = allocate_memory(game, 0x5Cu, 4u);
    stStructure_construct(game, made, sp(0x40u), 0x14Cu);
    put(game, sp(0x44u), made);
    Holder_copy_6(game, handle, sp(0x44u));
    Symbol_release(game, sp(0x40u));
    for (const Attribute &attribute : kAttributes) {
        const Ptr<Object_0881B068> target = *handle;
        if (target == 0u) gt_core_null_object_check(game);
        Symbol_from_text(game, sp(attribute.name_slot), attribute.name);
        switch (attribute.kind) {
        case Kind::kTyped: {
            const Ptr<Object_08A52660> object = allocate_memory(game, 0x38u, 4u);
            Symbol_from_text(game, sp(attribute.inner_slot), attribute.type);
            stType_construct_5(game, object, sp(attribute.inner_slot));
            Symbol_release(game, sp(attribute.inner_slot));
            object->method_table = attribute.vtable;
            put(game, sp(attribute.object_slot), object);
            Holder_copy_6(game, sp(attribute.value_slot), sp(attribute.object_slot));
            break;
        }
        case Kind::kValue:
            add_int_node(game, sp(attribute.value_slot));
            break;
        case Kind::kBoxed: {
            add_int_node(game, sp(attribute.inner_slot));
            const Ptr<stArray> object = allocate_memory(game, 0x44u, 4u);
            stArray_construct(game, object, sp(attribute.inner_slot), 0xAu);
            put(game, sp(attribute.object_slot), object);
            Holder_copy_6(game, sp(attribute.value_slot), sp(attribute.object_slot));
            break;
        }
        }
        define_member(game, target, sp(attribute.name_slot), sp(attribute.value_slot), 0xFFFFFFFFu, attribute.flags);
        gt_core_holder_destroy(game, sp(attribute.value_slot));
        if (attribute.kind == Kind::kBoxed) gt_core_holder_destroy(game, sp(attribute.inner_slot));
        Symbol_release(game, sp(attribute.name_slot));
    }
    const Ptr<Object_08808D54> owner = holder->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owner, pointer_cast<Object_08A7CE50_1>(handle));
    g_race_display_state_class = *handle;
    gt_core_holder_destroy(game, handle);
}

} // namespace gt::game
