// Functions from 08824000 on, in address order.
#include "gt/globals/08C99.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0882462Cu, mRaceOperator_the_class, Word, (Game &game)) {
    return g_mraceoperator_class;
}

GT_FUNCTION(0x08824638u, mRaceOperator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mraceoperator_class = result;
    return result;
}

GT_FUNCTION(0x0882465Cu, mRaceOperator_forget_class, Word, (Game &game)) {
    g_mraceoperator_class = 0u;
    return ((data_race_operator_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08824668u, mRaceOperator_holder_class, Word, (Game &game)) {
    return mRaceOperator_the_class(game);
}

// Class_08CC16E8_construct_2 with other constants:
GT_FUNCTION(0x08824670u, mRaceOperator_construct_2, Word, (Game &game, Ptr<mRaceOperator> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceOperator;
    const Ptr<Object_0885C3C8> block = static_cast<u32>(operator_new(game, 0x30u));
    const u32 result = construct_race_operator_with_parts(game, block);
    self->f14 = block;
    return result;
}

GT_FUNCTION(0x088246C0u, mRaceOperator_construct, Void, (Game &game, Ptr<mRaceOperator> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceOperator;
    const Ptr<Object_0885C3C8> block = static_cast<u32>(operator_new(game, 0x30u));
    construct_race_operator_with_parts(game, block);
    self->f14 = block;
}

GT_FUNCTION(0x08824710u, func_08824710, Void, (Game &)) {
}

GT_FUNCTION(0x08824718u, mRaceOperator_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_race_operator_class_record, text_08C99B08, 0x18u, 0x08824638u, 0x088257FCu, 0x0882465Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08824774u, func_08824774, Void, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = value;
        put(game, slot, g_seven_attribute_class);
        func_08A53224(game, self, slot);
    }
}

GT_FUNCTION(0x08824818u, func_08824818, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08824820u, func_08824820, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08824828u, func_08824828, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08824830u, func_08824830, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08824838u, mRaceOperator_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08824838_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRaceOperator_holder_class(game);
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

GT_FUNCTION(0x088248E4u, mRaceOperator_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceOperator_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08824AD0u, MRaceOperator_popSeriesCourseCode, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824AD0_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C88C> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return pop_series_course_code(game, member);
}

GT_FUNCTION(0x08824B20u, MRaceOperator_writebackAccountParameters, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824B20_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C2C8> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return gather_all_allowed_actions(game, member);
}

GT_FUNCTION(0x08824B70u, MRaceOperator_applyAccountParameters, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824B70_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885D110> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return apply_entry_parameters(game, member);
}

GT_FUNCTION(0x08824BC0u, MRaceOperator_clearPersonalStatus, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824BC0_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885BBE8> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    func_0885BBE8(game, member);
}

GT_FUNCTION(0x08824C10u, MRaceOperator_returnToPaddock, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824C10_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885D07C> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return set_unset_entries_from_records(game, member);
}

GT_FUNCTION(0x08824C60u, MRaceOperator_disableReplay, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824C60_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CBA4> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return disable_replay(game, member);
}

GT_FUNCTION(0x08824D00u, MRaceOperator_clearResource, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824D00_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C0D4> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    func_0885C0D4(game, member);
}

GT_FUNCTION(0x08824D50u, MRaceOperator_checkOut, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824D50_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C3C8> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return withdraw_all_entries(game, member);
}

GT_FUNCTION(0x08824E38u, MRaceOperator_destroyRace, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceOperator_holder_from(game, &sp, source);
    const Ptr<Object_08824E38_guard> guard = sp;
    if (guard == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885C3C8> member = guard->f14;
    gt_core_holder_destroy(game, &sp);
    return reset_race(game, member);
}

GT_FUNCTION(0x08824F70u, mRaceOperator_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceOperator> block = allocate_memory(game, 0x18u, 4u);
    mRaceOperator_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08824FC0u, mRaceOperator_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRaceOperator> object = allocate_memory(game, 0x18u, 0x4u);
    mRaceOperator_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08825010u, func_08825010, Word, (Game &game, Ptr<mRaceOperator> self)) {
    self->method_table = methods_of_mRaceOperator;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08825020u, mRaceOperator_destroy, Word, (Game &game, Ptr<mRaceOperator> self)) {
    self->method_table = methods_of_mRaceOperator;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// mRaceSound_destroy_and_free with other constants:
GT_FUNCTION(0x08825030u, mRaceOperator_destroy_and_free, Void, (Game &game, Ptr<mRaceOperator> self)) {
    self->method_table = methods_of_mRaceOperator;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Registers the script class of the race operator on `self`: stores its class name through virtual method 0x108, keeps a weak
// reference to the handle of hObject_the_class at +0x38, then registers its constructor, destructor, methods and properties by name.
GT_FUNCTION(0x0882506Cu, mRaceOperator_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    static constexpr u32 methods[][2] = {
        {text_08C99B94, 0x08824E88u}, {text_08C99BA4, 0x08825848u}, {text_08C99BB0, 0x088258D4u}, {text_08C99BBC, 0x08824E38u},
        {text_08C99BC8, 0x08824DA0u}, {text_08C99BD8, 0x08825960u}, {text_08C99BE8, 0x08825AE8u}, {text_08C99BF0, 0x08824D50u},
        {text_08C99BFC, 0x08825B74u}, {text_08C99C10, 0x08824D00u}, {text_08C99C20, 0x08825C00u}, {text_08C99C30, 0x08824CB0u},
        {text_08C99C38, 0x08825FE4u}, {text_08C99C44, 0x08824C60u}, {text_08C99C54, 0x08826070u}, {text_08C99C60, 0x08824C10u},
        {text_08C99C70, 0x08824BC0u}, {text_08C99C84, 0x08824B70u}, {text_08C99C9C, 0x08824B20u}, {text_08C99CB8, 0x088260FCu},
        {text_08C99CD0, 0x08824AD0u}, {text_08C99CE4, 0x088261CCu}, {text_08C99CF8, 0x0882629Cu}, {text_08C99D08, 0x08826328u},
        {text_08C99D24, 0x088263B4u}, {text_08C99D38, 0x08826440u}, {text_08C99D4C, 0x0882650Cu}, {text_08C99D64, 0x08826628u},
        {text_08C99D7C, 0x08826700u}, {text_08C99D94, 0x088249F8u}, {text_08C99DAC, 0x088267D0u}, {text_08C99DBC, 0x08824924u},
        {text_08C99DCC, 0x0882689Cu}, {text_08C99DDC, 0x08826968u}, {text_08C99DF4, 0x08826A4Cu}, {text_08C99E0C, 0x08826B80u},
        {text_08C99E28, 0x08826C50u}, {text_08C99E48, 0x08826D9Cu}, {text_08C99E64, 0x08826E68u}, {text_08C99E80, 0x08826FB8u},
        {text_08C99E9C, 0x088270E8u}, {text_08C99EB8, 0x08827200u}, {text_08C99ED4, 0x0882736Cu}, {text_08C99EF0, 0x088274C0u},
        {text_08C99F08, 0x0882758Cu}, {text_08C99F24, 0x08827658u}, {text_08C99F38, 0x08827758u}, {text_08C99F4C, 0x08827890u},
        {text_08C99F60, 0x088279A4u}, {text_08C99F7C, 0x08827AB4u}, {text_08C99F94, 0x08827B98u}, {text_08C99FAC, 0x08827D0Cu},
        {text_08C99FC4, 0x08827E7Cu}, {text_08C99FE0, 0x08827F50u}, {text_08C99FFC, 0x08828024u}, {text_08C9A018, 0x088280F8u},
        {text_08C9A038, 0x088281CCu}, {text_08C9A058, 0x088282A0u},
    };
    static constexpr u32 properties[][2] = {
        {text_08C9A074, 0x08828374u}, {text_08C9A080, 0x08828494u}, {text_08C9A090, 0x088285ACu}, {text_08C9A0A0, 0x088286B8u},
        {text_08C9A0B4, 0x088287C4u}, {text_08C9A0CC, 0x088288DCu}, {text_08C9A0E0, 0x0882897Cu}, {text_08C9A0F8, 0x08828A1Cu},
        {text_08C9A108, 0x08828ABCu}, {text_08C9A114, 0x08828BA4u}, {text_08C9A124, 0x08828C8Cu},
    };
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = self->method_table->registration_method;
    String_from_text(game, name, text_08C99B4C, frame.at(1u));
    call_pointer(game, set_name, {self, name});
    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08825808u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08824710u);
    for (const auto &method : methods) register_native_method(game, self, method[0], method[1]);
    u32 last = 0u;
    for (const auto &property : properties) last = register_attribute(game, self, property[0], property[1], property[1]);
    return last;
}

GT_FUNCTION(0x08825808u, mRaceOperator_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRaceOperator_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// MRaceOperator_buildRace(this): a holder made by mRaceOperator_holder_from (gt_core_null_object_check(message) when null); RaceOperator_build_race(the object's +0x14) goes to
// adhoc_new_bool_object(&local, .) whose local is assigned to this and released.
GT_FUNCTION(0x08825848u, MRaceOperator_buildRace, Void, (Game &game, u32 self, u32 receiver)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mRaceOperator_holder_from(game, &local_4, receiver);
    const Ptr<Object_08825848_object> object = local_4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BD3C> inner = object->inner;
    (void)gt_core_holder_destroy(game, &local_4);
    const u32 value = RaceOperator_build_race(game, inner);
    (void)adhoc_new_bool_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// MRaceOperator_allocateResource(out = a0): the resolver is lay_out_selected_screen.
GT_FUNCTION(0x08825B74u, MRaceOperator_allocateResource, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    mRaceOperator_holder_from(game, &holder, source);
    Ptr<Object_08825B74_object> object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BFE0> field = object->f14;
    gt_core_holder_destroy(game, &holder);
    const u32 answer = lay_out_selected_screen(game, field);
    adhoc_new_bool_object(game, address_of(local_0), answer);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// MRaceOperator_getAccountFixedCarParameterList(out): mRaceOperator_holder_from(sp + 4); u = sp[4] (null: gt_core_null_object_check(D_08C99B4C) first), s4 = u[0x14]; gt_core_holder_destroy(sp + 4); n = func_0885C2B4(s4); ArrayObject_make(sp + 8, n); then for i from 0 while i < n and i < 4 (n <= 0 skips the loop): item = RaceOperator_get_account_fixed_car_parameter(s4, i), ArrayObject_make(sp + 0xC, 2),
// the destination d = sp[8][0x14] + 4 * i gets make_car_parameter_holder(sp, item, 0), the holder sp copied to d with gt_core_holder_reset(d, sp[0]) unless d is sp, and gt_core_holder_destroy on sp and sp + 0xC. After the loop the holder sp + 8 is copied to `out` with gt_core_holder_reset(out, sp[8]) unless it is `out`, and gt_core_holder_destroy(sp + 8) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null check of u (0x08826C90; D_08C99B4C), n <= 0 (0x08826CCC blez), the destination equal to sp (0x08826D2C beq), the loop ending by `i == n` (0x08826CE4 beq) rather than by `i == 4` (0x08826D4C) and `out` equal to sp + 8 (0x08826D54) never occurred.
GT_FUNCTION(0x08826C50u, MRaceOperator_getAccountFixedCarParameterList, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, p0, 0u);
    GT_LOCAL(u32, p4, 4u);
    GT_LOCAL(u32, p8, 8u);
    GT_LOCAL(u32, pC, 0xCu);
    mRaceOperator_holder_from(game, &p4, source);
    const Ptr<Object_08826C50_unit> unit = p4;
    if (unit == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885C2B4> list = unit->list;
    gt_core_holder_destroy(game, &p4);
    const u32 count = func_0885C2B4(game, list);
    ArrayObject_make(game, &p8, count);
    if (signed_of(count) > 0) {
        u32 index = 0u;
        for (;;) {
            const Ptr<Object_08857B24_1> item = RaceOperator_get_account_fixed_car_parameter(game, list, index);
            ArrayObject_make(game, &pC, 2u);
            const Ptr<Object_08826C50_array> array = p8;
            const u32 destination = array->destination + (index << 2);
            make_car_parameter_holder(game, address_of(p0), item, 0u);
            ++index;
            if (destination != address_of(p0)) (void)gt_core_holder_reset(game, destination, p0);
            gt_core_holder_destroy(game, &p0);
            gt_core_holder_destroy(game, &pC);
            if (index == 4u) break;
            if (count == index) break;
        }
    }
      // the delay slot of the beq
    if (out != address_of(p8)) (void)gt_core_holder_reset(game, out, p8);
    return gt_core_holder_destroy(game, &p8);
}

// 0x08827200 (a0 = the object, argument_count = the argument count, a3 = the two stream slots): when argument_count >= 3, calls
// 0x088248E4 on a cell and the record it leaves, reads the stream at *a3 through its virtual +0x3C, and takes
// 0x0885BBF0 of that and the record's +0x14. If that is >= 0, the second stream feeds 0x0884D660 / 0x0884D3D8 and
// 0x0885C1D0; then 0x08A97A6C with the sign flag and the releases.
GT_FUNCTION(0x08827200u, MRaceOperator_setTargetDriverParameter, Void, (Game &game, u32 object, u32 source, u32 argument_count, Ptr<Object_08827200_3> table)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, cell0, 0u);
    GT_LOCAL(u32, cell4, 4u);
    GT_LOCAL(u32, cell8, 8u);
    if (static_cast<s32>(argument_count) >= 3) {
        mRaceOperator_holder_from(game, &cell8, source);
        const Ptr<Object_08827200_record> record = cell8;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 len = record->length;
        gt_core_holder_destroy(game, &cell8);
        const Ptr<Object_08827200_stream> stream = table->stream;
        if (stream == 0u) gt_core_null_object_check(game);
        const u32 method = stream->method_table->f3C;
        const u32 first = call_pointer(game, method, {stream}).v0;
        const u32 r = RaceOperator_get_target_slot(game, len, first);
        if (static_cast<s32>(r) >= 0) {
            const Ptr<Object_08827200_stream2> stream2 = table->stream2;
            if (stream2 == 0u) gt_core_null_object_check(game);
            const u32 method2 = stream2->method_table->f3C;
            const u32 mid = call_pointer(game, method2, {stream2}).v0;
            mCarDriverParameter_holder_from(game, &cell4, table + 8u);
            const u32 text_cell = cell4;
            if (text_cell == 0u) gt_core_null_object_check(game);
            const Ptr<Object_0885C1D0_3> text = func_0884D3D8(game, text_cell);
            gt_core_holder_destroy(game, &cell4);
            set_driver_parameter(game, len, r, mid, text);
        }
        const u32 flag = (~r) >> 31;
        adhoc_new_bool_object(game, address_of(cell0), flag);
        const u32 released = cell0;
        if (object != address_of(cell0)) gt_core_holder_reset(game, object, released);
        gt_core_holder_destroy(game, &cell0);
    }
}

// With a positive count (a2): 0x088248E4 fills a temporary at sp+4 and the record it points to gives the handle (+0x14).
// The object in the slot at a3 gives the first value (its vtable's +0x3C method, called with the object), then 0x0885C2C0
// and 0x0885C164 work on handle and value, 0x08A97A6C runs on the temporary, and 0x08A5BAD8 / 0x08A5B9EC finish it.
GT_FUNCTION(0x08827AB4u, MRaceOperator_restoreSlotCarParameter, Void, (Game &game, u32 object, u32 source, u32 count, Ptr<Object_08827AB4_3> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, temp, 4u);
        mRaceOperator_holder_from(game, &temp, source);
        const Ptr<Object_08827AB4_record> record = temp;
        if (record == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885C2C0> handle = record->handle;
        gt_core_holder_destroy(game, &temp);
        const Ptr<Object_08827AB4_target> target = slot->target;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 method = target->method_table->f3C;
        const u32 first = call_pointer(game, method, {target}).v0;
        const u32 found = func_0885C2C0(game, handle, first);
        if (found != 0xFFFFFFFFu) restore_car_parameter(game, pointer_cast<Object_0885C164>(handle), found);
        adhoc_new_bool_object(game, address_of(local_0), (found + 1u) != 0u ? 1u : 0u);
        const u32 kept = local_0;
        if (object != address_of(local_0)) gt_core_holder_reset(game, object, kept);
        gt_core_holder_destroy(game, &local_0);
    }
}

// 0x08827D0C (a0 = the object, argument_count = the argument count, a3 = the two stream slots): when argument_count >= 2, calls 0x088248E4 on a
// cell and the record it leaves, takes 0x0885C2C0 of the stream's virtual +0x3C and the record's +0x14. If the result is
// not -1, a second stream's virtual feeds 0x0885C228; a non-zero answer releases cell +8 with 0x0884F674, otherwise cell
// +4 goes to 0x08A76AA0. Otherwise cell 0 goes to 0x08A76AA0. Then the chosen cell's word goes to 0x08A5BAD8 (with the
// object) when the cell is not the object, and the cell is released with 0x08A5B9EC.
GT_FUNCTION(0x08827D0Cu, MRaceOperator_getSlotDriverParameter, Void, (Game &game, u32 object, u32 source, u32 argument_count, Ptr<Object_08827D0C_3> table)) {
    GT_FRAME(0x30u);
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    GT_LOCAL(u32, cell12, 0xCu);
    if (static_cast<s32>(argument_count) >= 2) {
        mRaceOperator_holder_from(game, &cell12, source);
        const Ptr<Object_08827D0C_record> record = cell12;
        if (record == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885C2C0> owner = record->owner;
        gt_core_holder_destroy(game, &cell12);
        const Ptr<Object_08827D0C_stream> stream = table->stream;
        if (stream == 0u) gt_core_null_object_check(game);
        const u32 method = stream->method_table->f3C;
        const u32 n = call_pointer(game, method, {stream}).v0;
        const u32 found = func_0885C2C0(game, owner, n);
        Ptr<u32> cell = cell0;
        if (found != 0xFFFFFFFFu) {
            const Ptr<Object_08827D0C_stream2> stream2 = table->stream2;
            if (stream2 == 0u) gt_core_null_object_check(game);
            const u32 method2 = stream2->method_table->f3C;
            const u32 m = call_pointer(game, method2, {stream2}).v0;
            const Ptr<Object_0884F2C4_1> hit = RaceOperator_get_account_driver_parameter(game, owner, found, m);
            if (hit != 0u) {
                mCarDriverParameter_new_object_for(game, cell8, hit);
                cell = cell8;
            } else {
                Holder_make_empty(game, cell4);
                cell = cell4;
            }
        } else {
            Holder_make_empty(game, cell0);
        }
        const Ptr<Object_0881B068> released = *cell;
        if (object != cell) gt_core_holder_reset(game, object, released);
        gt_core_holder_destroy(game, cell);
    }
}

} // namespace gt::game
