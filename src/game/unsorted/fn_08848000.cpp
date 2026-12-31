// Functions from 08848000 on, in address order.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// When count > 0: picks the object matching the source's name, then copies six settings of the chosen entry into it.
GT_FUNCTION(0x08848398u, MRaceParameter_setBoostParamsWithRaceSpec, Void, (Game &game, u32, u32 key, s32 count, Ptr<Object_08848398_3> source)) {
    GT_FRAME(0x40);
    const u32 sp = frame.at(0);
    if (count <= 0) return;
    mRaceSpec_new_object(game, sp + 0xC);
    Ptr<Object_08848398_object> object = source->f0;
    if (object == 0) gt_core_null_object_check(game);
    u32 kind = mRaceSpec_the_class(game);
    u32 entry;
    if (gt_game_isInstanceOf(game, object, kind) != 0) {
        mRaceSpec_holder_from(game, sp + 8, source);
        const Ptr<Object_08838DC4> found = word(game, sp + 8);
        if (found == 0) gt_core_null_object_check(game);
        entry = func_08838DC4(game, found);
        gt_core_holder_destroy(game, sp + 8);
    } else {
        object = source->f0;
        if (object == 0) gt_core_null_object_check(game);
        kind = hString_the_class(game);
        if (gt_game_isInstanceOf(game, object, kind) == 0) {
            const Ptr<Object_08838E68> holder = word(game, sp + 0xC);
            if (holder == 0) gt_core_null_object_check(game);
            const Ptr<Object_08848398_object> value = source->f0;
            if (value == 0) gt_core_null_object_check(game);
            high_word_before(game, value->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
            const GuestResult wide = call_pointer(game, value->f0->f50, {value});
            forward_to_member_object(game, holder, wide.a1, wide.v0, wide.v1);
        } else {
            const Ptr<Object_08848398_object> value = source->f0;
            if (value == 0) gt_core_null_object_check(game);
            call_pointer(game, value->f0->fC, {sp + 0x10, value});
            const Ptr<Object_08838DC4> holder = word(game, sp + 0xC);
            Ptr<Object_08838DA8_1> text = word(game, sp + 0x10);
            if (holder == 0) {
                gt_core_null_object_check(game);
                text = word(game, sp + 0x10);
            }
            apply_id_by_name(game, holder, text);
            const u32 temporary = word(game, sp + 0x10);
            if (temporary - 0xC != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, temporary - 4, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, temporary - 0xC);
        }
        const Ptr<Object_08838DC4> holder = word(game, sp + 0xC);
        if (holder == 0) gt_core_null_object_check(game);
        entry = func_08838DC4(game, holder);
    }
    mRaceParameter_holder_from(game, sp + 4, key);
    const u32 found = word(game, sp + 4);
    if (found == 0) gt_core_null_object_check(game);
    const u32 settings = func_08846E50(game, found);
    gt_core_holder_destroy(game, sp + 4);
    u32 value = func_08931820(game, entry);
    RaceParameter_set_boost_param_0(game, settings, 0, value);
    value = func_0893182C(game, entry);
    RaceParameter_set_boost_param_1(game, settings, 0, value);
    value = func_08931838(game, entry);
    RaceParameter_set_boost_param_2(game, settings, 0, value);
    value = func_0893185C(game, entry);
    RaceParameter_set_boost_param_0(game, settings, 1, value);
    value = func_08931844(game, entry);
    RaceParameter_set_boost_param_1(game, settings, 1, value);
    value = func_08931850(game, entry);
    RaceParameter_set_boost_param_2(game, settings, 1, value);
    gt_core_holder_destroy(game, sp + 0xC);
}

// 0x0884865C (object = a3, count = count, track = a1): builds the per-track block of a scene object. count <= 0 returns
// the entry v0; the rest picks the object at +0 of `object` through 0x08A76F20 and fills the block with the values the
// 0x0893xxxx getters/0x088D5xxx setters move into it. Its own a0 is written before it is read.
GT_FUNCTION(0x0884865Cu, MRaceParameter_setParamsWithRaceSpec, Void, (Game &game, u32, u32 track, u32 count, Ptr<Object_0884865C_3> object)) {
    GT_FRAME(0x40u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, holder, 0xCu);
    mRaceSpec_new_object(game, &holder);

    // The tail every path shares: the object at frame + 4, its member through 0x08846E50, then the value setters.
    const auto fill_block = [&](Ptr<Object_089316D0> block) {
        GT_LOCAL(u32, track_holder, 4u);
        mRaceParameter_holder_from(game, &track_holder, track);
        const u32 inner = track_holder;
        if (inner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08861CB0_1> target = func_08846E50(game, inner);
        gt_core_holder_destroy(game, &track_holder);
        RaceParameter_set_start_type(game, target, func_08931718(game, block));
        RaceParameter_set_complete_type(game, target, func_089316F4(game, block));
        const u32 flag = RaceParameter_complete_type(game, target);
        RaceParameter_set_race_type(game, target, flag == 1u ? 1u : 0u);
        RaceParameter_set_race_limit_laps(game, target, func_08931790(game, block));
        RaceParameter_set_race_limit_minute(game, target, func_089316D0(game, block));
        const u64 pair = func_08931970(game, block);  // a 64-bit answer, v0 and v1
        set_course_code(game, target, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32), 0u);
        RaceParameter_set_over_entry_max(game, pointer_cast<Object_088D5A8C>(target), func_08931784(game, pointer_cast<Object_08931784>(block)));
        RaceParameter_set_racers_max(game, target, func_08931784(game, pointer_cast<Object_08931784>(block)));
        RaceParameter_set_penalty_level(game, target, func_0893170C(game, block));
        for (u32 index = 0u; index != 4u; ++index) {
            const u32 first = get_byte_array_entry(game, block, index);
            RaceParameter_set_launch_speed(game, target, index, first);
            const u32 second = get_halfword_array_entry(game, block, index);
            RaceParameter_set_launch_position(game, target, index, second);
        }
        RaceParameter_set_boost_param_0(game, target, 0u, func_08931820(game, pointer_cast<Object_08931820>(block)));
        RaceParameter_set_boost_param_1(game, target, 0u, func_0893182C(game, pointer_cast<Object_0893182C>(block)));
        RaceParameter_set_boost_param_2(game, target, 0u, func_08931838(game, pointer_cast<Object_08931838>(block)));
        RaceParameter_set_boost_param_0(game, target, 1u, func_0893185C(game, pointer_cast<Object_0893185C>(block)));
        RaceParameter_set_boost_param_1(game, target, 1u, func_08931844(game, pointer_cast<Object_08931844>(block)));
        RaceParameter_set_boost_param_2(game, target, 1u, func_08931850(game, pointer_cast<Object_08931850>(block)));
        gt_core_holder_destroy(game, &holder);
    };

    Ptr<Object_08838DC4> node = object->node;
    if (node == 0u) gt_core_null_object_check(game);
    if (gt_game_isInstanceOf(game, node, mRaceSpec_the_class(game)) != 0u) {
        GT_LOCAL(u32, local, 8u);
        mRaceSpec_holder_from(game, &local, object);
        node = local;
        if (node == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089316D0> block = func_08838DC4(game, node);
        gt_core_holder_destroy(game, &local);
        fill_block(block);
        return;
    }
    node = object->node;
    if (node == 0u) gt_core_null_object_check(game);
    if (gt_game_isInstanceOf(game, node, hString_the_class(game)) != 0u) {
        // The virtual at vtable + 0x0C writes into frame + 0x10; the value at +0x0C of `object` is refcounted down.
        const u32 slot = frame.at(0x10u);
        node = object->node;
        if (node == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0884865C_vtable> vtable = node->method_table;
        call_pointer(game, vtable->fC, {slot, node});
        Ptr<Object_08838DC4> block_source = holder;
        if (block_source == 0u) gt_core_null_object_check(game);
        apply_id_by_name(game, block_source, word(game, slot));
        const u32 pointer = word(game, slot);
        if (pointer - 0xCu != &g_empty_string_sentinel &&
            static_cast<s32>(exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, pointer - 0xCu);
        block_source = holder;
        if (block_source == 0u) gt_core_null_object_check(game);
        fill_block(func_08838DC4(game, block_source));
        return;
    }
    // The third variant: the block is the object at frame + 0x0C itself.
    const Ptr<Object_08838E68> block = holder;
    if (block == 0u) gt_core_null_object_check(game);
    node = object->node;
    if (node == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0884865C_vtable> vtable = node->method_table;
    const GuestResult both = call_pointer(game, vtable->f50, {node});
    const u32 result = both.v0;
    forward_to_member_object(game, block, 0u, result, both.v1);
    const Ptr<Object_08838DC4> after = holder;
    if (after == 0u) gt_core_null_object_check(game);
    fill_block(func_08838DC4(game, after));
}

// The same shape as mUsbPspCommPSP_construct_2, with another flag (0x08D751C0), vtable and sub-object size 8.
GT_FUNCTION(0x08848A48u, mRaceParameter_construct_3, Word, (Game &game, Ptr<mRaceParameter> self, u32 source)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceParameter;
    const Ptr<Object_08861CB0_1> sub = static_cast<u32>(operator_new(game, 8u));
    copy_race_parameter_block(game, sub, source);
    self->handle.f0 = sub;
    const u32 flag = static_cast<u32>(g_race_parameter_is_ready);
    const Ptr<Object_08B8DDF4> slot = pointer_cast<Object_08B8DDF4>(&g_race_parameter_methods);
    u32 result = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = static_cast<u32>(cxa_guard_acquire(game, &g_race_parameter_is_ready)); result = registered;
        if (registered != 0u) {
            slot->method_table = methods_08CBED98;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_parameter_is_ready)));
        }
    }
    self->handle.f4 = slot;
    return result;
}

// Constructor: vtable 0x08CBD568u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x088D65DCu, at +0x14u.
// Its function-local static at 0x08D751C8u (guard byte 0x08D751C0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBED98u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08848B00u, mRaceParameter_construct, Void, (Game &game, Ptr<mRaceParameter> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mRaceParameter;
    const Ptr<Object_08861CB0_1> member = static_cast<u32>(operator_new(game, 0x8u));
    Class_08CC36F8_construct(game, member);
    self->handle.f0 = member;
    const Ptr<Object_08848B00_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = &g_race_parameter_is_ready;
    const Ptr<Object_08B8DDF4> object = pointer_cast<Object_08B8DDF4>(&g_race_parameter_methods);
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            object->method_table = methods_08CBED98;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08848BB0u, mRaceParameter_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceParameter> object = allocate_memory(game, 0x1Cu, 0x4u);
    mRaceParameter_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08848C00u, mRaceParameter_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceParameter> block = allocate_memory(game, 0x1Cu, 4u);
    mRaceParameter_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08848E78u, mRaceParameter_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceParameter_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// MRaceParameter_entry_max(target, race_parameter, count, holder): the script property of the object func_08846E50(w) finds (w as in
// script_property): with count > 0, RaceParameter_set_racers_max(object, holder->+0's virtual slot 0x3C) and then
// RaceParameter_set_over_entry_max(object, RaceParameter_racers_max(object)); otherwise adhoc_new_integer_object(temp, RaceParameter_over_entry_max(object)) goes to target.
GT_FUNCTION(0x08849848u, MRaceParameter_entry_max, Word, (Game &game, u32 target, u32 race_parameter, u32 count, Ptr<Object_08849848_3> holder)) {
    const bool set = signed_of(count) > 0;
    GT_FRAME(0x30u);
    const u32 source = frame.at(set ? 8u : 4u);
    mRaceParameter_holder_from(game, source, race_parameter);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = func_08846E50(game, value);
    gt_core_holder_destroy(game, source);
    if (set) {
        const u32 argument = holder->f0;
        if (argument == 0u) gt_core_null_object_check(game);
        RaceParameter_set_racers_max(game, object, call_virtual(game, argument, 0x3Cu, {argument}).v0);
        return RaceParameter_set_over_entry_max(game, object, RaceParameter_racers_max(game, object));
    }
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, RaceParameter_over_entry_max(game, object));
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x0884B224u, MRaceParameter_getBoostParams, Word, (Game &game, u32 result, u32 self_ref)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, object_ref, 0x18u);
    mRaceParameter_holder_from(game, &object_ref, self_ref);
    u32 object = object_ref;
    if (object == 0u) (void)gt_core_null_object_check(game);
    object = func_08846E50(game, object);
    gt_core_holder_destroy(game, &object_ref);
    u32 values[6];
    values[0] = get_first_boost_byte(game, object, 0u);
    values[1] = get_first_boost_byte(game, object, 1u);
    values[2] = get_second_boost_byte(game, object, 0u);
    values[3] = get_second_boost_byte(game, object, 1u);
    values[4] = get_third_boost_byte(game, object, 0u);
    values[5] = get_third_boost_byte(game, object, 1u);
    GT_LOCAL(u32, array_ref, 0x1Cu);
    ArrayObject_make(game, &array_ref, 6u);
    static constexpr u32 kTemps[6] = {0x14u, 0x10u, 0x0Cu, 0x08u, 0x04u, 0x00u};
    for (u32 k = 0u; k != 6u; ++k) {
                                       u32 temp = frame.at(kTemps[k]);
                                       u32 offset = 4u * k;
                                       u32 value = values[k];
                                       const u32 storage = word(game, array_ref + 0x14u);
                                       adhoc_new_integer_object(game, temp, value);
                                       const u32 element = storage + offset;
                                       if (element != temp) (void)gt_core_holder_reset(game, element, word(game, temp));
                                       gt_core_holder_destroy(game, temp);
                                   }
    if (result != address_of(array_ref)) (void)gt_core_holder_reset(game, result, array_ref);
    return gt_core_holder_destroy(game, &array_ref);
}

// 0x0884B9D0 (a0 = a factory): 0x08847008(&temporary), 0x08846E50(temporary), release it, 0x088D47EC() as the size,
// 0x08B2B4D8(0x10, size), 0x088D51BC(first, block), 0x08A44D9C(&temporary, block, size, 1), release the temporary.
GT_FUNCTION(0x0884B9D0u, MRaceParameter_pack, Word, (Game &game, u32 factory, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, slot, 4u);
    mRaceParameter_holder_from(game, &slot, source);
    const u32 holder = slot;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 first = func_08846E50(game, holder);
    gt_core_holder_destroy(game, &slot);
    const u32 size = func_088D47EC(game);
    const Ptr<Object_0880D054_2> block = allocate_aligned_with_retry(game, 0x10u, size);
    pack_to_buffer(game, first, address_of(block->buffer[0u]));
    create_blob_holder_2(game, &local_0, block, size, 1u);
    if (factory != address_of(local_0)) gt_core_holder_reset(game, factory, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Script accessor of a race parameter's accumulation. mode > 0: sets it on the object made from `source` to the truth of *value;
// otherwise reads it into a new integer object stored in the holder `out`.
GT_FUNCTION(0x0884BBBCu, MRaceParameter_accumulation, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0884BBBC_3> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(mode) > 0) {
        GT_LOCAL(u32, holder, 8u);
        mRaceParameter_holder_from(game, &holder, source);
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088D4CF8> parameter = func_08846E50(game, object);
        gt_core_holder_destroy(game, &holder);
        const u32 argument_object = value->accumulation;
        if (argument_object == 0u) gt_core_null_object_check(game);
        const GuestResult answer = call_virtual(game, argument_object, 0x3Cu, {argument_object});
        return RaceParameter_set_accumulation(game, parameter, answer.v0 != 0u ? 1u : 0u);
    }
    GT_LOCAL(u32, holder, 4u);
    mRaceParameter_holder_from(game, &holder, source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D4CE8> parameter = func_08846E50(game, object);
    gt_core_holder_destroy(game, &holder);
    const u32 accumulation = RaceParameter_accumulation(game, parameter);
    adhoc_new_integer_object(game, address_of(local_0), accumulation);
    const u32 integer_object = local_0;
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, integer_object);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
