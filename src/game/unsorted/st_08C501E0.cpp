// Structured rewrites of functions from 08C501E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C501E0 {

using namespace gt::game::structured;

} // namespace st_08C501E0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C501E0;

// The table walk of 0x08C50034 over a ring: (object, count, source, visitor, bounds {limit, span}); index and table value at
// or past `limit` are moved up by `span` before visitor(object, position, target).
GT_FUNCTION(0x08C501E0u, unshuffle_ring_elements, Void, (Game &game, Ptr<Object_08B2A634> object, u32 count, Ptr<Object_08B1EDE8> source, u32 visitor, Ptr<Object_08C501E0_4> bounds)) {
    GT_FRAME(0x50u);
    const u32 limit = bounds->limit;
    const u32 span = bounds->span;
    const u32 linear = count < limit ? count : count - span;
    const u32 size = linear - 1u;
    put(game, frame.at(0x10u), object);
    put(game, frame.at(0x14u), source);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    u32 bytes = 0u;
    Ptr<u16> table = 0u;
    if (size != 0u) {
        bytes = size * 2u;
        table = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    put(game, frame.at(0xCu), table + bytes);
    put(game, frame.at(4u), table);
    put(game, frame.at(8u), table);
    put16(game, frame.at(2u), 0u);
    call_fill_halves(game, table, size, frame.at(2u));
    put(game, frame.at(8u), bytes + word(game, frame.at(4u)));
    if (size != 0u) {
        // One entry per round, from the last entry down: 0x08B1EF70(source, rounds) gives the multiplier, the entry gets
        // the low halfword of multiplier * rounds as a float (rounded toward zero).
        u32 entry_offset = size * 2u - 2u;
        u32 rounds = linear;
        for (u32 index = 1u; index != size + 1u; ++index, entry_offset -= 2u) {
            const Ptr<u16> entry = entry_offset + word(game, frame.at(4u));
            const float multiplier = get_random_unit_float(game, word(game, frame.at(0x14u)));
            const float product = psp_mul(multiplier, static_cast<float>(rounds));
            --rounds;
            *entry = static_cast<u32>(gt::trunc_word(product));
        }
    }
    if (linear < 2u) {
    } else {
        u32 offset = 0u;
        for (u32 index = 1u; index != linear; ++index, offset += 2u) {
            const u32 value = u16_at(game, word(game, frame.at(4u)) + offset);
            const u32 position = index < limit ? index : index + span;
            const u32 target = value < limit ? value : value + span;
            low_word_before(game, value + span);
            call_address(game, visitor, {word(game, frame.at(0x10u)), position, target});
        }
    }
    func_08C4FC40(game, word(game, frame.at(4u)), word(game, frame.at(8u)));
    if (word(game, frame.at(4u)) != 0u) gt_libc_free(game, word(game, frame.at(4u)));
}

// (a0 = object, a1 = source stream; v0 = object): the object's words +0 and +4 become -1 and +8..+0x1C zero; unless bit 0 or 2
// is set at +0x14 of the source's sub-object, its stream at +0x78 (virtual +0x10) gives eight words for the object and sp.
GT_FUNCTION(0x08C557CCu, get_stream_position, Word, (Game &game, Ptr<u32> object, Ptr<Object_08C557CC_1> source)) {
    GT_FRAME(0x50u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    const u32 source_table = source->f0;
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    const u32 sub_offset = word(game, source_table - 0xCu);
    object[1u] = 0xFFFFFFFFu;
    const Ptr<Object_08C557CC_sub> sub = source + sub_offset;
    *object = 0xFFFFFFFFu;
    if ((sub->flags & 5u) != 0u) {
        return object;
    }
    const Ptr<Object_08C557CC_stream> stream = sub->stream;
    return catching(game, [&]() -> u32 {
        call_pointer(game, stream->method_table->f10, {frame.at(0x20u), stream, 0u, 0u, 1u, 8u});
        u32 block[8];
        for (u32 index = 0u; index < 8u; ++index) block[index] = word(game, frame.at(0x20u + 4u * index));
        for (u32 index = 0u; index < 8u; ++index) object[index] = block[index];
        for (u32 index = 0u; index < 8u; ++index) put(game, frame.at(4u * index), block[index]);
        return object;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, source, exception);
        return object;
    });
}

// (a0 = object, a1 = destination, a2 = limit): inside a sentry (0x08C55FDC), the object's source gives a count (end - begin, or
// virtual +0x1C when empty) and virtual +0x20 copies min(limit, count); -1 sets state bit 1. Returns the object's word +4.
GT_FUNCTION(0x08C5693Cu, read_available_characters, Word, (Game &game, Ptr<Object_08C5693C> object, u32 destination, u32 limit)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    put(game, frame.at(0x10u), limit);
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    return catching(game, [&]() -> u32 {
        if (local_0 != 0u) {
            const Ptr<Object_08C5693C_base> base = object + word(game, object->method_table - 0xCu);
            const Ptr<Object_08C5693C_source> source = base->source;
            const u32 end = source->fC;
            u32 available = end - source->position;
            if (available == 0u) {
                available = call_pointer(game, source->f0->f1C, {source, 0u, 0u}).v0;
            }
            put(game, frame.at(4u), available);
            if (signed_of(available) > 0) {
                const u32 table = object->method_table;
                const s32 wanted = s32_at(game, frame.at(0x10u));
                const Ptr<Object_08C5693C_now> now = object + word(game, table - 0xCu);
                const Ptr<Object_08C5693C_stream> stream = now->stream;
                const Ptr<Object_08C5693C_smaller> smaller = wanted < signed_of(available) ? frame.at(0x10u) : frame.at(4u);
                const u32 amount = smaller->amount;
                const u32 copied = call_pointer(game, stream->method_table->f20, {stream, destination, amount, smaller}).v0;
                object->f4 = copied;
            } else if (available == 0xFFFFFFFFu) {
                const Ptr<Object_08C5693C_block> block = object + word(game, object->method_table - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(block), block->flags | 2u);
            }
        }
        return object->f4;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return object->f4;
    });
}

} // namespace gt::game

