// Structured rewrites of functions from 08C61010 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C61010 {

using namespace gt::game::structured;

namespace {

// Reads the next character of the stream buffer when its cache holds none (get pointer +8, end +0xC, virtual 0x24); an
// end-of-file answer drops the buffer. Returns the cache.
static u32 look_r2232(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        const u32 next = word(rt, buffer + 8u);
        cached = next < word(rt, buffer + 0xCu) ? u8_at(rt, next) : call_virtual(rt, ctx, buffer, 0x24u, {buffer});
        if (cached == 0xFFFFFFFFu) buffer = 0u;
    }
    return cached;
}

} // namespace

} // namespace st_08C61010
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C61010;

// Locale pair step: parses from the stream iterators at a1 (left) and a2 (right) with the facet of the locale at a3 (flags
// at t0, value at t1); returns the left iterator pair in v0/v1 and sets bit 1 of the flags when both sides are at their end.
GT_FUNCTION(0x08C61010u, TimeGet_do_get_time, DoubleWord,
            (Game &game, u32 self, Ptr<Object_08C61010_1> left_range, Ptr<Object_08C61010_2> right_range, Ptr<Object_08C5FBAC_3> locale, u32 flags, u32 extra_argument)) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08C5FBAC_2, local_8, 8u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u},
                                          {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    put(game, frame.at(0x30u), flags);
    const Ptr<Object_08C5FBAC_3> left_buffer = left_range->f0;
    u32 right_buffer = right_range->f0;
    const u32 left_cached = left_range->f4;
    u32 right_cached = right_range->f4;
    const u32 id = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5FBAC_locale> facets = pointer_cast<Object_08C5FBAC_locale>(locale->locale.descriptor);
    const u32 count = facets->count;
    const Ptr<u32> entries = facets->entries;
    const Ptr<Object_08C61010_entry> entry = id < count ? u32(entries[id]) : 0u;
    u32 buffer = left_buffer;
    u32 current = left_cached;
    u32 left_char = kEnd;
    u32 right_char = kEnd;
    if (entry == 0u) {
        const u64 both = func_08B5A9FC(game);
        // Should the report return, the right side is read at whatever position it left in v1, and the pair returned is
        // made of the locale and self.
        const Ptr<u8> next = static_cast<u32>(both >> 32);
        right_char = next < Ptr<Object_08C61010_right_buffer>(right_buffer)->fC ? u32(*next)
                                                          : call_virtual(game, right_buffer, 0x24u, {right_buffer}).v0;
        buffer = locale;
        current = self;
        left_char = extra_argument;
    } else {
        const Ptr<Object_08C61010_facet> facet = entry->f8;
        const u32 method = facet->f10;
        put(game, frame.at(0x14u), left_cached);
        put(game, frame.at(0x10u), left_buffer);
        local_8.last_cached = right_cached;
        local_8.last_buffer = right_buffer;
        const u64 parsed = parse_time_by_format(game, self, frame.at(0x10u), &local_8, locale, word(game, frame.at(0x30u)), extra_argument, method);
        buffer = static_cast<u32>(parsed);
        current = static_cast<u32>(parsed >> 32);
        put(game, frame.at(0x20u), static_cast<u32>(parsed));
        put(game, frame.at(0x24u), static_cast<u32>(parsed >> 32));
        put(game, frame.at(0x10u), static_cast<u32>(parsed));
        put(game, frame.at(0x14u), static_cast<u32>(parsed >> 32));
        if (buffer != 0u) {
            if (current == kEnd) current = look_r2232(game.rt, game.ctx, buffer, current);
            left_char = current;
        }
        right_char = look_r2232(game.rt, game.ctx, right_buffer, right_cached);
    }

    if ((left_char == kEnd) == (right_char == kEnd)) {
        const Ptr<u32> state = word(game, frame.at(0x30u));
        *state |= 2u;
    }
    return pair(buffer, current);
}

} // namespace gt::game
