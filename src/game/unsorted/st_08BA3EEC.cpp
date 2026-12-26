// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies 0x08AF2978 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
GT_FUNCTION(0x08BD32F8u, func_08BD32F8, Void, (Game &game, u32 destination, u32 first, u32 end, u32 record)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), word(game, record));
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 field_10 = word(game, record + 0x10u);
    const u32 table = word(game, record + 0xCu);
    const u32 field_4 = word(game, record + 4u);
    const u32 filter = word(game, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(game, cursor);
        const u32 accepted = func_089063A8(game, table, filter, code);
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(game, frame.at(0u), code);
        const u32 found = func_08BD32A8(game, field_4, frame.at(0u));
        const u32 entry = word(game, table + 0x30u) + code * 48u + 4u;
        const float value = func_08906304(game, field_10, entry);
        func_08AF2978(game, word(game, frame.at(0x10u)), found, value);
    }
    put(game, destination + 0x10u, field_10);
    put(game, destination + 4u, field_4);
    put(game, destination + 8u, filter);
    put(game, destination, word(game, frame.at(0x10u)));
    put(game, destination + 0xCu, table);
}

// Applies 0x08AF10C4 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
GT_FUNCTION(0x08BD344Cu, func_08BD344C, Void, (Game &game, u32 destination, u32 first, u32 end, u32 record)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), word(game, record));
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 field_10 = word(game, record + 0x10u);
    const u32 table = word(game, record + 0xCu);
    const u32 field_4 = word(game, record + 4u);
    const u32 filter = word(game, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(game, cursor);
        const u32 accepted = func_089063A8(game, table, filter, code);
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(game, frame.at(0u), code);
        const u32 found = func_08BD32A8(game, field_4, frame.at(0u));
        const u32 entry = word(game, table + 0x30u) + code * 48u + 4u;
        const float value = func_08906304(game, field_10, entry);
        func_08AF10C4(game, word(game, frame.at(0x10u)), found, value);
    }
    put(game, destination + 0x10u, field_10);
    put(game, destination + 4u, field_4);
    put(game, destination + 8u, filter);
    put(game, destination, word(game, frame.at(0x10u)));
    put(game, destination + 0xCu, table);
}

} // namespace gt::game
