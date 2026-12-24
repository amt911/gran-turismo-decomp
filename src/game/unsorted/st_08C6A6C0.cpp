// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6A6C0 {

using namespace gt::game::structured;

namespace {

// The character a stream node {vtable, -, cursor at +8, end at +0xC} is on: the byte at the cursor, or virtual 0x24 past the end.
static u32 peek_character_679(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const u32 cursor = word(rt, node + 8u);
    if (cursor < word(rt, node + 0xCu)) return u8_at(rt, cursor);
    return call_virtual(rt, ctx, node, 0x24u, {node});
}

} // namespace

// Runs the parse 0x08C6C56C on copies of the two stream records with the base flags of the state at +0xC replaced by 8, then
// restores them; unless bit 2 of *watcher is set, the parsed word lands in *out. Returns the call's pair.
void func_08C6D18C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), record_a = argument(ctx, 1), record_b = argument(ctx, 2);
    const u32 state = argument(ctx, 3), watcher = argument(ctx, 4), out = argument(ctx, 5);
    GuestFrame frame(ctx, 0x50u);
    const u32 flags = word(rt, state + 0xCu);
    const u32 b_node = word(rt, record_b);
    const u32 a_value = word(rt, record_a + 4u);
    const u32 a_node = word(rt, record_a);
    const u32 b_value = word(rt, record_b + 4u);
    put(rt, state + 0xCu, (flags & 0xFFFFFFB5u) | 8u);
    put(rt, frame.at(0x18u), a_value);
    put(rt, frame.at(0x14u), a_node);
    put(rt, frame.at(0x10u), b_value);
    put(rt, frame.at(0x0Cu), b_node);
    const u64 end = call_wide(rt, ctx, 0x08C6C56Cu,
                              {self, frame.at(0x14u), frame.at(0x0Cu), state, watcher, frame.at(0u)});
    const u32 watched = word(rt, watcher);
    put(rt, state + 0xCu, flags);
    if ((watched & 4u) == 0u) put(rt, out, word(rt, frame.at(0u)));
    give_pair(ctx, static_cast<u32>(end), static_cast<u32>(end >> 32));
}

// Initialises the 0x20-byte position object from the stream at owner+0x20: all invalid (-1), and unless the seek 0x08B78E7C
// (value, direction from `mode`) fails, the offset 0x08B79048 reports. Returns the object.
void func_08C6F6B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), owner = argument(ctx, 1), value = argument(ctx, 2), mode = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 4u, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(rt, self + offset, 0u);
    u32 direction = 0u;
    if (mode != 0u) direction = mode == 1u ? 1u : 2u;
    if (call(rt, ctx, 0x08B78E7Cu, {word(rt, owner + 0x20u), value, direction}) == 0u) {
        const u32 position = call(rt, ctx, 0x08B79048u, {word(rt, owner + 0x20u)});
        put(rt, self, position);
        put(rt, self + 4u, static_cast<u32>(signed_of(position) >> 31));
        for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(rt, self + offset, 0u);
    }
    give(ctx, self);
}

// Calls 0x08B79698 on the stream at self+0x20 and passes its result with that stream to 0x08B7EF8C.
void func_08C6F7E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result, stream;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B79698u, {word(rt, self + 0x20u)});
        stream = word(rt, self + 0x20u);
    }
    tail_call(ctx, 0x08B7EF8Cu, {result, stream});
}

// Stream output of the string `other` to the stream `self`, padded to the field width when that is larger than the string.
// A short write sets the stream's bad bit; the flush-each-output flag (0x2000) is honoured at the end. Returns self.
void func_08C6F818(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), other = argument(ctx, 1);
    gt::GuestVarFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08C70314u, {frame.at(0u), self});  // the sentry: {ok byte, stream}
    if (u8_at(rt, frame.at(0u)) != 0u) {
        u32 source = word(rt, other);
        u32 length = word(rt, source - 0xCu);
        const u32 record = self + word(rt, word(rt, self) - 0xCu);
        const u32 width = word(rt, record + 8u);
        if (signed_of(length) < signed_of(width)) {
            const u32 has_fill = u8_at(rt, record + 0x75u);
            const u32 buffer = frame.alloca_bytes(width, 0x1Eu, 4u);
            if (has_fill == 0u) {
                put8(rt, record + 0x74u, call(rt, ctx, 0x08C5477Cu, {record, 0x20u}));
                put8(rt, record + 0x75u, 1u);
            }
            const u32 fill = static_cast<u32>(s8_at(rt, record + 0x74u));
            call(rt, ctx, 0x08C5F3E4u, {record, fill, buffer, source, width, length, 0u});
            source = buffer;
            length = width;
        }
        const u32 info = self + word(rt, word(rt, self) - 0xCu);
        const u32 sink = word(rt, info + 0x78u);
        if (call_virtual(rt, ctx, sink, 0x30u, {sink, source, length}) != length) {
            const u32 bad = self + word(rt, word(rt, self) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {bad, word(rt, bad + 0x14u) | 1u});
        }
        put(rt, self + word(rt, word(rt, self) - 0xCu) + 8u, 0u);
    }
    const u32 stream = word(rt, frame.at(4u));
    const u32 state = stream + word(rt, word(rt, stream) - 0xCu);
    if ((word(rt, state + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 holder = word(rt, frame.at(4u));
        const u32 info = holder + word(rt, word(rt, holder) - 0xCu);
        const u32 sink = word(rt, info + 0x78u);
        if (sink != 0u && call_virtual(rt, ctx, sink, 0x18u, {sink}) == 0xFFFFFFFFu) {
            const u32 again = word(rt, frame.at(4u));
            const u32 bad = again + word(rt, word(rt, again) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {bad, word(rt, bad + 0x14u) | 1u});
        }
    }
    give(ctx, self);
}

// Jumps to the function pointer in a1, leaving the arguments as they are.
void func_08C6FE68(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 method = argument(ctx, 1);
    tail_call(ctx, method, {argument(ctx, 0), method});
}

// Applies the manipulator `method` to the virtual base of `self` (offset at vtable[-3]) and returns `self`.
void func_08C6FEA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), method = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    call_pointer(rt, ctx, method, {base, method});
    give(ctx, self);
}

// Constructs the object: its part at +4 by 0x08B65660, then the two vtables and the cleared fields of that part.
void func_08C6FF80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 part = object + 4u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B65660u, {part});
    put(rt, object + 4u, 0x08CDBDA8u);
    put8(rt, part + 0x74u, 0u);
    put(rt, part + 0x84u, 0u);
    put(rt, object, 0x08CDBD94u);
    put(rt, part + 0x70u, 0u);
    put8(rt, part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    give(ctx, 0x08CDBD94u);
}

// Writes through the sink at +0x78 of the stream's virtual base (virtual 0x30, data a1, count a2); a short write sets the
// stream's bad bit by 0x08C54CFC.
void func_08C70078(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), data = argument(ctx, 1), count = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 info = self + word(rt, word(rt, self) - 0xCu);
        const u32 sink = word(rt, info + 0x78u);
        if (call_virtual(rt, ctx, sink, 0x30u, {sink, data, count}) == count) return;
    }
    const u32 vtable = word(rt, self);
    const u32 bad = self + word(rt, vtable - 0xCu);
    const u32 state = word(rt, bad + 0x14u) | 1u;
    give(ctx, vtable);
    tail_call(ctx, 0x08C54CFCu, {bad, state});
}

// Initialises the 0x20-byte position object to invalid; if the source stream has not failed (bits 0 and 2 of +0x14), asks its
// sink (virtual 0x10: offset 0, from the current place, output mode) for the real position. Returns the object.
void func_08C70444(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 vtable = word(rt, source);
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(rt, object + offset, 0u);
    const u32 base_offset = word(rt, vtable - 0xCu);
    put(rt, object + 4u, 0xFFFFFFFFu);
    const u32 info = source + base_offset;
    put(rt, object, 0xFFFFFFFFu);
    if ((word(rt, info + 0x14u) & 5u) == 0u) {
        const u32 sink = word(rt, info + 0x78u);
        const u32 answer = frame.at(0x20u);
        call_virtual(rt, ctx, sink, 0x10u, {answer, sink, 0u, 0u, 1u, 0x10u});
        for (u32 offset = 0u; offset < 0x20u; offset += 4u) {
            put(rt, object + offset, word(rt, answer + offset));
        }
    }
    give(ctx, object);
}

} // namespace st_08C6A6C0
} // namespace gt::game

GT_DECOMP(0x08C6D18Cu, gt::game::st_08C6A6C0::func_08C6D18C, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F6B4u, gt::game::st_08C6A6C0::func_08C6F6B4, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F7E8u, gt::game::st_08C6A6C0::func_08C6F7E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F818u, gt::game::st_08C6A6C0::func_08C6F818, gt::ReturnKind::Word);
GT_DECOMP(0x08C6FE68u, gt::game::st_08C6A6C0::func_08C6FE68, gt::ReturnKind::Word);
GT_DECOMP(0x08C6FEA8u, gt::game::st_08C6A6C0::func_08C6FEA8, gt::ReturnKind::Word);
GT_DECOMP(0x08C6FF80u, gt::game::st_08C6A6C0::func_08C6FF80, gt::ReturnKind::Word);
GT_DECOMP(0x08C70078u, gt::game::st_08C6A6C0::func_08C70078, gt::ReturnKind::Word);
GT_DECOMP(0x08C70444u, gt::game::st_08C6A6C0::func_08C70444, gt::ReturnKind::Word);
