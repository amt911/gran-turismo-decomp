// Structured rewrites of functions from 08A243FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A243FC {

using namespace gt::game::structured;

namespace {

// The shared body of the empty string: it is never counted or freed.
static constexpr u32 kEmptyStringBlock_087 = 0x08D74FD0u;

// Drops one use of the string whose characters are at `text` and frees its block (12 bytes before) on the last one.
static void release_string_087(Runtime &rt, AllegrexContext &ctx, u32 text, u32 pad) {
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_087) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, pad});
}

} // namespace

// Script function (destination holder, argument count, argument array): with two or more arguments, feeds a name from each of
// the first two objects to a lookup and stores the answer in the destination as a bool object.
void func_08A243FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count < 2) return;
    const u32 first_holder = frame.at(0x10u);
    const u32 second_holder = frame.at(0x14u);
    call(rt, ctx, 0x08A6C410u, {first_holder, arguments});
    call(rt, ctx, 0x08A6C410u, {second_holder, arguments + 4u});
    const u32 table = call(rt, ctx, 0x08ABB9E8u, {0u});

    const u32 first = word(rt, first_holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAACD8u});
    call_virtual(rt, ctx, first, 0xCu, {frame.at(0xCu), first});
    const u32 second = word(rt, second_holder);
    const u32 first_name = word(rt, frame.at(0xCu));
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAACD8u});
    call_virtual(rt, ctx, second, 0xCu, {frame.at(8u), second});

    const u32 answer = call(rt, ctx, 0x08ABBAE0u, {table, first_name, word(rt, frame.at(8u))});
    release_string_087(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    release_string_087(rt, ctx, word(rt, frame.at(0xCu)), frame.at(0u));

    const u32 result = frame.at(4u);
    call(rt, ctx, guest::new_bool_object, {result, answer});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

// Script function (destination holder, argument count, argument array): stores the speed the first object reports, converted
// for display when the unit setting at 0x08D6950C is on, rounded to an integer object.
void func_08A25A9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAFBCu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float velocity = call_float(rt, ctx, method, {object});

    const u32 unit_setting = 0x08D6950Cu;
    const float scaled = velocity * float_of(0x3E8E38E4u);
    const u32 convert = word(rt, unit_setting);
    give(ctx, convert);
    float shown = velocity;
    if (convert != 0u) shown = call_float(rt, ctx, guest::get_velocity_for_display, {unit_setting}, {scaled});

    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, static_cast<u32>(gt::trunc_word(shown + 0.5f))});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Stores in the holder `destination` the text for the current language (index at 0x08D69514, table at 0x08CDEBC8).
void func_08A25FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 result = frame.at(8u);
    const u32 language = word(rt, 0x08D69514u);
    call(rt, ctx, 0x08B85EB8u, {text, word(rt, 0x08CDEBC8u + language * 4u), frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    const u32 characters = word(rt, text);
    give(ctx, kEmptyStringBlock_087);
    release_string_087(rt, ctx, characters, frame.at(0u));
}

// Stores in the holder `destination` a new list of integer objects, one for each of the (up to 14) values 0x08ABD5EC reports.
void func_08A27FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const u32 item = frame.at(0u);
    const u32 list = frame.at(4u);
    const u32 values = frame.at(8u);
    const s32 count = signed_of(call(rt, ctx, 0x08ABD5ECu, {values, 0xEu}));
    call(rt, ctx, 0x08A98A70u, {list});
    for (s32 i = 0; i < count; ++i) {
        const u32 head = word(rt, list);
        const u32 elements = head + 0x14u;  // vector: end of the elements at +4, end of the storage at +8
        if (head == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB890u});
        call(rt, ctx, guest::new_integer_object, {item, word(rt, values + i * 4u)});
        const u32 end = word(rt, elements + 4u);
        if (end == word(rt, elements + 8u)) {
            call(rt, ctx, 0x08B8A03Cu, {elements, end, item});
        } else {
            if (end != 0u) call(rt, ctx, 0x08A76ABCu, {end, item, item});
            put(rt, elements + 4u, word(rt, elements + 4u) + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {item});
        give(ctx, word(rt, list));
    }
    if (destination != list) call(rt, ctx, guest::holder_reset, {destination, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Script function (destination holder, argument count, argument array): takes the first object's string and, when 0x08B1D7BC
// accepts it, stores in the destination a new string made from what 0x08B1D7F0 returns for it.
void func_08A29408(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB54Cu});
    const u32 source = frame.at(0xCu);
    call_virtual(rt, ctx, object, 0xCu, {source, object});
    if (call(rt, ctx, 0x08B1D7BCu, {word(rt, source)}) != 0u) {
        const u32 text = frame.at(4u);
        const u32 result = frame.at(8u);
        const u32 characters = call(rt, ctx, 0x08B1D7F0u, {word(rt, source), 0u});
        call(rt, ctx, 0x08B85EB8u, {text, characters, frame.at(2u)});
        call(rt, ctx, 0x08A6D2D4u, {result, text});
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        give(ctx, 0x08D70000u);
        release_string_087(rt, ctx, word(rt, text), frame.at(1u));
    } else {
        give(ctx, 0x08D70000u);
    }
    release_string_087(rt, ctx, word(rt, source), frame.at(0u));
}

// Script function (destination, argument count, argument array): packs the integers of the first two arguments as
// low + (high << 10) and tail-calls 0x08AB9894 with it.
void func_08A29780(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    u32 packed;
    {
        GuestFrame frame(ctx, 0x10u);
        if (count < 2) return;
        const u32 first = word(rt, arguments);
        if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB9D8u});
        const u32 low = call_virtual(rt, ctx, first, 0x3Cu, {first});
        const u32 second = word(rt, arguments + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB9D8u});
        const u32 high = call_virtual(rt, ctx, second, 0x3Cu, {second});
        give(ctx, high << 10);
        packed = low + (high << 10);
    }
    tail_call(ctx, 0x08AB9894u, {packed});
}

// The inverse of the packing above: splits the value 0x08AB983C returns into its low 10 and next 6 bits and stores them as
// two integer objects in the two slots of a new pair, which goes to the destination holder.
void func_08A29B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 part = frame.at(0u);
    const u32 low_part = frame.at(4u);
    const u32 pair = frame.at(8u);
    const u32 packed =
        call(rt, ctx, 0x08AB983Cu, {destination, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    call(rt, ctx, 0x08A98C1Cu, {pair, 2u});

    const u32 first_slot = word(rt, word(rt, pair) + 0x14u);
    call(rt, ctx, guest::new_integer_object, {low_part, packed & 0x3FFu});
    if (first_slot != low_part) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, low_part)});
    call(rt, ctx, guest::holder_destroy, {low_part});

    const u32 second_slot = word(rt, word(rt, pair) + 0x14u) + 4u;
    call(rt, ctx, guest::new_integer_object, {part, bit_field(packed, 10u, 6u)});
    if (second_slot != part) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, part)});
    call(rt, ctx, guest::holder_destroy, {part});

    if (destination != pair) call(rt, ctx, guest::holder_reset, {destination, word(rt, pair)});
    call(rt, ctx, guest::holder_destroy, {pair});
}

// Script function (destination holder, argument count, argument array of flags and a time value): stores the time as text,
// filled into the template at 0x08CABB4C (bit 1 of the flags adds a sign; negative flags give the fixed text 0x08CABB40).
void func_08A29C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count < 2) return;
    const u32 flags_object = word(rt, arguments);
    if (flags_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB9D8u});
    const s32 flags = signed_of(call_virtual(rt, ctx, flags_object, 0x3Cu, {flags_object}));
    const u32 time_object = word(rt, arguments + 4u);
    if (time_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAB9D8u});
    const s32 time = signed_of(call_virtual(rt, ctx, time_object, 0x3Cu, {time_object}));

    const u32 digits = frame.at(0x14u);
    const u32 pattern = 0x08CABB4Cu;
    const u32 word0 = word(rt, pattern), word1 = word(rt, pattern + 4u);
    const u32 word2 = word(rt, pattern + 8u), word3 = word(rt, pattern + 0xCu);
    put(rt, digits, word0);
    put(rt, digits + 4u, word1);
    put(rt, digits + 8u, word2);
    put(rt, digits + 0xCu, word3);

    u32 text, result, characters, text_pad, release_pad;
    if (flags < 0) {
        text = frame.at(4u);
        result = frame.at(8u);
        characters = 0x08CABB40u;
        text_pad = frame.at(2u);
        release_pad = frame.at(0u);
    } else {
        const s32 negated = signed_of(0u - static_cast<u32>(time));
        const s32 magnitude = time > negated ? time : negated;
        s32 head, last_digit;
        if (magnitude > 59999999) {
            head = 5999999;
            last_digit = 9;
        } else {
            head = magnitude / 10;
            last_digit = magnitude - head * 10;
        }
        put8(rt, frame.at(0x22u), last_digit + '0');
        put8(rt, frame.at(0x21u), head % 10 + '0');
        put8(rt, frame.at(0x20u), head / 10 % 10 + '0');
        put8(rt, frame.at(0x1Eu), head / 100 % 10 + '0');
        put8(rt, frame.at(0x1Du), head / 1000 % 6 + '0');

        s32 rest = head / 6000;
        u32 cursor = frame.at(0x1Bu);
        while (true) {
            put8(rt, cursor, rest % 10 + '0');
            rest /= 10;
            if (rest == 0) break;
            cursor -= 1u;
        }
        if ((flags & 1) != 0) {
            cursor -= 1u;
            put8(rt, cursor, time < 0 ? '-' : '+');
        }
        text = frame.at(0xCu);
        result = frame.at(0x10u);
        characters = cursor;
        text_pad = frame.at(3u);
        release_pad = frame.at(1u);
    }
    call(rt, ctx, 0x08B85EB8u, {text, characters, text_pad});
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    const u32 made = word(rt, text);
    give(ctx, kEmptyStringBlock_087);
    release_string_087(rt, ctx, made, release_pad);
}

// Builds a 0x38-byte object from the text at 0x08CABD04, sets one integer attribute on it (name and value at 0x08CDEC44) and
// hands it to the object held by `owner`.
void func_08A2A724(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(0u);
    const u32 raw = frame.at(4u);
    const u32 attribute = frame.at(8u);
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08CABD04u});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {block, name});
    put(rt, raw, block);
    call(rt, ctx, 0x08A76AB4u, {holder, raw});
    call(rt, ctx, 0x08A69D68u, {name});

    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CABCECu});
    const u32 key = word(rt, 0x08CDEC44u);
    call(rt, ctx, guest::new_integer_object, {attribute, word(rt, 0x08CDEC48u)});
    call(rt, ctx, 0x08B86E98u, {object, key, attribute});
    call(rt, ctx, guest::holder_destroy, {attribute});

    const u32 target = word(rt, owner);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CABCECu});
    call(rt, ctx, 0x08A7CE50u, {target, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Script function (destination holder, argument count, argument array): runs 0x08ACBEB0 with the first argument's string (or
// none) and stores a bool object telling whether it answered.
void func_08A2ADB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 state = frame.at(0x10u);
    call(rt, ctx, 0x08ACC220u, {state});

    u32 answer;
    u32 object = 0u;
    if (count == 1u) object = word(rt, arguments);
    if (object != 0u) {
        const u32 text = frame.at(0xCu);
        call_virtual(rt, ctx, object, 0xCu, {text, object});
        answer = call(rt, ctx, 0x08ACBEB0u, {state, word(rt, text)});
        release_string_087(rt, ctx, word(rt, text), frame.at(0u));
    } else {
        answer = call(rt, ctx, 0x08ACBEB0u, {state, 0u});
    }

    u32 result;
    if (answer != 0u) {
        result = frame.at(4u);
        call(rt, ctx, 0x08A2AA84u, {state});
        call(rt, ctx, guest::new_bool_object, {result, 1u});
    } else {
        result = frame.at(8u);
        call(rt, ctx, guest::new_bool_object, {result, 0u});
    }
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, 0x08ACC0F4u, {state});
}

} // namespace st_08A243FC
} // namespace gt::game

GT_DECOMP(0x08A243FCu, gt::game::st_08A243FC::func_08A243FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A25A9Cu, gt::game::st_08A243FC::func_08A25A9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A25FACu, gt::game::st_08A243FC::func_08A25FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08A27FB0u, gt::game::st_08A243FC::func_08A27FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A29408u, gt::game::st_08A243FC::func_08A29408, gt::ReturnKind::Word);
GT_DECOMP(0x08A29780u, gt::game::st_08A243FC::func_08A29780, gt::ReturnKind::Word);
GT_DECOMP(0x08A29B1Cu, gt::game::st_08A243FC::func_08A29B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A29C9Cu, gt::game::st_08A243FC::func_08A29C9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2A724u, gt::game::st_08A243FC::func_08A2A724, gt::ReturnKind::Word);
GT_DECOMP(0x08A2ADB4u, gt::game::st_08A243FC::func_08A2ADB4, gt::ReturnKind::Word);
