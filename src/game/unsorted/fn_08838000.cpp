// Functions from 08838000 on, in address order.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08838D64u, mRaceSpec_the_class, Word, (Game &game)) {
    return g_mracespec_class;
}

GT_FUNCTION(0x08838D70u, mRaceSpec_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mracespec_class = result;
    return result;
}

GT_FUNCTION(0x08838D94u, mRaceSpec_forget_class, Word, (Game &game)) {
    g_mracespec_class = 0u;
    return ((data_race_spec_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08838DA0u, mRaceSpec_holder_class, Word, (Game &game)) {
    return mRaceSpec_the_class(game);
}

GT_FUNCTION(0x08838DA8u, apply_id_found_by_name_2, Word, (Game &game, Ptr<Object_08838DA8> object, Ptr<Object_08838DA8_1> text)) {
    GT_FRAME(0x10u);
    return apply_id_found_by_name(game, object, text);
}

GT_FUNCTION(0x08838DC4u, func_08838DC4, Word, (Game &game, Ptr<Object_08838DC4> self)) {
    return self->f14;
}

GT_FUNCTION(0x08838DCCu, mRaceSpec_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_race_spec_class_record, text_08C9BB9C, 0x1Cu, 0x08838D70u, 0x08839FD0u, 0x08838D94u);
    }
    return 0xFFFFu;
}

// Batch 158: more members of the load_then_call family (tools.family_rows), verified by synthetic cases.
GT_FUNCTION(0x08838E28u, apply_id_by_name, Word, (Game &game, Ptr<Object_08838DC4> self, Ptr<Object_08838DA8_1> text)) {
    const Ptr<Object_08838DA8> object = self->f14;
    GT_FRAME(0x10u);
    return apply_id_found_by_name_2(game, object, text);
}

GT_FUNCTION(0x08838E44u, func_08838E44, Word, (Game &game, Ptr<Object_08838E44> self)) {
    return self->f14;
}

GT_FUNCTION(0x08838E4Cu, forward_three_arguments, Word, (Game &game, Ptr<Object_08838DA8> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    return update_pair_state_for_key(game, object, first, second, third);
}

GT_FUNCTION(0x08838E68u, forward_to_member_object, Word, (Game &game, Ptr<Object_08838E68> self, u32 first, u32 second, u32 third)) {
    const Ptr<Object_08838DA8> object = self->member_object;
    GT_FRAME(0x10u);
    return forward_three_arguments(game, object, first, second, third);
}

GT_FUNCTION(0x08838E84u, func_08838E84, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08838E8Cu, func_08838E8C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08838E94u, func_08838E94, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08838E9Cu, func_08838E9C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08838EA4u, mRaceSpec_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08838EA4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mRaceSpec_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08838F10u, mRaceSpec_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08838F10_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRaceSpec_holder_class(game);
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

GT_FUNCTION(0x08838FBCu, mRaceSpec_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceSpec_take_or_empty(game, out, source);
}

// 0x08838FFC: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08838F10(a0, a1).
GT_FUNCTION(0x08838FFCu, mRaceSpec_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mRaceSpec_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08839A44u, MRaceSpec_getShuffleParams, Word, (Game &game, u32 result, u32 source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, cast, 0x20u);
    mRaceSpec_holder_from(game, &cast, source);
    const Ptr<Object_08838DC4> self = cast;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 record = func_08838DC4(game, self);
    gt_core_holder_destroy(game, &cast);
    GT_LOCAL(u32, outer, 0x24u);  // the Array of four
    GT_LOCAL(u32, inner, 0x28u);  // the Array of two, rebuilt for every pair_value
    ArrayObject_make(game, &outer, 4u);
    static constexpr u32 kFirst[4] = {0x08931724u, 0x08931730u, 0x0893173Cu, 0x08931748u};
    static constexpr u32 kSecond[4] = {0x08931754u, 0x08931760u, 0x0893176Cu, 0x08931778u};
    static constexpr u32 kFirstTemp[4] = {0x1Cu, 0x14u, 0x0Cu, 0x04u};
    static constexpr u32 kSecondTemp[4] = {0x18u, 0x10u, 0x08u, 0x00u};
    for (u32 pair_value = 0; pair_value < 4u; ++pair_value) {
        ArrayObject_make(game, &inner, 2u);
        {
            u32 element = word(game, inner + 0x14u);
            u32 temporary = frame.at(kFirstTemp[pair_value]);
            u32 accessor = kFirst[pair_value];
            const u32 flag = call_address(game, accessor, {record}).v0;
            adhoc_new_integer_object(game, temporary, flag);
            if (element != temporary) gt_core_holder_reset(game, element, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        {
            u32 element = word(game, inner + 0x14u) + 4u;
            u32 temporary = frame.at(kSecondTemp[pair_value]);
            u32 accessor = kSecond[pair_value];
            const u32 flag = call_address(game, accessor, {record}).v0;
            adhoc_new_integer_object(game, temporary, flag);
            if (element != temporary) gt_core_holder_reset(game, element, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        const u32 slot = word(game, outer + 0x14u) + pair_value * 4u;
        if (slot != address_of(inner)) gt_core_holder_reset(game, slot, inner);
        gt_core_holder_destroy(game, &inner);
    }
    if (result != address_of(outer)) gt_core_holder_reset(game, result, outer);
    return gt_core_holder_destroy(game, &outer);
}

// Appends a text for a key when the count is positive: from the object's own value or a looked-up one.
GT_FUNCTION(0x08839FDCu, MRaceSpec_initialize, Void, (Game &game, u32 out, u32 key, u32 count_value, Ptr<Object_08839FDC_3> args)) {
    const s32 count = s32(count_value);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (count <= 0) return;
    Ptr<Object_08839FDC_object> object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 probe = hString_the_class(game);
    u32 text = 0u;
    if (gt_game_isInstanceOf(game, object, probe) == 0u) {
        mRaceSpec_holder_from(game, &local_C, key);
        const Ptr<Object_08838E68> table = local_C;
        if (table == 0u) gt_core_null_object_check(game);
        object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        text = forward_to_member_object(game, table, key, low, high);
        gt_core_holder_destroy(game, &local_C);
    } else {
        object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_pointer(game, object->method_table->fC, {frame.at(0x10u), object});
        mRaceSpec_holder_from(game, &local_8, key);
        const Ptr<Object_08838DC4> table = local_8;
        if (table == 0u) gt_core_null_object_check(game);
        text = apply_id_by_name(game, table, word(game, frame.at(0x10u)));
        gt_core_holder_destroy(game, &local_8);
        const u32 data = word(game, frame.at(0x10u));
        if (data - 0xCu != &g_empty_string_sentinel) {
            if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, data - 0xCu);
        }
    }
    adhoc_new_integer_object(game, address_of(local_4), text);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// Constructor: vtable 0x08CBDAB8u at +0; a member of 0x20u bytes from 0x08B62344, built by 0x08931B74u, at +0x14u.
// Its function-local static at 0x08D75178u (guard byte 0x08D75170u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBA8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x0883A244u, mRaceSpec_construct, Void, (Game &game, Ptr<mRaceSpec> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mRaceSpec;
    const Ptr<Object_08838DA8> member = static_cast<u32>(operator_new(game, 0x20u));
    Class_08CC67A8_construct(game, member);
    self->handle.f0 = member;
    const Ptr<Object_0883A244_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = &g_race_spec_is_ready;
    const Ptr<u32> object = &g_race_spec_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBEBA8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x0883A2F4u, mRaceSpec_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceSpec> object = allocate_memory(game, 0x1Cu, 0x4u);
    mRaceSpec_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x0883A344u, mRaceSpec_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceSpec_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0883A384u, mRaceSpec_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceSpec> block = allocate_memory(game, 0x1Cu, 4u);
    mRaceSpec_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x0883A3D4u, MSpecDB_finalize, Word, (Game &game)) {
    return func_0892EE4C(game);
}

// get_tuner_for_slot(...): get_byte_pair_by_value(a, b, &p, &q), then func_0892C8B8(q).
GT_FUNCTION(0x0883B7F8u, get_tuner_for_slot, Word, (Game &game, u32 count, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0883B6D4_2, local_0, 0u);
    GT_LOCAL(Object_0883B6D4_3, local_4, 4u);
    (void)get_byte_pair_by_value(game, count, slot, &local_0, &local_4);
    return func_0892C8B8(game, local_4.f0);
}

GT_FUNCTION(0x0883BA58u, MSpecDB_getDataVersion, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_08936408(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// func_088DA57C with other constants:
GT_FUNCTION(0x0883BB48u, MSpecDB_getDataDir, Void, (Game &game, u32 destination)) {
    MSpecDB_getVersionDir(game, destination);
}

} // namespace gt::game
