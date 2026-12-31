// Structured rewrites of functions from 08C661C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/stream_failure.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C661C4 {

using namespace gt::game::structured;

namespace {

// Drops the counted string whose characters are `chars`; `scratch` is the local the deallocator is handed.
static void release_chars_zr903(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 scratch, u32 empty) {
    const u32 record = chars - 0xCu;
    if (record == empty) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08C74884u, {record, scratch});
}
// Copies the `length` characters at `first` to `out` through the ctype object's cached table (state at +0x1C, table at +0x1D).
static void widen_zr903(Runtime &rt, AllegrexContext &ctx, u32 ctype, u32 first, u32 last, u32 out, u32 identity,
                        u32 identity_end) {
    const s32 state = s8_at(rt, ctype + 0x1Cu);
    if (state == 1) {
        call(rt, ctx, guest::memcpy, {out, first, last - first});
        return;
    }
    if (state == 0) {
        for (u32 value = 0u; value != 0x100u; ++value) put8(rt, identity + value, value);
        const u32 table = ctype + 0x1Du;
        call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, identity, identity_end, table});
        put8(rt, ctype + 0x1Cu, 1u);
        if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, ctype + 0x1Cu, 2u);
    }
    call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, first, last, out});
}

} // namespace

// Fills the punctuation cache `self` from the numpunct-like facet of the locale `source`: grouping, the two names,
// the two separator characters and the widened digit tables.
void func_08C661C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    Game game{rt, ctx};
    GuestFrame frame(ctx, 0x150u);
    const Saved callers(rt, ctx, frame, {{21u, 0x144u}, {19u, 0x13Cu}, {31u, 0x14Cu}, {22u, 0x148u}, {20u, 0x140u},
                                         {18u, 0x138u}, {17u, 0x134u}, {16u, 0x130u}});
    put8(rt, self + 0x64u, 1u);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {&g_number_format_facet});
    const u32 holder = word(rt, source);
    u32 facet = 0u;
    u32 empty = &g_empty_string_rep;  // header of the shared empty string
    bool found = false;
    const bool in_range = index < word(rt, holder + 8u);
    if (in_range) facet = word(rt, word(rt, holder + 4u) + index * 4u);
    found = facet != 0u;
    if (!found) {
        VisibleRegisters registers(ctx);
        registers.set(3, self);
        registers.set(5, source);
        if (in_range) registers.set(1, 0u);
        call(rt, ctx, 0x08B5A9FCu);  // bad_cast
        // Were the throw to return, the original goes on with the caller's s1 and s4 (read from their frame slots).
        if (!in_range) facet = word(rt, frame.at(0x134u));
        empty = word(rt, frame.at(0x140u));
    }

    // One string of the facet: its length to `length_field`, a fresh copy of its characters to `buffer_field`.
    const auto copy_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second, u32 first_scratch,
                                 u32 second_scratch) {
        call_virtual(rt, ctx, facet, slot, {frame.at(first), facet});
        const u32 chars = word(rt, frame.at(first));
        put(rt, self + length_field, word(rt, chars - 0xCu));
        release_chars_zr903(rt, ctx, chars, frame.at(first_scratch), empty);
        const u32 buffer = call(rt, ctx, 0x08B6461Cu, {word(rt, self + length_field)});
        call_virtual(rt, ctx, facet, slot, {frame.at(second), facet});
        const OnException leave([&] { leave_characters(game, frame.at(second)); });
        call(rt, ctx, 0x08C742D8u, {frame.at(second), buffer, word(rt, self + length_field), 0u});
        release_chars_zr903(rt, ctx, word(rt, frame.at(second)), frame.at(second_scratch), empty);
        put(rt, self + buffer_field, buffer);
    };

    bool has_grouping = true;
    if (found) {
        copy_string(0x10u, 0xCu, 8u, 0x20u, 0x1Cu, 6u, 5u);
        has_grouping = word(rt, self + 0xCu) != 0u;
    }
    if (has_grouping) {
        call_virtual(rt, ctx, facet, 0x10u, {frame.at(0x18u), facet});
        const OnException leave([&] { leave_characters(game, frame.at(0x18u)); });
        u32 chars = word(rt, frame.at(0x18u));
        if (s32_at(rt, chars - 4u) >= 0) {
            call(rt, ctx, 0x08C75524u, {frame.at(0x18u)});
            chars = word(rt, frame.at(0x18u));
        }
        put8(rt, self + 0x10u, s8_at(rt, chars) > 0 ? 1u : 0u);
        release_chars_zr903(rt, ctx, word(rt, frame.at(0x18u)), frame.at(4u), empty);
    } else {
        put8(rt, self + 0x10u, 0u);
    }
    copy_string(0x14u, 0x18u, 0x14u, 0x14u, 0x10u, 3u, 2u);
    copy_string(0x18u, 0x20u, 0x1Cu, 0xCu, 8u, 1u, 0u);
    put8(rt, self + 0x24u, call_virtual(rt, ctx, facet, 8u, {facet}));
    put8(rt, self + 0x25u, call_virtual(rt, ctx, facet, 0xCu, {facet}));

    const u32 ctype = call(rt, ctx, 0x08B64C80u, {source});
    const u32 out_digits = word(rt, &g_number_punctuation_source);
    widen_zr903(rt, ctx, ctype, out_digits, out_digits + 0x24u, self + 0x26u, frame.at(0x24u), frame.at(0x124u));
    const u32 in_digits = word(rt, &g_number_punctuation);
    widen_zr903(rt, ctx, ctype, in_digits, in_digits + 0x1Au, self + 0x4Au, frame.at(0x24u), frame.at(0x124u));
}

} // namespace st_08C661C4
} // namespace gt::game

GT_DECOMP(0x08C661C4u, gt::game::st_08C661C4::func_08C661C4, gt::ReturnKind::Word);
