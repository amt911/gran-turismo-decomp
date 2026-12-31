// Functions from 0884C000 on, in address order.
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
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

// 0x0884C03C (a0 = the object, a1 = an argument for 0x08846EC8; v0 = a0): 0x08846EC8(a1) and 0x08A813F4(sp + 0x1C) run first; the
// latter fills sp + 0x1C with a pointer whose virtual +0xA0 is looked up (0x08A5BB7C(name 0x08C9D044) runs when it is null).
// Twice the same sequence runs: 0x08A69B3C(frame slot, name) formats the name (0x08C9D04C, then 0x08C9D054) into a local; a
// 0x18-byte object is made (0x08A5BC20(0x18, 4), 0x08A76ACC), given the vtable 0x08CB6B88, 0x08A6972C(o + 0x14, slot), and
// registered with 0x08A76AB4(local, sp + slot); 0x08A69D68 frees the local; then the pointer's virtual +0xA0 is called with the
// second object and the local. The second round registers with 0x08A76ABC(o + 0x1C), and each local and object is released
// (0x08A5B9EC). In between, 0x088D5018(0x08846EC8's result) feeds 0x08A85B1C(sp + 0x14, r) for the first virtual call, and
// 0x088D47EC() feeds 0x08A950D0(sp + 0x20, 0, r, 0x10) whose result's +0x14 goes to 0x088D51BC(0x08846EC8's result).
GT_FUNCTION(0x0884C03Cu, mRaceParameter_serialize_to_map, Word, (Game &game, Ptr<mRaceParameter> object, Ptr<Object_08846EC8> argument_value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const Ptr<Object_088D5018> first = func_08846EC8(game, argument_value);
    hMap_new_object(game, &local_1C);
    const Ptr<Object_0884C03C_target> target = local_1C;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 virtual_call = target->method_table->fA0;
    Symbol_from_text(game, &local_8, text_08C9D04C);
    const Ptr<hSymbol> made = allocate_memory(game, 0x18u, 0x4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(made));
    made->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(made->symbol_value), &local_8.symbol);
    local_C = made;
    Holder_copy(game, &local_18, address_of(local_C));
    Symbol_release(game, &local_8.symbol);
    const u32 prepared = func_088D5018(game, first);
    adhoc_new_integer_object(game, address_of(local_14), prepared);
    call_address(game, virtual_call, {target, address_of(local_18), address_of(local_14)});
    gt_core_holder_destroy(game, &local_14);
    gt_core_holder_destroy(game, &local_18);
    const u32 table = func_088D47EC(game);
    make_holder_from_source(game, address_of(local_20), 0u, table, 0x10u);
    pack_to_buffer(game, pointer_cast<Object_088D51BC>(first), word(game, local_20 + 0x14u));
    const Ptr<Object_0884C03C_second_target> second_target = local_1C;
    if (second_target == 0u) gt_core_null_object_check(game);
    const u32 second_virtual = second_target->method_table->fA0;
    Symbol_from_text(game, &local_0, text_08C9D054);
    const Ptr<hSymbol> second_made = allocate_memory(game, 0x18u, 0x4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(second_made));
    second_made->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(second_made->symbol_value), &local_0.symbol);
    local_4 = second_made;
    Holder_copy(game, &local_10, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    call_address(game, second_virtual, {second_target, address_of(local_10), address_of(local_20)});
    gt_core_holder_destroy(game, &local_10);
    Holder_copy_3(game, object, &local_1C);
    gt_core_holder_destroy(game, &local_20);
    gt_core_holder_destroy(game, &local_1C);
    return object;
}

GT_FUNCTION(0x0884C458u, mCarThin_the_class, Word, (Game &game)) {
    return g_mcarthin_class;
}

GT_FUNCTION(0x0884C464u, mCarThin_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcarthin_class = result;
    return result;
}

GT_FUNCTION(0x0884C488u, mCarThin_forget_class, Word, (Game &game)) {
    g_mcarthin_class = 0u;
    return ((data_car_thin_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0884C494u, mCarThin_holder_class, Word, (Game &game)) {
    return mCarThin_the_class(game);
}

// mCarThin_construct with other constants:
GT_FUNCTION(0x0884C49Cu, mCarThin_construct_4, Word, (Game &game, Ptr<Object_0884C49C> self)) {
    GT_FRAME(0x10u);
    constexpr u32 kVtable = methods_of_mCarThin;
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = kVtable;
    self->f18 = 0xFFFFFFFFu;
    self->f1C = 0xFFFFFFFFu;
    self->f22 = 0u;
    self->f20 = 0u;
    return kVtable;
}

GT_FUNCTION(0x0884C4E4u, mCarThin_construct, Void, (Game &game, Ptr<Object_0884C4E4> self)) {
    GT_FRAME(0x10u);
    constexpr u32 kVtable = methods_of_mCarThin;
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = kVtable;
    self->f18 = 0xFFFFFFFFu;
    self->f1C = 0xFFFFFFFFu;
    self->f22 = 0u;
    self->f20 = 0u;
}

GT_FUNCTION(0x0884C6D4u, mCarThin_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_car_thin_class_record, text_08C9D05C, 0x28u, 0x0884C464u, 0x0884CF6Cu, 0x0884C488u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0884C730u, func_0884C730, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0884C738u, func_0884C738, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0884C740u, func_0884C740, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0884C748u, func_0884C748, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0884C750u, mCarThin_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0884C750_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mCarThin_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0884C7BCu, mCarThin_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0884C7BC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCarThin_holder_class(game);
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

GT_FUNCTION(0x0884C868u, mCarThin_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCarThin_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0884C8A8u, mCarThin_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCarThin_take_or_empty(game, self, argument_value);
}

// 0x0884C8E8 (a0 = output, count = selector, a3 = pointer to the source object): a signed half at +0x22 of the looked-up
// object; selector > 0 stores the source's virtual slot 0x3C there, else reads it into the output.
GT_FUNCTION(0x0884C8E8u, mCarThin_stack_num, Void, (Game &game, u32 out, u32 lookup_source, u32 count, Ptr<Object_0884C8E8_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[3], sp, 0u);
    if (static_cast<s32>(count) > 0) {
        mCarThin_holder_from(game, &sp[2], lookup_source);
        const Ptr<Object_0884C8E8_object> object = sp[2];
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0884C8E8_node> node = source->node;
        if (node == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, node->method_table->f3C, {node}).v0;
        object->f22 = static_cast<u16>(value);
        gt_core_holder_destroy(game, &sp[2]);
    } else {
        mCarThin_holder_from(game, &sp[0], lookup_source);
        const Ptr<Object_0884C8E8_object_v2> object = sp[0];
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = static_cast<u32>(object->f22);
        adhoc_new_integer_object(game, address_of(sp[1]), value);
        // The branch's delay slot loads lookup_source on both paths, so it reaches the release when the copy is skipped.
        const u32 text = sp[1];
        if (out != address_of(sp[1])) {
            gt_core_holder_reset(game, out, text);
            gt_core_holder_destroy(game, &sp[1]);
        } else {
            gt_core_holder_destroy(game, &sp[1]);
        }
        gt_core_holder_destroy(game, &sp[0]);
    }
}

// mCarThin_color(out, _, n, holder): for positive n the object mCarThin_holder_from gives takes the held object's
// virtual +0x3C as its halfword +0x20; otherwise out = an int value of that halfword.
GT_FUNCTION(0x0884C9D0u, mCarThin_color, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_0884C9D0_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        (void)mCarThin_holder_from(game, &local_8, source);
        const Ptr<Object_0884C9D0_target> target = local_8;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_0884C9D0_object> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        target->f20 = static_cast<u16>(call_pointer(game, object->method_table->f3C, {object}).v0);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    (void)mCarThin_holder_from(game, &local_0, source);
    const Ptr<Object_0884C9D0_target_v2> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_integer_object(game, address_of(local_4), static_cast<u32>(target->f20));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x0884CAB8u, mCarThin_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0884C4E4> block = allocate_memory(game, 0x28u, 4u);
    mCarThin_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x0884CB08u, mCarThin_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0884C4E4> object = allocate_memory(game, 0x28u, 0x4u);
    mCarThin_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x0884CB58u, mCarThin_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mCarThin_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Goes on in 0884CF78 when the count is positive.
GT_FUNCTION(0x0884D1C8u, func_0884D1C8, Void, (Game &game, u32 destination, u32 key, u32 count, Ptr<Object_0884CF78_3> values)) {
    if (static_cast<s32>(count) > 0) MCarThin_getCarCode(game, destination, key, count, values);
}

// 0x0884D1E0 (a0 = result string, a1, a2 = mode, a3 = pointer to an object): with a2 > 0 the object (null reports 0x08A5BB7C) answers
// virtual slot 0xC into a frame string, which 0x08930170 turns into a 64-bit number stored at +0x18 / +0x1C of the record 0x0884C868(a1)
// returns; otherwise the record's 64-bit number (+0x18 / +0x1C) is formatted by 0x0892FFE0 into a 0x80-byte frame buffer, copied
// to a string (0x08B85EB8, 0x08A6D2D4) and put into a0 (0x08A5BAD8). The frame strings are released (0x08B60804 / 0x08B8542C)
// unless they are the shared empty string 0x08D74FD0. v0 = the last call's result, 0x08D74FD0 when the last release was skipped.
GT_FUNCTION(0x0884D1E0u, MCarThin_getCarLabel, Void, (Game &game, u32 result, u32 argument_value, s32 mode, Ptr<Object_0884D1E0_3> holder)) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    if (mode > 0) {
        u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x14u), object});
        const u64 number = find_value_with_fallback(game, word(game, frame.at(0x14u)));
        mCarThin_holder_from(game, &local_10, argument_value);
        const Ptr<Object_0884D1E0_record> record = local_10;
        if (record == 0u) gt_core_null_object_check(game);
        record->f18 = static_cast<u32>(number);
        record->f1C = static_cast<u32>(number >> 32);
        gt_core_holder_destroy(game, &local_10);
        const u32 text = word(game, frame.at(0x14u));
        if (text - 0xCu != kEmptyString) {
            const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) String_free_block(game, text - 0xCu);
        }
        return;
    }
    mCarThin_holder_from(game, &local_C, argument_value);
    const Ptr<Object_0884D1E0_record_v2> record = local_C;
    if (record == 0u) gt_core_null_object_check(game);
    copy_string_by_ids(game, record->f18, record->f1C, frame.at(0x14u), 0x80u);
    gt_core_holder_destroy(game, &local_C);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), frame.at(0x14u), frame.at(2u));
    StringObject_make(game, &local_8, &local_4);
    // The `beq`'s delay slot loads a1 = word(sp + 8) whatever the branch does: 0x08A5B9EC reads it when the
    // assignment is skipped, and 0x08A5BAD8 takes it as its second argument_value.
    const u32 loaded = local_8;
    if (result != address_of(local_8)) gt_core_holder_reset(game, result, loaded);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    if (text - 0xCu != kEmptyString) {
        const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, text - 0xCu);
    }
}

GT_FUNCTION(0x0884D394u, mCarDriverParameter_the_class, Word, (Game &game)) {
    return g_mcardriverparameter_class;
}

GT_FUNCTION(0x0884D3A0u, mCarDriverParameter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcardriverparameter_class = result;
    return result;
}

GT_FUNCTION(0x0884D3C4u, mCarDriverParameter_forget_class, Word, (Game &game)) {
    g_mcardriverparameter_class = 0u;
    return ((data_car_driver_parameter_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0884D3D0u, mCarDriverParameter_holder_class, Word, (Game &game)) {
    return mCarDriverParameter_the_class(game);
}

GT_FUNCTION(0x0884D3D8u, func_0884D3D8, Word, (Game &game, Ptr<Object_0884D3D8> self)) {
    return self->f14;
}

GT_FUNCTION(0x0884D3E0u, func_0884D3E0, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x0884D3ECu, mCarDriverParameter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_car_driver_parameter_class_record, text_08C9D160, 0x1Cu, 0x0884D3A0u, 0x0884ED38u, 0x0884D3C4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0884D448u, func_0884D448, Word, (Game &game, Ptr<Object_0884D448> self)) {
    return self->f14;
}

GT_FUNCTION(0x0884D450u, func_0884D450, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0884D458u, func_0884D458, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0884D460u, func_0884D460, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0884D468u, func_0884D468, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// Builds a string from the looked-up entry and returns it in the result object.
GT_FUNCTION(0x0884D470u, mCarDriverParameter_copy_entry_to_buffer, Word, (Game &game, Ptr<mCarDriverParameter> result, Ptr<Object_0884D448> key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 entry = func_0884D448(game, key);
    const u32 pool = func_088975C8(game);
    make_holder_from_source(game, address_of(local_0), 0u, pool, 0x10u);
    const Ptr<Object_0884D470_table> table = local_0;
    copy_record_out(game, entry, table->f14);
    Holder_copy_3(game, result, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

GT_FUNCTION(0x0884D5B4u, mCarDriverParameter_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0884D5B4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCarDriverParameter_holder_class(game);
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

GT_FUNCTION(0x0884D660u, mCarDriverParameter_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCarDriverParameter_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0884DB04u, set_type_from_script, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_0884DB04_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mCarDriverParameter_holder_from(game, &local_0, source);
    const u32 holder_object = local_0;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = func_0884D3D8(game, holder_object);
    (void)gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_0884DB04_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, object->method_table->f3C, {object}).v0;
    (void)CarDriverParameter_set_type(game, value, result);
}

GT_FUNCTION(0x0884DBA4u, mCarDriverParameter_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCarDriverParameter_take_or_empty(game, self, argument_value);
}

// mCarDriverParameter_destroy_and_free(this): delete_pair_owner with vtable 0x08CBD018.
GT_FUNCTION(0x0884DCA4u, mCarDriverParameter_destroy_and_free, Void, (Game &game, Ptr<mCarDriverParameter> self)) {
    self->method_table = methods_of_mCarDriverParameter;
    {
        GT_FRAME(0x10u);
        if (const Ptr<Object_0884DCA4_owner> owner = pointer_cast<Object_0884DCA4_owner>(self->handle.f4); owner != 0u) {
            call_pointer(game, *owner->method_table, {owner, self->handle.member});
            self->handle.f4 = 0u;
            self->handle.member = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// mCarDriverParameter_construct_3(this = a0, argument = a1): 0x08A76ACC, the vtable 0x08CBD018 at +0x18, a 0x30-byte block
// (0x08B62344) built by 0x08897D9C(block, argument) and stored at +0x14; the function-local static at 0x08D751D8
// (its vtable 0x08CBEDC8 set once behind the guard byte 0x08D751D0 through 0x08B6441C / 0x08B64494) at +0x18.
// v0 is the guard call's answer, or the lui's high half when the guard was already set.
GT_FUNCTION(0x0884F2C4u, mCarDriverParameter_construct_3, Word, (Game &game, Ptr<mCarDriverParameter> self, Ptr<Object_0884F2C4_1> argument_value)) {
    constexpr u32 kGuard = &g_car_driver_parameter_is_ready;
    constexpr u32 kStatic = &g_car_driver_parameter_methods;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCarDriverParameter;
    const Ptr<Object_08866510_4> block = static_cast<u32>(operator_new(game, 0x30u));
    copy_mcar_driver_parameter(game, block, argument_value);
    self->handle.member = block;
    u32 result = ((kStatic + 0x8000u) & 0xFFFF0000u);
    if (s8_at(game, kGuard) == 0) {
        const u32 granted = static_cast<u32>(cxa_guard_acquire(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, methods_08CBEDC8);
            result = static_cast<u32>(cxa_guard_release(game, kGuard));
        }
    }
    self->handle.f4 = kStatic;
    return result;
}

// Constructor: vtable 0x08CBD018u at +0; a member of 0x30u bytes from 0x08B62344, built by 0x08897B8Cu, at +0x14u.
// Its function-local static at 0x08D751D8u (guard byte 0x08D751D0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEDC8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x0884F37Cu, mCarDriverParameter_construct, Void, (Game &game, Ptr<mCarDriverParameter> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mCarDriverParameter;
    const Ptr<Object_08866510_4> member = static_cast<u32>(operator_new(game, 0x30u));
    Class_08CC1FF0_construct(game, member);
    self->handle.member = member;
    const Ptr<Object_0884F37C_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = &g_car_driver_parameter_is_ready;
    const Ptr<u32> object = &g_car_driver_parameter_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBEDC8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x0884F42Cu, mCarDriverParameter_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mCarDriverParameter> object = allocate_memory(game, 0x1Cu, 0x4u);
    mCarDriverParameter_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x0884F47Cu, mCarDriverParameter_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mCarDriverParameter_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0884F4BCu, mCarDriverParameter_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mCarDriverParameter> block = allocate_memory(game, 0x1Cu, 4u);
    mCarDriverParameter_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// mCarDriverParameter_new_object_for(holder *out, x) -> Holder_copy(out, &node): a new 28-byte node built by mCarDriverParameter_construct_2(x).
GT_FUNCTION(0x0884F674u, mCarDriverParameter_new_object_for, Void, (Game &game, Ptr<u32> out, Ptr<Object_0884F2C4_1> x)) {
    GT_FRAME(0x20u);
    const Ptr<mCarDriverParameter> node = allocate_memory(game, 28u, 4u);
    (void)mCarDriverParameter_construct_2(game, node, x);
    put(game, frame.at(0u), node);
    Holder_copy(game, out, frame.at(0u));
}

// register_script_members(object): registers 61 script members on `object`, in this order: plain methods through
// register_native_method(object, name, method) and properties through register_attribute(object, name, getter, setter) with the same
// function for both (the last as a tail jump).
GT_FUNCTION(0x0884F808u, register_script_members, Void, (Game &game, Ptr<Object_08808D54> object)) {
    struct Member {
        u32 name;
        u32 function;
        bool property;
    };
    static constexpr Member kMembers[] = {
        {text_08C9D3CC, 0x0884F760u, false}, {text_08C9D3DC, 0x0884F7B4u, false},
        {text_08C9D3E8, 0x0884FE7Cu, false}, {text_08C9D404, 0x0884FF84u, false},
        {text_08C9D420, 0x08850080u, false}, {text_08C9D43C, 0x0885017Cu, false},
        {text_08C9D450, 0x08850264u, false}, {text_08C9D46C, 0x08850370u, false},
        {text_08C9D480, 0x0885046Cu, false}, {text_08C9D494, 0x08850574u, true},
        {text_08C9D49C, 0x08850684u, false}, {text_08C9D4AC, 0x08850750u, false},
        {text_08C9D4BC, 0x08850854u, false}, {text_08C9D4CC, 0x08850958u, false},
        {text_08C9D4E4, 0x08850B84u, false}, {text_08C9D4F8, 0x08850C74u, false},
        {text_08C9D508, 0x088511E0u, false}, {text_08C9D524, 0x088512FCu, false},
        {text_08C9D53C, 0x08851390u, false}, {text_08C9D548, 0x08851420u, false},
        {text_08C9D55C, 0x08851670u, false}, {text_08C9D56C, 0x08851760u, true},
        {text_08C9D580, 0x08851864u, true}, {text_08C9D594, 0x08851968u, true},
        {text_08C9D5A4, 0x08851A6Cu, true}, {text_08C9D5B4, 0x08851B70u, true},
        {text_08C9D5C4, 0x08851C74u, true}, {text_08C9D5D4, 0x08851D78u, true},
        {text_08C9D5E4, 0x08851E7Cu, true}, {text_08C9D5F4, 0x08851F80u, true},
        {text_08C9D604, 0x08852084u, true}, {text_08C9D614, 0x08852188u, true},
        {text_08C9D624, 0x0885228Cu, true}, {text_08C9D634, 0x08852390u, true},
        {text_08C9D644, 0x08852494u, true}, {text_08C9D654, 0x08852598u, true},
        {text_08C9D660, 0x0885269Cu, true}, {text_08C9D668, 0x088527A0u, true},
        {text_08C9D674, 0x088528A4u, true}, {text_08C9D680, 0x088529A8u, true},
        {text_08C9D68C, 0x08852AACu, true}, {text_08C9D698, 0x08852BB0u, true},
        {text_08C9D6A0, 0x08852CB4u, true}, {text_08C9D6A8, 0x08852DB8u, true},
        {text_08C9D6B0, 0x08852EBCu, true}, {text_08C9D6BC, 0x08852FC0u, true},
        {text_08C9D6C4, 0x088530C4u, true}, {text_08C9D6CC, 0x088531C8u, true},
        {text_08C9D6D4, 0x088532CCu, true}, {text_08C9D6DC, 0x088533D0u, true},
        {text_08C9D6E4, 0x088534D4u, true}, {text_08C9D6EC, 0x088535D8u, true},
        {text_08C9D6F4, 0x088536DCu, true}, {text_08C9D6FC, 0x088537E0u, true},
        {text_08C9D704, 0x088538E4u, true}, {text_08C9D710, 0x088539E8u, true},
        {text_08C9D71C, 0x08853AECu, true}, {text_08C9D72C, 0x08853BF0u, true},
        {text_08C9D738, 0x08853CF4u, true}, {text_08C9D750, 0x08853DF8u, true},
        {text_08C9D768, 0x08853EFCu, true},
    };
    GT_FRAME(0x10u);
    const std::size_t count = std::size(kMembers);
    for (std::size_t index = 0u; index < count; ++index) {
        const Member &member = kMembers[index];
        if (index + 1u == count) {
            frame.close();
            register_attribute(game, object, member.name, member.function, member.function);
            return;
        }
        if (member.property)
            register_attribute(game, object, member.name, member.function, member.function);
        else
            register_native_method(game, object, member.name, member.function);
    }
}

GT_FUNCTION(0x0884FF84u, adhoc_init_04B808_getSettingInfoSuspension, Word, (Game &game, u32 result_slot, Ptr<Object_0881BF5C_2> self_ref)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, cast, 4u);
    mCarParameter_holder_from(game, &cast, self_ref);
    const Ptr<Object_0881B068> owner = cast;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5D0C> middle = func_08854678(game, owner);
    gt_core_holder_destroy(game, &cast);
    const u32 object = func_088A5D0C(game, middle);
    const Ptr<u8> buffer = allocate_with_retry(game, 0x1B0u);
    for (u32 offset = 0u; offset < 0x1B0u; offset += 0x10u) {
        // four words are loaded before any is stored, as the original's loop does
        const u32 w0 = word(game, object + 0x38u + offset);
        const u32 w1 = word(game, object + 0x38u + offset + 4u);
        const u32 w2 = word(game, object + 0x38u + offset + 8u);
        const u32 w3 = word(game, object + 0x38u + offset + 0xCu);
        put(game, buffer + offset, w0);
        put(game, buffer + offset + 4u, w1);
        put(game, buffer + offset + 8u, w2);
        put(game, buffer + offset + 0xCu, w3);
    }
    make_record_object(game, &local_0, g_setting_info_suspension_class, buffer, 0xFFFFFFFFu, 0x0884F734u, 0u);
    const u32 made = local_0;
    if (result_slot != address_of(local_0)) gt_core_holder_reset(game, result_slot, made);
    gt_core_holder_destroy(game, &local_0);
    const u32 counter = g_setting_info_count + 1u;
    g_setting_info_count = counter;
    return counter;
}

} // namespace gt::game
