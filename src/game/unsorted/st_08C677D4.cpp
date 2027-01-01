// Structured rewrites of functions from 08C677D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C677D4 {

using namespace gt::game::structured;

namespace {

// The number facet cache of the stream's locale (ios+0x6C) in `slot`; builds and installs the 0x68-byte object when there is none.
static u32 number_cache_678(Runtime &rt, AllegrexContext &ctx, u32 ios, u32 slot, u32 index) {
    const u32 cache = word(rt, slot);
    if (cache != 0u) return cache;
    const u32 locale_at = ios + 0x6Cu;
    const u32 built = call(rt, ctx, 0x08B62344u, {0x68u});
    put(rt, built, methods_08CDBAD8);  // vtable
    put(rt, built + 4u, 0u);
    put(rt, built + 8u, 0u);
    put(rt, built + 0xCu, 0u);
    put8(rt, built + 0x10u, 0u);
    put(rt, built + 0x14u, 0u);
    put(rt, built + 0x18u, 0u);
    put(rt, built + 0x1Cu, 0u);
    put(rt, built + 0x20u, 0u);
    put8(rt, built + 0x24u, 0u);
    put8(rt, built + 0x25u, 0u);
    put8(rt, built + 0x64u, 0u);
    call(rt, ctx, 0x08C661C4u, {built, locale_at});
    call(rt, ctx, 0x08B5C2F8u, {word(rt, locale_at), built, index});
    return word(rt, slot);
}

// Puts the "0" (octal) or "0x" / "0X" (hexadecimal) prefix before `text` when showbase is set and the value is not zero.
// The length is kept at `length_at`.
static void base_prefix_678(Runtime &rt, u32 flags, bool nonzero, u32 literals, u32 &text, u32 length_at) {
    if ((flags & 0x200u) == 0u || !nonzero) return;
    const u32 length = word(rt, length_at);
    if ((flags & 0x4Au) == 0x40u) {
        const u32 zero = u8_at(rt, literals + 4u);
        text -= 1u;
        put8(rt, text, zero);
        put(rt, length_at, length + 1u);
    } else {
        const u32 letter = u8_at(rt, literals + bit_field(flags, 14, 1) + 2u);
        put8(rt, text - 1u, letter);
        text -= 2u;
        const u32 zero = u8_at(rt, literals + 4u);
        put(rt, length_at, length + 2u);
        put8(rt, text, zero);
    }
}

// Clears the field width, writes the text to the output iterator's stream buffer (unless it had already failed) and returns
// the iterator {stream buffer, failed} in v0:v1.
static void write_out_678(Runtime &rt, AllegrexContext &ctx, u32 locals, u32 ios, u32 text, u32 length) {
    u32 failed = word(rt, locals + 0x10u);
    put(rt, ios + 8u, 0u);
    if (failed == 0u) {
        const u32 sink = word(rt, locals + 0x14u);
        const u32 written = call_virtual(rt, ctx, sink, 0x30u, {sink, text, length, 0u});
        failed = written != length ? 1u : word(rt, locals + 0x10u);
    }
    put8(rt, locals + 8u, failed);
    const u32 stream = word(rt, locals + 0x14u);
    const u32 state = word(rt, locals + 8u);
    put(rt, locals + 0x20u, stream);
    put(rt, locals + 0x24u, state);
    give_pair(ctx, word(rt, locals + 0x20u), word(rt, locals + 0x24u));
}

} // namespace

} // namespace st_08C677D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C677D4;

// Calls 0x08C699FC(a0, copy of the pair at a1, copy of the pair at a2, io, t0, t1) and returns its result.
GT_FUNCTION(0x08C6A670u, NumGet_do_get_long, Word, (Game &game, Ptr<Object_08C59B3C> object, Ptr<Object_08C6A670_1> left, Ptr<Object_08C6A670_2> right, Ptr<Object_08C699FC_3> io, u32 value, u32 number_output)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 right_low = right->right_low;
    const u32 left_high = left->left_high;
    const u32 left_low = left->left_low;
    const u32 right_high = right->right_high;
    put(game, frame.at(0x14u), left_high);
    put(game, frame.at(0x10u), left_low);
    put(game, frame.at(0xCu), right_high);
    put(game, frame.at(0x8u), right_low);
      // v0, v1 as the callee finds them
    return static_cast<u32>(extract_long(game, object, frame.at(0x10u), frame.at(0x8u), io, value, number_output));
}

} // namespace gt::game

