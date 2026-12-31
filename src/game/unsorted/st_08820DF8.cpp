// Structured rewrites of functions from 08820DF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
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
    if (header == &g_empty_string_sentinel) return;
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
GT_FUNCTION(0x08820DF8u, post_record_event, Word, (Game &game, Ptr<Object_08820DF8> record)) {
    u32 result = 0u;
    GT_FRAME(0x60u);
    if ((result = get_first_event_callback(game)) == 0u) return result;
    if ((result = get_second_event_callback(game)) == 0u) return result;
    GT_LOCAL(u32, dump, 0x28u);
    ArrayObject_make(game, &dump, 8u);

    const u32 kind = record->kind;
    if (kind >= 0x21u) {
    } else {
        switch (kind) {
        case 2u: {
            const Ptr<Object_088D45D8_1> member = record->member;
            const Ptr<Object_08820DF8_object> object = dump;
            const u32 value = member->members[0u].f0;
            const u32 target = object->f14;
            GT_LOCAL(u32, holder, 0x24u);
            adhoc_new_integer_object(game, address_of(holder), value);
            if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
            gt_core_holder_destroy(game, &holder);
            post_event_to_callbacks(game, text_08C99418, address_of(dump));
            break;
        }
        case 3u: {
            const Ptr<Object_08820DF8_object_v2> object = dump;
            const Ptr<Object_088D45D8_1> value = record->member;
            const u32 target = object->f14;
            GT_LOCAL(u32, holder, 0x20u);
            mPDINetworkUserId_new_object_for(game, &holder, value);
            if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
            gt_core_holder_destroy(game, &holder);
            post_event_to_callbacks(game, text_08C9942C, address_of(dump));
            break;
        }
        case 4u: {
            const Ptr<Object_08820DF8_object_v3> object = dump;
            const u32 value = record->f4;
            const u32 target = object->f14;
            GT_LOCAL(u32, text, 0x10u);
            GT_LOCAL(u32, holder, 0x14u);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), value, frame.at(0x04u));
            StringObject_make(game, &holder, &text);
            if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
            gt_core_holder_destroy(game, &holder);
            const u32 characters = text;
            release_string_705(game.rt, game.ctx, characters, frame.at(0x01u));
            post_event_to_callbacks(game, text_08C99558, address_of(dump));
            break;
        }
        case 5u: {
            const Ptr<Object_08820DF8_object_v4> object = dump;
            const u32 value = record->f4;
            const u32 target = object->f14;
            GT_LOCAL(u32, text, 8u);
            GT_LOCAL(u32, holder, 0xCu);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), value, frame.at(0x03u));
            StringObject_make(game, &holder, &text);
            if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
            gt_core_holder_destroy(game, &holder);
            const u32 characters = text;
            release_string_705(game.rt, game.ctx, characters, frame.at(0x00u));
            post_event_to_callbacks(game, text_08C99564, address_of(dump));
            break;
        }
        case 0x20u: {
            const Ptr<Object_088D45D8_1> sub = record->member;
            GT_LOCAL(u32, name, 0x2Cu);
            name = &g_empty_string_table;
            const u32 sub_kind = sub->members[0u].f0;
            Ptr<u8> literal = 0u;
            u32 length = 0u;
            switch (sub_kind) {
            case 1u: literal = text_08C9943C; length = 0x14u; break;
            case 2u: literal = text_08C99454; length = 0x16u; break;
            case 3u: literal = text_08C9946C; length = 0x14u; break;
            case 4u: literal = text_08C99484; length = 0x13u; break;
            case 5u: literal = text_08C99498; length = 0x15u; break;
            case 6u: literal = text_08C994B0; length = 0x15u; break;
            case 7u: literal = text_08C994C8; length = 0x1Au; break;
            case 8u: literal = text_08C994E4; length = 0x16u; break;
            case 10u: literal = text_08C994FC; length = 0x12u; break;
            case 11u: literal = text_08C99510; length = 0x13u; break;
            case 13u: literal = text_08C99524; length = 0x1Au; break;
            case 14u: literal = text_08C99540; length = 0x14u; break;
            default: break;
            }
            if (literal == 0u) break;
            assign_chars(game, &name, literal, length);

            Ptr<Object_08820DF8_object_v5> object = dump;
            const u32 low = sub->members[0u].f8;
            const u32 high = sub->members[0u].fC;
            u32 target = object->f14;
            GT_LOCAL(u32, long_holder, 0x1Cu);
            adhoc_new_long_object(game, &long_holder, 0u, low, high);
            if (target != address_of(long_holder)) gt_core_holder_reset(game, target, long_holder);
            gt_core_holder_destroy(game, &long_holder);

            const s32 size = signed_of(sub->size);
            if (size > 0) {
                const Ptr<Object_0880D054_2> data = allocate_with_retry(game, static_cast<u32>(size));
                gt_libc_memcpy(game, data, sub->source_data, sub->size);
                GT_LOCAL(u32, data_holder, 0x30u);
                create_blob_holder_2(game, &data_holder, data, sub->size, 1u);
                object = dump;
                target = object->f14 + 4u;
                if (target != address_of(data_holder)) gt_core_holder_reset(game, target, data_holder);
                gt_core_holder_destroy(game, &data_holder);
            }

            object = dump;
            const u32 value = sub->members[0u].f4;
            target = object->f14 + 8u;
            GT_LOCAL(u32, holder, 0x18u);
            adhoc_new_integer_object(game, address_of(holder), value);
            if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
            gt_core_holder_destroy(game, &holder);
            post_event_to_callbacks(game, name, address_of(dump));
            release_string_705(game.rt, game.ctx, name, frame.at(0x02u));
            break;
        }
        default: break;
        }
    }
    return gt_core_holder_destroy(game, &dump);
}

// Length of the zero-terminated 16-bit string at a0.
GT_FUNCTION(0x088212D0u, get_wide_string_length, Word, (Game &game, Ptr<u16> text)) {
    u32 length = 0u;
    while (text[length] != 0u) ++length;
    return length;
}

// Calls 0x08824718 with (1, 0xFFFF).
GT_FUNCTION(0x08824768u, mRaceOperator_enlist_at_start, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return mRaceOperator_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x0882506C with the object held in the global at 0x08CE2B34.
GT_FUNCTION(0x088257FCu, mRaceOperator_fill_class, Word, (Game &game)) {
    return mRaceOperator_register_members(game, g_mraceoperator_class);
}

// Calls 0x08829370 with (1, 0xFFFF).
GT_FUNCTION(0x08829440u, mOrganizer_enlist_at_start, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return mOrganizer_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08829370 with (0, 0xFFFF).
GT_FUNCTION(0x0882944Cu, mOrganizer_enlist_at_end, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return mOrganizer_enlist_class(game, 0u, 0xFFFFu);
}

// Gets a value object from 0x088297A8, converts its content and hands it through 0x0885EE58 to 0x088936D4.
GT_FUNCTION(0x08829B34u, MOrganizer_fetchRaceDisplay, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    mOrganizer_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, &holder);
    const Ptr<Object_088936D4> next = func_0885EE58(game, converted);
    return func_088936D4(game, next);
}

// Gets the value object for the key in a1, converts its content and passes it to 0x0885E758 with two zeros.
GT_FUNCTION(0x08829C4Cu, MOrganizer_clearEventCallback, Void, (Game &game, u32, u32 key)) {
    GT_FRAME(0x20u);
    set_first_event_callback_2(game, 0u);
    set_second_event_callback_2(game, 0u);
    GT_LOCAL(u32, holder, 0u);
    mOrganizer_holder_from(game, &holder, key);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, &holder);
    func_0885E758(game, converted, 0u, 0u);
}

// Calls 0x0882C2A8 with the object held in the global at 0x08CE2B54.
GT_FUNCTION(0x0882D3D8u, mOrganizer_fill_class, Word, (Game &game)) {
    return mOrganizer_register_members(game, g_morganizer_class);
}

// Formats the text in a1 with the values of the six objects held in the array at a3 (only when a2 >= 6), then replaces
// the holder in a0 with a new integer object of value 1.
GT_FUNCTION(0x0882E624u, MOrganizer_startVehiclePitWork, Void, (Game &game, u32 destination, u32 text, s32 count, Ptr<u32> holders)) {
    GT_FRAME(0x30u);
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

    GT_LOCAL(u32, pattern, 4u);
    mOrganizer_holder_from(game, &pattern, text);
    const Ptr<Object_0881B068> object = pattern;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08860AD0> converted = func_088294D0(game, object);
    set_slot_entry_from_block(game, converted, first, values);
    gt_core_holder_destroy(game, &pattern);

    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), 1u);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);
}

// Stores into the holder in a0 a new bool object made from what 0x08862BF8 says about the current value object.
GT_FUNCTION(0x08833B90u, MOrganizer_startReplayWithCurrentRace, Word, (Game &game, u32 destination, u32 context)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, source, 4u);
    mOrganizer_holder_from(game, &source, context);
    const Ptr<Object_0881B068> object = source;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08862A90> converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, &source);
    const u32 flag = start_matching_replay(game, converted);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_bool_object(game, address_of(result), flag);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &result);
}

// Like 0x08833B90, but the flag comes from 0x088DE9CC applied to what 0x0885EDF8 returns; the source object is
// destroyed last.
GT_FUNCTION(0x08833CACu, MOrganizer_isOnline, Word, (Game &game, u32 destination, u32 context)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, source, 0u);
    GT_LOCAL(u32, result, 4u);
    mOrganizer_holder_from(game, &source, context);
    const Ptr<Object_0881B068> object = source;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> converted = func_088294D0(game, object);
    const Ptr<Object_08865F04_2> subject = func_0885EDF8(game, converted);
    const u32 flag = is_online_link_ready(game, subject);
    adhoc_new_bool_object(game, address_of(result), flag);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &source);
}

} // namespace gt::game
