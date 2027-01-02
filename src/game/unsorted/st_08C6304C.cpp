// Structured rewrites of functions from 08C6304C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// Drops one use of the reference-counted string whose characters start at `data`; the last use frees it. The shared
// empty string is left alone.
static void release_string_zr905(Game &game, u32 data) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_rep) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, header);
}

} // namespace

// Fills the cached number-punctuation data of `self` from the facet of the locale `source`: grouping, decimal point,
// thousands separator, fraction digits, the three symbol strings, both formats and the widened digits.
GT_FUNCTION(0x08C6304Cu, func_08C6304C, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x170u);
    const Saved callers(game, frame,
                        {{22u, 0x168u}, {18u, 0x158u}, {31u, 0x16Cu}, {21u, 0x164u}, {20u, 0x160u}, {19u, 0x15Cu},
                         {17u, 0x154u}, {16u, 0x150u}});
    put8(game, self + 0x43u, 1u);
    const u32 index = LocaleId_index_of(game, &g_money_format_facet);
    const u32 locale = word(game, source);
    u32 facet = 0u;
    if (index < word(game, locale + 8u)) facet = word(game, word(game, locale + 4u) + index * 4u);
    if (facet == 0u) {
        // Bad cast. The s-registers stay as set (never destroyed, so not restored): the unwinder and the code after the throw read them.
        VisibleRegisters registers(game);
        if (index < word(game, locale + 8u)) registers.set(1, 0u);
        registers.set(2, self);
        registers.set(6, source);
        registers.leave_to_throw();
        leave_through(game, frame, throw_bad_cast_address, 0x08C63468u, {});
        return 0u;
    }

    // Asks the facet for a string, stores its length in `self` and returns a fresh copy of its characters.
    const auto copy_string = [&](u32 slot, u32 length_field, u32 first, u32 first_scratch, u32 second, u32 second_scratch) {
        call_virtual(game, facet, slot, {frame.at(first), facet});
        const u32 data = word(game, frame.at(first));
        put(game, self + length_field, word(game, data - 0xCu));
        release_string_zr905(game, data);
        const u32 buffer = operator_new_array(game, word(game, self + length_field));
        call_virtual(game, facet, slot, {frame.at(second), facet});
        func_08C742D8(game, frame.at(second), buffer, word(game, self + length_field), 0u);
        release_string_zr905(game, word(game, frame.at(second)));
        return buffer;
    };

    const u32 grouping = copy_string(0x10u, 0xCu, 0x34u, 8u, 0x30u, 7u);
    const u32 grouping_length = word(game, self + 0xCu);
    put(game, self + 8u, grouping);
    if (grouping_length != 0u) {
        call_virtual(game, facet, 0x10u, {frame.at(0x2Cu), facet});
        u32 data = word(game, frame.at(0x2Cu));
        if (s32_at(game, data - 4u) >= 0) {
            mark_string_unshareable_2(game, frame.at(0x2Cu));
            data = word(game, frame.at(0x2Cu));
        }
        put8(game, self + 0x10u, s8_at(game, data) > 0 ? 1u : 0u);
        release_string_zr905(game, word(game, frame.at(0x2Cu)));
    } else {
        put8(game, self + 0x10u, 0u);
    }

    put8(game, self + 0x11u, call_virtual(game, facet, 8u, {facet}).v0);
    put8(game, self + 0x12u, call_virtual(game, facet, 0xCu, {facet}).v0);
    put(game, self + 0x2Cu, call_virtual(game, facet, 0x20u, {facet}).v0);
    const u32 symbol = copy_string(0x14u, 0x18u, 0x28u, 5u, 0x24u, 4u);
    put(game, self + 0x14u, symbol);
    const u32 positive = copy_string(0x18u, 0x20u, 0x20u, 3u, 0x1Cu, 2u);
    put(game, self + 0x1Cu, positive);
    const u32 negative = copy_string(0x1Cu, 0x28u, 0x18u, 1u, 0x14u, 0u);
    put(game, self + 0x24u, negative);

    // Both four-byte formats pass through an unaligned local on their way into `self`.
    const u32 digits_out = self + 0x38u;
    const u32 positive_format = call_virtual(game, facet, 0x24u, {facet}).v0;
    put(game, frame.at(0x140u), positive_format);
    put_unaligned(game, frame.at(0xDu), positive_format);
    const u32 first_format = unaligned_word(game, frame.at(0xDu));
    put(game, self + 0x30u, first_format);
    put(game, frame.at(0x3Cu), first_format);
    const u32 negative_format = call_virtual(game, facet, 0x28u, {facet}).v0;
    put(game, frame.at(0x140u), negative_format);
    put_unaligned(game, frame.at(9u), negative_format);
    const u32 second_format = unaligned_word(game, frame.at(9u));
    put(game, self + 0x34u, second_format);
    put(game, frame.at(0x38u), second_format);

    const u32 ctype = get_entry_for_locale_id(game, source);
    const u32 digits = word(game, &g_money_punctuation);
    const u32 digits_end = digits + 0xBu;
    const s32 state = s8_at(game, ctype + 0x1Cu);
    if (state == 1) {
        return call_address(game, guest::memcpy, {digits_out, digits, digits_end - digits}).v0;
    }
    if (state == 0) {
        // The widening table of the ctype facet is not built yet.
        const u32 identity = frame.at(0x40u);
        for (u32 i = 0u; i < 0x100u; ++i) put8(game, identity + i, i);
        const u32 table = ctype + 0x1Du;
        call_virtual(game, ctype, 0x1Cu, {ctype, identity, frame.at(0x140u), table});
        put8(game, ctype + 0x1Cu, 1u);
        if (call_address(game, guest::memcmp, {identity, table, 0x100u}).v0 != 0u) put8(game, ctype + 0x1Cu, 2u);
    }
    return call_virtual(game, ctype, 0x1Cu, {ctype, digits, digits_end, digits_out}).v0;
}

} // namespace gt::game
