// Structured rewrites of functions from 08C501E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C501E0 {

using namespace gt::game::structured;

namespace {

// Calls the method at `slot` of the object's vtable (a0) with a copy of the record (word + tag byte) at a1; a2, the
// signed byte a3, a4, a5 and a6 are passed on. v0 is the method's result; v1 is the byte the method left in v1.
static void call_record_method_r194(Runtime &rt, AllegrexContext &ctx, u32 slot) {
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
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), argument(ctx, 6)});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

// The current character of a stream buffer read at `position`: that byte while it is before the end, else virtual +0x24.
static u32 peek_stream_r194(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 position) {
    if (position < word(rt, stream + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, stream, 0x24u, {stream});
}

} // namespace

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59D8C(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r194(rt, ctx, 0x20u);
}

// Parses from the stream range [*a1, *a2) with the facet of the locale in a3 (flags at t0, value at t1); returns the new
// position pair and sets flag 2 when "left is at its end" equals "right is at its end".
void func_08C61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 left_range = argument(ctx, 1);
    const u32 right_range = argument(ctx, 2);
    const u32 format = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra_argument = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u},
                         {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    put(rt, frame.at(0x30u), flags);
    const u32 left_stream = word(rt, left_range);
    const u32 right_stream = word(rt, right_range);
    const u32 left_position = word(rt, left_range + 4u);
    const u32 right_position = word(rt, right_range + 4u);
    const u32 id = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 facets = word(rt, format + 0x6Cu);
    const u32 count = word(rt, facets + 8u);
    const u32 entries = word(rt, facets + 4u);
    const u32 entry = id < count ? word(rt, entries + id * 4u) : 0u;

    // The values the "facet missing" path goes on with, should 0x08B5A9FC return.
    u32 stream = format;
    u32 current = self;
    u32 left_char = extra_argument;
    u32 right_char = right_position;
    if (entry == 0u) {
        give_pair(ctx, 0u, entries);
        call(rt, ctx, 0x08B5A9FCu, {id});
        right_char = peek_stream_r194(rt, ctx, right_stream, given_high(ctx));
    } else {
        const u32 facet = word(rt, entry + 8u);
        const u32 method = word(rt, facet + 0x10u);
        put(rt, frame.at(0x14u), left_position);
        put(rt, frame.at(0x10u), left_stream);
        put(rt, frame.at(0xCu), right_position);
        put(rt, frame.at(8u), right_stream);
        const GuestResult parsed = call_full(rt, ctx, 0x08C5FBACu,
                                             {self, frame.at(0x10u), frame.at(8u), format, word(rt, frame.at(0x30u)),
                                              extra_argument, method});
        stream = parsed.v0;
        current = parsed.v1;
        put(rt, frame.at(0x20u), parsed.v0);
        put(rt, frame.at(0x24u), parsed.v1);
        put(rt, frame.at(0x10u), parsed.v0);
        put(rt, frame.at(0x14u), parsed.v1);
        left_char = 0xFFFFFFFFu;
        if (stream != 0u) {
            left_char = current;
            if (current == 0xFFFFFFFFu) {
                left_char = peek_stream_r194(rt, ctx, stream, word(rt, stream + 8u));
                current = left_char;
                if (left_char == 0xFFFFFFFFu) {
                    current = 0xFFFFFFFFu;
                    stream = 0u;
                }
            }
        }
        if (right_stream == 0u) {
            right_char = 0xFFFFFFFFu;
        } else if (right_position == 0xFFFFFFFFu) {
            right_char = peek_stream_r194(rt, ctx, right_stream, word(rt, right_stream + 8u));
        }
    }

    if ((left_char == 0xFFFFFFFFu) == (right_char == 0xFFFFFFFFu)) put(rt, flags, word(rt, flags) | 2u);
    give_pair(ctx, stream, current);
}

} // namespace st_08C501E0
} // namespace gt::game

GT_DECOMP(0x08C59D8Cu, gt::game::st_08C501E0::func_08C59D8C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C61010u, gt::game::st_08C501E0::func_08C61010, gt::ReturnKind::DoubleWord);
