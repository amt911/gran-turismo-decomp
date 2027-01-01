// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6A6C0 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08C6A6C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6A6C0;

// Runs the parse 0x08C6C56C on copies of the two stream records with the base flags of the state at +0xC replaced by 8, then
// restores them; unless bit 2 of *watcher is set, the parsed word lands in *out. Returns the call's pair.
GT_FUNCTION(0x08C6D18Cu, NumGet_do_get_pointer, DoubleWord, (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C6D18C_1> record_a, Ptr<Object_08C6D18C_2> record_b, Ptr<Object_08C6B8FC_3> state, Ptr<Object_08C6D18C_4> watcher, Ptr<u32> out)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[2], local_C, 0xCu);
    const u32 flags = state->flags;
    const u32 b_node = record_b->b_node;
    const u32 a_value = record_a->a_value;
    const u32 a_node = record_a->a_node;
    const u32 b_value = record_b->b_value;
    state->flags = (flags & 0xFFFFFFB5u) | 8u;
    put(game, frame.at(0x18u), a_value);
    put(game, frame.at(0x14u), a_node);
    local_C[1] = b_value;
    local_C[0] = b_node;
    const u64 end = parse_unsigned_number_2(game, self, frame.at(0x14u), address_of(local_C[0]), state, watcher, address_of(local_0));
    const u32 watched = watcher->watched;
    state->flags = flags;
    if ((watched & 4u) == 0u) *out = local_0;
    return pair(static_cast<u32>(end), static_cast<u32>(end >> 32));
}

// Initialises the 0x20-byte position object from the stream at owner+0x20: all invalid (-1), and unless the seek 0x08B78E7C
// (value, direction from `mode`) fails, the offset 0x08B79048 reports. Returns the object.
GT_FUNCTION(0x08C6F6B4u, StdioSyncFilebuf_seekoff, Word, (Game &game, Ptr<Object_08C6F458> self, Ptr<Object_08C6F6B4_1> owner, u32 value, u32, u32 mode)) {
    GT_FRAME(0x30u);
    self->method_table[0u] = 0xFFFFFFFFu;
    self->method_table[1u] = 0xFFFFFFFFu;
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    u32 direction = 0u;
    if (mode != 0u) direction = mode == 1u ? 1u : 2u;
    if (seek_stream_3(game, owner->stream, value, direction) == 0u) {
        const u32 position = get_current_stream_position(game, owner->stream);
        self->method_table[0u] = position;
        self->method_table[1u] = static_cast<u32>(signed_of(position) >> 31);
        for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    }
    return self;
}

// Calls 0x08B79698 on the stream at self+0x20 and passes its result with that stream to 0x08B7EF8C.
GT_FUNCTION(0x08C6F7E8u, StdioSyncFilebuf_underflow, Word, (Game &game, Ptr<Object_08C6F458> self)) {
    u32 result;
    u32 stream;
    {
        GT_FRAME(0x10u);
        result = get_stream_char(game, self->stream);
        stream = self->stream;
    }
    return push_back_character_3(game, result, stream);
}

// Jumps to the function pointer in a1, leaving the arguments as they are.
GT_FUNCTION(0x08C6FE68u, func_08C6FE68, Word, (Game &game, u32 a0, u32 method)) {
    static_cast<void>(game.rt);
    return call_address(game, method, {a0, method}).v0;
}

// Applies the manipulator `method` to the virtual base of `self` (offset at vtable[-3]) and returns `self`.
GT_FUNCTION(0x08C6FEA8u, apply_manipulator_3, Word, (Game &game, Ptr<u32> value, u32 manipulator)) {
    const Ptr<u32> self = value;
    const u32 method = manipulator;
    GT_FRAME(0x10u);
    const u32 base = self + word(game, *self - 0xCu);
    call_pointer(game, method, {base, method});
    return self;
}

// Constructs the object: its part at +4 by 0x08B65660, then the two vtables and the cleared fields of that part.
GT_FUNCTION(0x08C6FF80u, func_08C6FF80, Word, (Game &game, Ptr<Object_08C6FF80> object)) {
    const Ptr<Object_08B6534C> part = address_of(object->subobject);
    GT_FRAME(0x10u);
    IosBase_construct(game, part);
    object->subobject.method_table = methods_08CDBDA8;
    part->f74 = 0u;
    part->f84 = 0u;
    object->method_table = methods_08CDBD94;
    part->f70 = 0u;
    part->f75 = 0u;
    part->child = 0u;
    part->f7C = 0u;
    part->f80 = 0u;
    return methods_08CDBD94;
}

// Writes through the sink at +0x78 of the stream's virtual base (virtual 0x30, `data`, `count`); a short write sets the
// stream's bad bit by 0x08C54CFC.
GT_FUNCTION(0x08C70078u, write_bytes, Word, (Game &game, Ptr<Object_08C70078> self, u32 data, u32 count)) {
    u32 written = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C70078_info> info = self + word(game, self->info_offset - 0xCu);
        const u32 sink = info->f78;
        if ((written = call_virtual(game, sink, 0x30u, {sink, data, count}).v0) == count) return written;
    }
    const u32 vtable = self->info_offset;
    const Ptr<Object_08C70078_bad> base = self + word(game, vtable - 0xCu);
    const u32 bad_state = base->state | 1u;
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), bad_state);
}

// Initialises the 0x20-byte position object to invalid; if the source stream has not failed (bits 0 and 2 of +0x14), asks its
// sink (virtual 0x10: offset 0, from the current place, output mode) for the real position. Returns the object.
GT_FUNCTION(0x08C70444u, get_stream_position_2, Word, (Game &game, Ptr<Object_08C70444> value, Ptr<Object_08C70444_1> source_stream)) {
    const Ptr<Object_08C70444> object = value;
    const Ptr<Object_08C70444_1> source = source_stream;
    GT_FRAME(0x50u);
    const u32 vtable = source->method_table;
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    const u32 base_offset = word(game, vtable - 0xCu);
    object->f4 = 0xFFFFFFFFu;
    const Ptr<Object_08C70444_info> info = source + base_offset;
    object->f0 = 0xFFFFFFFFu;
    if ((info->flags & 5u) == 0u) {
        const u32 sink = info->sink;
        const u32 answer = frame.at(0x20u);
        return catching(game, [&]() -> u32 {
            call_virtual(game, sink, 0x10u, {answer, sink, 0u, 0u, 1u, 0x10u});
            for (u32 offset = 0u; offset < 0x20u; offset += 4u) {
                put(game, object + offset, word(game, answer + offset));
            }
            return object;
        }, [&](u32 exception) -> u32 {
            mark_stream(game, source, exception);
            return object;
        });
    }
    return object;
}

} // namespace gt::game

