// Structured rewrites of functions from 08C548C4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Constructor: vtable 0x08CDB174 at self, 0x08CDB088 at self + 8, self + 4 cleared, self + 8 built (0x08B6543C), then the
// caller tail-calls 0x08B64654(self).
void func_08C55D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CDB174u);
        put(rt, self + 8u, 0x08CDB088u);
        put(rt, self + 4u, 0u);
        call(rt, ctx, 0x08B6543Cu, {self + 8u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Stream extraction into *out through the handler at +0x84 of the base object (virtual +0xC), OR-ing the flags it
// reports into the state word; a missing handler throws. Returns the stream.
void func_08C581D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    put(rt, frame.at(4u), 0u);  // the flags the handler reports
    const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
    const u32 handler = word(rt, base + 0x84u);
    if (handler == 0u) {
        call(rt, ctx, 0x08B5A9FCu);
        call(rt, ctx, 0x08B62198u);
        return;
    }
    const u32 table = word(rt, handler);
    put(rt, frame.at(0x1Cu), word(rt, base + 0x78u));
    put(rt, frame.at(0x18u), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0u);
    const u32 method = word(rt, table + 0xCu);
    give_pair(ctx, method, 0xFFFFFFFFu);
    const GuestResult parsed = call_full(rt, ctx, method,
                                         {handler, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u), table});
    put(rt, frame.at(0xCu), parsed.v0);
    put(rt, frame.at(0x10u), parsed.v1);
    put(rt, frame.at(0x30u), parsed.v0);
    put(rt, frame.at(0x34u), parsed.v1);
    u32 flags = word(rt, frame.at(4u));
    if ((flags & 4u) == 0u) {
        put(rt, out, word(rt, frame.at(8u)));
    } else {
        flags |= 4u;
        put(rt, frame.at(4u), flags);
    }
    if (flags == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 object = stream + word(rt, word(rt, stream) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {object, word(rt, object + 0x14u) | flags, flags});
    give(ctx, stream);
}

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
// Returns the method's v0 and, in v1, the low byte of its v1.
void func_08C59D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0x20u);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), argument(ctx, 6)});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, low_byte);
}

// Format-string scanner over [t1, t2): plain characters go to the stream of the {stream, failed} state at a1; each '%'
// conversion (optionally modified by E or O) goes to virtual +8 of a0 with a2, a3 and t0. Returns the state's stream.
void func_08C5BA40(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 extra = argument(ctx, 4);
    u32 cursor = argument(ctx, 5);
    const u32 end = argument(ctx, 6);
    GuestFrame frame(ctx, 0x70u);
    const u32 failed = u8_at(rt, state + 4u);
    const u32 first_stream = word(rt, state);
    put(rt, frame.at(0x34u), extra);
    put(rt, frame.at(0x30u), fill);
    put8(rt, frame.at(0x14u), failed);
    put(rt, frame.at(0x10u), first_stream);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {source + 0x6Cu});
    while (cursor != end) {
        if (narrow_character_r427(rt, ctx, facet, s8_at(rt, cursor)) != '%') {
            if (u8_at(rt, frame.at(0x14u)) == 0u) {
                const u32 character = u8_at(rt, cursor);
                const u32 stream = word(rt, frame.at(0x10u));
                const u32 position = word(rt, stream + 0x14u);
                u32 written;
                if (position < word(rt, stream + 0x18u)) {
                    put8(rt, position, character);
                    put(rt, stream + 0x14u, position + 1u);
                    written = character;
                } else {
                    written = call_virtual(rt, ctx, stream, 0x34u, {stream, character});
                }
                if (written == 0xFFFFFFFFu) put8(rt, frame.at(0x14u), 1u);
            }
            cursor += 1u;
            continue;
        }
        if (cursor + 1u == end) break;
        s32 conversion = narrow_character_r427(rt, ctx, facet, s8_at(rt, cursor + 1u));
        s32 modifier = 0;
        if (conversion == 'E' || conversion == 'O') {
            modifier = conversion;
            cursor += 2u;
            if (cursor == end) break;
            conversion = narrow_character_r427(rt, ctx, facet, s8_at(rt, cursor));
        } else {
            cursor += 1u;
        }
        const u32 next_stream = call_virtual(rt, ctx, out, 8u,
                                             {out, frame.at(0x10u), source, fill, extra, static_cast<u32>(conversion),
                                              static_cast<u32>(modifier)});
        const u32 next_failed = given_high(ctx);
        put(rt, frame.at(0x24u), next_failed);
        put(rt, frame.at(0x10u), next_stream);
        put8(rt, frame.at(0x14u), next_failed);
        put(rt, frame.at(0x20u), next_stream);
        put(rt, frame.at(0x8u), next_stream);
        put8(rt, frame.at(0xCu), next_failed);
        cursor += 1u;
    }
    const u32 final_stream = word(rt, frame.at(0x10u));
    put8(rt, frame.at(0x4u), u8_at(rt, frame.at(0x14u)));
    give_pair(ctx, final_stream, u8_at(rt, frame.at(0x4u)));
}

} // namespace st_08C548C4
} // namespace gt::game

GT_DECOMP(0x08C55D88u, gt::game::st_08C548C4::func_08C55D88, gt::ReturnKind::Word);
GT_DECOMP(0x08C581D0u, gt::game::st_08C548C4::func_08C581D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C59D8Cu, gt::game::st_08C548C4::func_08C59D8C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5BA40u, gt::game::st_08C548C4::func_08C5BA40, gt::ReturnKind::Word);
