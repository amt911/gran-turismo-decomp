// Structured rewrites of functions from 08835E1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08835E1C {

using namespace gt::game::structured;

namespace {

// Releases the string whose characters start at `characters` (header 0xC bytes before them), except the static empty one.
static void release_string_011(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08835E1C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08835E1C;

// Script accessor of the float at +0x1C of the object 0x08835BD8 holds: with argc > 0 it is set from *args, otherwise it is
// returned in `out` as a new float object. Arguments: out, context, argc, args.
GT_FUNCTION(0x08835E1Cu, mRaceSound_world_se_volume, Word, (Game &game, u32 out, u32 context, s32 argc, Ptr<Object_08835E1C_3> args)) {
    GT_FRAME(0x20u);
    if (argc > 0) {
        GT_LOCAL(u32, holder, 8u);
        mRaceSound_holder_from(game, &holder, context);
        const Ptr<Object_08835E1C_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08835E1C_value> value = args->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 to_float = value->f0->f54;
        low_word_before(game, to_float);
        object->f1C = call_pointer(game, to_float, {value}).f0;
        return gt_core_holder_destroy(game, &holder);
    } else {
        GT_LOCAL(u32, holder, 0u);
        mRaceSound_holder_from(game, &holder, context);
        const Ptr<Object_08835E1C_object_v2> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, result, 4u);
        adhoc_new_float_object(game, address_of(result), object->f1C);
        if (out != address_of(result)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &holder);
    }
}

// Script accessor of the float pair at +4/+8 of `target`: with argc > 0 it is set from the first two elements of the array
// made from args, otherwise `out` receives a new two-element array. Arguments: out, -, argc, args, target.
GT_FUNCTION(0x08836124u, access_filter_freq_pair, Word, (Game &game, u32 out, u32, s32 argc, Ptr<Object_0881E0AC_3> args, Ptr<Object_08836124_4> target)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, array, 8u);
    if (argc > 0) {
        hArray_holder_from(game, &array, args);
        for (u32 index = 0u; index < 2u; ++index) {
            const Ptr<u32> elements = word(game, array + 0x14u);
            const Ptr<Object_08836124_value> value = elements[index];
            if (value == 0u) gt_core_null_object_check(game);
            const u32 to_float = value->f0->f54;
            low_word_before(game, to_float);
            put_float(game, target + 4u + index * 4u, call_pointer(game, to_float, {value}).f0);
        }
        return gt_core_holder_destroy(game, &array);
    }
    ArrayObject_make(game, &array, 2u);
    const Ptr<Object_08836124_first_array> first_array = array;
    const float first = target->freq_pair[0u];
    GT_LOCAL(u32, first_value, 4u);
    const u32 first_slot = first_array->first_slot;
    adhoc_new_float_object(game, address_of(first_value), first);
    if (first_slot != address_of(first_value)) gt_core_holder_reset(game, first_slot, first_value);
    gt_core_holder_destroy(game, &first_value);

    const Ptr<Object_08836124_second_array> second_array = array;
    const float second = target->freq_pair[1u];
    GT_LOCAL(u32, second_value, 0u);
    const u32 second_slot = second_array->second_slot + 4u;
    adhoc_new_float_object(game, address_of(second_value), second);
    if (second_slot != address_of(second_value)) gt_core_holder_reset(game, second_slot, second_value);
    gt_core_holder_destroy(game, &second_value);

    if (out != address_of(array)) gt_core_holder_reset(game, out, array);
    return gt_core_holder_destroy(game, &array);
}

// With count > 0, takes a string from the object at *source and stores what 0x08B20A54 makes of it in *number; otherwise turns
// *number back into a string object in `out`. Arguments: out, name, count, source, number.
GT_FUNCTION(0x08836FD4u, access_value_by_name, Void, (Game &game, u32 out, u32, s32 count, Ptr<Object_08836FD4_3> source, Ptr<Object_08836FD4_4> number)) {
    GT_FRAME(0x20u);
    if (count > 0) {
        const u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0xCu);
        call_virtual(game, object, 0xCu, {text, object});
        const u32 parsed = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_racesound_value_map), word(game, text), 0xFFFFFFFFu);
        const u32 characters = word(game, text);
        number->parsed_value = parsed;
        release_string_011(game.rt, game.ctx, characters, frame.at(1u));
        return;
    }
    const u32 formatted = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_racesound_value_map), number->parsed_value);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, holder, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), formatted, frame.at(2u));
    StringObject_make(game, &holder, &text);
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    gt_core_holder_destroy(game, &holder);
    const u32 characters = text;
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// With at least three arguments: looks up the numbers of the first two strings and hands them, with the float of the third
// object, to 0x089107A0. Arguments: -, argc, args.
GT_FUNCTION(0x0883728Cu, mRaceSound_setCameraSEVolume, Void, (Game &game, u32, s32 argc, Ptr<Object_0883728C_2> args)) {
    GT_FRAME(0x30u);
    if (argc < 3) return;

    GT_LOCAL(u32, first_text, 4u);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(first_text), object});
    const u32 first = get_value_or_default(game, &g_racesound_camera_se_volume_first_map, first_text, 0xFFFFFFFFu);

    const u32 second_text = frame.at(8u);
    object = args->f4;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {second_text, object});
    const u32 second = get_value_or_default(game, &g_racesound_camera_se_volume_second_map, word(game, second_text), 0xFFFFFFFFu);

    object = args->f8;
    if (object == 0u) gt_core_null_object_check(game);
    const float amount = call_slot(game, object, 0x54u, {object}).f0;
    store_clamped_level(game, first, second, amount);
    build_decibel_gain_tables(game);

    const u32 second_characters = word(game, second_text);
      // the upper half of the empty string's address
    release_string_011(game.rt, game.ctx, second_characters, frame.at(1u));
    release_string_011(game.rt, game.ctx, first_text, frame.at(0u));
}

// Passes the array made from args, and the flag the second argument gives (0 without one), to 0x08837DB0 on the object found
// through the context. Arguments: -, context, argc, args.
GT_FUNCTION(0x088381F8u, MController_setConfig, Word, (Game &game, u32, u32 script_context, s32 argc, Ptr<Object_088381F8_3> arguments)) {
    const u32 context = script_context;
    const Ptr<Object_088381F8_3> args = arguments;
    GT_FRAME(0x30u);
    if (argc <= 0) return argc < 2 ? 1u : 0u;

    u32 flag = 0u;
    if (argc >= 2) {
        const u32 value = args->f4;
        if (value == 0u) gt_core_null_object_check(game);
        flag = call_virtual(game, value, 0x3Cu, {value}).v0;
    }
    GT_LOCAL(u32, holder, 0u);
    mController_holder_from_2(game, &holder, context);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 target = func_08837498(game, object, 0u);
    gt_core_holder_destroy(game, &holder);

    GT_LOCAL(u32, array, 4u);
    hMap_holder_from(game, &array, args);
    apply_controller_config(game, target, address_of(array), flag);
    return gt_core_holder_destroy(game, &array);
}

// Has the object of a new holder fill a value (virtual +0xA0, from index 0 and the list 0x08838380 makes of `input`) and
// copies that holder to `out`, which is returned. Arguments: out, input.
GT_FUNCTION(0x088388BCu, mController_get_controller_config_map, Word, (Game &game, Ptr<mController> value, u32 list_source)) {
    const Ptr<mController> out = value;
    const u32 input = list_source;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, index, 0u);
    GT_LOCAL(u32, result, 4u);
    GT_LOCAL(Object_08838380, list, 8u);
    const u32 count = func_088374A0(game, input, 0u);
    hMap_new_object(game, &result);
    build_controller_config_map(game, &list, count, 0u);

    const Ptr<Object_088388BC_object> object = result;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->fA0;
    adhoc_new_integer_object(game, address_of(index), 0u);
    call_address(game, method, {object, address_of(index), address_of(list)});

    gt_core_holder_destroy(game, &index);
    gt_core_holder_destroy(game, pointer_cast<u32>(&list));
    Holder_copy_3(game, out, &result);
    gt_core_holder_destroy(game, &result);
    return out;
}

// Puts in `out` an array with one integer object for each entry of the table that the descriptor of `input` leads to.
// Arguments: out, input.
GT_FUNCTION(0x0883932Cu, mRaceSpec_cars, Word, (Game &game, u32 destination, u32 source_object)) {
    const u32 out = destination;
    const u32 input = source_object;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    mRaceSpec_holder_from(game, &holder, input);
    const Ptr<Object_08838DC4> descriptor = holder;
    if (descriptor == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08838DA8> table = func_08838DC4(game, descriptor);
    gt_core_holder_destroy(game, &holder);

    const s32 count = signed_of(get_file_data_first_word(game, table));
    GT_LOCAL(u32, array, 8u);
    ArrayObject_make(game, &array, static_cast<u32>(count));
    if (count > 0) {
        GT_LOCAL(u32, value, 0u);
        u32 index = 0u;
        do {
            const u32 element = word(game, array + 0x14u) + index * 4u;
            const u64 key = get_entry_first_pair(game, table, index);
            ++index;
            adhoc_new_long_object(game, &value, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32));
            if (element != address_of(value)) gt_core_holder_reset(game, element, value);
            gt_core_holder_destroy(game, &value);
        } while (static_cast<u32>(count) != index);
    }
    if (out != address_of(array)) gt_core_holder_reset(game, out, array);
    return gt_core_holder_destroy(game, &array);
}

// With count > 0, applies (second, third) to the object at *slot: an instance of the class of 0x08A6BF34 goes by its string
// (virtual +0xC) to 0x08930E68, any other by its 64-bit value (virtual +0x50) to 0x08930EBC. Arguments: count, slot, second, third.
GT_FUNCTION(0x0883B6D4u, get_byte_pair_by_value, Void, (Game &game, s32 count, Ptr<Object_0883B6D4_1> slot, Ptr<Object_0883B6D4_2> second, Ptr<Object_0883B6D4_3> third)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;

    const u32 value = slot->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hString_the_class(game);
    const u32 is_instance = gt_game_isInstanceOf(game, value, type);
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if (is_instance == 0u) {
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        get_car_record_byte_pair(game, low, high, second, third);
        return;
    }
    const u32 text = frame.at(4u);
    call_virtual(game, object, 0xCu, {text, object});
    get_car_record_byte_pair_2(game, word(game, text), second, third);
    const u32 characters = word(game, text);
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// With count > 0, has 0x0893119C write into a name buffer for the number the object at *slot gives (virtual +0x4C) and puts it
// in `out` as a string object. Arguments: out, count, slot.
GT_FUNCTION(0x0883BD4Cu, MSpecDB_getCarLabelByIndex, Void, (Game &game, u32 value, s32 count, Ptr<Object_0883BD4C_2> object_slot)) {
    const u32 out = value;
    const Ptr<Object_0883BD4C_2> slot = object_slot;
    GT_FRAME(0x130u);
    GT_LOCAL(u8, local_18, 0x18u);
    if (count <= 0) {
          // the upper half of the address of the name's initial text
        return;
    }
    // char name[0x100]: twelve bytes of initial text, the rest zeroed.
    const u32 name = frame.at(0xCu);
    const u32 text_0 = g_08C8821C;
    const u32 text_1 = g_08C88220;
    const u32 text_2 = g_08C88224;
    put(game, name, text_0);
    put(game, name + 4u, text_1);
    put(game, name + 8u, text_2);
    gt_libc_memset(game, &local_18, 0u, 0xF4u);

    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 number = call_virtual(game, object, 0x4Cu, {object}).v0;
    func_0893119C(game, number, name, 0x100u);

    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, holder, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(1u));
    StringObject_make(game, &holder, &text);
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    gt_core_holder_destroy(game, &holder);
    const u32 characters = text;
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// Puts in `out` an array with one integer object per car label; an entry whose name 0x0893119C cannot give is left as made.
// Argument: out.
GT_FUNCTION(0x0883BE74u, MSpecDB_getCarCodeList, Word, (Game &game, u32 out)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, value, 0u);
    GT_LOCAL(u32, array, 4u);
    const s32 count = signed_of(SpecDB_get_car_label_count(game));
    ArrayObject_make(game, &array, static_cast<u32>(count));
    if (count > 0) {
        GT_LOCAL(Object_08838DA8_1, name, 8u);
        u32 index = 0u;
        do {
            if (signed_of(func_0893119C(game, index, address_of(name), 0x40u)) >= 0) {
                const u64 code = find_value_with_fallback(game, &name);
                const Ptr<Object_0883BE74_object> object = array;
                if (object == 0u) gt_core_null_object_check(game);
                adhoc_new_long_object(game, &value, 0u, static_cast<u32>(code), static_cast<u32>(code >> 32));
                const u32 element = object->elements + index * 4u;
                if (element != address_of(value)) gt_core_holder_reset(game, element, value);
                gt_core_holder_destroy(game, &value);
            }
            ++index;
        } while (static_cast<u32>(count) != index);
    }
    if (out != address_of(array)) gt_core_holder_reset(game, out, array);
    return gt_core_holder_destroy(game, &array);
}

} // namespace gt::game

