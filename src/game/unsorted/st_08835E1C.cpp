// Structured rewrites of functions from 08835E1C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Script accessor of the float at +0x1C of the object 0x08835BD8 holds: with argc > 0 it is set from *args, otherwise it is
// returned in `out` as a new float object. Arguments: out, context, argc, args.
void func_08835E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (argc > 0) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08835BD8u, {holder, context});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B7B8u});
        const u32 value = word(rt, args);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
        const u32 to_float = word(rt, word(rt, value) + 0x54u);
        give(ctx, to_float);
        put_float(rt, object + 0x1Cu, call_float(rt, ctx, to_float, {value}));
        call(rt, ctx, guest::holder_destroy, {holder});
    } else {
        const u32 holder = frame.at(0u);
        call(rt, ctx, 0x08835BD8u, {holder, context});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B7B8u});
        const u32 result = frame.at(4u);
        call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, object + 0x1Cu)});
        if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
}

// Script accessor of the float pair at +4/+8 of `target`: with argc > 0 it is set from the first two elements of the array
// made from args, otherwise `out` receives a new two-element array. Arguments: out, -, argc, args, target.
void func_08836124(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), args = argument(ctx, 3), target = argument(ctx, 4);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    const u32 array = frame.at(8u);
    if (argc > 0) {
        call(rt, ctx, 0x08A98674u, {array, args});
        for (u32 index = 0u; index < 2u; ++index) {
            const u32 elements = word(rt, word(rt, array) + 0x14u);
            const u32 value = word(rt, elements + index * 4u);
            if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
            const u32 to_float = word(rt, word(rt, value) + 0x54u);
            give(ctx, to_float);
            put_float(rt, target + 4u + index * 4u, call_float(rt, ctx, to_float, {value}));
        }
        call(rt, ctx, guest::holder_destroy, {array});
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {array, 2u});
    const u32 first_array = word(rt, array);
    const float first = float_at(rt, target + 4u);
    const u32 first_value = frame.at(4u);
    const u32 first_slot = word(rt, first_array + 0x14u);
    call(rt, ctx, guest::new_float_object, {first_value}, {first});
    if (first_slot != first_value) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, first_value)});
    call(rt, ctx, guest::holder_destroy, {first_value});

    const u32 second_array = word(rt, array);
    const float second = float_at(rt, target + 8u);
    const u32 second_value = frame.at(0u);
    const u32 second_slot = word(rt, second_array + 0x14u) + 4u;
    call(rt, ctx, guest::new_float_object, {second_value}, {second});
    if (second_slot != second_value) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, second_value)});
    call(rt, ctx, guest::holder_destroy, {second_value});

    if (out != array) call(rt, ctx, guest::holder_reset, {out, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

// With count > 0, takes a string from the object at *source and stores what 0x08B20A54 makes of it in *number; otherwise turns
// *number back into a string object in `out`. Arguments: out, name, count, source, number.
void func_08836FD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), source = argument(ctx, 3), number = argument(ctx, 4);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
        const u32 text = frame.at(0xCu);
        call_virtual(rt, ctx, object, 0xCu, {text, object});
        const u32 parsed = call(rt, ctx, 0x08B20A54u, {0x08CE2BCCu, word(rt, text), 0xFFFFFFFFu});
        const u32 characters = word(rt, text);
        put(rt, number, parsed);
        give(ctx, 0x08D74FD0u);
        release_string_011(rt, ctx, characters, frame.at(1u));
        return;
    }
    const u32 formatted = call(rt, ctx, 0x08B20968u, {0x08CE2BCCu, word(rt, number)});
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, formatted, frame.at(2u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, text});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_011(rt, ctx, characters, frame.at(0u));
}

// With at least three arguments: looks up the numbers of the first two strings and hands them, with the float of the third
// object, to 0x089107A0. Arguments: -, argc, args.
void func_0883728C(Runtime &rt, AllegrexContext &ctx) {
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (argc < 3) return;

    const u32 first_text = frame.at(4u);
    u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
    call_virtual(rt, ctx, object, 0xCu, {first_text, object});
    const u32 first = call(rt, ctx, 0x08B20A54u, {0x08CE2BDCu, word(rt, first_text), 0xFFFFFFFFu});

    const u32 second_text = frame.at(8u);
    object = word(rt, args + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
    call_virtual(rt, ctx, object, 0xCu, {second_text, object});
    const u32 second = call(rt, ctx, 0x08B20A54u, {0x08CE2BD4u, word(rt, second_text), 0xFFFFFFFFu});

    object = word(rt, args + 8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
    const float amount = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    call(rt, ctx, 0x089107A0u, {first, second}, {amount});
    call(rt, ctx, 0x089106A4u, {0u});

    const u32 second_characters = word(rt, second_text);
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_string_011(rt, ctx, second_characters, frame.at(1u));
    release_string_011(rt, ctx, word(rt, first_text), frame.at(0u));
}

// Passes the array made from args, and the flag the second argument gives (0 without one), to 0x08837DB0 on the object found
// through the context. Arguments: -, context, argc, args.
void func_088381F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    give(ctx, argc < 2 ? 1u : 0u);
    if (argc <= 0) return;

    u32 flag = 0u;
    if (argc >= 2) {
        const u32 value = word(rt, args + 4u);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BA2Cu});
        flag = call_virtual(rt, ctx, value, 0x3Cu, {value});
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x088378F0u, {holder, context});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BAB4u});
    const u32 target = call(rt, ctx, 0x08837498u, {object, 0u});
    call(rt, ctx, guest::holder_destroy, {holder});

    const u32 array = frame.at(4u);
    call(rt, ctx, 0x08A810F4u, {array, args});
    call(rt, ctx, 0x08837DB0u, {target, array, flag});
    call(rt, ctx, guest::holder_destroy, {array});
}

// Has the object of a new holder fill a value (virtual +0xA0, from index 0 and the list 0x08838380 makes of `input`) and
// copies that holder to `out`, which is returned. Arguments: out, input.
void func_088388BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), input = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 index = frame.at(0u);
    const u32 result = frame.at(4u);
    const u32 list = frame.at(8u);
    const u32 count = call(rt, ctx, 0x088374A0u, {input, 0u});
    call(rt, ctx, 0x08A813F4u, {result});
    call(rt, ctx, 0x08838380u, {list, count, 0u});

    const u32 object = word(rt, result);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BB48u});
    const u32 method = word(rt, word(rt, object) + 0xA0u);
    call(rt, ctx, guest::new_integer_object, {index, 0u});
    call(rt, ctx, method, {object, index, list});

    call(rt, ctx, guest::holder_destroy, {index});
    call(rt, ctx, guest::holder_destroy, {list});
    call(rt, ctx, 0x08A76ABCu, {out, result});
    call(rt, ctx, guest::holder_destroy, {result});
    give(ctx, out);
}

// Puts in `out` an array with one integer object for each entry of the table that the descriptor of `input` leads to.
// Arguments: out, input.
void func_0883932C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), input = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08838FBCu, {holder, input});
    const u32 descriptor = word(rt, holder);
    if (descriptor == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BBF8u});
    const u32 table = call(rt, ctx, 0x08838DC4u, {descriptor});
    call(rt, ctx, guest::holder_destroy, {holder});

    const s32 count = signed_of(call(rt, ctx, 0x0893205Cu, {table}));
    const u32 array = frame.at(8u);
    call(rt, ctx, 0x08A98C1Cu, {array, static_cast<u32>(count)});
    if (count > 0) {
        const u32 value = frame.at(0u);
        u32 index = 0u;
        do {
            const u32 element = word(rt, word(rt, array) + 0x14u) + index * 4u;
            const u64 key = call_wide(rt, ctx, 0x08932100u, {table, index});
            ++index;
            call(rt, ctx, guest::new_long_object, {value, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32)});
            if (element != value) call(rt, ctx, guest::holder_reset, {element, word(rt, value)});
            call(rt, ctx, guest::holder_destroy, {value});
        } while (static_cast<u32>(count) != index);
    }
    if (out != array) call(rt, ctx, guest::holder_reset, {out, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

// With count > 0, applies (second, third) to the object at *slot: an instance of the class of 0x08A6BF34 goes by its string
// (virtual +0xC) to 0x08930E68, any other by its 64-bit value (virtual +0x50) to 0x08930EBC. Arguments: count, slot, second, third.
void func_0883B6D4(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 0));
    const u32 slot = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;

    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 type = call(rt, ctx, 0x08A6BF34u);
    const u32 is_instance = call(rt, ctx, guest::isInstanceOf, {value, type});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    if (is_instance == 0u) {
        const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, 0x08930EBCu, {low, high, second, third});
        return;
    }
    const u32 text = frame.at(4u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    call(rt, ctx, 0x08930E68u, {word(rt, text), second, third});
    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_011(rt, ctx, characters, frame.at(0u));
}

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

// With count > 0, has 0x0893119C write into a name buffer for the number the object at *slot gives (virtual +0x4C) and puts it
// in `out` as a string object. Arguments: out, count, slot.
void func_0883BD4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), slot = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x130u);
    if (count <= 0) {
        give(ctx, 0x08C90000u);  // the upper half of the address of the name's initial text
        return;
    }
    // char name[0x100]: twelve bytes of initial text, the rest zeroed.
    const u32 name = frame.at(0xCu);
    const u32 text_0 = word(rt, 0x08C8821Cu);
    const u32 text_1 = word(rt, 0x08C88220u);
    const u32 text_2 = word(rt, 0x08C88224u);
    put(rt, name, text_0);
    put(rt, name + 4u, text_1);
    put(rt, name + 8u, text_2);
    call(rt, ctx, guest::memset, {frame.at(0x18u), 0u, 0xF4u});

    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 number = call_virtual(rt, ctx, object, 0x4Cu, {object});
    call(rt, ctx, 0x0893119Cu, {number, name, 0x100u});

    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, text});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_011(rt, ctx, characters, frame.at(0u));
}

// Puts in `out` an array with one integer object per car label; an entry whose name 0x0893119C cannot give is left as made.
// Argument: out.
void func_0883BE74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const u32 value = frame.at(0u);
    const u32 array = frame.at(4u);
    const s32 count = signed_of(call(rt, ctx, guest::get_car_label_count, {out}));
    call(rt, ctx, 0x08A98C1Cu, {array, static_cast<u32>(count)});
    if (count > 0) {
        const u32 name = frame.at(8u);
        u32 index = 0u;
        do {
            if (signed_of(call(rt, ctx, 0x0893119Cu, {index, name, 0x40u})) >= 0) {
                const u64 code = call_wide(rt, ctx, 0x08930170u, {name});
                const u32 object = word(rt, array);
                if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
                call(rt, ctx, guest::new_long_object, {value, 0u, static_cast<u32>(code), static_cast<u32>(code >> 32)});
                const u32 element = word(rt, object + 0x14u) + index * 4u;
                give(ctx, element);
                if (element != value) call(rt, ctx, guest::holder_reset, {element, word(rt, value)});
                call(rt, ctx, guest::holder_destroy, {value});
            }
            ++index;
        } while (static_cast<u32>(count) != index);
    }
    if (out != array) call(rt, ctx, guest::holder_reset, {out, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

} // namespace st_08835E1C
} // namespace gt::game

GT_DECOMP(0x08835E1Cu, gt::game::st_08835E1C::func_08835E1C, gt::ReturnKind::Word);
GT_DECOMP(0x08836124u, gt::game::st_08835E1C::func_08836124, gt::ReturnKind::Word);
GT_DECOMP(0x08836FD4u, gt::game::st_08835E1C::func_08836FD4, gt::ReturnKind::Word);
GT_DECOMP(0x0883728Cu, gt::game::st_08835E1C::func_0883728C, gt::ReturnKind::Word);
GT_DECOMP(0x088381F8u, gt::game::st_08835E1C::func_088381F8, gt::ReturnKind::Word);
GT_DECOMP(0x088388BCu, gt::game::st_08835E1C::func_088388BC, gt::ReturnKind::Word);
GT_DECOMP(0x0883932Cu, gt::game::st_08835E1C::func_0883932C, gt::ReturnKind::Word);
GT_DECOMP(0x0883B6D4u, gt::game::st_08835E1C::func_0883B6D4, gt::ReturnKind::Word);
GT_DECOMP(0x0883B950u, gt::game::st_08835E1C::func_0883B950, gt::ReturnKind::Word);
GT_DECOMP(0x0883BD4Cu, gt::game::st_08835E1C::func_0883BD4C, gt::ReturnKind::Word);
GT_DECOMP(0x0883BE74u, gt::game::st_08835E1C::func_0883BE74, gt::ReturnKind::Word);
