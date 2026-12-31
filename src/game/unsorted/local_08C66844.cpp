// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline u32 sext_byte(u32 value) {
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
}

u32 number_cache(Game &game, u32 locale_at, u32 index, u32 slot) {
    u32 cache = word(game, slot);
    if (cache != 0u) return cache;
    cache = operator_new(game, 0x68u);
    put(game, cache, methods_08CDBAD8);
    put(game, cache + 4u, 0u);
    put(game, cache + 8u, 0u);
    put(game, cache + 0xCu, 0u);
    put8(game, cache + 0x10u, 0u);
    put(game, cache + 0x14u, 0u);
    put(game, cache + 0x18u, 0u);
    put(game, cache + 0x1Cu, 0u);
    put(game, cache + 0x20u, 0u);
    put8(game, cache + 0x24u, 0u);
    put8(game, cache + 0x25u, 0u);
    put8(game, cache + 0x64u, 0u);
    {
        const OnException unfinished([&] { delete_unfinished(game, cache); });
        func_08C661C4(game, cache, locale_at);
    }
    install_slot_entry(game, word(game, locale_at), cache, index);
    return word(game, slot);
}

void build_widen_table(Game &game, u32 fp, u32 facet) {
    const u32 table = fp + 0x20u;
    for (u32 i = 0u; i != 0x100u; ++i) put8(game, table + i, i);
    const u32 widened = facet + 0x1Du;
    call_virtual(game, facet, 0x1Cu, {facet, table, fp + 0x120u, widened});
    put8(game, facet + 0x1Cu, 1u);
    if (gt_libc_memcmp(game, table, widened, 0x100u) != 0u) put8(game, facet + 0x1Cu, 2u);
}

// Formats a float through the locale facet: self is the format state, iterator the stream iterator, ios the stream,
// fill and modifier are sign-extended bytes, value_low/value_high the double's bits and convert the conversion routine.
// Returns the result stream in the low word and the failure flag in the high word.
u64 format_float(Game &game, u32 self, u32 iterator, u32 ios, u32 fill, u32 modifier, u32 value_low, u32 value_high, u32 convert) {
    const u32 fill_byte = sext_byte(fill);
    const u32 modifier_byte = sext_byte(modifier);

    Frame saver(game, 0x180u);
    SavedAndReloaded saved(game, saver, {{16u, 0x150u}, {17u, 0x154u}, {18u, 0x158u}, {19u, 0x15Cu},
                                         {20u, 0x160u}, {21u, 0x164u}, {22u, 0x168u}, {23u, 0x16Cu},
                                         {30u, 0x170u}, {31u, 0x174u}});
    VariableFrame frame(game, 0u);
    const u32 stream = word(game, iterator);
    const u32 failed_byte = u8_at(game, iterator + 4u);
    put(game, frame.at(0x128u), self);
    put(game, frame.at(0x12Cu), fill_byte);
    put(game, frame.at(0x130u), value_low);
    put(game, frame.at(0x134u), value_high);
    put(game, frame.at(0x124u), stream);
    put(game, frame.at(0x120u), failed_byte);
    const u32 fp = frame.at(0u);
    const u32 locale_at = ios + 0x6Cu;

    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const u32 facets = word(game, word(game, ios + 0x6Cu) + 0xCu);
    put(game, fp + 0x138u, 0u);
    const u32 slot = facets + (index << 2);
    put(game, fp + 0x13Cu, 0u);
    const u32 cache = number_cache(game, locale_at, index, slot);

    s32 precision = static_cast<s32>(word(game, ios + 4u));
    const u32 flags = word(game, ios + 0xCu);
    if (precision < 0) precision = 6;
    const u32 room = (flags & 4u) != 0u ? static_cast<u32>(precision) + 0x138u : static_cast<u32>(precision) + 0x1Eu;
    const u32 format = fp + 0x10u;
    const u32 narrow = frame.alloca_bytes(room, 0x1Eu, 4u);
    build_float_format_spec(game, ios, format, modifier_byte);
    const u32 c_locale = get_or_init_global_word(game);
    put(game, fp, c_locale);
    const u32 low_now = word(game, fp + 0x130u);
    const u32 high_now = word(game, fp + 0x134u);
    u32 length = call_address(game, convert,
                              {narrow, 0u, format, fill_byte, low_now, high_now, fp, static_cast<u32>(precision)}).v0;
    put(game, fp + 4u, length);
    const u32 facet = get_entry_for_locale_id(game, locale_at);
    length = word(game, fp + 4u);
    const u32 state = static_cast<u32>(s8_at(game, facet + 0x1Cu));
    const u32 narrow_end = narrow + length;
    const u32 wide = frame.alloca_bytes(length, 0x1Eu, 4u);

    if (state == 1u) {
        gt_libc_memcpy(game, wide, narrow, narrow_end - narrow);
    } else {
        if (state == 0u) build_widen_table(game, fp, facet);
        call_virtual(game, facet, 0x1Cu, {facet, narrow, narrow_end, wide});
    }

    u32 dot;
    if (u8_at(game, facet + 0x1Cu) != 0u) {
        dot = u8_at(game, facet + 0x4Bu);
    } else {
        build_widen_table(game, fp, facet);
        dot = call_virtual(game, facet, 0x18u, {facet, 0x2Eu}).v0;
    }
    const u32 dot_length = word(game, fp + 4u);
    const u32 decimal_point = static_cast<u32>(s8_at(game, cache + 0x24u));
    const u32 found = find_byte_in_memory(game, wide, sext_byte(dot), dot_length);
    if (found != 0u) put8(game, found, decimal_point);

    const u32 grouping_used = u8_at(game, cache + 0x10u);
    s32 count = static_cast<s32>(word(game, fp + 4u));
    bool group = grouping_used != 0u;
    if (group && found == 0u && count >= 3) {
        const s32 first = static_cast<s32>(s8_at(game, narrow + 1u));
        group = false;
        if (first < 0x3A) {
            const s32 second = static_cast<s32>(s8_at(game, narrow + 2u));
            group = second < 0x3A && first >= 0x30 && second >= 0x30;
        }
    }
    u32 wide_out = wide;
    if (group) {
        const s32 lead = static_cast<s32>(s8_at(game, narrow));
        const u32 grouped = frame.alloca_bytes(static_cast<u32>(count) << 1, 0x1Eu, 4u);
        u32 sign = 0u;
        u32 prefix = 0u;
        if (lead == 0x2Du || lead == 0x2Bu) {
            const u32 first_wide = u8_at(game, wide);
            const u32 whole = word(game, fp + 4u);
            sign = 1u;
            put8(game, grouped, first_wide);
            prefix = 1u;
            put(game, fp + 4u, whole - 1u);
        }
        write_grouped_number(game, word(game, fp + 0x128u), word(game, cache + 8u), word(game, cache + 0xCu),
                       static_cast<u32>(s8_at(game, cache + 0x25u)), found, grouped + prefix, wide + prefix, fp + 4u);
        count = static_cast<s32>(sign + word(game, fp + 4u));
        put(game, fp + 4u, static_cast<u32>(count));
        wide_out = grouped;
    }

    const s32 width = static_cast<s32>(word(game, ios + 8u));
    if (count < width) {
        const u32 padded = frame.alloca_bytes(static_cast<u32>(width), 0x1Eu, 4u);
        write_padded_number_set_length(game, word(game, fp + 0x128u), word(game, fp + 0x12Cu), static_cast<u32>(width), ios,
                      padded, wide_out, fp + 4u);
        count = static_cast<s32>(word(game, fp + 4u));
        wide_out = padded;
    }

    u32 failed = word(game, fp + 0x120u);
    put(game, ios + 8u, 0u);
    if (failed == 0u) {
        const u32 buffer = word(game, fp + 0x124u);
        const u32 written = call_virtual(game, buffer, 0x30u, {buffer, wide_out, static_cast<u32>(count)}).v0;
        failed = static_cast<u32>(count) != written ? 1u : word(game, fp + 0x120u);
    }
    put8(game, fp + 0xCu, failed);
    const u32 result_stream = word(game, fp + 0x124u);
    const u32 result_flag = word(game, fp + 0xCu);
    put(game, fp + 0x138u, result_stream);
    put(game, fp + 0x13Cu, result_flag);
    return pair(word(game, fp + 0x138u), word(game, fp + 0x13Cu));
}

} // namespace

// Formats a float argument through the locale facet using format_in_c_locale_2 as the conversion routine.
GT_FUNCTION(0x08C66844u, put_float_2, DoubleWord, (Game &game, u32 self, u32 iter, Ptr<Object_08B659B4> ios, u32 fill, u32 mod, u32, u32 lo, u32 hi)) {
    return format_float(game, self, iter, ios, fill, mod, lo, hi, 0x08C6F354u);
}

// Formats a float argument through the locale facet using format_in_c_locale as the conversion routine.
GT_FUNCTION(0x08C67F3Cu, put_float_3, DoubleWord, (Game &game, u32 self, u32 iter, Ptr<Object_08B659B4> ios, u32 fill, u32 mod, u32, u32 lo, u32 hi)) {
    return format_float(game, self, iter, ios, fill, mod, lo, hi, 0x08C6F250u);
}

} // namespace gt::game
