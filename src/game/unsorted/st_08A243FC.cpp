// Structured rewrites of functions from 08A243FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A243FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A243FC;

// Script function (destination holder, argument count, argument array): with two or more arguments, feeds a name from each of
// the first two objects to a lookup and stores the answer in the destination as a bool object.
GT_FUNCTION(0x08A243FCu, MEngineSound_loadPreset, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08808608> arguments)) {
    Frame frame(game, 0x40u);
    if (count < 2) return;
    const u32 first_holder = frame.at(0x10u);
    const u32 second_holder = frame.at(0x14u);
    func_08A6C410(game, first_holder, arguments);
    func_08A6C410(game, second_holder, arguments + 4u);
    const Ptr<Object_08ABBAE0> table = func_08ABB9E8(game, 0u);

    const u32 first = word(game, first_holder);
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {frame.at(0xCu), first});
    const u32 second = word(game, second_holder);
    const u32 first_name = word(game, frame.at(0xCu));
    if (second == 0u) gt_core_null_object_check(game);
    call_virtual(game, second, 0xCu, {frame.at(8u), second});

    const u32 answer = func_08ABBAE0(game, table, first_name, word(game, frame.at(8u)));
    release_string_087(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(1u));
    release_string_087(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(0u));

    const u32 result = frame.at(4u);
    adhoc_new_bool_object(game, result, answer);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, second_holder);
    gt_core_holder_destroy(game, first_holder);
}

// Script function (destination holder, argument count, argument array): stores the speed the first object reports, converted
// for display when the unit setting at 0x08D6950C is on, rounded to an integer object.
GT_FUNCTION(0x08A25A9Cu, MUnit_GetVelocityForDisplay, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A25A9C_2> arguments)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const Ptr<Object_08A25A9C_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->f54;
    low_word_before(game, method);
    const float velocity = call_pointer(game, method, {object}).f0;

    const Ptr<Object_08B48EAC> unit_setting = 0x08D6950Cu;
    const float scaled = velocity * float_of(0x3E8E38E4u);
    const u32 convert = unit_setting->f0;
    float shown = velocity;
    if (convert != 0u) shown = UnitSystem_get_velocity_for_display(game, unit_setting, scaled);

    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, static_cast<u32>(gt::trunc_word(shown + 0.5f)));
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Stores in the holder `destination` the text for the current language (index at 0x08D69514, table at 0x08CDEBC8).
GT_FUNCTION(0x08A25FACu, MUnit_GetUnitKeywordOfTorque, Void, (Game &game, u32 destination)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 result = frame.at(8u);
    const u32 language = word(game, 0x08D69514u);
    func_08B85EB8(game, text, word(game, 0x08CDEBC8u + language * 4u), frame.at(1u));
    func_08A6D2D4(game, result, text);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    gt_core_holder_destroy(game, result);
    const u32 characters = word(game, text);
    release_string_087(game.rt, game.ctx, characters, frame.at(0u));
}

// Stores in the holder `destination` a new list of integer objects, one for each of the (up to 14) values 0x08ABD5EC reports.
GT_FUNCTION(0x08A27FB0u, MProductInformation_GetAvailableLanguages, Word, (Game &game, u32 destination)) {
    Frame frame(game, 0x70u);
    const u32 item = frame.at(0u);
    const u32 list = frame.at(4u);
    const u32 values = frame.at(8u);
    const s32 count = signed_of(func_08ABD5EC(game, values, 0xEu));
    func_08A98A70(game, list);
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08A27FB0_head> head = word(game, list);
        const Ptr<Object_08B8A03C> elements = address_of(head->f14);  // vector: end of the elements at +4, end of the storage at +8
        if (head == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, item, word(game, values + i * 4u));
        const Ptr<Object_08B859C4_1> end = elements->f4;
        if (end == elements->f8) {
            func_08B8A03C(game, elements, end, item);
        } else {
            if (end != 0u) func_08A76ABC(game, end, item);
            elements->f4 = elements->f4 + 4u;
        }
        gt_core_holder_destroy(game, item);
    }
    if (destination != list) gt_core_holder_reset(game, destination, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// Script function (destination holder, argument count, argument array): takes the first object's string and, when 0x08B1D7BC
// accepts it, stores in the destination a new string made from what 0x08B1D7F0 returns for it.
GT_FUNCTION(0x08A29408u, MProductInformation_GetProductInformationString, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A29408_2> arguments)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = frame.at(0xCu);
    call_virtual(game, object, 0xCu, {source, object});
    if (func_08B1D7BC(game, word(game, source)) != 0u) {
        const u32 text = frame.at(4u);
        const u32 result = frame.at(8u);
        const Ptr<u8> characters = func_08B1D7F0(game, word(game, source), 0u);
        func_08B85EB8(game, text, characters, frame.at(2u));
        func_08A6D2D4(game, result, text);
        if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
        gt_core_holder_destroy(game, result);
        release_string_087(game.rt, game.ctx, word(game, text), frame.at(1u));
    }
    release_string_087(game.rt, game.ctx, word(game, source), frame.at(0u));
}

// Script function (destination, argument count, argument array): packs the integers of the first two arguments as
// low + (high << 10) and tail-calls 0x08AB9894 with it.
GT_FUNCTION(0x08A29780u, MSystemConfiguration_SetSystemAudioOutputMode, Void, (Game &game, u32, s32 count, Ptr<Object_08A29780_2> arguments)) {
    u32 packed;
    {
        Frame frame(game, 0x10u);
        if (count < 2) return;
        const u32 first = arguments->f0;
        if (first == 0u) gt_core_null_object_check(game);
        const u32 low = call_virtual(game, first, 0x3Cu, {first}).v0;
        const u32 second = arguments->f4;
        if (second == 0u) gt_core_null_object_check(game);
        const u32 high = call_virtual(game, second, 0x3Cu, {second}).v0;
        packed = low + (high << 10);
    }
    func_08AB9894(game, packed);
}

// The inverse of the packing above: splits the value 0x08AB983C returns into its low 10 and next 6 bits and stores them as
// two integer objects in the two slots of a new pair, which goes to the destination holder.
GT_FUNCTION(0x08A29B1Cu, MSystemConfiguration_GetSystemAudioOutputMode, Word, (Game &game, u32 destination)) {
    Frame frame(game, 0x30u);
    const u32 part = frame.at(0u);
    const u32 low_part = frame.at(4u);
    const u32 pair = frame.at(8u);
    const u32 packed =
        func_08AB983C(game);
    func_08A98C1C(game, pair, 2u);

    const u32 first_slot = word(game, word(game, pair) + 0x14u);
    adhoc_new_integer_object(game, low_part, packed & 0x3FFu);
    if (first_slot != low_part) gt_core_holder_reset(game, first_slot, word(game, low_part));
    gt_core_holder_destroy(game, low_part);

    const u32 second_slot = word(game, word(game, pair) + 0x14u) + 4u;
    adhoc_new_integer_object(game, part, bit_field(packed, 10u, 6u));
    if (second_slot != part) gt_core_holder_reset(game, second_slot, word(game, part));
    gt_core_holder_destroy(game, part);

    if (destination != pair) gt_core_holder_reset(game, destination, word(game, pair));
    return gt_core_holder_destroy(game, pair);
}

// Script function (destination holder, argument count, argument array of flags and a time value): stores the time as text,
// filled into the template at 0x08CABB4C (bit 1 of the flags adds a sign; negative flags give the fixed text 0x08CABB40).
GT_FUNCTION(0x08A29C9Cu, MSystemConfiguration_TimeToString, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A29C9C_2> arguments)) {
    Frame frame(game, 0x50u);
    if (count < 2) return;
    const u32 flags_object = arguments->f0;
    if (flags_object == 0u) gt_core_null_object_check(game);
    const s32 flags = signed_of(call_virtual(game, flags_object, 0x3Cu, {flags_object}).v0);
    const u32 time_object = arguments->f4;
    if (time_object == 0u) gt_core_null_object_check(game);
    const s32 time = signed_of(call_virtual(game, time_object, 0x3Cu, {time_object}).v0);

    const u32 digits = frame.at(0x14u);
    const Ptr<Object_08A29C9C_pattern> pattern = 0x08CABB4Cu;
    const u32 word0 = pattern->f0;
    const u32 word1 = pattern->f4;
    const u32 word2 = pattern->f8;
    const u32 word3 = pattern->fC;
    put(game, digits, word0);
    put(game, digits + 4u, word1);
    put(game, digits + 8u, word2);
    put(game, digits + 0xCu, word3);

    u32 text;
    u32 result;
    u32 characters;
    u32 text_pad;
    u32 release_pad;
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
        put8(game, frame.at(0x22u), last_digit + '0');
        put8(game, frame.at(0x21u), head % 10 + '0');
        put8(game, frame.at(0x20u), head / 10 % 10 + '0');
        put8(game, frame.at(0x1Eu), head / 100 % 10 + '0');
        put8(game, frame.at(0x1Du), head / 1000 % 6 + '0');

        s32 rest = head / 6000;
        u32 cursor = frame.at(0x1Bu);
        while (true) {
            put8(game, cursor, rest % 10 + '0');
            rest /= 10;
            if (rest == 0) break;
            cursor -= 1u;
        }
        if ((flags & 1) != 0) {
            cursor -= 1u;
            put8(game, cursor, time < 0 ? '-' : '+');
        }
        text = frame.at(0xCu);
        result = frame.at(0x10u);
        characters = cursor;
        text_pad = frame.at(3u);
        release_pad = frame.at(1u);
    }
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(Ptr<Object_08A29C9C_text>(text)), characters, text_pad);
    func_08A6D2D4(game, result, pointer_cast<Object_08808608>(Ptr<Object_08A29C9C_text>(text)));
    if (destination != result) gt_core_holder_reset(game, destination, Ptr<Object_08808608>(result)->f0[0u]);
    gt_core_holder_destroy(game, result);
    const u32 made = Ptr<Object_08A29C9C_text>(text)->f0;
    release_string_087(game.rt, game.ctx, made, release_pad);
}

// Builds a 0x38-byte object from the text at 0x08CABD04, sets one integer attribute on it (name and value at 0x08CDEC44) and
// hands it to the object held by `owner`.
GT_FUNCTION(0x08A2A724u, func_08A2A724, Word, (Game &game, Ptr<Object_08858E20> owner)) {
    Frame frame(game, 0x30u);
    const u32 name = frame.at(0u);
    const u32 raw = frame.at(4u);
    const u32 attribute = frame.at(8u);
    const u32 holder = frame.at(0xCu);
    func_08A69B3C(game, name, 0x08CABD04u);
    const Ptr<Object_08A7D4E4> block = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, block, name);
    put(game, raw, block);
    func_08A76AB4(game, holder, raw);
    func_08A69D68(game, name);

    const Ptr<Object_08808D54> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<u8> key = word(game, 0x08CDEC44u);
    adhoc_new_integer_object(game, attribute, word(game, 0x08CDEC48u));
    func_08B86E98(game, object, key, attribute);
    gt_core_holder_destroy(game, attribute);

    const Ptr<Object_08808D54> target = owner->f0;
    if (target == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, target, holder);
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
