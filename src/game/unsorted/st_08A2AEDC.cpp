// Structured rewrites of functions from 08A2AEDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2AEDC {

using namespace gt::game::structured;

namespace {

// The script object at `slot`; a null one is reported first and then used anyway.
static u32 script_object_088(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAC140});
    return object;
}

// Drops one use of a shared string (its characters at `text`, its header 0xC before); the empty string is never freed.
static void release_string_088(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08A2AEDC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2AEDC;

// Script method (result holder, argument count, arguments): with two arguments, builds a record from the first one's string,
// sets it with the second one's float (virtual +0x54) and gives the float 0x08C1A13C reads back.
GT_FUNCTION(0x08A2C754u, MDynRes_setFloat, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x50u);
    if (count < 2) return;

    GT_LOCAL(u32, text, 8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    const u32 number = script_object_088(game.rt, game.ctx, arguments + 4u);
    const float amount = call_slot(game, number, 0x54u, {number}).f0;

    GT_LOCAL(Object_08C1A1E4, record, 0xCu);
    Class_08CD1D40_construct(game, &record, text);
    set_float_value(game, pointer_cast<Object_08C1A168>(&record), amount);
    const float answer = get_float_value(game, pointer_cast<Object_08C1A13C>(&record));

    GT_LOCAL(u32, value, 4u);
    adhoc_new_float_object(game, address_of(value), answer);
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    Class_08CD1D40_destroy(game, &record);

    const u32 characters = text;
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): with two arguments, builds a record from the first one's string,
// sets a flag on it from the second one (virtual +0x3C) and gives the integer 0x08C19BEC reads back.
GT_FUNCTION(0x08A2C87Cu, MDynRes_setBool, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x50u);
    if (count < 2) return;

    GT_LOCAL(u32, text, 8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    const u32 option = script_object_088(game.rt, game.ctx, arguments + 4u);
    const u32 enabled = call_virtual(game, option, 0x3Cu, {option}).v0;

    GT_LOCAL(Object_08C19C20, record, 0xCu);
    Class_08CD0E18_construct(game, &record, text);
    set_bool_value(game, pointer_cast<Object_08C1A114>(&record), enabled != 0u ? 1u : 0u);
    const u32 answer = get_system_config_member_value(game, pointer_cast<Object_08C19BEC>(&record));

    GT_LOCAL(u32, value, 4u);
    adhoc_new_integer_object(game, address_of(value), answer);
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    Class_08CD0E18_destroy(game, &record);

    const u32 characters = text;
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): feeds the strings of two arguments to a scratch object; if it
// then yields text, that text is made into an object (0x08A6D2D4) and given as the result.
GT_FUNCTION(0x08A2C9A4u, MDynRes_setString, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x50u);
    if (count < 2) return;

    GT_LOCAL(u32, first_text, 0xCu);
    GT_LOCAL(u32, second_text, 0x10u);
    const u32 first = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, first, 0xCu, {address_of(first_text), first});
    const u32 second = script_object_088(game.rt, game.ctx, arguments + 4u);
    call_virtual(game, second, 0xCu, {address_of(second_text), second});

    GT_LOCAL(Object_08C1A21C, scratch, 0x14u);
    Class_08CD1D88_construct(game, &scratch, first_text);
    set_string_value(game, pointer_cast<Object_08C1A0F0>(&scratch), second_text);
    const u32 combined = get_dynres_string_member_value(game, pointer_cast<Object_08C1A0C4>(&scratch));
    if (combined != 0u) {
        GT_LOCAL(u32, text, 4u);
        GT_LOCAL(u32, value, 8u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), combined, frame.at(3u));
        StringObject_make(game, &value, &text);
        if (result != address_of(value)) gt_core_holder_reset(game, result, value);
        gt_core_holder_destroy(game, &value);
        const u32 characters = text;
        release_string_088(game.rt, game.ctx, characters, frame.at(2u));
    }
    Class_08CD1D88_destroy(game, &scratch);
    release_string_088(game.rt, game.ctx, second_text, frame.at(1u));
    release_string_088(game.rt, game.ctx, first_text, frame.at(0u));
}

// Script method (result holder, argument count, arguments): converts the strings of two arguments to values and, if the first
// value is not zero, gives what 0x08A44D9C builds from the two.
GT_FUNCTION(0x08A2CB48u, MDynRes_importBlob, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x60u);
    if (count < 2) return;

    GT_LOCAL(u32, first_text, 8u);
    const u32 first_object = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, first_object, 0xCu, {address_of(first_text), first_object});
    GT_LOCAL(Object_08C1A254, first_parser, 0x28u);
    Class_08CD1DA0_construct(game, &first_parser, first_text);
    const Ptr<Object_0880D054_2> first = get_dynres_blob_first_value(game, pointer_cast<Object_08C1A18C>(&first_parser));
    Class_08CD1DA0_destroy(game, &first_parser);

    GT_LOCAL(u32, second_text, 0xCu);
    const u32 second_object = script_object_088(game.rt, game.ctx, arguments + 4u);
    call_virtual(game, second_object, 0xCu, {address_of(second_text), second_object});
    GT_LOCAL(Object_08C1A28C, second_parser, 0x10u);
    Class_08CD1DB8_construct(game, &second_parser, second_text);
    const u32 second = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&second_parser));
    Class_08CD1DB8_destroy(game, &second_parser);

    if (first != 0u) {
        GT_LOCAL(u32, value, 4u);
        create_blob_holder_2(game, &value, first, second, 0u);
        if (result != address_of(value)) gt_core_holder_reset(game, result, value);
        gt_core_holder_destroy(game, &value);
    }

    const u32 second_characters = second_text;
    release_string_088(game.rt, game.ctx, second_characters, frame.at(1u));
    release_string_088(game.rt, game.ctx, first_text, frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a float (the
// second argument's virtual +0x54, or 0) and gives the float 0x08C1A13C reads from it.
GT_FUNCTION(0x08A2CCC8u, MDynRes_importFloat, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x60u);
    if (count <= 0) return;

    GT_LOCAL(u32, text, 8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    float amount = 0.0f;
    if (count >= 2) {
        const Ptr<Object_08A2CCC8_number> number = script_object_088(game.rt, game.ctx, arguments + 4u);
        amount = call_pointer(game, number->method_table->f54, {number}).f0;
    }

    GT_LOCAL(Object_08C1A39C, record, 0xCu);
    Class_08CD1DD0_construct(game, &record, text, amount);
    const float answer = get_float_value(game, pointer_cast<Object_08C1A13C>(&record));
    Class_08CD1DD0_destroy(game, &record);

    GT_LOCAL(u32, value, 4u);
    adhoc_new_float_object(game, address_of(value), answer);
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);

    const u32 characters = text;
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a flag (the
// second argument's virtual +0x3C, off when the count is 1) and gives the integer 0x08C19BEC reads from it.
GT_FUNCTION(0x08A2CDFCu, MDynRes_importBool, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x50u);
    if (count <= 0) return;

    GT_LOCAL(u32, text, 8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    u32 enabled = 0u;
    if (count != 1) {
        const u32 option = script_object_088(game.rt, game.ctx, arguments + 4u);
        enabled = call_virtual(game, option, 0x3Cu, {option}).v0 != 0u ? 1u : 0u;
    }

    GT_LOCAL(Object_08C1A348, record, 0xCu);
    Class_08CD1DE8_construct(game, &record, text, enabled);
    const u32 answer = get_system_config_member_value(game, pointer_cast<Object_08C19BEC>(&record));
    Class_08CD1DE8_destroy(game, &record);

    GT_LOCAL(u32, value, 4u);
    adhoc_new_integer_object(game, address_of(value), answer);
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);

    const u32 characters = text;
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): passes the first argument's string through a scratch object; if it
// yields text, that text is made into an object (0x08A6D2D4) and given as the result.
GT_FUNCTION(0x08A2CF30u, MDynRes_importString, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;

    GT_LOCAL(u32, input, 0xCu);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {address_of(input), source});

    GT_LOCAL(Object_08C1A21C, scratch, 0x10u);
    Class_08CD1D88_construct(game, &scratch, input);
    const u32 converted = get_dynres_string_member_value(game, pointer_cast<Object_08C1A0C4>(&scratch));
    Class_08CD1D88_destroy(game, &scratch);
    if (converted != 0u) {
        GT_LOCAL(u32, text, 4u);
        GT_LOCAL(u32, value, 8u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), converted, frame.at(2u));
        StringObject_make(game, &value, &text);
        if (result != address_of(value)) gt_core_holder_reset(game, result, value);
        gt_core_holder_destroy(game, &value);
        const u32 characters = text;
        release_string_088(game.rt, game.ctx, characters, frame.at(1u));
    }
    release_string_088(game.rt, game.ctx, input, frame.at(0u));
}

// Script method (result holder, -, argument count, arguments): with two or more, calls 0x08B31000 on a service with one value
// from the first argument (virtual +0x3C) and two from the object built at arguments + 4, and gives its answer as a bool.
GT_FUNCTION(0x08A30468u, MPDINetwork_updateAdHocMatchingSharedObject, Void, (Game &game, u32 result, u32, s32 count, Ptr<Object_08A30468_3> arguments)) {
    GT_FRAME(0x30u);
    if (count < 2) return;

    GT_LOCAL(u32, target, 4u);
    hByteData_holder_from(game, &target, arguments + 4u);
    const Ptr<Object_08B2F44C> service = func_08B09A04(game, g_pdi_network);

    const u32 first = arguments->shared_object;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 key = call_virtual(game, first, 0x3Cu, {first}).v0;

    u32 object = target;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<u8> field_dc = call_virtual(game, object, 0xDCu, {object, 0u}).v0;

    object = target;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field_d8 = call_virtual(game, object, 0xD8u, {object}).v0;

    const u32 answer = update_shared_object(game, service, key, field_dc, field_d8);
    GT_LOCAL(u32, value, 0u);
    adhoc_new_bool_object(game, address_of(value), answer);
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    gt_core_holder_destroy(game, &target);
}

// Appends `length` bytes of `source` to a fixed text buffer (enabled byte at +0, used size at +4, characters at +8) and
// terminates it. Returns 0 when it fills up (the last byte, +0x407, is zeroed), otherwise 1.
GT_FUNCTION(0x08A322A8u, append_to_text_buffer, Void, (Game &game, Ptr<Object_08A322A8> buffer, Ptr<u8> source, s32 length)) {
    if (buffer->f0 == 0u) {
        return;
    }

    u32 used = buffer->used_length;
    if (length > 0) {
        s32 index = 0;
        do {
            if (signed_of(used) >= 0x3FF) {
                buffer->null_terminator = 0u;
                return;
            }
            buffer->text[used] = source[index];
            ++index;
            ++used;
            buffer->used_length = used;
        } while (index != length);
    }
    buffer->text[used] = 0u;
}

} // namespace gt::game
