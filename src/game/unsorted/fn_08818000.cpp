// Functions from 08818000 on, in address order.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0881800C: 0x08817FCC(scope), 0x08817A54(scope) -> 0x08817A0C.
GT_FUNCTION(0x0881800Cu, MCalendar_incDate, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mCalendar_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08817A0C> value = func_08817A54(game, object);
    gt_core_holder_destroy(game, &local_0);
    return Calendar_incDate(game, value);
}

// func_08818064() -> store_queried_value(func_08817A54(the object a holder made by mCalendar_holder_from gives)); the holder released.
GT_FUNCTION(0x08818064u, func_08818064, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mCalendar_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<u32> value = func_08817A54(game, object);
    (void)gt_core_holder_destroy(game, &local_0);
    return store_queried_value(game, value);
}

GT_FUNCTION(0x088180BCu, mCalendar_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCalendar_take_or_empty(game, self, argument_value);
}

// 0x088187AC (a0 = output, value = a count, a2 = pointer to a source word): with a positive count the source's virtual
// +0x3C, less 5, is taken modulo 7 (the original's 0x92492493 magic division, then value - 7 * quotient) into the field
// 0x08A85B1C builds at sp+4; otherwise the constant 0x08CF6ED8 fills sp. The temporary is assigned to a0 when a0 is not
// it and destroyed. v0 = the last destroy's.
GT_FUNCTION(0x088187ACu, MCalendar_dayToWeekDay, Word, (Game &game, u32 out, u32 value, Ptr<Object_088187AC_2> source)) {
    const s32 count = static_cast<s32>(value);  // blez: signed
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (count > 0) {
        const Ptr<Object_088187AC_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const s32 kind = static_cast<s32>(call_pointer(game, object->method_table->f3C, {object}).v0);
        const s32 remainder = (kind - 5) % 7;
        adhoc_new_integer_object(game, address_of(local_4), static_cast<u32>(remainder));
        if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
        return gt_core_holder_destroy(game, &local_4);
    }
    Holder_copy_2(game, address_of(local_0), &g_empty_holder);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Formats `count`'s time-like object into the string at `out` from three named parts of a source object.
GT_FUNCTION(0x08818C38u, MCalendar_dayToDate, Void, (Game &game, u32 out, s32 count, Ptr<Object_08818C38_2> holder)) {
    GT_FRAME(0x70u);
    if (count <= 0) {
        GT_LOCAL(u32, empty, 8u);
        Holder_copy_2(game, address_of(empty), &g_empty_holder);
        if (out != address_of(empty)) gt_core_holder_reset(game, out, empty);
        gt_core_holder_destroy(game, &empty);
        return;
    }
    const Ptr<Object_08818C38_source> source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, source->method_table->f3C, {source}).v0;
    const u32 result_string = frame.at(0x34u);
    const u32 packed = convert_days_to_date(game, value);
    put(game, frame.at(0x30u), packed);
    put(game, frame.at(0x40u), packed);
    hMap_new_object(game, result_string);
    Ptr<Object_08818C38_target> target = word(game, result_string);
    const auto append = [&](u32 name, u32 name_at, u32 text_at, u32 flag_at, u32 number_at, const auto &number, u32 release_at) {
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08818C38_table> table = target->table;
        const u32 name_string = frame.at(name_at);
        const u32 text = frame.at(text_at);
        const u32 method = table->method;
        String_from_text(game, name_string, name, frame.at(flag_at));
        StringObject_make(game, text, name_string);
        const u32 part = number();
        const u32 number_string = frame.at(number_at);
        adhoc_new_integer_object(game, number_string, part);
        call_pointer(game, method, {target, text, number_string});
        gt_core_holder_destroy(game, number_string);
        gt_core_holder_destroy(game, text);
        const u32 data = word(game, name_string);
        const u32 rep = data - 12u;
        if (rep != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, rep);
            }
        }
    };
    append(text_08C98E94, 0x28u, 0x2Cu, 5u, 0x24u, [&]() { return static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, frame.at(0x30u))))); }, 2u);
    target = word(game, result_string);
    append(text_08C98E9C, 0x1Cu, 0x20u, 4u, 0x18u, [&]() { return static_cast<u32>(u8_at(game, frame.at(0x32u))); }, 1u);
    target = word(game, result_string);
    append(text_08C98EA4, 0x10u, 0x14u, 3u, 0xCu, [&]() { return static_cast<u32>(u8_at(game, frame.at(0x33u))); }, 0u);
    if (out != result_string) gt_core_holder_reset(game, out, word(game, result_string));
    gt_core_holder_destroy(game, result_string);
}

// Collects text and values from a record of seven virtual getters (record at a3) and passes them to 0x08818210 with the
// id of a name (a3's list, a2 the count: a2 < 7 returns at once, v0 untouched). Returns what 0x08818210 returns.
GT_FUNCTION(0x08818F28u, MCalendar_putRunCourseEvent, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08818F28_3> record)) {
    Frame frame(game, 0x60u);
    if (signed_of(count) < 7) {
        return;
    }

    mCalendar_holder_from(game, frame.at(0x18u), source);
    const u32 name = word(game, frame.at(0x18u));
    if (name == 0u) gt_core_null_object_check(game);
    const u32 id = func_08817A54(game, name);
    put(game, frame.at(0x24u), id);
    gt_core_holder_destroy(game, frame.at(0x18u));

    const u32 first = record->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const GuestResult first_pair = call_virtual(game, first, 0x50u, {first});

    const u32 second = record->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const GuestResult second_value = call_virtual(game, second, 0x4Cu, {second});
    put(game, frame.at(0x20u), second_value.v0);

    const u32 third = record->f8;
    if (third == 0u) gt_core_null_object_check(game);
    const GuestResult third_pair = call_virtual(game, third, 0x50u, {third});

    const u32 text_holder = record->text_holder;
    if (text_holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, text_holder, 0xCu, {frame.at(0x14u), text_holder});
    const u32 text_result = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_mcalendar_run_course_event_map), word(game, frame.at(0x14u)), 0u);
    const u32 text = word(game, frame.at(0x14u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 left = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (signed_of(left) <= 0) String_free_block(game, header);
    }

    const u32 fourth = record->f10;
    if (fourth == 0u) gt_core_null_object_check(game);
    const GuestResult fourth_value = call_virtual(game, fourth, 0x44u, {fourth});

    const u32 fifth = record->f14;
    u32 fifth_value = 0u;
    if (fifth != 0u) {
        fifth_value = call_virtual(game, fifth, 0x44u, {fifth}).v0;
    }

    const u32 sixth = record->sixth_value;
    if (sixth == 0u) gt_core_null_object_check(game);
    const u32 sixth_value = call_virtual(game, sixth, 0x3Cu, {sixth}).v0;

    const Ptr<Object_08818210> name_id = word(game, frame.at(0x24u));
    const u32 id_value = name_id->id_value;
    const u32 flags = word(game, frame.at(0x20u)) & 0xFFu;
    put(game, frame.at(0x0u), text_result);
    put(game, frame.at(0x4u), fourth_value.v0);
    put(game, frame.at(0x8u), fifth_value);
    put(game, frame.at(0xCu), sixth_value);
    append_run_course_event(game, name_id, id_value, first_pair.v0, first_pair.v1, flags, 0u, third_pair.v0);
}

// Sets the object's vtable (0x08CBE1F0) and a block from 0x08B62344(0x39E4) (its +4 passed to 0x08B89CD4, the block kept at +0x14).
// When the byte at 0x08D75118 is clear it takes the guard there (0x08B6441C; the slot at 0x08D75120 then gets vtable 0x08CBE310 and
// the guard is released by 0x08B64494). The slot 0x08D75120 is stored at +0x18.
GT_FUNCTION(0x0881A5B4u, mCalendar_construct, Void, (Game &game, Ptr<mCalendar> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCalendar;
    const Ptr<Object_0881A5B4_member> member = static_cast<u32>(operator_new(game, 0x39E4u));
    Class_08CBE300_construct(game, address_of(member->f4));
    const Ptr<Object_0881A5B4_slot> slot = address_of(self->slot);
    slot->member = member;
    const Ptr<s8> guard = &g_calendar_is_ready;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            g_calendar_methods = methods_08CBE310;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    slot->method_table = &g_calendar_methods;
}

// Holders made by a builder (build_and_assign): assign_new_calendar_object (mCalendar_new_object_for(local, 0)), adhoc_init_0049D4_load_map_and_array (load_map_and_array_from_xml(local,
// a, b, 0, 0)), create_external_node (mExternalNode_new_object_for(local, 0x08C8DAF8)).
GT_FUNCTION(0x0881A6C4u, assign_new_calendar_object, Void, (Game &game, u32 self)) {
    std::initializer_list<u32> arguments = {0u};
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 list[8] = {address_of(local_0)};
    unsigned count = 1;
    for (const u32 argument : arguments) list[count++] = argument;
    switch (count) {
    case 2: (void)mCalendar_new_object_for(game, list[0], list[1]); break;
    case 3: (void)mCalendar_new_object_for(game, list[0], list[1]); break;
    case 4: (void)mCalendar_new_object_for(game, list[0], list[1]); break;
    default: (void)mCalendar_new_object_for(game, list[0], list[1]); break;
    }
    if (self != address_of(local_0)) (void)gt_core_holder_reset(game, self, local_0);
    (void)gt_core_holder_destroy(game, &local_0);
}

// 0x0881A708 (a0 = self, a1 = argument): block = allocate(0x1C, 4); 0x0881A5B4(block, argument); local = block;
// 0x08A76AB4(self, &local). The delay slot of the constructor's jal captures the allocator's answer in s0, so the local
// and the sink get the block, never the constructor's v0 (the earlier draft stored the constructor's v0, which is the
// object's vtable: the gate saw a vtable at self+0 and the sink's counters inside .data).
GT_FUNCTION(0x0881A708u, mCalendar_new_object_for_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    const Ptr<mCalendar> block = allocate_memory(game, 0x1Cu, 4u);
    mCalendar_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x0881A768u, mCarCollection_the_class, Word, (Game &game)) {
    return g_mcarcollection_class;
}

GT_FUNCTION(0x0881A774u, free_member_buffer, Void, (Game &game, Ptr<Object_0881A774> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0881A774> self = value;
        const Ptr<Object_0880D054_2> member = self->entries;
        if (member != 0u) {
            gt_libc_free(game, member);
            self->entries = 0u;
        }
    }
}

GT_FUNCTION(0x0881AA10u, func_0881AA10, Word, (Game &game, Ptr<Object_0881A880> object, u32 count, u32 first_output, u32 second_output)) {
    return get_entry_by_code(game, object, count, first_output, second_output);
}

GT_FUNCTION(0x0881AA7Cu, func_0881AA7C, Word, (Game &game, Ptr<Object_0881AA7C> resolved)) {
    const u32 answer = resolved->entry_count;
    const u32 value = answer << 5;
    return (answer << 1) + value + 0x30u;
}

// 0x0881ACA0 (base = base, slot = index): v0 = the address of element slot (stride 4) after the 0x34-byte header.
GT_FUNCTION(0x0881ACA0u, func_0881ACA0, Word, (Game &, Ptr<Object_0881ACA0> base, u32 slot)) {
    return base + (slot << 2) + 0x34u;
}

// Walks the table at a0 from index source_index - a2 (clamped to 0; nothing is done when that is 30 or more), up to index 30. While the
// walked index is below 30 it calls 0x088A6C18 on the left entry (+8 per step, from 0x354) and the right entry of that index;
// otherwise it calls 0x088A79AC, then 0x088A6C18 on the left entry and a block in the frame, then 0x088A7548 on that block.
GT_FUNCTION(0x0881ACC0u, shift_car_parameters_down, Void, (Game &game, Ptr<Object_0881A880> table, u32 source_index, u32 offset)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0881AFA0_1, local_0, 0u);
    s32 count = static_cast<s32>(source_index - offset);
    if (count < 0) {
        count = 0;
    } else if (count >= 0x1E) {
        return;
    }
    u32 index = static_cast<u32>(count) + offset;
    Ptr<Object_0881AFA0_1> left = address_of(table->favorite_entries[count]);
    Ptr<Object_0881AFA0_1> right = address_of(table->favorite_entries[index]);
    for (s32 step = count; step != 0x1E; ++step, ++index, ++left, ++right) {
        if (static_cast<s32>(index) < 0x1E) {
            CarParameter_deep_copy(game, left, right);
        } else {
            create_car_parameter(game, &local_0, 0u);
            CarParameter_deep_copy(game, left, &local_0);
            release_info_and_object(game, &local_0);
        }
    }
}

GT_FUNCTION(0x0881AE5Cu, CarCollection_remove_favorite, Word, (Game &game, Ptr<Object_0881A880> self, u32 first, u32 wanted_key1, u32 wanted_key2, u32 wanted_value)) {
    GT_FRAME(0x10u);
    const s32 index = static_cast<s32>(CarCollection_get_index_favorite(game, self, first, wanted_key1, wanted_key2, wanted_value));
    u32 done = 0u;
    if (index >= 0) {
        shift_car_parameters_down(game, self, static_cast<u32>(index) + 1u, 1u);
        done = 1u;
    }
    return done;
}

GT_FUNCTION(0x0881AF04u, CarCollection_get_favorite_by_index, Word, (Game &, Ptr<Object_0881AF04> car_collection, u32 collection)) {
    const u32 value = static_cast<s32>(collection) < 0x1E ? 1u : 0u;
    if (static_cast<s32>(collection) < 0) { return 0u;  }
    if (value != 0u) return (collection << 3) + car_collection + 0x354u;
    return 0u;
}

// CarCollection_get_favorite_size(): v0 = 0x1E.
GT_FUNCTION(0x0881AF28u, CarCollection_get_favorite_size, Word, (Game &)) {
    return 0x1Eu;
}

GT_FUNCTION(0x0881B030u, mCarCollection_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcarcollection_class = result;
    return result;
}

GT_FUNCTION(0x0881B054u, mCarCollection_forget_class, Word, (Game &game)) {
    g_mcarcollection_class = 0u;
    return ((data_car_collection_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0881B060u, mCarCollection_holder_class, Word, (Game &game)) {
    return mCarCollection_the_class(game);
}

GT_FUNCTION(0x0881B068u, func_0881B068, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->interface_objects[1u].begin;
}

GT_FUNCTION(0x0881B070u, func_0881B070, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x0881B07Cu, mCarCollection_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_car_collection_class_record, text_08C98F04, 0x1Cu, 0x0881B030u, 0x0881C890u, 0x0881B054u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0881BBF4u, func_0881BBF4, Word, (Game &game, Ptr<Object_0881BBF4> self)) {
    return self->f14;
}

GT_FUNCTION(0x0881BBFCu, func_0881BBFC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0881BC04u, func_0881BC04, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0881BC0Cu, func_0881BC0C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0881BC14u, func_0881BC14, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0881BCECu, mCarCollection_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0881BCEC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCarCollection_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x0881BD98u, mCarCollection_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCarCollection_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0881BE7Cu, initialize_car_collection_entry_table, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_0881BE7C_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mCarCollection_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> holder_object = local_0;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0881A774> value = func_0881B068(game, holder_object);
    (void)gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_0881BE7C_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, object->method_table->f4C, {object}).v0;
    (void)initialize_entry_table(game, value, result);
}

GT_FUNCTION(0x0881BF1Cu, mCarCollection_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCarCollection_take_or_empty(game, self, argument_value);
}

// Classifies the object args[0] by type, writes its 64-bit car code to *out_code and an extra word to *out_extra (the second object's
// slot 0x3C, or a colour), then checks the code: a failed check gives -1 and 0. owner->+0 bounds the index. Returns the kind, 0 if unknown.
GT_FUNCTION(0x0881BF5Cu, parse_car_argument, Word, (Game &game, Ptr<s32> owner, u32 mode, Ptr<Object_0881BF5C_2> args, Ptr<Object_0881BF5C_3> out_code, Ptr<Object_0881BF5C_4> out_extra)) {
    GT_FRAME(0x2B0u);
    const auto checked_object = [&](Ptr<Object_0881BF5C_2> slot) {
        const u32 object = slot->item[0u];
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const auto put_code = [&](u64 code) {
        out_code->code_low = static_cast<u32>(code);
        out_code->code_high = static_cast<u32>(code >> 32);
    };
    u32 kind = 0u;
    const auto put_extra_by_mode = [&]() {
        if (static_cast<s32>(mode) < 2) {
            kind = 1u;
            out_extra->index = 0xFFFFFFFFu;
        } else {
            const u32 other = checked_object(args + 4u);
            const u32 value = call_virtual(game, other, 0x3Cu, {other}).v0;
            kind = 2u;
            out_extra->index = value;
        }
    };
    const auto finish = [&]() {
        GT_LOCAL(Object_0892C9F0, context, 0x108u);
        func_0893600C(game, &context);
        const u32 low = out_code->code_low;
        const u32 high = out_code->code_high;
        if (dispatch_by_lookup_key(game, address_of(context), 0u, low, high) == 0u) {
            put_code(pair(0xFFFFFFFFu, 0xFFFFFFFFu));
            out_extra->index = 0u;
        }
        func_08932448(game);
        return kind;
    };
    const auto is_a = [&](u32 object, u32 type) { return gt_game_isInstanceOf(game, object, type) != 0u; };

    u32 object = checked_object(args);
    bool direct = is_a(object, hULong_the_class(game));
    if (!direct) {
        object = checked_object(args);
        direct = is_a(object, hLong_the_class(game));
    }
    if (direct) {
        object = checked_object(args);
        const GuestResult code = call_virtual(game, object, 0x50u, {object});
        put_code(pair(code.v0, code.v1));
        put_extra_by_mode();
        return finish();
    }
    object = checked_object(args);
    bool indexed = is_a(object, hInt_the_class(game));
    if (!indexed) {
        object = checked_object(args);
        indexed = is_a(object, hUInt_the_class(game));
    }
    if (indexed) {
        object = checked_object(args);
        const u32 index = call_virtual(game, object, 0x3Cu, {object}).v0;
        if (static_cast<s32>(index) < 0 || !(static_cast<s32>(index) < *owner)) {
            put_code(pair(0xFFFFFFFFu, 0xFFFFFFFFu));
            kind = 2u;
            out_extra->index = 0xFFFFFFFFu;
            return finish();
        }
        GT_LOCAL(Object_08838DA8_1, buffer, 4u);
        func_0893119C(game, index, address_of(buffer), 0x100u);
        put_code(find_value_with_fallback(game, &buffer));
        put_extra_by_mode();
        return finish();
    }
    object = checked_object(args);
    if (is_a(object, mCarParameter_the_class(game))) {
        GT_LOCAL(u32, holder, 0u);
        mCarParameter_holder_from(game, &holder, args);
        const Ptr<Object_0881B068> inner = holder;
        if (inner == 0u) gt_core_null_object_check(game);
        const u32 parameter = func_08854678(game, inner);
        gt_core_holder_destroy(game, &holder);
        put_code(CarParameter_car_code(game, parameter));
        kind = 1u;
        const u32 color = CarParameter_color(game, parameter);
        out_extra->index = color;
    }
    return finish();
}

} // namespace gt::game
