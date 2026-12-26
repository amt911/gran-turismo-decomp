// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C6A6C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6A6C0;

// Runs the parse 0x08C6C56C on copies of the two stream records with the base flags of the state at +0xC replaced by 8, then
// restores them; unless bit 2 of *watcher is set, the parsed word lands in *out. Returns the call's pair.
GT_FUNCTION(0x08C6D18Cu, func_08C6D18C, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 self = a0, record_a = a1, record_b = a2;
    const u32 state = a3, watcher = a4, out = a5;
    Frame frame(game, 0x50u);
    const u32 flags = word(game, state + 0xCu);
    const u32 b_node = word(game, record_b);
    const u32 a_value = word(game, record_a + 4u);
    const u32 a_node = word(game, record_a);
    const u32 b_value = word(game, record_b + 4u);
    put(game, state + 0xCu, (flags & 0xFFFFFFB5u) | 8u);
    put(game, frame.at(0x18u), a_value);
    put(game, frame.at(0x14u), a_node);
    put(game, frame.at(0x10u), b_value);
    put(game, frame.at(0x0Cu), b_node);
    const u64 end = func_08C6C56C(game, self, frame.at(0x14u), frame.at(0x0Cu), state, watcher, frame.at(0u));
    const u32 watched = word(game, watcher);
    put(game, state + 0xCu, flags);
    if ((watched & 4u) == 0u) put(game, out, word(game, frame.at(0u)));
    return pair(static_cast<u32>(end), static_cast<u32>(end >> 32));
}

// Initialises the 0x20-byte position object from the stream at owner+0x20: all invalid (-1), and unless the seek 0x08B78E7C
// (value, direction from `mode`) fails, the offset 0x08B79048 reports. Returns the object.
GT_FUNCTION(0x08C6F6B4u, func_08C6F6B4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4)) {
    const u32 self = a0, owner = a1, value = a2, mode = a4;
    Frame frame(game, 0x30u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 4u, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    u32 direction = 0u;
    if (mode != 0u) direction = mode == 1u ? 1u : 2u;
    if (func_08B78E7C(game, word(game, owner + 0x20u), value, direction) == 0u) {
        const u32 position = func_08B79048(game, word(game, owner + 0x20u));
        put(game, self, position);
        put(game, self + 4u, static_cast<u32>(signed_of(position) >> 31));
        for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    }
    return self;
}

// Calls 0x08B79698 on the stream at self+0x20 and passes its result with that stream to 0x08B7EF8C.
GT_FUNCTION(0x08C6F7E8u, func_08C6F7E8, Word, (Game &game, u32 self)) {
    u32 result, stream;
    {
        Frame frame(game, 0x10u);
        result = func_08B79698(game, word(game, self + 0x20u));
        stream = word(game, self + 0x20u);
    }
    return func_08B7EF8C(game, result, stream);
}

// Jumps to the function pointer in a1, leaving the arguments as they are.
GT_FUNCTION(0x08C6FE68u, func_08C6FE68, Word, (Game &game, u32 a0, u32 method)) {
    static_cast<void>(game.rt);
    return call_address(game, method, {a0, method}).v0;
}

// Applies the manipulator `method` to the virtual base of `self` (offset at vtable[-3]) and returns `self`.
GT_FUNCTION(0x08C6FEA8u, func_08C6FEA8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, method = a1;
    Frame frame(game, 0x10u);
    const u32 base = self + word(game, word(game, self) - 0xCu);
    call_pointer(game, method, {base, method});
    return self;
}

// Constructs the object: its part at +4 by 0x08B65660, then the two vtables and the cleared fields of that part.
GT_FUNCTION(0x08C6FF80u, func_08C6FF80, Word, (Game &game, u32 object)) {
    const u32 part = object + 4u;
    Frame frame(game, 0x10u);
    func_08B65660(game, part);
    put(game, object + 4u, 0x08CDBDA8u);
    put8(game, part + 0x74u, 0u);
    put(game, part + 0x84u, 0u);
    put(game, object, 0x08CDBD94u);
    put(game, part + 0x70u, 0u);
    put8(game, part + 0x75u, 0u);
    put(game, part + 0x78u, 0u);
    put(game, part + 0x7Cu, 0u);
    put(game, part + 0x80u, 0u);
    return 0x08CDBD94u;
}

// Writes through the sink at +0x78 of the stream's virtual base (virtual 0x30, data a1, count a2); a short write sets the
// stream's bad bit by 0x08C54CFC.
GT_FUNCTION(0x08C70078u, func_08C70078, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
    const u32 self = a0, data = a1, count = a2;
    {
        Frame frame(game, 0x10u);
        const u32 info = self + word(game, word(game, self) - 0xCu);
        const u32 sink = word(game, info + 0x78u);
        if ((result = call_virtual(game, sink, 0x30u, {sink, data, count}).v0) == count) return result;
    }
    const u32 vtable = word(game, self);
    const u32 bad = self + word(game, vtable - 0xCu);
    const u32 state = word(game, bad + 0x14u) | 1u;
    return func_08C54CFC(game, bad, state);
}

// Initialises the 0x20-byte position object to invalid; if the source stream has not failed (bits 0 and 2 of +0x14), asks its
// sink (virtual 0x10: offset 0, from the current place, output mode) for the real position. Returns the object.
GT_FUNCTION(0x08C70444u, func_08C70444, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = a0, source = a1;
    Frame frame(game, 0x50u);
    const u32 vtable = word(game, source);
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    const u32 base_offset = word(game, vtable - 0xCu);
    put(game, object + 4u, 0xFFFFFFFFu);
    const u32 info = source + base_offset;
    put(game, object, 0xFFFFFFFFu);
    if ((word(game, info + 0x14u) & 5u) == 0u) {
        const u32 sink = word(game, info + 0x78u);
        const u32 answer = frame.at(0x20u);
        call_virtual(game, sink, 0x10u, {answer, sink, 0u, 0u, 1u, 0x10u});
        for (u32 offset = 0u; offset < 0x20u; offset += 4u) {
            put(game, object + offset, word(game, answer + offset));
        }
    }
    return object;
}

} // namespace gt::game

GT_DECOMP(0x08C6F818u, gt::game::st_08C6A6C0::func_08C6F818, gt::ReturnKind::Word);
