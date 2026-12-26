// Structured rewrites of functions from 08C49524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C49524_r554 {

using namespace gt::game::structured;

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4 and a5 go on.
// Returns the method's v0 and, in v1, the frame word whose low byte is the low byte of the method's v1.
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
                                          argument(ctx, 5), table, value});
    put(rt, frame.at(0x14u), result.v1);
    put8(rt, frame.at(4u), u8_at(rt, frame.at(0x14u)));
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

} // namespace st_08C49524_r554
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C49524_r554;

// Partial sort of halfword indices, smallest key first: makes a heap of [first, middle), lets each smaller element of [middle, last)
// replace its top, then sorts it with 0x08C49480. The fourth argument is the comparer {column, table}.
GT_FUNCTION(0x08C49524u, func_08C49524, Void, (Game &game, u32 first, u32 middle, u32 last, u32 comparer)) {
    Frame frame(game, 0x60u);
    const s32 count = signed_of(middle - first) >> 1;
    const u32 column = word(game, comparer);
    const u32 table = word(game, comparer + 4u);
    put(game, frame.at(0x20u), last);
    put(game, frame.at(0xCu), table);
    put(game, frame.at(0x8u), column);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        u32 cursor = first + static_cast<u32>(parent) * 2u;
        for (s32 hole = parent; hole >= 0; --hole, cursor -= 2u) {
            const u32 value = static_cast<u32>(s16_at(game, cursor));
            func_08C4935C(game, first, static_cast<u32>(hole), static_cast<u32>(count), value, frame.at(0x8u));
        }
    }
    // The end of the range lives in the frame and is read again on every step.
    for (u32 cursor = middle; cursor < word(game, frame.at(0x20u)); cursor += 2u) {
        const s32 index = s16_at(game, cursor);
        const s32 head = s16_at(game, first);
        const u32 rows = word(game, table);
        const float key = float_at(game, rows + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
        const float head_key = float_at(game, rows + static_cast<u32>(head) * 240u + column * 4u + 0x98u);
        if (key < head_key) {
            const u32 value = static_cast<u32>(s16_at(game, cursor));
            put(game, frame.at(4u), table);
            put(game, frame.at(0u), column);
            put16(game, cursor, static_cast<u32>(head));
            func_08C4935C(game, first, 0u, static_cast<u32>(count), value, frame.at(0u));
        }
    }
    put(game, frame.at(0x10u), column);
    put(game, frame.at(0x14u), table);
    func_08C49480(game, first, middle, frame.at(0x10u));
}

} // namespace gt::game

GT_DECOMP(0x08C59D8Cu, gt::game::st_08C49524_r554::func_08C59D8C, gt::ReturnKind::DoubleWord);
