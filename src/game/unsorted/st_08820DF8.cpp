// Structured rewrites of functions from 08820DF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0882.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08820DF8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (the shared empty string is left alone).
static void release_string_705(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

} // namespace st_08820DF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08820DF8;

// Debug dump of the record in a0: builds an object at sp + 0x28 and fills it according to the record's first word
// (2, 3: a member's value; 4, 5: the +4 word; 0x20: the sub-record's name, +8/+0xC, optional data and +4).
GT_FUNCTION(0x08820DF8u, func_08820DF8, Word, (Game &game, Ptr<Object_08820DF8> record)) {
    u32 result = 0u;
    Frame frame(game, 0x60u);
    if ((result = func_08820B14(game)) == 0u) return result;
    if ((result = func_08820AC0(game)) == 0u) return result;
    const u32 dump = frame.at(0x28u);
    func_08A98C1C(game, dump, 8u);

    const u32 kind = record->f0;
    if (kind >= 0x21u) {
    } else {
        switch (kind) {
        case 2u: {
            const Ptr<Object_088D45D8_1> member = record->f14;
            const Ptr<Object_08820DF8_object> object = word(game, dump);
            const u32 value = member->f0[0u].f0;
            const u32 target = object->f14;
            const u32 holder = frame.at(0x24u);
            adhoc_new_integer_object(game, holder, value);
            if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
            gt_core_holder_destroy(game, holder);
            func_08820D1C(game, 0x08C99418u, dump);
            break;
        }
        case 3u: {
            const Ptr<Object_08820DF8_object_v2> object = word(game, dump);
            const Ptr<Object_088D45D8_1> value = record->f14;
            const u32 target = object->f14;
            const u32 holder = frame.at(0x20u);
            func_08A2DCE0(game, holder, value);
            if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
            gt_core_holder_destroy(game, holder);
            func_08820D1C(game, 0x08C9942Cu, dump);
            break;
        }
        case 4u: {
            const Ptr<Object_08820DF8_object_v3> object = word(game, dump);
            const Ptr<u8> value = record->f4;
            const u32 target = object->f14;
            const u32 text = frame.at(0x10u);
            const u32 holder = frame.at(0x14u);
            func_08B85EB8(game, text, value, frame.at(0x04u));
            func_08A6D2D4(game, holder, text);
            if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
            gt_core_holder_destroy(game, holder);
            const u32 characters = word(game, text);
            release_string_705(game.rt, game.ctx, characters, frame.at(0x01u));
            func_08820D1C(game, 0x08C99558u, dump);
            break;
        }
        case 5u: {
            const Ptr<Object_08820DF8_object_v4> object = word(game, dump);
            const Ptr<u8> value = record->f4;
            const u32 target = object->f14;
            const u32 text = frame.at(0x08u);
            const u32 holder = frame.at(0x0Cu);
            func_08B85EB8(game, text, value, frame.at(0x03u));
            func_08A6D2D4(game, holder, text);
            if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
            gt_core_holder_destroy(game, holder);
            const u32 characters = word(game, text);
            release_string_705(game.rt, game.ctx, characters, frame.at(0x00u));
            func_08820D1C(game, 0x08C99564u, dump);
            break;
        }
        case 0x20u: {
            const Ptr<Object_088D45D8_1> sub = record->f14;
            const u32 name = frame.at(0x2Cu);
            put(game, name, 0x08D74FD0u + 0xCu);
            const u32 sub_kind = sub->f0[0u].f0;
            Ptr<u8> literal = 0u;
            u32 length = 0u;
            switch (sub_kind) {
            case 1u: literal = 0x08C9943Cu; length = 0x14u; break;
            case 2u: literal = 0x08C99454u; length = 0x16u; break;
            case 3u: literal = 0x08C9946Cu; length = 0x14u; break;
            case 4u: literal = 0x08C99484u; length = 0x13u; break;
            case 5u: literal = 0x08C99498u; length = 0x15u; break;
            case 6u: literal = 0x08C994B0u; length = 0x15u; break;
            case 7u: literal = 0x08C994C8u; length = 0x1Au; break;
            case 8u: literal = 0x08C994E4u; length = 0x16u; break;
            case 10u: literal = 0x08C994FCu; length = 0x12u; break;
            case 11u: literal = 0x08C99510u; length = 0x13u; break;
            case 13u: literal = 0x08C99524u; length = 0x1Au; break;
            case 14u: literal = 0x08C99540u; length = 0x14u; break;
            default: break;
            }
            if (literal == 0u) break;
            func_08B8A4C0(game, name, literal, length);

            Ptr<Object_08820DF8_object_v5> object = word(game, dump);
            const u32 low = sub->f0[0u].f8;
            const u32 high = sub->f0[0u].fC;
            u32 target = object->f14;
            const u32 long_holder = frame.at(0x1Cu);
            adhoc_new_long_object(game, long_holder, 0u, low, high);
            if (target != long_holder) gt_core_holder_reset(game, target, word(game, long_holder));
            gt_core_holder_destroy(game, long_holder);

            const s32 size = signed_of(sub->f10);
            if (size > 0) {
                const Ptr<Object_0880D054_2> data = func_08B2B5E0(game, static_cast<u32>(size));
                gt_libc_memcpy(game, data, sub->f14, sub->f10);
                const u32 data_holder = frame.at(0x30u);
                func_08A44D9C(game, data_holder, data, sub->f10, 1u);
                object = word(game, dump);
                target = object->f14 + 4u;
                if (target != data_holder) gt_core_holder_reset(game, target, word(game, data_holder));
                gt_core_holder_destroy(game, data_holder);
            }

            object = word(game, dump);
            const u32 value = sub->f0[0u].f4;
            target = object->f14 + 8u;
            const u32 holder = frame.at(0x18u);
            adhoc_new_integer_object(game, holder, value);
            if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
            gt_core_holder_destroy(game, holder);
            func_08820D1C(game, word(game, name), dump);
            release_string_705(game.rt, game.ctx, word(game, name), frame.at(0x02u));
            break;
        }
        default: break;
        }
    }
    return gt_core_holder_destroy(game, dump);
}

// Length of the zero-terminated 16-bit string at a0.
GT_FUNCTION(0x088212D0u, func_088212D0, Word, (Game &game, Ptr<u16> text)) {
    u32 length = 0u;
    while (text[length] != 0u) ++length;
    return length;
}

// Calls 0x08824718 with (1, 0xFFFF).
GT_FUNCTION(0x08824768u, func_08824768, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return func_08824718(game, 1u, 0xFFFFu);
}

// Calls 0x0882506C with the object held in the global at 0x08CE2B34.
GT_FUNCTION(0x088257FCu, func_088257FC, Word, (Game &game)) {
    return func_0882506C(game, word(game, 0x08CE2B34u));
}

// Calls 0x08829370 with (1, 0xFFFF).
GT_FUNCTION(0x08829440u, func_08829440, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return func_08829370(game, 1u, 0xFFFFu);
}

// Calls 0x08829370 with (0, 0xFFFF).
GT_FUNCTION(0x0882944Cu, func_0882944C, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return func_08829370(game, 0u, 0xFFFFu);
}

// Gets a value object from 0x088297A8, converts its content and hands it through 0x0885EE58 to 0x088936D4.
GT_FUNCTION(0x08829B34u, MOrganizer_fetchRaceDisplay, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    func_088297A8(game, holder, a1);
    const Ptr<Object_0881B068> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, holder);
    const Ptr<Object_088936D4> next = func_0885EE58(game, converted);
    return func_088936D4(game, next);
}

// Gets the value object for the key in a1, converts its content and passes it to 0x0885E758 with two zeros.
GT_FUNCTION(0x08829C4Cu, MOrganizer_clearEventCallback, Void, (Game &game, u32, u32 key)) {
    Frame frame(game, 0x20u);
    func_08829598(game, 0u);
    func_08829604(game, 0u);
    const u32 holder = frame.at(0u);
    func_088297A8(game, holder, key);
    const Ptr<Object_0881B068> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, holder);
    func_0885E758(game, converted, 0u, 0u);
}

// Calls 0x0882C2A8 with the object held in the global at 0x08CE2B54.
GT_FUNCTION(0x0882D3D8u, func_0882D3D8, Word, (Game &game)) {
    return func_0882C2A8(game, word(game, 0x08CE2B54u));
}

// Formats the text in a1 with the values of the six objects held in the array at a3 (only when a2 >= 6), then replaces
// the holder in a0 with a new integer object of value 1.
GT_FUNCTION(0x0882E624u, MOrganizer_startVehiclePitWork, Void, (Game &game, u32 destination, u32 text, s32 count, Ptr<u32> holders)) {
    Frame frame(game, 0x30u);
    if (count < 6) return;
    const auto value_of = [&](u32 index) {
        const u32 object = holders[index];
        if (object == 0u) gt_core_null_object_check(game);
        return call_virtual(game, object, 0x3Cu, {object}).v0;
    };
    const u32 first = value_of(0u);
    const u32 values = frame.at(8u);
    put8(game, frame.at(9u), value_of(1u));
    put8(game, frame.at(0xAu), value_of(2u));
    put8(game, frame.at(0xBu), value_of(3u));
    put16(game, frame.at(0xCu), value_of(4u));
    put16(game, frame.at(0xEu), value_of(5u));

    const u32 pattern = frame.at(4u);
    func_088297A8(game, pattern, text);
    const Ptr<Object_0881B068> object = word(game, pattern);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08860AD0> converted = func_088294D0(game, object);
    func_08860AD8(game, converted, first, values);
    gt_core_holder_destroy(game, pattern);

    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, 1u);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Stores into the holder in a0 a new bool object made from what 0x08862BF8 says about the current value object.
GT_FUNCTION(0x08833B90u, MOrganizer_startReplayWithCurrentRace, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 source = frame.at(4u);
    func_088297A8(game, source, a1);
    const Ptr<Object_0881B068> object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08862A90> converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, source);
    const u32 flag = func_08862BF8(game, converted);
    const u32 result = frame.at(0u);
    adhoc_new_bool_object(game, result, flag);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    return gt_core_holder_destroy(game, result);
}

// Like 0x08833B90, but the flag comes from 0x088DE9CC applied to what 0x0885EDF8 returns; the source object is
// destroyed last.
GT_FUNCTION(0x08833CACu, MOrganizer_isOnline, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 source = frame.at(0u);
    const u32 result = frame.at(4u);
    func_088297A8(game, source, a1);
    const Ptr<Object_0881B068> object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> converted = func_088294D0(game, object);
    const Ptr<Object_08865F04_2> subject = func_0885EDF8(game, converted);
    const u32 flag = func_088DE9CC(game, subject);
    adhoc_new_bool_object(game, result, flag);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, source);
}

} // namespace gt::game
