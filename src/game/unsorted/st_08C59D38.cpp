// Structured rewrites of functions from 08C59D38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C59D38 {

using namespace gt::game::structured;

namespace {

// Calls the method at `slot` of the object's vtable with a copy of the record (word + tag byte). v0 is the method's result;
// v1 is the stack word whose low byte is the low byte of the method's v1.
static void call_on_record_210(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 option, u32 extra) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4), option, extra});
    put8(rt, frame.at(4u), result.v1);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

// The current character of a stream buffer read at `position`: that byte while it is before the end, else virtual +0x24.
static u32 peek_210(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 position) {
    if (position < word(rt, stream + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, stream, 0x24u, {stream});
}

// Drops one reference to the shared string whose text is at `data` (the shared empty one at 0x08D77498 is left alone).
static void release_string_210(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08C74884u, {header, scratch});
}

} // namespace

} // namespace st_08C59D38
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C59D38;

// sprintf(a0 = buffer, a2 = format, t3, format_value as left, t0, t1) with locale category 4 switched to "C" for the call.
static u32 format_in_c_locale_210(Game &game, u32 buffer, u32 format, u32 format_value, u32 third_value, u32 fourth_value, u32 first_value) {
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    u32 saved_locale = 0u;
    const u32 locale = set_name_if_known(game, 4u, 0u);
    if (gt_libc_strcmp(game, locale, table_08CB5818) != 0u) {
        const u32 length = gt_libc_strlen(game, locale);
        saved_locale = static_cast<u32>(operator_new_array(game, length + 1u));
        libc_strcpy(game, saved_locale, locale);
        set_name_if_known(game, 4u, table_08CB5818);
    }
    const u32 written = gt_libc_sprintf(game, buffer, format, first_value, format_value, third_value, fourth_value);
    if (saved_locale != 0u) {
        set_name_if_known(game, 4u, saved_locale);
        operator_delete_array(game, saved_locale);
    }
    return written;
}

// Calls 0x08C5942C(base, signed byte `separator`, groups, group_count, step, *slot + step), then stores its result minus
// `base` at *slot and returns it.
GT_FUNCTION(0x08C59E34u, group_digits_and_get_length, Word, (Game &game, Ptr<Object_08B659B4>, u32 groups, u32 group_count, u32 separator, Ptr<Object_08B659B4>, u32 base, Ptr<u8> step, Ptr<Object_08C59E34_7> slot)) {
    const u32 source_length = slot->source_length;
    const u32 signed_separator = static_cast<u32>(static_cast<s32>(static_cast<s8>(separator)));
    GT_FRAME(0x10u);
    const u32 output_end = insert_digit_separators(game, base, signed_separator, groups, group_count, step, source_length + step);
    const u32 output_length = output_end - base;
    slot->source_length = output_length;
    return output_length;
}

// Calls 0x08C5F3E4(state, fill as a signed byte, destination, source, width, *length, 1) and then stores width in *length.
GT_FUNCTION(0x08C5F858u, write_padded_number_set_length, Word, (Game &game, u32, u32 fill, u32 width, Ptr<Object_08B659B4> state, Ptr<u8> destination, Ptr<u8> source, Ptr<Object_08C5F858_6> length)) {
    const u32 fill_character = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill)));
    GT_FRAME(0x10u);
    const u32 result = write_padded_number(game, state, fill_character, destination, source, width, length->length, 1u);
    length->length = width;
    return result;
}

// Locale-aware comparison (-1, 0, 1) of the ranges [range_begin, range_end) and [a3, t0) with the collator in a0: both are copied into
// strings and compared one NUL-terminated piece at a time.
GT_FUNCTION(0x08C6EE0Cu, Collate_do_compare, Word, (Game &game, u32 collator, Ptr<u8> range_begin, u32 range_end, Ptr<u8> second_begin, u32 second_end)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    construct_string_for_collation(game, &local_4, range_begin, range_end, frame.at(3u));
    construct_string_for_collation(game, &local_8, second_begin, second_end, frame.at(2u));
    Ptr<u8> left = local_4;
    Ptr<u8> right = local_8;
    const u32 left_end = left + word(game, left - 0xCu);
    const u32 right_end = right + word(game, right - 0xCu);
    u32 order;
    while (true) {
        order = compare_strings_sign(game, collator, left, right);
        if (order != 0u) break;
        left += gt_libc_strlen(game, left);
        const Ptr<Object_08C6EE0C_right_stop> right_stop = right + gt_libc_strlen(game, right);
        if (left == left_end) {
            if (right_stop != right_end) order = 0xFFFFFFFFu;
            break;
        }
        if (right_stop == right_end) {
            order = 1u;
            break;
        }
        ++left;
        right = address_of(right_stop->f1);
    }
    release_string_210(game.rt, game.ctx, local_8, frame.at(1u));
    release_string_210(game.rt, game.ctx, local_4, frame.at(0u));
    return order;
}

// sprintf into a0 with the format in a2 and the values in t3, format_value, t0, t1, done under the "C" locale.
GT_FUNCTION(0x08C6F250u, format_in_c_locale, Word, (Game &game, u32 buffer, u32, u32 format, u32 format_value, u32 third_value, u32 fourth_value, u32, u32 first_value)) {
    return format_in_c_locale_210(game, buffer, format, format_value, third_value, fourth_value, first_value);
}

// A second copy of 0x08C6F250: sprintf into a0 with the format in a2, done under the "C" locale.
GT_FUNCTION(0x08C6F354u, format_in_c_locale_2, Word, (Game &game, u32 buffer, u32, u32 format, u32 format_value, u32 third_value, u32 fourth_value, u32, u32 first_value)) {
    return format_in_c_locale_210(game, buffer, format, format_value, third_value, fourth_value, first_value);
}

} // namespace gt::game

