// Functions from 08844000 on, in address order.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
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

// Constructor: vtable 0x08CBD898u at +0; a member of 0x88u bytes from 0x08B62344, built by 0x088D441Cu, at +0x14u.
// Its function-local static at 0x08D75198u (guard byte 0x08D75190u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC08u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08844238u, mRaceBuildParameter_construct, Void, (Game &game, Ptr<mRaceBuildParameter> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mRaceBuildParameter;
    const Ptr<Object_088D43A8> member = static_cast<u32>(operator_new(game, 0x88u));
    reset_records_and_fields(game, member);
    self->member.f0 = member;
    const Ptr<Object_08844238_handle> handle = address_of(self->member);
    const Ptr<s8> guard = &g_race_build_parameter_is_ready;
    const Ptr<u32> object = &g_race_build_parameter_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBEC08;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x088442E8u, mRaceBuildParameter_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceBuildParameter> object = allocate_memory(game, 0x1Cu, 0x4u);
    mRaceBuildParameter_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08844338u, mRaceBuildParameter_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceBuildParameter_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08844378u, mRaceBuildParameter_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceBuildParameter> block = allocate_memory(game, 0x1Cu, 4u);
    mRaceBuildParameter_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x088445F0u, mGadgetCondition_the_class, Word, (Game &game)) {
    return g_mgadgetcondition_class;
}

GT_FUNCTION(0x088445FCu, mGadgetCondition_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgadgetcondition_class = result;
    return result;
}

GT_FUNCTION(0x08844620u, mGadgetCondition_forget_class, Word, (Game &game)) {
    g_mgadgetcondition_class = 0u;
    return ((data_gadget_condition_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0884462Cu, mGadgetCondition_holder_class, Word, (Game &game)) {
    return mGadgetCondition_the_class(game);
}

GT_FUNCTION(0x08844634u, func_08844634, Word, (Game &game, Ptr<Object_08844634> self)) {
    return self->f14;
}

GT_FUNCTION(0x0884463Cu, MGadgetCondition_initialize, Void, (Game &)) {
}

GT_FUNCTION(0x08844644u, MGadgetCondition_finalize, Void, (Game &)) {
}

GT_FUNCTION(0x0884464Cu, mGadgetCondition_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_gadget_condition_class_record, text_08C9C910, 0x1Cu, 0x088445FCu, 0x08845090u, 0x08844620u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088446A8u, func_088446A8, Word, (Game &game, Ptr<Object_088446A8> self)) {
    return self->f14;
}

GT_FUNCTION(0x088446B0u, func_088446B0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088446B8u, func_088446B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088446C0u, func_088446C0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088446C8u, func_088446C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088446D0u, mGadgetCondition_take_if_class, Word, (Game &game, u32 out, Ptr<Object_088446D0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mGadgetCondition_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0884473Cu, mGadgetCondition_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0884473C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mGadgetCondition_holder_class(game);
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

GT_FUNCTION(0x088447E8u, mGadgetCondition_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGadgetCondition_take_or_empty(game, out, source);
}

GT_FUNCTION(0x088448E4u, mGadgetCondition_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mGadgetCondition_take_or_empty(game, self, argument_value);
}

// 0x08844EF0 (a0 = an object): fills a string holder on the frame with 0x08B85EB8(holder, 0x08C9C948, frame + 1), runs the
// object's vtable slot 0x108 on it (the slot is read before that call), releases the holder's buffer unless it is the shared
// empty one (0x08D74FD0; 0x08B60804 / 0x08B8542C), replaces the object's word at +0x38 with the object 0x08A76A94 returns
// (0x08A5BA08 takes a reference to the new one, 0x08A5B930 drops the old) and registers one property (0x08B8850C) and eight
// handlers (0x08B87108) on it. v0 = the last call's.
GT_FUNCTION(0x08844EF0u, mGadgetCondition_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 target = self->method_table->registration_method;
    String_from_text(game, frame.at(4), text_08C9C948, frame.at(1));
    call_pointer(game, target, {self, frame.at(4)});
    const u32 text = word(game, frame.at(4));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (!(count > 0)) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> created = hObject_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, created);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08845494u);
    register_native_method(game, self, text_08C9C9A0, 0x0884463Cu);
    register_native_method(game, self, text_08C9C9AC, 0x08844644u);
    register_native_method(game, self, text_08C9C9B8, 0x08844924u);
    register_native_method(game, self, text_08C9C9C0, 0x08844C88u);
    register_native_method(game, self, text_08C9C9CC, 0x08844D1Cu);
    register_native_method(game, self, text_08C9C9D4, 0x08844828u);
    register_native_method(game, self, text_08C9C9E0, 0x088451C0u);
    return register_native_method(game, self, text_08C9C9F8, 0x0884509Cu);
}

// Looks up an object's name in a table and copies the resulting string into the output.
GT_FUNCTION(0x0884509Cu, MGadgetCondition_getGadgetNameFromDBID, Void, (Game &game, u32 output, u32 gadget_condition, s32 count, Ptr<Object_0884509C_3> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    GT_LOCAL(u32, guard, 0xCu);
    mGadgetCondition_holder_from(game, &guard, gadget_condition);
    const Ptr<Object_08844634> table = guard;
    if (table == 0u) gt_core_null_object_check(game);
    const u32 entry = func_08844634(game, table);
    gt_core_holder_destroy(game, &guard);
    const Ptr<Object_0884509C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 name = call_pointer(game, object->method_table->f3C, {object}).v0;
    GT_LOCAL(u32, source, 4u);
    GT_LOCAL(u32, copy, 8u);
    const u32 found = get_gadget_name_by_id(game, entry, name);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&source), found, frame.at(1u));
    StringObject_make(game, &copy, &source);
    const u32 value = copy;
    if (output != address_of(copy)) gt_core_holder_reset(game, output, value);
    gt_core_holder_destroy(game, &copy);
    const u32 data = source;
    const u32 rep = data - 0xCu;
    if (rep == &g_empty_string_sentinel) {
        return;
    }
    const s32 refs = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (refs <= 0) String_free_block(game, rep);
}

// Constructor: vtable 0x08CBD788u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08893F7Cu, at +0x14u.
// Its function-local static at 0x08D751A8u (guard byte 0x08D751A0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC38u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08845394u, mGadgetCondition_construct, Void, (Game &game, Ptr<mGadgetCondition> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mGadgetCondition;
    const u32 member = static_cast<u32>(operator_new(game, 0x8u));
    Class_08CC1DA8_construct_2(game, member);
    self->f14.f0 = member;
    const Ptr<Object_08845394_handle> handle = address_of(self->f14);
    const Ptr<s8> guard = &g_gadget_condition_is_ready;
    const Ptr<u32> object = &g_gadget_condition_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBEC38;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08845444u, mGadgetCondition_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGadgetCondition> object = allocate_memory(game, 0x1Cu, 0x4u);
    mGadgetCondition_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08845494u, mGadgetCondition_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGadgetCondition_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x088454D4u, mGadgetCondition_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mGadgetCondition> block = allocate_memory(game, 0x1Cu, 4u);
    mGadgetCondition_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08845754u, mGameCondition_the_class, Word, (Game &game)) {
    return g_mgamecondition_class;
}

GT_FUNCTION(0x08845760u, mGameCondition_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mgamecondition_class = result;
    return result;
}

GT_FUNCTION(0x08845784u, mGameCondition_forget_class, Word, (Game &game)) {
    g_mgamecondition_class = 0u;
    return ((data_game_condition_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08845790u, mGameCondition_holder_class, Word, (Game &game)) {
    return mGameCondition_the_class(game);
}

GT_FUNCTION(0x08845798u, func_08845798, Word, (Game &game, Ptr<Object_08845798> self)) {
    return self->f14;
}

GT_FUNCTION(0x088457A0u, mGameCondition_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_game_condition_class_record, text_08C9CA5C, 0x1Cu, 0x08845760u, 0x08846070u, 0x08845784u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088457FCu, func_088457FC, Word, (Game &game, Ptr<Object_088457FC> self)) {
    return self->f14;
}

GT_FUNCTION(0x08845804u, func_08845804, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0884580Cu, func_0884580C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08845814u, func_08845814, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0884581Cu, func_0884581C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08845824u, mGameCondition_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08845824_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mGameCondition_holder_class(game);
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

GT_FUNCTION(0x088458D0u, mGameCondition_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mGameCondition_take_or_empty(game, out, source);
}

GT_FUNCTION(0x088459CCu, mGameCondition_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mGameCondition_take_or_empty(game, self, argument_value);
}

// Constructor: vtable 0x08CBD678u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08894444u, at +0x14u.
// Its function-local static at 0x08D751B8u (guard byte 0x08D751B0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBED68u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08846134u, mGameCondition_construct, Void, (Game &game, Ptr<mGameCondition> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mGameCondition;
    const Ptr<Object_08894574> member = static_cast<u32>(operator_new(game, 0x8u));
    Class_08CC1DD8_construct(game, pointer_cast<Object_08890448_1>(member));
    self->member.f0 = member;
    const Ptr<Object_08846134_handle> handle = address_of(self->member);
    const Ptr<s8> guard = &g_game_condition_is_ready;
    const Ptr<u32> object = &g_game_condition_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBED68;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x088461E4u, mGameCondition_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mGameCondition> object = allocate_memory(game, 0x1Cu, 0x4u);
    mGameCondition_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08846234u, mGameCondition_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGameCondition_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08846274u, mGameCondition_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mGameCondition> block = allocate_memory(game, 0x1Cu, 4u);
    mGameCondition_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// mGameCondition_new_object_for / store_new_sized_holder(this, x[, y]): a new 28 / 36-byte object (allocate_memory(n, 4)) constructed by mGameCondition_construct_2 /
// hByteData_construct, handed in a local holder to Holder_copy(this, &holder).
GT_FUNCTION(0x0884642Cu, mGameCondition_new_object_for, Void, (Game &game, Ptr<u32> self, Ptr<Object_08846374_1> x)) {
    GT_FRAME(0x20u);
    const Ptr<mGameCondition> object = allocate_memory(game, 28u, 4u);
    (void)mGameCondition_construct_2(game, object, x);
    put(game, frame.at(0u), object);
    (void)Holder_copy(game, self, frame.at(0u));
}

// mGameCondition_eval_condition(out, owner, set, value): a script property of the game condition (literal "MGameCondition"): a record of
// a kind and three integers, func_08894100 (read) / func_0889410C (write) of func_08845798 on mGameCondition_holder_from's
// object. Reading (`set` 0) builds [kind, [v1, v2, v3]] (ArrayObject_make arrays of adhoc_new_integer_object integers; the inner
// array only for kinds 1-4) into `out`. Writing takes the array `value` (hArray_holder_from): the kind from its element 0
// and, for kinds 1-4 and a non-empty element 1, up to three integers from element 1 through slot 0x3C of each.
GT_FUNCTION(0x088467D4u, mGameCondition_eval_condition, Word, (Game &game, u32 out, u32 owner, u32 set, Ptr<Object_0881E0AC_3> value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    const auto condition = [&](Ptr<u32> holder) {
        const Ptr<Object_08845798> object = checked(*holder, text_08C9CA90);
        const u32 result = func_08845798(game, object);
        gt_core_holder_destroy(game, holder);
        return result;
    };
    // array element `slot` = an integer value of `number`, built in the temporary at `temp`
    const auto store_int = [&](u32 slot, u32 number, Ptr<u32> temp) {
        adhoc_new_integer_object(game, temp, number);
        if (slot != temp) (void)gt_core_holder_reset(game, slot, *temp);
        gt_core_holder_destroy(game, temp);
    };
    if (set == 0u) {
        mGameCondition_holder_from(game, &local_38, owner);
        const Ptr<Object_08894100> source = condition(&local_38);
        GT_LOCAL(u32, outer, 0x40u);
        const Ptr<Object_08894100_result> record = func_08894100(game, source);
        ArrayObject_make(game, &outer, 2u);
        store_int(word(game, outer + 0x14u), record->f0, &local_34);
        const u32 kind = record->f0;
        if (kind - 1u < 4u) {
            static constexpr u32 kTemps[4][3] = {{0x30u, 0x2Cu, 0x28u}, {0x24u, 0x20u, 0x1Cu}, {0x18u, 0x14u, 0x10u}, {0xCu, 8u, 4u}};
            GT_LOCAL(u32, inner, 0x3Cu);
            ArrayObject_make(game, &inner, 3u);
            for (u32 k = 0u; k != 3u; ++k) {
                const u32 slot = word(game, inner + 0x14u) + 4u * k;
                store_int(slot, record->f4[k], frame.at(kTemps[kind - 1u][k]));
            }
            const u32 slot = word(game, outer + 0x14u) + 4u;
            if (slot != address_of(inner)) (void)gt_core_holder_reset(game, slot, inner);
            gt_core_holder_destroy(game, &inner);
        }
        if (out != address_of(outer)) (void)gt_core_holder_reset(game, out, outer);
        return gt_core_holder_destroy(game, &outer);
    }
    GT_LOCAL(u32, array, 0x3Cu);
    hArray_holder_from(game, &array, value);
    mGameCondition_holder_from(game, frame.at(0u), owner);
    const u32 source = condition(frame.at(0u));
    const Ptr<Object_088467D4_record> record = func_0889410C(game, source);
    const auto integer = [&](u32 element) {
        const Ptr<Object_088467D4_object> object = checked(element, text_08C9CA54);
        return call_pointer(game, object->f0->f3C, {object}).v0;
    };
    const u32 kind = integer(word(game, word(game, array + 0x14u)));
    record->f0 = kind;
    const Ptr<Object_088467D4_data> data = word(game, array + 0x14u);
    if (data->f4.f0 != 0u && kind - 1u < 4u) {
        GT_LOCAL(u32, inner, 0x40u);
        hArray_holder_from(game, &inner, address_of(data->f4));
        for (u32 k = 0u; k != 3u; ++k) {
            const Ptr<Object_088467D4_holder> holder = checked(inner, text_08C9CB60);
            const u32 items = static_cast<u32>(signed_of(holder->f18 - holder->f14) >> 2);
            if (items <= k) continue;
            put(game, record + 4u + 4u * k, integer(word(game, word(game, inner + 0x14u) + 4u * k)));
        }
        gt_core_holder_destroy(game, &inner);
    }
    return gt_core_holder_destroy(game, &array);
}

GT_FUNCTION(0x08846E0Cu, mRaceParameter_the_class, Word, (Game &game)) {
    return g_mraceparameter_class;
}

GT_FUNCTION(0x08846E18u, mRaceParameter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mraceparameter_class = result;
    return result;
}

GT_FUNCTION(0x08846E3Cu, mRaceParameter_forget_class, Word, (Game &game)) {
    g_mraceparameter_class = 0u;
    return ((data_race_parameter_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08846E48u, mRaceParameter_holder_class, Word, (Game &game)) {
    return mRaceParameter_the_class(game);
}

GT_FUNCTION(0x08846E50u, func_08846E50, Word, (Game &game, Ptr<Object_08846E50> self)) {
    return self->f14;
}

GT_FUNCTION(0x08846E58u, func_08846E58, Void, (Game &)) {
}

GT_FUNCTION(0x08846E60u, func_08846E60, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x08846E6Cu, mRaceParameter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_race_parameter_class_record, text_08C9CB88, 0x1Cu, 0x08846E18u, 0x0884838Cu, 0x08846E3Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08846EC8u, func_08846EC8, Word, (Game &game, Ptr<Object_08846EC8> self)) {
    return self->f14;
}

GT_FUNCTION(0x08846F3Cu, func_08846F3C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08846F44u, func_08846F44, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08846F4Cu, func_08846F4C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08846F54u, func_08846F54, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08846F5Cu, mRaceParameter_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08846F5C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRaceParameter_holder_class(game);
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

GT_FUNCTION(0x08847008u, mRaceParameter_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceParameter_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08847048u, mRaceParameter_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mRaceParameter_take_or_empty(game, self, argument_value);
}

// 0x08847580: 0x08847008(scope), 0x08846E50(scope) -> 0x088D5AFC.
GT_FUNCTION(0x08847580u, MRaceParameter_setDefault, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRaceParameter_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, &local_0);
    return set_default_2(game, value);
}

// 0x08847958: action 0x088D4D24.
GT_FUNCTION(0x08847958u, MRaceParameter_clearDelayStartSecond, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRaceParameter_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, &local_0);
    return clear_delay_start_seconds(game, value);
}

// 0x088479B0: action 0x088D59B8.
GT_FUNCTION(0x088479B0u, MRaceParameter_clearGridList, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRaceParameter_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D59B8> value = func_08846E50(game, object);
    gt_core_holder_destroy(game, &local_0);
    return clear_grid_list(game, value);
}

// Pair owners (delete_pair_owner): mRaceParameter_destroy_and_free (vtable 0x08CBD568).
GT_FUNCTION(0x08847AC8u, mRaceParameter_destroy_and_free, Void, (Game &game, Ptr<mRaceParameter> self)) {
    self->method_table = methods_of_mRaceParameter;
    {
        GT_FRAME(0x10u);
        if (const Ptr<Object_08B8DDF4> owner = self->handle.f4; owner != 0u) {
            call_pointer(game, *owner->method_table, {owner, self->handle.f0});
            self->handle.f4 = 0u;
            self->handle.f0 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Script registration of the MRaceParameter class on `object`: keeps a weak reference to the shared handle at object+0x38,
// then binds every method and property by name. Returns what the last binding returns.
GT_FUNCTION(0x08847C90u, mRaceParameter_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, name, text_08C9CBBC, frame.at(1u));
    call_pointer(game, set_name, {object, name});
    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08848E78u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08846E58u);
    register_native_method(game, object, text_08C9CC00, 0x08847088u);
    register_attribute(game, object, text_08C9CC0C, 0x08848EB8u, 0x08848EB8u);
    register_attribute(game, object, text_08C9CC18, 0x08848FC8u, 0x08848FC8u);
    register_attribute(game, object, text_08C9CC24, 0x088490D8u, 0x088490D8u);
    register_attribute(game, object, text_08C9CC34, 0x088491E8u, 0x088491E8u);
    register_attribute(game, object, text_08C9CC40, 0x088492F8u, 0x088492F8u);
    register_attribute(game, object, text_08C9CC50, 0x08849408u, 0x08849408u);
    register_attribute(game, object, text_08C9CC64, 0x08849518u, 0x08849518u);
    register_attribute(game, object, text_08C9CC74, 0x08849628u, 0x08849628u);
    register_attribute(game, object, text_08C9CC84, 0x08849738u, 0x08849738u);
    register_attribute(game, object, text_08C9CC94, 0x08849848u, 0x08849848u);
    register_attribute(game, object, text_08C9CCA0, 0x0884996Cu, 0x0884996Cu);
    register_attribute(game, object, text_08C9CCAC, 0x08849A7Cu, 0x08849A7Cu);
    register_attribute(game, object, text_08C9CCB8, 0x08849B8Cu, 0x08849B8Cu);
    register_attribute(game, object, text_08C9CCC4, 0x08849D4Cu, 0x08849D4Cu);
    register_attribute(game, object, text_08C9CCD8, 0x08849E5Cu, 0x08849E5Cu);
    register_attribute(game, object, text_08C9CCE8, 0x08849F6Cu, 0x08849F6Cu);
    register_attribute(game, object, text_08C9CD00, 0x0884A07Cu, 0x0884A07Cu);
    register_attribute(game, object, text_08C9CD20, 0x0884A18Cu, 0x0884A18Cu);
    register_attribute(game, object, text_08C9CD34, 0x0884A29Cu, 0x0884A29Cu);
    register_attribute(game, object, text_08C9CD44, 0x0884A3ACu, 0x0884A3ACu);
    register_attribute(game, object, text_08C9CD50, 0x0884A4BCu, 0x0884A4BCu);
    register_attribute(game, object, text_08C9CD58, 0x0884A5CCu, 0x0884A5CCu);
    register_attribute(game, object, text_08C9CD60, 0x0884A6DCu, 0x0884A6DCu);
    register_attribute(game, object, text_08C9CD6C, 0x0884A7ECu, 0x0884A7ECu);
    register_attribute(game, object, text_08C9CD80, 0x0884A8FCu, 0x0884A8FCu);
    register_attribute(game, object, text_08C9CD90, 0x0884AA0Cu, 0x0884AA0Cu);
    register_attribute(game, object, text_08C9CDA4, 0x0884AB1Cu, 0x0884AB1Cu);
    register_attribute(game, object, text_08C9CDB4, 0x0884AC2Cu, 0x0884AC2Cu);
    register_attribute(game, object, text_08C9CDC8, 0x0884AD3Cu, 0x0884AD3Cu);
    register_attribute(game, object, text_08C9CDE0, 0x0884AE4Cu, 0x0884AE4Cu);
    register_attribute(game, object, text_08C9CDF8, 0x0884AF5Cu, 0x0884AF5Cu);
    register_native_method(game, object, text_08C9CE0C, 0x08847144u);
    register_native_method(game, object, text_08C9CE1C, 0x0884B06Cu);
    register_native_method(game, object, text_08C9CE2C, 0x088471E4u);
    register_native_method(game, object, text_08C9CE3C, 0x0884B148u);
    register_native_method(game, object, text_08C9CE50, 0x088472C0u);
    register_native_method(game, object, text_08C9CE64, 0x0884B224u);
    register_native_method(game, object, text_08C9CE74, 0x0884739Cu);
    register_native_method(game, object, text_08C9CE84, 0x08847580u);
    register_native_method(game, object, text_08C9CE90, 0x0884865Cu);
    register_native_method(game, object, text_08C9CEA8, 0x08848398u);
    register_attribute(game, object, text_08C9CEC4, 0x0884B478u, 0x0884B478u);
    register_native_method(game, object, text_08C9CEDC, 0x088475D8u);
    register_native_method(game, object, text_08C9CEF0, 0x088476BCu);
    register_attribute(game, object, text_08C9CF00, 0x0884B8C0u, 0x0884B8C0u);
    register_native_method(game, object, text_08C9CF10, 0x0884B9D0u);
    register_native_method(game, object, text_08C9CF18, 0x0884BA94u);
    register_native_method(game, object, text_08C9CF24, 0x0884BB28u);
    register_attribute(game, object, text_08C9CF3C, 0x0884BBBCu, 0x0884BBBCu);
    register_native_method(game, object, text_08C9CF4C, 0x0884BCCCu);
    register_native_method(game, object, text_08C9CF58, 0x088477A0u);
    register_native_method(game, object, text_08C9CF64, 0x0884787Cu);
    register_native_method(game, object, text_08C9CF78, 0x0884BDA8u);
    register_native_method(game, object, text_08C9CF8C, 0x08847958u);
    register_native_method(game, object, text_08C9CFA4, 0x0884BE84u);
    register_native_method(game, object, text_08C9CFB0, 0x0884BF60u);
    register_native_method(game, object, text_08C9CFC0, 0x088479B0u);
    return register_native_method(game, object, text_08C9CFD0, 0x08847B38u);
}

} // namespace gt::game
