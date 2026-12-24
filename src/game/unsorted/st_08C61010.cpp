// Structured rewrites of functions from 08C61010 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Locale pair step: parses from the stream iterators at a1 (left) and a2 (right) with the facet of the locale at a3 (flags
// at t0, value at t1); returns the left iterator pair in v0/v1 and sets bit 1 of the flags when both sides are at their end.
void func_08C61010(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    const u32 self = argument(ctx, 0);
    const u32 left_range = argument(ctx, 1);
    const u32 right_range = argument(ctx, 2);
    const u32 locale = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra_argument = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u},
                                          {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    put(rt, frame.at(0x30u), flags);
    const u32 left_buffer = word(rt, left_range);
    u32 right_buffer = word(rt, right_range);
    const u32 left_cached = word(rt, left_range + 4u);
    u32 right_cached = word(rt, right_range + 4u);
    const u32 id = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 facets = word(rt, locale + 0x6Cu);
    const u32 count = word(rt, facets + 8u);
    const u32 entries = word(rt, facets + 4u);
    const u32 entry = id < count ? word(rt, entries + id * 4u) : 0u;
    u32 buffer = left_buffer;
    u32 current = left_cached;
    u32 left_char = kEnd;
    u32 right_char = kEnd;
    if (entry == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {id});
        // Should the report return, the right side is read at whatever position it left in v1, and the pair returned is
        // made of the locale and self.
        const u32 next = given_high(ctx);
        right_char = next < word(rt, right_buffer + 0xCu) ? u8_at(rt, next)
                                                          : call_virtual(rt, ctx, right_buffer, 0x24u, {right_buffer});
        buffer = locale;
        current = self;
        left_char = extra_argument;
    } else {
        const u32 facet = word(rt, entry + 8u);
        const u32 method = word(rt, facet + 0x10u);
        put(rt, frame.at(0x14u), left_cached);
        put(rt, frame.at(0x10u), left_buffer);
        put(rt, frame.at(0xCu), right_cached);
        put(rt, frame.at(8u), right_buffer);
        const GuestResult parsed = call_full(rt, ctx, 0x08C5FBACu,
                                             {self, frame.at(0x10u), frame.at(8u), locale, word(rt, frame.at(0x30u)), extra_argument,
                                              method});
        buffer = parsed.v0;
        current = parsed.v1;
        put(rt, frame.at(0x20u), parsed.v0);
        put(rt, frame.at(0x24u), parsed.v1);
        put(rt, frame.at(0x10u), parsed.v0);
        put(rt, frame.at(0x14u), parsed.v1);
        if (buffer != 0u) {
            if (current == kEnd) current = look_r2232(rt, ctx, buffer, current);
            left_char = current;
        }
        right_char = look_r2232(rt, ctx, right_buffer, right_cached);
    }

    if ((left_char == kEnd) == (right_char == kEnd)) {
        const u32 state = word(rt, frame.at(0x30u));
        put(rt, state, word(rt, state) | 2u);
    }
    give_pair(ctx, buffer, current);
}

// a0 = string object (character data pointer at +0), a1 = position: returns the address of the character at the position,
// or calls the out-of-range thrower 0x08B5AEDC with the text at 0x08CB581C when the position is not below the length.
void func_08C7359C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
    if (position < word(rt, data - 0xCu)) {
        give(ctx, data + position);
        return;
    }
    give(ctx, 0u);
    call(rt, ctx, 0x08B5AEDCu, {0x08CB581Cu});
    call(rt, ctx, 0x08C735D0u);  // no epilogue: falls into the next function
}

} // namespace st_08C61010
} // namespace gt::game

GT_DECOMP(0x08C61010u, gt::game::st_08C61010::func_08C61010, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C7359Cu, gt::game::st_08C61010::func_08C7359C, gt::ReturnKind::Word);
