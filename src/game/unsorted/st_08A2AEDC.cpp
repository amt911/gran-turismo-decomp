// Structured rewrites of functions from 08A2AEDC on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC140u});
    return object;
}

// Drops one use of a shared string (its characters at `text`, its header 0xC before); the empty string is never freed.
static void release_string_088(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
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
    Frame frame(game, 0x50u);
    if (count < 2) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {text, source});
    const u32 number = script_object_088(game.rt, game.ctx, arguments + 4u);
    const float amount = call_slot(game, number, 0x54u, {number}).f0;

    const u32 record = frame.at(0xCu);
    func_08C1A1E4(game, record, word(game, text));
    func_08C1A168(game, record, amount);
    const float answer = func_08C1A13C(game, record);

    const u32 value = frame.at(4u);
    adhoc_new_float_object(game, value, answer);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    func_08C1A2C4(game, record);

    const u32 characters = word(game, text);
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): with two arguments, builds a record from the first one's string,
// sets a flag on it from the second one (virtual +0x3C) and gives the integer 0x08C19BEC reads back.
GT_FUNCTION(0x08A2C87Cu, MDynRes_setBool, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x50u);
    if (count < 2) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {text, source});
    const u32 option = script_object_088(game.rt, game.ctx, arguments + 4u);
    const u32 enabled = call_virtual(game, option, 0x3Cu, {option}).v0;

    const u32 record = frame.at(0xCu);
    func_08C19C20(game, record, word(game, text));
    func_08C1A114(game, record, enabled != 0u ? 1u : 0u);
    const u32 answer = func_08C19BEC(game, record);

    const u32 value = frame.at(4u);
    adhoc_new_integer_object(game, value, answer);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    func_08C19C60(game, record);

    const u32 characters = word(game, text);
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): feeds the strings of two arguments to a scratch object; if it
// then yields text, that text is made into an object (0x08A6D2D4) and given as the result.
GT_FUNCTION(0x08A2C9A4u, MDynRes_setString, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x50u);
    if (count < 2) return;

    const u32 first_text = frame.at(0xCu);
    const u32 second_text = frame.at(0x10u);
    const u32 first = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, first, 0xCu, {first_text, first});
    const u32 second = script_object_088(game.rt, game.ctx, arguments + 4u);
    call_virtual(game, second, 0xCu, {second_text, second});

    const u32 scratch = frame.at(0x14u);
    func_08C1A21C(game, scratch, word(game, first_text));
    func_08C1A0F0(game, scratch, word(game, second_text));
    const Ptr<u8> combined = func_08C1A0C4(game, scratch);
    if (combined != 0u) {
        const u32 text = frame.at(4u);
        const u32 value = frame.at(8u);
        func_08B85EB8(game, text, combined, frame.at(3u));
        func_08A6D2D4(game, value, text);
        if (result != value) gt_core_holder_reset(game, result, word(game, value));
        gt_core_holder_destroy(game, value);
        const u32 characters = word(game, text);
        release_string_088(game.rt, game.ctx, characters, frame.at(2u));
    }
    func_08C1A2D4(game, scratch);
    release_string_088(game.rt, game.ctx, word(game, second_text), frame.at(1u));
    release_string_088(game.rt, game.ctx, word(game, first_text), frame.at(0u));
}

// Script method (result holder, argument count, arguments): converts the strings of two arguments to values and, if the first
// value is not zero, gives what 0x08A44D9C builds from the two.
GT_FUNCTION(0x08A2CB48u, MDynRes_importBlob, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x60u);
    if (count < 2) return;

    const u32 first_text = frame.at(8u);
    const u32 first_object = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, first_object, 0xCu, {first_text, first_object});
    const u32 first_parser = frame.at(0x28u);
    func_08C1A254(game, first_parser, word(game, first_text));
    const Ptr<Object_0880D054_2> first = func_08C1A18C(game, first_parser);
    func_08C1A2E4(game, first_parser);

    const u32 second_text = frame.at(0xCu);
    const u32 second_object = script_object_088(game.rt, game.ctx, arguments + 4u);
    call_virtual(game, second_object, 0xCu, {second_text, second_object});
    const u32 second_parser = frame.at(0x10u);
    func_08C1A28C(game, second_parser, word(game, second_text));
    const u32 second = func_08C1A1B8(game, second_parser);
    func_08C1A2F4(game, second_parser);

    if (first != 0u) {
        const u32 value = frame.at(4u);
        func_08A44D9C(game, value, first, second, 0u);
        if (result != value) gt_core_holder_reset(game, result, word(game, value));
        gt_core_holder_destroy(game, value);
    }

    const u32 second_characters = word(game, second_text);
    release_string_088(game.rt, game.ctx, second_characters, frame.at(1u));
    release_string_088(game.rt, game.ctx, word(game, first_text), frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a float (the
// second argument's virtual +0x54, or 0) and gives the float 0x08C1A13C reads from it.
GT_FUNCTION(0x08A2CCC8u, MDynRes_importFloat, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x60u);
    if (count <= 0) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {text, source});
    float amount = 0.0f;
    if (count >= 2) {
        const Ptr<Object_08A2CCC8_number> number = script_object_088(game.rt, game.ctx, arguments + 4u);
        amount = call_pointer(game, number->f0->f54, {number}).f0;
    }

    const u32 record = frame.at(0xCu);
    func_08C1A4B8(game, record, word(game, text), amount);
    const float answer = func_08C1A13C(game, record);
    func_08C1A39C(game, record);

    const u32 value = frame.at(4u);
    adhoc_new_float_object(game, value, answer);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);

    const u32 characters = word(game, text);
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a flag (the
// second argument's virtual +0x3C, off when the count is 1) and gives the integer 0x08C19BEC reads from it.
GT_FUNCTION(0x08A2CDFCu, MDynRes_importBool, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x50u);
    if (count <= 0) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {text, source});
    u32 enabled = 0u;
    if (count != 1) {
        const u32 option = script_object_088(game.rt, game.ctx, arguments + 4u);
        enabled = call_virtual(game, option, 0x3Cu, {option}).v0 != 0u ? 1u : 0u;
    }

    const u32 record = frame.at(0xCu);
    func_08C1A538(game, record, word(game, text), enabled);
    const u32 answer = func_08C19BEC(game, record);
    func_08C1A348(game, record);

    const u32 value = frame.at(4u);
    adhoc_new_integer_object(game, value, answer);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);

    const u32 characters = word(game, text);
    release_string_088(game.rt, game.ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): passes the first argument's string through a scratch object; if it
// yields text, that text is made into an object (0x08A6D2D4) and given as the result.
GT_FUNCTION(0x08A2CF30u, MDynRes_importString, Void, (Game &game, u32 result, s32 count, u32 arguments)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;

    const u32 input = frame.at(0xCu);
    const u32 source = script_object_088(game.rt, game.ctx, arguments);
    call_virtual(game, source, 0xCu, {input, source});

    const u32 scratch = frame.at(0x10u);
    func_08C1A21C(game, scratch, word(game, input));
    const Ptr<u8> converted = func_08C1A0C4(game, scratch);
    func_08C1A2D4(game, scratch);
    if (converted != 0u) {
        const u32 text = frame.at(4u);
        const u32 value = frame.at(8u);
        func_08B85EB8(game, text, converted, frame.at(2u));
        func_08A6D2D4(game, value, text);
        if (result != value) gt_core_holder_reset(game, result, word(game, value));
        gt_core_holder_destroy(game, value);
        const u32 characters = word(game, text);
        release_string_088(game.rt, game.ctx, characters, frame.at(1u));
    }
    release_string_088(game.rt, game.ctx, word(game, input), frame.at(0u));
}

// Script method (result holder, -, argument count, arguments): with two or more, calls 0x08B31000 on a service with one value
// from the first argument (virtual +0x3C) and two from the object built at arguments + 4, and gives its answer as a bool.
GT_FUNCTION(0x08A30468u, MPDINetwork_updateAdHocMatchingSharedObject, Void, (Game &game, u32 result, u32, s32 count, Ptr<Object_08A30468_3> arguments)) {
    Frame frame(game, 0x30u);
    if (count < 2) return;

    const u32 target = frame.at(4u);
    func_08A94DA0(game, target, arguments + 4u);
    const Ptr<Object_08B2F44C> service = func_08B09A04(game, word(game, 0x08CF6648u));

    const u32 first = arguments->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 key = call_virtual(game, first, 0x3Cu, {first}).v0;

    u32 object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<u8> field_dc = call_virtual(game, object, 0xDCu, {object, 0u}).v0;

    object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field_d8 = call_virtual(game, object, 0xD8u, {object}).v0;

    const u32 answer = func_08B31000(game, service, key, field_dc, field_d8);
    const u32 value = frame.at(0u);
    adhoc_new_bool_object(game, value, answer);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, target);
}

// Appends `length` bytes of `source` to a fixed text buffer (enabled byte at +0, used size at +4, characters at +8) and
// terminates it. Returns 0 when it fills up (the last byte, +0x407, is zeroed), otherwise 1.
GT_FUNCTION(0x08A322A8u, func_08A322A8, Void, (Game &game, Ptr<Object_08A322A8> buffer, Ptr<u8> source, s32 length)) {
    if (buffer->f0 == 0u) {
        return;
    }

    u32 used = buffer->f4;
    if (length > 0) {
        s32 index = 0;
        do {
            if (signed_of(used) >= 0x3FF) {
                buffer->f407 = 0u;
                return;
            }
            buffer->f8[used] = source[index];
            ++index;
            ++used;
            buffer->f4 = used;
        } while (index != length);
    }
    buffer->f8[used] = 0u;
}

} // namespace gt::game
