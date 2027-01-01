// Structured rewrites of functions from 08C661C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/stream_failure.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// Drops the counted string whose characters are `chars`; `scratch` is the local the deallocator is handed.
static void release_chars_zr903(Game &game, u32 chars, u32 scratch, u32 empty) {
    const u32 record = chars - 0xCu;
    if (record == empty) return;  // the shared empty string
    if (signed_of(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08C74884(game, record);
}
// Copies the characters from `first` to `last` to `out` through the ctype object's cached table (state at +0x1C, table at +0x1D), and gives what the copy gave.
static u32 widen_zr903(Game &game, u32 ctype, u32 first, u32 last, u32 out, u32 identity,
                       u32 identity_end) {
    const s32 state = s8_at(game, ctype + 0x1Cu);
    if (state == 1) {
        return call_address(game, guest::memcpy, {out, first, last - first}).v0;
    }
    if (state == 0) {
        for (u32 value = 0u; value != 0x100u; ++value) put8(game, identity + value, value);
        const u32 table = ctype + 0x1Du;
        call_virtual(game, ctype, 0x1Cu, {ctype, identity, identity_end, table});
        put8(game, ctype + 0x1Cu, 1u);
        if (call_address(game, guest::memcmp, {identity, table, 0x100u}).v0 != 0u) put8(game, ctype + 0x1Cu, 2u);
    }
    return call_virtual(game, ctype, 0x1Cu, {ctype, first, last, out}).v0;
}

} // namespace

// Fills the punctuation cache `self` from the numpunct-like facet of the locale `source`: grouping, the two names,
// the two separator characters and the widened digit tables.
GT_FUNCTION(0x08C661C4u, func_08C661C4, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x150u);
    const Saved callers(game, frame, {{21u, 0x144u}, {19u, 0x13Cu}, {31u, 0x14Cu}, {22u, 0x148u}, {20u, 0x140u},
                                      {18u, 0x138u}, {17u, 0x134u}, {16u, 0x130u}});
    put8(game, self + 0x64u, 1u);
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const u32 holder = word(game, source);
    u32 facet = 0u;
    u32 empty = &g_empty_string_rep;  // header of the shared empty string
    bool found = false;
    const bool in_range = index < word(game, holder + 8u);
    if (in_range) facet = word(game, word(game, holder + 4u) + index * 4u);
    found = facet != 0u;
    if (!found) {
        VisibleRegisters registers(game);
        registers.set(3, self);
        registers.set(5, source);
        if (in_range) registers.set(1, 0u);
        throw_bad_cast(game);  // bad_cast
        // Were the throw to return, the original goes on with the caller's s1 and s4 (read from their frame slots).
        if (!in_range) facet = word(game, frame.at(0x134u));
        empty = word(game, frame.at(0x140u));
    }

    // One string of the facet: its length to `length_field`, a fresh copy of its characters to `buffer_field`.
    const auto copy_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second, u32 first_scratch,
                                 u32 second_scratch) {
        call_virtual(game, facet, slot, {frame.at(first), facet});
        const u32 chars = word(game, frame.at(first));
        put(game, self + length_field, word(game, chars - 0xCu));
        release_chars_zr903(game, chars, frame.at(first_scratch), empty);
        const u32 buffer = operator_new_array(game, word(game, self + length_field));
        call_virtual(game, facet, slot, {frame.at(second), facet});
        const OnException leave([&] { leave_characters(game, frame.at(second)); });
        func_08C742D8(game, frame.at(second), buffer, word(game, self + length_field), 0u);
        release_chars_zr903(game, word(game, frame.at(second)), frame.at(second_scratch), empty);
        put(game, self + buffer_field, buffer);
    };

    bool has_grouping = true;
    if (found) {
        copy_string(0x10u, 0xCu, 8u, 0x20u, 0x1Cu, 6u, 5u);
        has_grouping = word(game, self + 0xCu) != 0u;
    }
    if (has_grouping) {
        call_virtual(game, facet, 0x10u, {frame.at(0x18u), facet});
        const OnException leave([&] { leave_characters(game, frame.at(0x18u)); });
        u32 chars = word(game, frame.at(0x18u));
        if (s32_at(game, chars - 4u) >= 0) {
            mark_string_unshareable_2(game, frame.at(0x18u));
            chars = word(game, frame.at(0x18u));
        }
        put8(game, self + 0x10u, s8_at(game, chars) > 0 ? 1u : 0u);
        release_chars_zr903(game, word(game, frame.at(0x18u)), frame.at(4u), empty);
    } else {
        put8(game, self + 0x10u, 0u);
    }
    copy_string(0x14u, 0x18u, 0x14u, 0x14u, 0x10u, 3u, 2u);
    copy_string(0x18u, 0x20u, 0x1Cu, 0xCu, 8u, 1u, 0u);
    put8(game, self + 0x24u, call_virtual(game, facet, 8u, {facet}).v0);
    put8(game, self + 0x25u, call_virtual(game, facet, 0xCu, {facet}).v0);

    const u32 ctype = get_entry_for_locale_id(game, source);
    const u32 out_digits = word(game, &g_number_punctuation_source);
    widen_zr903(game, ctype, out_digits, out_digits + 0x24u, self + 0x26u, frame.at(0x24u), frame.at(0x124u));
    const u32 in_digits = word(game, &g_number_punctuation);
    return widen_zr903(game, ctype, in_digits, in_digits + 0x1Au, self + 0x4Au, frame.at(0x24u), frame.at(0x124u));
}

} // namespace gt::game
