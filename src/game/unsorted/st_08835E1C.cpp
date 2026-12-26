// Structured rewrites of functions from 08835E1C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// The 64-bit value of the object at *slot: an instance of the class of 0x08A6BF34 has its string (virtual +0xC) converted by
// 0x08931014, any other answers through virtual +0x50. Argument: slot.
void func_0883B950(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 type = call(rt, ctx, 0x08A6BF34u);
    const u32 is_instance = call(rt, ctx, guest::isInstanceOf, {value, type});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    if (is_instance == 0u) {
        call_virtual(rt, ctx, object, 0x50u, {object});
        return;
    }
    const u32 text = frame.at(4u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u64 result = call_wide(rt, ctx, 0x08931014u, {word(rt, text)});
    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_011(rt, ctx, characters, frame.at(0u));
    give_pair(ctx, static_cast<u32>(result), static_cast<u32>(result >> 32));
}

} // namespace st_08835E1C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08835E1C;

// Script accessor of the float at +0x1C of the object 0x08835BD8 holds: with argc > 0 it is set from *args, otherwise it is
// returned in `out` as a new float object. Arguments: out, context, argc, args.
GT_FUNCTION(0x08835E1Cu, func_08835E1C, Word, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x20u);
    if (argc > 0) {
        const u32 holder = frame.at(8u);
        func_08835BD8(game, holder, context);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, args);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 to_float = word(game, word(game, value) + 0x54u);
        low_word_before(game, to_float);
        put_float(game, object + 0x1Cu, call_pointer(game, to_float, {value}).f0);
        return gt_core_holder_destroy(game, holder);
    } else {
        const u32 holder = frame.at(0u);
        func_08835BD8(game, holder, context);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = frame.at(4u);
        adhoc_new_float_object(game, result, float_at(game, object + 0x1Cu));
        if (out != result) gt_core_holder_reset(game, out, word(game, result));
        gt_core_holder_destroy(game, result);
        return gt_core_holder_destroy(game, holder);
    }
}

// Script accessor of the float pair at +4/+8 of `target`: with argc > 0 it is set from the first two elements of the array
// made from args, otherwise `out` receives a new two-element array. Arguments: out, -, argc, args, target.
GT_FUNCTION(0x08836124u, func_08836124, Word, (Game &game, u32 a0, u32, s32 argc, u32 a3, u32 a4)) {
    const u32 out = a0, args = a3, target = a4;
    Frame frame(game, 0x30u);
    const u32 array = frame.at(8u);
    if (argc > 0) {
        func_08A98674(game, array, args);
        for (u32 index = 0u; index < 2u; ++index) {
            const u32 elements = word(game, word(game, array) + 0x14u);
            const u32 value = word(game, elements + index * 4u);
            if (value == 0u) gt_core_null_object_check(game);
            const u32 to_float = word(game, word(game, value) + 0x54u);
            low_word_before(game, to_float);
            put_float(game, target + 4u + index * 4u, call_pointer(game, to_float, {value}).f0);
        }
        return gt_core_holder_destroy(game, array);
    }
    func_08A98C1C(game, array, 2u);
    const u32 first_array = word(game, array);
    const float first = float_at(game, target + 4u);
    const u32 first_value = frame.at(4u);
    const u32 first_slot = word(game, first_array + 0x14u);
    adhoc_new_float_object(game, first_value, first);
    if (first_slot != first_value) gt_core_holder_reset(game, first_slot, word(game, first_value));
    gt_core_holder_destroy(game, first_value);

    const u32 second_array = word(game, array);
    const float second = float_at(game, target + 8u);
    const u32 second_value = frame.at(0u);
    const u32 second_slot = word(game, second_array + 0x14u) + 4u;
    adhoc_new_float_object(game, second_value, second);
    if (second_slot != second_value) gt_core_holder_reset(game, second_slot, word(game, second_value));
    gt_core_holder_destroy(game, second_value);

    if (out != array) gt_core_holder_reset(game, out, word(game, array));
    return gt_core_holder_destroy(game, array);
}

// With count > 0, takes a string from the object at *source and stores what 0x08B20A54 makes of it in *number; otherwise turns
// *number back into a string object in `out`. Arguments: out, name, count, source, number.
GT_FUNCTION(0x08836FD4u, func_08836FD4, Void, (Game &game, u32 a0, u32, s32 count, u32 a3, u32 a4)) {
    const u32 out = a0, source = a3, number = a4;
    Frame frame(game, 0x20u);
    if (count > 0) {
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0xCu);
        call_virtual(game, object, 0xCu, {text, object});
        const u32 parsed = func_08B20A54(game, 0x08CE2BCCu, word(game, text), 0xFFFFFFFFu);
        const u32 characters = word(game, text);
        put(game, number, parsed);
        release_string_011(game.rt, game.ctx, characters, frame.at(1u));
        return;
    }
    const u32 formatted = func_08B20968(game, 0x08CE2BCCu, word(game, number));
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    func_08B85EB8(game, text, formatted, frame.at(2u));
    func_08A6D2D4(game, holder, text);
    if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
    gt_core_holder_destroy(game, holder);
    const u32 characters = word(game, text);
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// With at least three arguments: looks up the numbers of the first two strings and hands them, with the float of the third
// object, to 0x089107A0. Arguments: -, argc, args.
GT_FUNCTION(0x0883728Cu, func_0883728C, Void, (Game &game, u32, s32 argc, u32 args)) {
    Frame frame(game, 0x30u);
    if (argc < 3) return;

    const u32 first_text = frame.at(4u);
    u32 object = word(game, args);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {first_text, object});
    const u32 first = func_08B20A54(game, 0x08CE2BDCu, word(game, first_text), 0xFFFFFFFFu);

    const u32 second_text = frame.at(8u);
    object = word(game, args + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {second_text, object});
    const u32 second = func_08B20A54(game, 0x08CE2BD4u, word(game, second_text), 0xFFFFFFFFu);

    object = word(game, args + 8u);
    if (object == 0u) gt_core_null_object_check(game);
    const float amount = call_address(game, word(game, word(game, object) + 0x54u), {object}).f0;
    func_089107A0(game, first, second, amount);
    func_089106A4(game);

    const u32 second_characters = word(game, second_text);
      // the upper half of the empty string's address
    release_string_011(game.rt, game.ctx, second_characters, frame.at(1u));
    release_string_011(game.rt, game.ctx, word(game, first_text), frame.at(0u));
}

// Passes the array made from args, and the flag the second argument gives (0 without one), to 0x08837DB0 on the object found
// through the context. Arguments: -, context, argc, args.
GT_FUNCTION(0x088381F8u, MController_setConfig, Word, (Game &game, u32, u32 a1, s32 argc, u32 a3)) {
    const u32 context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc <= 0) return argc < 2 ? 1u : 0u;

    u32 flag = 0u;
    if (argc >= 2) {
        const u32 value = word(game, args + 4u);
        if (value == 0u) gt_core_null_object_check(game);
        flag = call_virtual(game, value, 0x3Cu, {value}).v0;
    }
    const u32 holder = frame.at(0u);
    func_088378F0(game, holder, context);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 target = func_08837498(game, object, 0u);
    gt_core_holder_destroy(game, holder);

    const u32 array = frame.at(4u);
    func_08A810F4(game, array, args);
    func_08837DB0(game, target, array, flag);
    return gt_core_holder_destroy(game, array);
}

// Has the object of a new holder fill a value (virtual +0xA0, from index 0 and the list 0x08838380 makes of `input`) and
// copies that holder to `out`, which is returned. Arguments: out, input.
GT_FUNCTION(0x088388BCu, func_088388BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 out = a0, input = a1;
    Frame frame(game, 0x30u);
    const u32 index = frame.at(0u);
    const u32 result = frame.at(4u);
    const u32 list = frame.at(8u);
    const u32 count = func_088374A0(game, input, 0u);
    func_08A813F4(game, result);
    func_08838380(game, list, count, 0u);

    const u32 object = word(game, result);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0xA0u);
    adhoc_new_integer_object(game, index, 0u);
    call_address(game, method, {object, index, list});

    gt_core_holder_destroy(game, index);
    gt_core_holder_destroy(game, list);
    func_08A76ABC(game, out, result);
    gt_core_holder_destroy(game, result);
    return out;
}

// Puts in `out` an array with one integer object for each entry of the table that the descriptor of `input` leads to.
// Arguments: out, input.
GT_FUNCTION(0x0883932Cu, func_0883932C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 out = a0, input = a1;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    func_08838FBC(game, holder, input);
    const u32 descriptor = word(game, holder);
    if (descriptor == 0u) gt_core_null_object_check(game);
    const u32 table = func_08838DC4(game, descriptor);
    gt_core_holder_destroy(game, holder);

    const s32 count = signed_of(func_0893205C(game, table));
    const u32 array = frame.at(8u);
    func_08A98C1C(game, array, static_cast<u32>(count));
    if (count > 0) {
        const u32 value = frame.at(0u);
        u32 index = 0u;
        do {
            const u32 element = word(game, word(game, array) + 0x14u) + index * 4u;
            const u64 key = func_08932100(game, table, index);
            ++index;
            adhoc_new_long_object(game, value, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32));
            if (element != value) gt_core_holder_reset(game, element, word(game, value));
            gt_core_holder_destroy(game, value);
        } while (static_cast<u32>(count) != index);
    }
    if (out != array) gt_core_holder_reset(game, out, word(game, array));
    return gt_core_holder_destroy(game, array);
}

// With count > 0, applies (second, third) to the object at *slot: an instance of the class of 0x08A6BF34 goes by its string
// (virtual +0xC) to 0x08930E68, any other by its 64-bit value (virtual +0x50) to 0x08930EBC. Arguments: count, slot, second, third.
GT_FUNCTION(0x0883B6D4u, func_0883B6D4, Void, (Game &game, s32 count, u32 a1, u32 a2, u32 a3)) {
    const u32 slot = a1, second = a2, third = a3;
    Frame frame(game, 0x30u);
    if (count <= 0) return;

    const u32 value = word(game, slot);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = func_08A6BF34(game);
    const u32 is_instance = gt_game_isInstanceOf(game, value, type);
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    if (is_instance == 0u) {
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        func_08930EBC(game, low, high, second, third);
        return;
    }
    const u32 text = frame.at(4u);
    call_virtual(game, object, 0xCu, {text, object});
    func_08930E68(game, word(game, text), second, third);
    const u32 characters = word(game, text);
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// With count > 0, has 0x0893119C write into a name buffer for the number the object at *slot gives (virtual +0x4C) and puts it
// in `out` as a string object. Arguments: out, count, slot.
GT_FUNCTION(0x0883BD4Cu, MSpecDB_getCarLabelByIndex, Void, (Game &game, u32 a0, s32 count, u32 a2)) {
    const u32 out = a0, slot = a2;
    Frame frame(game, 0x130u);
    if (count <= 0) {
          // the upper half of the address of the name's initial text
        return;
    }
    // char name[0x100]: twelve bytes of initial text, the rest zeroed.
    const u32 name = frame.at(0xCu);
    const u32 text_0 = word(game, 0x08C8821Cu);
    const u32 text_1 = word(game, 0x08C88220u);
    const u32 text_2 = word(game, 0x08C88224u);
    put(game, name, text_0);
    put(game, name + 4u, text_1);
    put(game, name + 8u, text_2);
    gt_libc_memset(game, frame.at(0x18u), 0u, 0xF4u);

    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 number = call_virtual(game, object, 0x4Cu, {object}).v0;
    func_0893119C(game, number, name, 0x100u);

    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    func_08B85EB8(game, text, name, frame.at(1u));
    func_08A6D2D4(game, holder, text);
    if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
    gt_core_holder_destroy(game, holder);
    const u32 characters = word(game, text);
    release_string_011(game.rt, game.ctx, characters, frame.at(0u));
}

// Puts in `out` an array with one integer object per car label; an entry whose name 0x0893119C cannot give is left as made.
// Argument: out.
GT_FUNCTION(0x0883BE74u, MSpecDB_getCarCodeList, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x80u);
    const u32 value = frame.at(0u);
    const u32 array = frame.at(4u);
    const s32 count = signed_of(SpecDB_get_car_label_count(game));
    func_08A98C1C(game, array, static_cast<u32>(count));
    if (count > 0) {
        const u32 name = frame.at(8u);
        u32 index = 0u;
        do {
            if (signed_of(func_0893119C(game, index, name, 0x40u)) >= 0) {
                const u64 code = func_08930170(game, name);
                const u32 object = word(game, array);
                if (object == 0u) gt_core_null_object_check(game);
                adhoc_new_long_object(game, value, 0u, static_cast<u32>(code), static_cast<u32>(code >> 32));
                const u32 element = word(game, object + 0x14u) + index * 4u;
                if (element != value) gt_core_holder_reset(game, element, word(game, value));
                gt_core_holder_destroy(game, value);
            }
            ++index;
        } while (static_cast<u32>(count) != index);
    }
    if (out != array) gt_core_holder_reset(game, out, word(game, array));
    return gt_core_holder_destroy(game, array);
}

} // namespace gt::game

GT_DECOMP(0x0883B950u, gt::game::st_08835E1C::func_0883B950, gt::ReturnKind::Word);
