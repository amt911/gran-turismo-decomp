// Functions from 08854000 on, in address order.
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08854000 (self = a0, table = a1): walks the 0xC-byte entries from a1 until the type word 2; a type 0 or 1 entry builds a
// string from its +4 word, wraps it in a 0x38-byte object (vtable 0x08CB79B8 for type 0, 0x08CB7CA8 for type 1) and hands it,
// the entry's +8 word and the owner to 0x08A535A4. v0 = 2.
GT_FUNCTION(0x08854000u, define_static_members, Void, (Game &game, Ptr<Object_08854000> self, Ptr<Object_08854000_1> table)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A69B3C, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(Object_08A69B3C, local_1C, 0x1Cu);
    u32 type = table->type;
    if (type == 2u) {
        return;
    }
    Ptr<Object_08854000_1> entry = table;
    for (;;) {
        const u32 field4 = entry->f4;
        const u32 field8 = entry->f8;
        if (type == 1u) {
            const Ptr<Object_0881B068> owner = self->owner;
            if (owner == 0u) gt_core_null_object_check(game);
            Symbol_from_text(game, &local_1C, field4);
            const Ptr<stLong> object = allocate_memory(game, 0x38u, 4u);
            Symbol_from_text(game, &local_8, text_08C9D7EC);
            stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_8));
            Symbol_release(game, &local_8.symbol);
            object->method_table = methods_of_stLong;
            local_C = object;
            Holder_copy_6(game, address_of(local_18), address_of(local_C));
            define_member(game, owner, &local_1C.symbol, &local_18, 0xFFFFFFFFu, field8);
            gt_core_holder_destroy(game, &local_18);
            Symbol_release(game, &local_1C.symbol);
        } else if (type == 0u) {
            const Ptr<Object_0881B068> owner = self->owner;
            if (owner == 0u) gt_core_null_object_check(game);
            Symbol_from_text(game, &local_14, field4);
            const Ptr<stInt> object = allocate_memory(game, 0x38u, 4u);
            Symbol_from_text(game, &local_0, text_08C9D7F4);
            stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
            Symbol_release(game, &local_0.symbol);
            object->method_table = methods_of_stInt;
            local_4 = object;
            Holder_copy_6(game, address_of(local_10), address_of(local_4));
            define_member(game, owner, &local_14.symbol, &local_10, 0xFFFFFFFFu, field8);
            gt_core_holder_destroy(game, &local_10);
            Symbol_release(game, &local_14.symbol);
        }
        // The next type is read after this entry's calls.
        ++entry;
        type = entry->type;
        if (type == 2u) break;
    }
}

// Defines seven script classes for the holder: each builds a symbol, allocates and initializes a sized object in the frame,
// attaches its method table, registers it with the holder (reporting 0x08C9E0C8 when the holder is empty) and stores it in its global.
GT_FUNCTION(0x088541F0u, define_seven_structures, Void, (Game &game, Ptr<Object_088541F0> holder)) {
    struct Class {
        u32 symbol_slot;
        u32 symbol;
        u32 size;
        u32 object_slot;
        u32 methods;
        u32 global;
    };
    static constexpr Class kClasses[] = {
        {0x30u, text_08C9E0B0, 0x38u, 0x34u, data_generic_car_setting_entries, table_generic_car_setting_descriptor},
        {0x28u, text_08C9E0D0, 0x1B0u, 0x2Cu, data_suspension_setting_entries, &g_setting_info_suspension_class},
        {0x20u, text_08C9E0E8, 0x60u, 0x24u, data_racing_modify_setting_entries, &g_setting_info_racing_modify_class},
        {0x18u, text_08C9E100, 0x10u, 0x1Cu, data_steer_setting_entries, &g_setting_info_steer_class},
        {0x10u, text_08C9E114, 0x38u, 0x14u, data_drivetrain_setting_entries, table_drivetrain_setting_descriptor},
        {0x8u, text_08C9E12C, 0x70u, 0xCu, data_gear_setting_entries, table_gear_setting_descriptor},
        {0x0u, text_08C9E13C, 0x18u, 0x4u, data_wing_setting_entries, table_wing_setting_descriptor},
    };
    GT_FRAME(0x60u);
    GT_LOCAL(u32, handle, 0x38u);
    for (const Class &entry : kClasses) {
        Symbol_from_text(game, frame.at(entry.symbol_slot), entry.symbol);
        const Ptr<stStructure> object = allocate_memory(game, 0x5Cu, 4u);
        stStructure_construct(game, object, frame.at(entry.symbol_slot), entry.size);
        put(game, frame.at(entry.object_slot), object);
        (void)Holder_copy_6(game, address_of(handle), frame.at(entry.object_slot));
        Symbol_release(game, frame.at(entry.symbol_slot));
        define_static_members(game, pointer_cast<Object_08854000>(&handle), entry.methods);
        const Ptr<Object_08808D54> owner = holder->owner;
        if (owner == 0u) gt_core_null_object_check(game);
        define_holder_by_name(game, owner, pointer_cast<Object_08A7CE50_1>(&handle));
        put(game, entry.global, handle);
        gt_core_holder_destroy(game, &handle);
    }
}

GT_FUNCTION(0x08854634u, mCarParameter_the_class, Word, (Game &game)) {
    return g_mcarparameter_class;
}

GT_FUNCTION(0x08854640u, mCarParameter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcarparameter_class = result;
    return result;
}

GT_FUNCTION(0x08854664u, mCarParameter_forget_class, Word, (Game &game)) {
    g_mcarparameter_class = 0u;
    return ((data_car_parameter_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08854670u, mCarParameter_holder_class, Word, (Game &game)) {
    return mCarParameter_the_class(game);
}

GT_FUNCTION(0x08854678u, func_08854678, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->interface_objects[1u].begin;
}

GT_FUNCTION(0x08854680u, func_08854680, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x0885468Cu, MCarParameter_dump, Void, (Game &)) {
}

GT_FUNCTION(0x08854694u, mCarParameter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_car_parameter_class_record, text_08C9E154, 0x1Cu, 0x08854640u, 0x088554CCu, 0x08854664u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088546F0u, func_088546F0, Word, (Game &game, Ptr<Object_088546F0> self)) {
    return self->f14;
}

GT_FUNCTION(0x088546F8u, func_088546F8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08854700u, func_08854700, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08854708u, func_08854708, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08854710u, func_08854710, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08854718u, mCarParameter_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08854718_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCarParameter_holder_class(game);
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

GT_FUNCTION(0x088547C4u, mCarParameter_holder_from, Void, (Game &game, Ptr<u32> out, Ptr<Object_0881BF5C_2> source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCarParameter_take_or_empty(game, out, pointer_cast<Object_08854718_1>(source));
}

// 0x08854804 (a0 = object, a1 = handle record): the base-class selection with the 0x08CF6ED8 key, then the assignment.
GT_FUNCTION(0x08854804u, mCarParameter_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCarParameter_take_or_empty(game, self, handle);
}

// 0x088548B0: 0x088547C4(scope), 0x08854678(scope) -> 0x088A719C.
GT_FUNCTION(0x088548B0u, MCarParameter_clear, Word, (Game &game, u32, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mCarParameter_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AFA0_1> value = func_08854678(game, object);
    gt_core_holder_destroy(game, &local_0);
    return CarParameter_clear(game, value);
}

// 0x088549C4 (a0 = destination, source = the first key, a3 = the second key): two lookups, each mCarParameter_holder_from(cell,
// key) + func_08854678(holder) (the holder reported through gt_core_null_object_check(0x08C9E188) when null) +
// gt_core_holder_destroy(cell), then CarParameter_set_changeable_params(first, second) combines them. v0 = that last answer.
GT_FUNCTION(0x088549C4u, MCarParameter_setChangeableParams, Word, (Game &game, u32, Ptr<Object_0881BF5C_2> source, u32, Ptr<Object_0881BF5C_2> second_key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, source);
    Ptr<Object_0881B068> holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AFA0_1> first = func_08854678(game, holder);
    gt_core_holder_destroy(game, &local_4);
    mCarParameter_holder_from(game, &local_0, second_key);
    holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AFA0_1> second = func_08854678(game, holder);
    gt_core_holder_destroy(game, &local_0);
    return CarParameter_set_changeable_params(game, first, second);
}

GT_FUNCTION(0x08854A78u, MCarParameter_beginPartsChange, Word, (Game &game, u32, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mCarParameter_holder_from(game, &sp, source);
    const Ptr<Object_0881B068> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5E54> inner = func_08854678(game, object);
    CarParameter_begin_parts_change(game, inner);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08854B20u, MCarParameter_permanentlyBeginInfo, Word, (Game &game, u32, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mCarParameter_holder_from(game, &sp, source);
    const Ptr<Object_0881B068> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A61A4> inner = func_08854678(game, object);
    CarParameter_permanently_begin_info(game, inner);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08854C74u, mCarParameter_construct, Void, (Game &game, Ptr<Object_0881B068> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->interface_objects[0u].begin = methods_of_mCarParameter;
    }
    self->interface_objects[1u].end = 0u;
    self->interface_objects[1u].begin = 0u;
}

GT_FUNCTION(0x08854CE4u, mCarParameter_new_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0881B068> block = allocate_memory(game, 0x1Cu, 4u);
    mCarParameter_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08854D34u, mCarParameter_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0881B068> object = allocate_memory(game, 0x1Cu, 0x4u);
    mCarParameter_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// mCarParameter_destroy_and_free(this): deleting destructor — vtable 0x08CBD238, the owned pair at +0x14 deleted (as
// release_owned_object), base SlotObject_destroy, 28 bytes.
GT_FUNCTION(0x08854E44u, mCarParameter_destroy_and_free, Void, (Game &game, Ptr<Object_0881B068> self)) {
    self->interface_objects[0u].begin = methods_of_mCarParameter;
    {
        GT_FRAME(0x10u);
        if (const Ptr<Object_08B859C4_1> owner = self->interface_objects[1u].end; owner != 0u) {
            call_pointer(game, *owner->method_table, {owner, self->interface_objects[1u].begin});
            self->interface_objects[1u].end = 0u;
            self->interface_objects[1u].begin = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// With three or more script arguments, gathers them from the objects and passes them on to one call.
GT_FUNCTION(0x088554D8u, MCarParameter_setSuitableTires, Void, (Game &game, u32, Ptr<Object_0881BF5C_2> context, u32 count, Ptr<Object_088554D8_3> arguments)) {
    u64 both_2 = 0u;
    GuestResult both{};
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) < 3) return;
    u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 type = hString_the_class(game);
    const u32 is_kind = gt_game_isInstanceOf(game, object, type);
    object = arguments->f0;
    u32 low;
    u32 high;
    if (is_kind == 0u) {
        if (object == 0u) gt_core_null_object_check(game);
        // A silent method leaves the table in v1.
        low = (both = call_virtual(game, object, 0x50u, {object})).v0;
        high = both.v1;
    } else {
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088554D8_table> table = Ptr<Object_088554D8_object>(object)->f0;
        call_pointer(game, table->method, {frame.at(0x8u), object});
        low = static_cast<u32>(both_2 = get_specdb_slot_34_value(game, word(game, frame.at(0x8u))));
        high = static_cast<u32>(both_2 >> 32);
        const u32 data = word(game, frame.at(0x8u));
        const u32 header = data - 0xCu;
        if (header != &g_empty_string_sentinel) {
            const u32 references = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(references) <= 0) String_free_block(game, header);
        }
    }
    GT_LOCAL(u32, holder, 4u);
    mCarParameter_holder_from(game, &holder, context);
    Ptr<Object_0881B068> found = holder;
    if (found == 0u) gt_core_null_object_check(game);
    const u32 target = func_08854678(game, found);
    gt_core_holder_destroy(game, &holder);
    object = arguments->f4;
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_088554D8_object_v2>(object)->f0;
    const u32 second = call_pointer(game, Ptr<Object_088554D8_table_v2>(table)->f3C, {object}).v0;
    object = arguments->f8;
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_088554D8_object_v3>(object)->f0;
    // a1 of the last call is whatever this method left there.
    const GuestResult third = call_pointer(game, Ptr<Object_088554D8_table_v3>(table)->f3C, {object});
    apply_suitable_tires(game, target, third.a1, low, high, second, third.v0);
}

GT_FUNCTION(0x08855698u, mCarParameter_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mCarParameter_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0885576Cu, MCarParameter_getSize, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_088A6C78(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// MCarParameter_color(holder *out, _, n, holder): with n <= 0, out = the value adhoc_new_integer_object makes of the list's
// current item (CarParameter::color); else the list selects the held object's index (virtual +0x3C) when in
// range (CarParameter::set_color). The list is func_08854678 of the object mCarParameter_holder_from gives.
GT_FUNCTION(0x088563A0u, MCarParameter_color, Void, (Game &game, u32 out, Ptr<Object_0881BF5C_2> source, u32 n, Ptr<Object_088563A0_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mCarParameter_holder_from(game, &local_4, source);
    const Ptr<Object_0881B068> owner = local_4;
    if (owner == 0u) (void)gt_core_null_object_check(game);
    const u32 list = func_08854678(game, owner);
    (void)gt_core_holder_destroy(game, &local_4);
    if (static_cast<s32>(n) <= 0) {
        (void)adhoc_new_integer_object(game, address_of(local_0), CarParameter_color(game, list));
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
        return;
    }
    const Ptr<Object_088563A0_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const auto index = static_cast<s32>(call_pointer(game, object->method_table->f3C, {object}).v0);
    const auto size = static_cast<s32>(CarParameter_color_max(game, list));
    if (index >= 0 && index < size) (void)CarParameter_set_color(game, list, static_cast<u32>(index));
}

// Script accessor of a car parameter's quality flag. With mode > 0, sets the flag of the car held by `source`
// from the integer object in `value`; otherwise stores the flag into `output` as a new integer object.
GT_FUNCTION(0x088565D8u, MCarParameter_quality_flag, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source, u32 mode, Ptr<Object_088565D8_3> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(mode) > 0) {
        GT_LOCAL(u32, temporary, 8u);
        mCarParameter_holder_from(game, &temporary, source);
        const Ptr<Object_0881B068> object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 handle = func_08854678(game, object);
        gt_core_holder_destroy(game, &temporary);
        const u32 target = value->target;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 flag = call_virtual(game, target, 0x3Cu, {target}).v0;
        return CarParameter_set_quality_flag(game, handle, flag);
    }
    GT_LOCAL(u32, temporary, 4u);
    mCarParameter_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A746C> handle = func_08854678(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 flag = CarParameter_quality_flag(game, handle);
    adhoc_new_integer_object(game, address_of(local_0), flag);
    const u32 built = local_0;
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, built);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08856AD8u, MCarParameter_getTorqueString, Void, (Game &game, u32 result_slot, Ptr<Object_0881BF5C_2> holder, s32 argc, Ptr<Object_08856AD8_3> argv)) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    constexpr u32 kUnits = &g_unit_system;
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u8, local_18, 0x18u);
    mCarParameter_holder_from(game, &local_C, holder);  // the cast of self
    const Ptr<Object_0881B068> self = local_C;
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5A6C> source = func_08854678(game, self);
    CarParameter_torque(game, source, &local_10, &local_14);
    gt_core_holder_destroy(game, &local_C);
    bool long_form = false;
    if (argc > 0) {
        const Ptr<Object_08856AD8_object> object = argv->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08856AD8_table> table = object->method_table;
        const u32 method = table->method;
        long_form = call_pointer(game, method, {object}).v0 != 0u;
    }
    const float value = local_10;
    const float scaled = UnitSystem_get_torque_for_display(game, kUnits, value);
    const u32 unit = UnitSystem_get_unit_of_torque(game, kUnits);
    const u32 whole = static_cast<u32>(truncated_word(scaled));  // trunc.w.s
    if (!long_form) {
        gt_libc_snprintf(game, address_of(local_18), 0x80u, text_08C9E518, whole, unit);
    } else {
        const u32 halfword = local_14;  // lw s1, 0x14(sp) before the call
        const u32 second = UnitSystem_get_unit_of_rpm(game, kUnits);
        gt_libc_snprintf(game, address_of(local_18), 0x80u, text_08C9E520, whole, unit, halfword, second);
    }
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), &local_18, frame.at(1));
    StringObject_make(game, &local_8, &local_4);
    if (result_slot != address_of(local_8)) gt_core_holder_reset(game, result_slot, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    if (text - 0xCu != kEmptyString) {
        const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, text - 0xCu);
    }
}

// MCarParameter_quicktune_tcs(holder *out, a, n, holder): the list mCarParameter_holder_from gives; with n == 0 out = adhoc_new_integer_object of
// its size (CarParameter::quicktune_tcs), else it is resized to the held object's value (virtual +0x3C, CarParameter::set_quicktune_tcs).
GT_FUNCTION(0x088571F8u, MCarParameter_quicktune_tcs, Void, (Game &game, u32 out, Ptr<Object_0881BF5C_2> source, u32 argument_count, Ptr<Object_088571F8_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (argument_count == 0u) {
        (void)mCarParameter_holder_from(game, &local_4, source);
        const Ptr<Object_0881B068> object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 size = CarParameter_quicktune_tcs(game, func_08854678(game, object));
        (void)adhoc_new_integer_object(game, address_of(local_8), size);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
        return;
    }
    (void)mCarParameter_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 list = func_08854678(game, object);
    const Ptr<Object_088571F8_held> held = holder->held_object;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)CarParameter_set_quicktune_tcs(game, list, call_pointer(game, held->method_table->f3C, {held}).v0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08857618u, MCarParameter_getWeightScratch, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), 1u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x0885765Cu, MCarParameter_getPPScratch, Word, (Game &game, u32 destination, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mCarParameter_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> handle = temporary;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A7618> number = func_08854678(game, handle);
    gt_core_holder_destroy(game, &temporary);
    const u32 raw = CarParameter_pp_scratch(game, number);
    ;                  // mtc1 $v0, $f1
    const float scratch_value = static_cast<float>(static_cast<s32>(raw));  // cvt.s.w $f0, $f1
    const float scale = std::bit_cast<float>(0x38D1B717u);
    // lui/ori $at; mtc1 $at, $f12
    const float scaled = scratch_value * scale;           // mul.s $f12, $f0, $f12
    adhoc_new_float_object(game, address_of(local_0), scaled);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08857798 (a0 = the output object): 0x08854678(0x088547C4(sp + 8)) answers the object, whose two-element array
// (0x08A98C1C(sp + 0xC, 2), elements at word(sp + 0xC) + 0x14) takes 0x088A60A8(object) then 0x088A60C8(object) as
// strings (0x08A85B1C, 0x08A5BAD8). The array is assigned to a0 and both temporaries are released.
GT_FUNCTION(0x08857798u, MCarParameter_getSoundID, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    mCarParameter_holder_from(game, &local_8, source);
    const Ptr<Object_0881B068> object = local_8;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = func_08854678(game, object);
    gt_core_holder_destroy(game, &local_8);
    ArrayObject_make(game, &local_C, 2u);
    const u32 first_entry = word(game, local_C + 0x14u);  // s0
    const u32 first_text = get_engine_sound_id_2(game, member);
    adhoc_new_integer_object(game, address_of(local_4), first_text);
    if (first_entry != address_of(local_4)) gt_core_holder_reset(game, first_entry, local_4);
    gt_core_holder_destroy(game, &local_4);
    const u32 second_entry = word(game, local_C + 0x14u) + 4u;  // s0
    const u32 second_text = get_sound_id(game, member);
    adhoc_new_integer_object(game, address_of(local_0), second_text);
    if (second_entry != address_of(local_0)) gt_core_holder_reset(game, second_entry, local_0);
    gt_core_holder_destroy(game, &local_0);
    if (output != address_of(local_C)) gt_core_holder_reset(game, output, local_C);
    return gt_core_holder_destroy(game, &local_C);
}

// 0x088579E8: the float variant of that chain (0x088A5AE4 returns $f0, 0x08A87EEC takes it in $f12).
GT_FUNCTION(0x088579E8u, MCarParameter_getGTPerformanceIndex, Word, (Game &game, u32 destination, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, slot, 4u);
    mCarParameter_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = func_08854678(game, object);
    const float value = CarParameter_pp(game, found);
    adhoc_new_float_object(game, address_of(slot), value);
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// construct_car_parameter_from_flag(this = a0, flag = flag_word as a byte): the same construction with vtable 0x08CBD238, an 8-byte block
// built by 0x088A79AC(block, flag), and the static 0x08D751E8 (vtable 0x08CBF2D8) behind the guard 0x08D751E0.
GT_FUNCTION(0x08857D64u, construct_car_parameter_from_flag, Word, (Game &game, Ptr<Object_0881B068> self, u32 flag_word)) {
    constexpr u32 kGuard = &g_08D751E0;
    constexpr u32 kStatic = &g_car_parameter_methods;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->interface_objects[0u].begin = methods_of_mCarParameter;
    const Ptr<Object_0881AFA0_1> block = static_cast<u32>(operator_new(game, 8u));
    create_car_parameter(game, block, flag);
    self->interface_objects[1u].begin = pointer_cast<u32>(block);
    u32 result = ((kStatic + 0x8000u) & 0xFFFF0000u);
    if (s8_at(game, kGuard) == 0) {
        // flag_word is the guard byte the lb loaded (0 here) at the first call, and the lui high half at the second.
        const u32 granted = static_cast<u32>(cxa_guard_acquire(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, methods_08CBF2D8);
            result = static_cast<u32>(cxa_guard_release(game, kGuard));
        }
    }
    self->interface_objects[1u].end = kStatic;
    return result;
}

// 0x08857F54 (a0 = this, a1, record_byte = a byte): a 0x1C-byte record is allocated by 0x08A5BC20(0x1C, 4), built by
// 0x08857E1C(record, a1, byte), stored on the stack and handed to 0x08A76AB4(this, sp).
GT_FUNCTION(0x08857F54u, assign_new_car_parameter_3, Word, (Game &game, Ptr<u32> self, Ptr<Object_08857B24_1> second, u32 record_byte)) {
    GT_FRAME(0x30u);
    const u32 third = record_byte & 0xFFu;
    const Ptr<Object_0881B068> record = allocate_memory(game, 0x1Cu, 4u);
    mCarParameter_construct_3(game, record, second, third);
    put(game, frame.at(0u), record);
    return Holder_copy(game, self, frame.at(0u));
}

} // namespace gt::game
