// Structured rewrites of functions from 0881F5CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F5CC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_006(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator_slot) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
    }
}

} // namespace

} // namespace st_0881F5CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881F5CC;

// Asks up to two of the objects in the fourth argument's list (third argument: how many) for a value through virtual
// +0x30, then runs 0x0881F5CC on the table named by the second argument, with the first argument as result and both values.
GT_FUNCTION(0x0881F9E4u, MCarCollection_listup, Word, (Game &game, u32 result, u32 source, s32 count, Ptr<Object_0881F9E4_3> objects)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 first_value = 0u;
    if (count > 0) {
        const u32 object = objects->f0;
        if (object == 0u) gt_core_null_object_check(game);
        first_value = call_virtual(game, object, 0x30u, {object}).v0;
    }
    u32 second_value = 0u;
    if (count >= 2) {
        const u32 object = objects->f4;
        if (object == 0u) gt_core_null_object_check(game);
        second_value = call_virtual(game, object, 0x30u, {object}).v0;
    }
    mCarCollection_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881F5CC> table = func_0881B068(game, holder);
    gt_core_holder_destroy(game, &local_0);
    return list_filtered_cars(game, table, result, first_value, second_value);
}

// With at least three arguments (second argument) reads the three objects of the list (third argument) through virtuals
// +0x3C, +0x50 (64-bit) and +0x54 (float), and hands the four words to 0x0881FB28 with the first answer as index.
GT_FUNCTION(0x0881FCC0u, set_entry_from_arguments, Void, (Game &game, u32, s32 argument_count, Ptr<Object_0881FCC0_2> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0881FB28_1, local_0, 0u);
    if (argument_count < 3) return;
    u32 object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, object, 0x3Cu, {object, 0u}).v0;
    object = list->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    object = list->f8;
    local_0.f0 = low;
    local_0.f4 = high;
    if (object == 0u) gt_core_null_object_check(game);
    const float third = call_pointer(game, Ptr<Object_0881FCC0_object_v3>(object)->f0->f54, {object}).f0;
    local_0.f8 = bits_of(third);
    local_0.fC = index;
    set_entry_at_index(game, index, &local_0);
}

// Registers a script class's natives: builds the class object for name 0x08C99304, adds every (name, function) pair of
// the table 0x08C87E34 to it, and hands it to the object that the argument (this) points at.
GT_FUNCTION(0x0881FDECu, register_module_class, Void, (Game &game, Ptr<Object_088175B8> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, name, 0u);
    GT_LOCAL(u32, object_slot, 4u);
    GT_LOCAL(u32, holder, 8u);
    Symbol_from_text(game, &name, text_08C99304);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &name.symbol);
    object_slot = object;
    Holder_copy(game, &holder, address_of(object_slot));
    Symbol_release(game, &name.symbol);
    Ptr<Object_0881FDEC_entry> entry = &g_module_class_entry;
    if (entry->f0 != 0u) {
        do {
            const Ptr<Object_08808D54> target = holder;
            if (target == 0u) gt_core_null_object_check(game);
            register_named_method(game, target, entry->f0, entry->method_pointer);
            ++entry;
        } while (entry->f0 != 0u);
    }
    const Ptr<Object_08808D54> owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owner, pointer_cast<Object_08A7CE50_1>(&holder));
    gt_core_holder_destroy(game, &holder);
}

// Script call (result, argument count, arguments: float key, start, count): finds the key's row and assigns to the result
// an array of `count` objects made from consecutive entries of the global table, starting at the row's base plus start.
GT_FUNCTION(0x08820404u, get_row_object_array, Void, (Game &game, u32 result, s32 argument_count, Ptr<Object_08820404_2> arguments)) {
    GT_FRAME(0x40u);
    if (argument_count < 3) return;
    u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float key = call_pointer(game, Ptr<Object_08820404_object>(object)->f0->f54, {object, 0u}).f0;
    const Ptr<Object_08820404_row> row = find_table_index_by_value(game, key);
    if (row == 0u) return;
    object = arguments->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 start = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = arguments->f8;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 wanted = call_virtual(game, object, 0x3Cu, {object}).v0;
    GT_LOCAL(u32, element, 0u);
    GT_LOCAL(u32, array, 4u);
    ArrayObject_make(game, &array, wanted);
    const u32 base = row->base;
    const s32 rows = s32_at(game, &g_entry_array_count);
    s32 first = signed_of(start + base);
    if (first < 0) first = 0;
    if (first >= rows) first = signed_of(static_cast<u32>(rows) - 1u);
    for (s32 i = 0; i < signed_of(wanted); ++i) {
        const u32 total = g_entry_array_count;
        u32 index = static_cast<u32>(i) + static_cast<u32>(first);
        if (signed_of(index) >= signed_of(total)) index = total - 1u;
        const Ptr<Object_08820404_entry> table = g_entry_array;
        const Ptr<Object_08820404_entry> entry = table + index * 16u;
        const u32 slot = word(game, array + 0x14u) + static_cast<u32>(i) * 4u;
        adhoc_new_long_object(game, &element, table, entry->f0, entry->f4);
        if (slot != address_of(element)) gt_core_holder_reset(game, slot, element);
        gt_core_holder_destroy(game, &element);
    }
    if (result != address_of(array)) gt_core_holder_reset(game, result, array);
    gt_core_holder_destroy(game, &array);
}

// Like 0x08820404 (result, argument count, arguments: float key, start, count), but each element is made by 0x0884CC18
// from a table entry and a number computed from that entry's two words.
GT_FUNCTION(0x088205BCu, make_random_car_list, Void, (Game &game, u32 result, s32 argument_count, Ptr<Object_088205BC_2> arguments)) {
    GT_FRAME(0x40u);
    if (argument_count < 3) return;
    u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float key = call_pointer(game, Ptr<Object_088205BC_object>(object)->f0->f54, {object, 0u}).f0;
    const Ptr<Object_088205BC_row> row = find_table_index_by_value(game, key);
    if (row == 0u) return;
    object = arguments->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 start = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = arguments->f8;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 wanted = call_virtual(game, object, 0x3Cu, {object}).v0;
    GT_LOCAL(u32, element, 0u);
    GT_LOCAL(u32, array, 4u);
    ArrayObject_make(game, &array, wanted);
    const u32 base = row->base;
    const s32 rows = s32_at(game, &g_entry_array_count);
    s32 first = signed_of(start + base);
    if (first < 0) first = 0;
    if (first >= rows) first = signed_of(static_cast<u32>(rows) - 1u);
    for (s32 i = 0; i < signed_of(wanted); ++i) {
        const u32 total = g_entry_array_count;
        u32 index = static_cast<u32>(i) + static_cast<u32>(first);
        if (signed_of(index) >= signed_of(total)) index = total - 1u;
        const Ptr<Object_088205BC_entry> entry = g_entry_array + index * 16u;
        const u32 raw = count_entries_for_database_id(game, entry->f0, entry->f4);
        const float scaled = get_random_scaled_float(game, static_cast<float>(signed_of(raw)));
        const u32 number = static_cast<u32>(gt::trunc_word(scaled));
        const u32 slot = word(game, array + 0x14u) + static_cast<u32>(i) * 4u;
        func_0884CC18(game, &element, 0u, entry->f0, entry->f4, number);
        if (slot != address_of(element)) gt_core_holder_reset(game, slot, element);
        gt_core_holder_destroy(game, &element);
    }
    if (result != address_of(array)) gt_core_holder_reset(game, result, array);
    gt_core_holder_destroy(game, &array);
}

// String "less than" of two objects: each is converted to a string (0x08A6C410, then virtual +0xC) and compared by
// bytes, then by length. Returns 1 when the first sorts before the second.
GT_FUNCTION(0x08821ADCu, is_string_less_than, Word, (Game &game, Ptr<u32> first_object, Ptr<u32> second_object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, first_holder, 0xCu);
    GT_LOCAL(u32, second_holder, 4u);
    GT_LOCAL(u32, first_string, 0x10u);
    GT_LOCAL(u32, second_string, 8u);
    convert_to_string(game, &first_holder, first_object);
    u32 value = first_holder;
    if (value == 0u) gt_core_null_object_check(game);
    call_virtual(game, value, 0xCu, {address_of(first_string), value});
    convert_to_string(game, &second_holder, second_object);
    value = second_holder;
    if (value == 0u) gt_core_null_object_check(game);
    call_virtual(game, value, 0xCu, {address_of(second_string), value});

    const Ptr<Object_08838DA8_1> first_text = first_string;
    const Ptr<Object_08838DA8_1> second_text = second_string;
    const u32 first_length = word(game, first_text - 0xCu);
    put(game, frame.at(0x14u), first_length);
    const u32 second_length = word(game, second_text - 0xCu);
    const Ptr<Object_08821ADC_shorter> shorter = second_length < first_length ? frame.at(0x18u) : frame.at(0x14u);
    put(game, frame.at(0x18u), second_length);
    u32 order = gt_libc_memcmp(game, first_text, second_text, shorter->length);
    if (order == 0u) order = first_length - second_length;

    release_string_006(game.rt, game.ctx, second_text, frame.at(1u));
    gt_core_holder_destroy(game, &second_holder);
    release_string_006(game.rt, game.ctx, first_string, frame.at(0u));
    gt_core_holder_destroy(game, &first_holder);
    return order >> 31;
}

// Builds two script objects (names 0x08C99708 and 0x08C99730), attaches the second to the first, gives the first to the
// object that the argument (this) points at, and keeps it in the global 0x08CE2B1C.
GT_FUNCTION(0x0882222Cu, register_structure_with_float, Void, (Game &game, Ptr<Object_0882222C> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, name, 0u);
    GT_LOCAL(u32, child_slot, 4u);
    GT_LOCAL(Object_08A69B3C, list_name, 8u);
    GT_LOCAL(u32, list_slot, 0xCu);
    GT_LOCAL(u32, child_holder, 0x10u);
    GT_LOCAL(Object_08A69B3C, child_name, 0x14u);
    GT_LOCAL(u32, list_holder, 0x18u);
    Symbol_from_text(game, &list_name, text_08C99708);
    const Ptr<stStructure> list_object = allocate_memory(game, 0x5Cu, 4u);
    stStructure_construct(game, list_object, address_of(list_name), 0x10u);
    list_slot = list_object;
    Holder_copy_6(game, address_of(list_holder), address_of(list_slot));
    Symbol_release(game, &list_name.symbol);
    const Ptr<Object_0881B068> list = list_holder;
    if (list == 0u) gt_core_null_object_check(game);
    Symbol_from_text(game, &child_name, text_08C99728);
    const Ptr<stFloat> child = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &name, text_08C99730);
    stType_construct_5(game, pointer_cast<Object_08A52660>(child), address_of(name));
    Symbol_release(game, &name.symbol);
    child->method_table = methods_of_stFloat;
    child_slot = child;
    Holder_copy_6(game, address_of(child_holder), address_of(child_slot));
    define_member(game, list, &child_name.symbol, &child_holder, 4u, 0u);
    gt_core_holder_destroy(game, &child_holder);
    Symbol_release(game, &child_name.symbol);
    const Ptr<Object_08808D54> owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owner, pointer_cast<Object_08A7CE50_1>(&list_holder));
    g_float_structure_class = list_holder;
    gt_core_holder_destroy(game, &list_holder);
}

} // namespace gt::game
