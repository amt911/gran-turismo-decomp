// Structured rewrites of functions from 08C501E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C501E0 {

using namespace gt::game::structured;

// Calls virtual +0x1C of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4 and a5 go on, with the
// object's table and the record's first word after them.
void func_08C59D38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0x1Cu);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), table, value});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

} // namespace st_08C501E0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C501E0;

// The table walk of 0x08C50034 over a ring: (object, count, source, visitor, bounds {limit, span}); index and table value at
// or past `limit` are moved up by `span` before visitor(object, position, target).
GT_FUNCTION(0x08C501E0u, func_08C501E0, Void, (Game &game, u32 object, u32 count, u32 source, u32 visitor, u32 bounds)) {
    Frame frame(game, 0x50u);
    const u32 limit = word(game, bounds);
    const u32 span = word(game, bounds + 4u);
    const u32 linear = count < limit ? count : count - span;
    const u32 size = linear - 1u;
    put(game, frame.at(0x10u), object);
    put(game, frame.at(0x14u), source);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    u32 bytes = 0u;
    u32 table = 0u;
    if (size != 0u) {
        bytes = size * 2u;
        table = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    put(game, frame.at(0xCu), table + bytes);
    put(game, frame.at(4u), table);
    put(game, frame.at(8u), table);
    put16(game, frame.at(2u), 0u);
    func_08C4FD44(game, table, size, frame.at(2u));
    put(game, frame.at(8u), bytes + word(game, frame.at(4u)));
    if (size != 0u) {
        // One entry per round, from the last entry down: 0x08B1EF70(source, rounds) gives the multiplier, the entry gets
        // the low halfword of multiplier * rounds as a float (rounded toward zero).
        u32 entry_offset = size * 2u - 2u;
        u32 rounds = linear;
        for (u32 index = 1u; index != size + 1u; ++index, entry_offset -= 2u) {
            const u32 entry = entry_offset + word(game, frame.at(4u));
            const float multiplier = func_08B1EF70(game, word(game, frame.at(0x14u)));
            const float product = psp_mul(multiplier, static_cast<float>(rounds));
            --rounds;
            put16(game, entry, static_cast<u32>(gt::trunc_word(product)));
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
GT_FUNCTION(0x08C557CCu, func_08C557CC, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x50u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    const u32 source_table = word(game, source);
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    const u32 sub_offset = word(game, source_table - 0xCu);
    put(game, object + 4u, 0xFFFFFFFFu);
    const u32 sub = source + sub_offset;
    put(game, object, 0xFFFFFFFFu);
    if ((word(game, sub + 0x14u) & 5u) != 0u) {
        return object;
    }
    const u32 stream = word(game, sub + 0x78u);
    call_pointer(game, word(game, word(game, stream) + 0x10u), {frame.at(0x20u), stream, 0u, 0u, 1u, 8u});
    u32 block[8];
    for (u32 index = 0u; index < 8u; ++index) block[index] = word(game, frame.at(0x20u + 4u * index));
    for (u32 index = 0u; index < 8u; ++index) put(game, object + 4u * index, block[index]);
    for (u32 index = 0u; index < 8u; ++index) put(game, frame.at(4u * index), block[index]);
    return object;
}

// (a0 = object, a1 = destination, a2 = limit): inside a sentry (0x08C55FDC), the object's source gives a count (end - begin, or
// virtual +0x1C when empty) and virtual +0x20 copies min(limit, count); -1 sets state bit 1. Returns the object's word +4.
GT_FUNCTION(0x08C5693Cu, func_08C5693C, Word, (Game &game, u32 object, u32 destination, u32 limit)) {
    Frame frame(game, 0x30u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    put(game, frame.at(0x10u), limit);
    put(game, object + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), object, 1u);
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 base = object + word(game, word(game, object) - 0xCu);
        const u32 source = word(game, base + 0x78u);
        const u32 end = word(game, source + 0xCu);
        u32 available = end - word(game, source + 8u);
        if (available == 0u) {
            available = call_pointer(game, word(game, word(game, source) + 0x1Cu), {source, 0u, 0u}).v0;
        }
        put(game, frame.at(4u), available);
        if (signed_of(available) > 0) {
            const u32 table = word(game, object);
            const s32 wanted = s32_at(game, frame.at(0x10u));
            const u32 now = object + word(game, table - 0xCu);
            const u32 stream = word(game, now + 0x78u);
            const u32 smaller = wanted < signed_of(available) ? frame.at(0x10u) : frame.at(4u);
            const u32 amount = word(game, smaller);
            const u32 copied = call_pointer(game, word(game, word(game, stream) + 0x20u), {stream, destination, amount, smaller}).v0;
            put(game, object + 4u, copied);
        } else if (available == 0xFFFFFFFFu) {
            const u32 block = object + word(game, word(game, object) - 0xCu);
            func_08C54CFC(game, block, word(game, block + 0x14u) | 2u);
        }
    }
    return word(game, object + 4u);
}

} // namespace gt::game

GT_DECOMP(0x08C59D38u, gt::game::st_08C501E0::func_08C59D38, gt::ReturnKind::DoubleWord);
