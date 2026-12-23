// Structured rewrites of functions from 08C677D4 on, in address order (each was a register-style body before; same address, same behaviour).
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
    put(rt, built, 0x08CDBAD8u);  // vtable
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

// num_put of a signed 64-bit integer (t0:t1): a0 = locale/this, a1 = output iterator {stream buffer, failed}, a2 = ios,
// a3 = fill character. Formats with sign, base prefix, grouping and padding, writes it and returns the iterator.
void func_08C677D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 iterator = argument(ctx, 1);
    const u32 ios = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    const u32 low = argument(ctx, 4);
    const u32 high = argument(ctx, 5);
    GuestVarFrame frame(ctx, 0x70u);
    const u32 stream = word(rt, iterator);
    const u32 stream_failed = u8_at(rt, iterator + 4u);
    put(rt, frame.at(0x18u), self);
    put(rt, frame.at(0x1Cu), fill);
    put(rt, frame.at(0x14u), stream);
    put(rt, frame.at(0x10u), stream_failed);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u, stream_failed, ios, fill});
    const u32 facets = word(rt, word(rt, ios + 0x6Cu) + 0xCu);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    const u32 cache = number_cache_678(rt, ctx, ios, facets + index * 4u, index);

    GuestFrame digits_room(ctx, 0x40u);
    const u32 buffer = digits_room.at(0u);
    const u32 literals = cache + 0x26u;
    const u32 flags = word(rt, ios + 0xCu);
    u64 magnitude = static_cast<u64>(high) << 32 | low;
    if (signed_of(high) < 0) magnitude = 0u - magnitude;
    u32 length = call(rt, ctx, 0x08C5B850u,
                      {buffer + 0x28u, buffer + 0x28u, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 32), literals, flags, 0u});
    const u32 grouping_used = u8_at(rt, cache + 0x10u);
    u32 text = buffer - length + 0x28u;
    put(rt, frame.at(0u), length);

    // Pads to the field width in a new stack buffer.
    const auto pad = [&](u32 width) {
        const u32 padded = frame.alloca_bytes(width, 0x1Eu, 4);
        call(rt, ctx, 0x08C5F858u,
             {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), width, ios, padded, text, frame.at(0u)});
        length = word(rt, frame.at(0u));
        text = padded;
    };

    if (grouping_used != 0u) {
        const u32 grouped = frame.alloca_bytes(length * 2u, 0x20u, 4) + 2u;
        const u32 separator = static_cast<u32>(s8_at(rt, cache + 0x25u));
        const u32 grouping = word(rt, cache + 8u);
        const u32 grouping_size = word(rt, cache + 0xCu);
        call(rt, ctx, 0x08C59E34u,
             {word(rt, frame.at(0x18u)), grouping, grouping_size, separator, ios, grouped, text, frame.at(0u)});
        text = grouped;
    }

    const u32 base = flags & 0x4Au;
    const bool nonzero = (low | high) != 0u;
    if (base == 0x40u || base == 8u) {
        base_prefix_678(rt, flags, nonzero, literals, text, frame.at(0u));
    } else if (signed_of(high) < 0) {
        const u32 count = word(rt, frame.at(0u));
        const u32 minus = u8_at(rt, literals);
        text -= 1u;
        put8(rt, text, minus);
        put(rt, frame.at(0u), count + 1u);
    } else if (nonzero && (flags & 0x800u) != 0u) {
        const u32 plus = u8_at(rt, literals + 1u);
        text -= 1u;
        const u32 count = word(rt, frame.at(0u));
        put8(rt, text, plus);
        put(rt, frame.at(0u), count + 1u);
    }

    length = word(rt, frame.at(0u));
    const s32 width = s32_at(rt, ios + 8u);
    if (signed_of(length) < width) pad(static_cast<u32>(width));
    write_out_678(rt, ctx, frame.base(), ios, text, length);
}

// num_put of an unsigned 64-bit integer (t0:t1): a0 = locale/this, a1 = output iterator {stream buffer, failed}, a2 = ios,
// a3 = fill character. Formats with base prefix, grouping and padding, writes it and returns the iterator.
void func_08C67BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 iterator = argument(ctx, 1);
    const u32 ios = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    const u32 low = argument(ctx, 4);
    const u32 high = argument(ctx, 5);
    GuestVarFrame frame(ctx, 0x70u);
    const u32 stream = word(rt, iterator);
    const u32 stream_failed = u8_at(rt, iterator + 4u);
    put(rt, frame.at(0x18u), self);
    put(rt, frame.at(0x1Cu), fill);
    put(rt, frame.at(0x14u), stream);
    put(rt, frame.at(0x10u), stream_failed);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u, stream_failed, ios, fill});
    const u32 facets = word(rt, word(rt, ios + 0x6Cu) + 0xCu);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    const u32 cache = number_cache_678(rt, ctx, ios, facets + index * 4u, index);

    const u32 flags = word(rt, ios + 0xCu);
    GuestFrame digits_room(ctx, 0x40u);
    const u32 buffer = digits_room.at(0u);
    const u32 literals = cache + 0x26u;
    // a1 is not set for this call: it holds what the last callee left there.
    const u32 leftover = argument(ctx, 1);
    u32 length = call(rt, ctx, 0x08C5B850u, {buffer + 0x28u, leftover, low, high, literals, flags, 0u});
    const u32 grouping_used = u8_at(rt, cache + 0x10u);
    u32 text = buffer - length + 0x28u;
    put(rt, frame.at(0u), length);

    if (grouping_used != 0u) {
        const u32 grouped = frame.alloca_bytes(length * 2u, 0x20u, 4) + 2u;
        const u32 separator = static_cast<u32>(s8_at(rt, cache + 0x25u));
        const u32 grouping = word(rt, cache + 8u);
        const u32 grouping_size = word(rt, cache + 0xCu);
        call(rt, ctx, 0x08C59E34u,
             {word(rt, frame.at(0x18u)), grouping, grouping_size, separator, ios, grouped, text, frame.at(0u)});
        text = grouped;
    }

    const u32 base = flags & 0x4Au;
    if (base == 0x40u || base == 8u) base_prefix_678(rt, flags, (low | high) != 0u, literals, text, frame.at(0u));

    length = word(rt, frame.at(0u));
    const s32 width = s32_at(rt, ios + 8u);
    if (signed_of(length) < width) {
        const u32 padded = frame.alloca_bytes(static_cast<u32>(width), 0x1Eu, 4);
        call(rt, ctx, 0x08C5F858u,
             {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), static_cast<u32>(width), ios, padded, text, frame.at(0u)});
        length = word(rt, frame.at(0u));
        text = padded;
    }
    write_out_678(rt, ctx, frame.base(), ios, text, length);
}

// Calls 0x08C699FC(a0, copy of the pair at a1, copy of the pair at a2, a3, t0, t1) and returns its result.
void func_08C6A670(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{31u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 right_low = word(rt, right);
    const u32 left_high = word(rt, left + 4u);
    const u32 left_low = word(rt, left);
    const u32 right_high = word(rt, right + 4u);
    put(rt, frame.at(0x14u), left_high);
    put(rt, frame.at(0x10u), left_low);
    put(rt, frame.at(0xCu), right_high);
    put(rt, frame.at(0x8u), right_low);
    give_pair(ctx, left_high, left_low);  // v0, v1 as the callee finds them
    call(rt, ctx, 0x08C699FCu,
         {object, frame.at(0x10u), frame.at(0x8u), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5), right_high, right_low});
}

} // namespace st_08C677D4
} // namespace gt::game

GT_DECOMP(0x08C677D4u, gt::game::st_08C677D4::func_08C677D4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C67BD8u, gt::game::st_08C677D4::func_08C67BD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C6A670u, gt::game::st_08C677D4::func_08C6A670, gt::ReturnKind::Word);
