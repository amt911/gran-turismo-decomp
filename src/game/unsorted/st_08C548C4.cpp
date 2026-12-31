// Structured rewrites of functions from 08C548C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C548C4 {

using namespace gt::game::structured;

namespace {

// Entry `index` of the table that `owner` points to (entries at +4, count at +8); 0 when out of range.
static u32 table_entry_r427(Runtime &rt, u32 owner, u32 index) {
    const u32 table = word(rt, owner);
    if (index >= word(rt, table + 8u)) return 0u;
    return word(rt, word(rt, table + 4u) + index * 4u);
}

// The narrow form of a character, cached in the facet at +0x11D; virtual +0x20 (default 0) fills an empty entry.
static s32 narrow_character_r427(Runtime &rt, AllegrexContext &ctx, u32 facet, s32 character) {
    const u32 entry = facet + (static_cast<u32>(character) & 0xFFu) + 0x11Du;
    const s32 cached = s8_at(rt, entry);
    if (cached != 0) return cached;
    const u32 result = call_virtual(rt, ctx, facet, 0x20u, {facet, static_cast<u32>(character), 0u});
    if (result != 0u) put8(rt, entry, result);
    return static_cast<s8>(result);
}

// The current character of a stream iterator {buffer, cached}, or -1 at the end; an ended stream drops its buffer.
static u32 look_r427(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        const u32 next = word(rt, buffer + 8u);
        if (next < word(rt, buffer + 0xCu)) {
            cached = u8_at(rt, next);
        } else {
            cached = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
        }
        if (cached == 0xFFFFFFFFu) buffer = 0u;
    }
    return cached;
}

// Consumes one character: moves the get pointer, else calls virtual uflow (+0x28).
static void advance_r427(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 next = word(rt, buffer + 8u);
    if (next < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, next + 1u);
    } else {
        call_virtual(rt, ctx, buffer, 0x28u, {buffer});
    }
}

} // namespace

} // namespace st_08C548C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C548C4;

// Constructor: vtable 0x08CDB174 at self, 0x08CDB088 at self + 8, self + 4 cleared, self + 8 built (0x08B6543C), then the
// caller tail-calls 0x08B64654(self).
GT_FUNCTION(0x08C55D88u, destroy_and_delete_2, Void, (Game &game, Ptr<Object_08C55664> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        self->method_table = methods_08CDB174;
        self->sub.method_table = methods_08CDB088;
        self->f4 = 0u;
        destroy_callback_list_and_reference(game, self + 8u);
    }
    operator_delete(game, self);
}

// Format-string scanner over [t1, t2): plain characters go to the stream of the {stream, failed} state at a1; each '%'
// conversion (optionally modified by E or O) goes to virtual +8 of a0 with a2, fill_character and t0. Returns the state's stream.
GT_FUNCTION(0x08C5BA40u, expand_format_string, DoubleWord, (Game &game, u32 out, Ptr<Object_08C5BA40_1> state, Ptr<Object_08C5BA40_2> source, u32 fill_character, u32 extra, Ptr<s8> cursor, u32 end)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(fill_character));
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u8, local_C, 0xCu);
    const u32 failed = state->failed;
    const u32 first_stream = state->first_stream;
    put(game, frame.at(0x34u), extra);
    put(game, frame.at(0x30u), fill);
    put8(game, frame.at(0x14u), failed);
    put(game, frame.at(0x10u), first_stream);
    const u32 facet = get_entry_for_locale_id(game, address_of(source->locale));
    while (cursor != end) {
        if (narrow_character_r427(game.rt, game.ctx, facet, *cursor) != '%') {
            if (u8_at(game, frame.at(0x14u)) == 0u) {
                const u32 character = u8(*cursor);
                const Ptr<Object_08C5BA40_stream> stream = word(game, frame.at(0x10u));
                const Ptr<Object_08C5BA40_position> position = stream->f14;
                u32 written;
                if (position < stream->f18) {
                    position->character = character;
                    stream->f14 = position + 1u;
                    written = character;
                } else {
                    written = call_virtual(game, stream, 0x34u, {stream, character}).v0;
                }
                if (written == 0xFFFFFFFFu) put8(game, frame.at(0x14u), 1u);
            }
            ++cursor;
            continue;
        }
        if (cursor + 1u == end) break;
        s32 conversion = narrow_character_r427(game.rt, game.ctx, facet, cursor[1u]);
        s32 modifier = 0;
        if (conversion == 'E' || conversion == 'O') {
            modifier = conversion;
            cursor += 2u;
            if (cursor == end) break;
            conversion = narrow_character_r427(game.rt, game.ctx, facet, *cursor);
        } else {
            ++cursor;
        }
        const GuestResult both = call_virtual(game, out, 8u, {out, frame.at(0x10u), source, fill, extra, static_cast<u32>(conversion), static_cast<u32>(modifier)});
        const u32 next_stream = both.v0;
        const u32 next_failed = both.v1;
        put(game, frame.at(0x24u), next_failed);
        put(game, frame.at(0x10u), next_stream);
        put8(game, frame.at(0x14u), next_failed);
        put(game, frame.at(0x20u), next_stream);
        local_8 = next_stream;
        local_C = next_failed;
        ++cursor;
    }
    const u32 final_stream = word(game, frame.at(0x10u));
    put8(game, frame.at(0x4u), u8_at(game, frame.at(0x14u)));
    return pair(final_stream, word(game, frame.at(0x4u)));  // the whole word: only its low byte was written
}

} // namespace gt::game
