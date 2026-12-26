// Structured rewrites of functions from 08974298 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the object held in the global at 0x08CF3F7C to 0x08974180.
GT_FUNCTION(0x08974298u, func_08974298, Word, (Game &game)) {
    return func_08974180(game, word(game, 0x08CF3F7Cu));
}

// Calls 0x08974388 with 1 and 0xFFFF.
GT_FUNCTION(0x0897454Cu, func_0897454C, Word, (Game &game)) {
    return func_08974388(game, 1u, 0xFFFFu);
}

// Copies the two floats at `source` to +0x20/+0x24 of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
GT_FUNCTION(0x08974618u, func_08974618, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object}).v0); ++index) {
        const u32 row = word(game, object + 0xA8u) + static_cast<u32>(index) * 0x30u;
        put_float(game, row + 0x20u, float_at(game, source));
        put_float(game, row + 0x24u, float_at(game, source + 4u));
    }
    return 0u;
}

// Copies the two floats at `source` to +0x28/+0x2C of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
GT_FUNCTION(0x08974698u, func_08974698, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object}).v0); ++index) {
        const u32 row = word(game, object + 0xA8u) + static_cast<u32>(index) * 0x30u;
        put_float(game, row + 0x28u, float_at(game, source));
        put_float(game, row + 0x2Cu, float_at(game, source + 4u));
    }
    return 0u;
}

// Passes the object to 0x089D7D14 unless the word at +0x14 of what 0x08BECDA4 returns is set.
GT_FUNCTION(0x089751CCu, func_089751CC, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 state = func_08BECDA4(game);
        if (word(game, state + 0x14u) != 0u) return state;
    }
    return func_089D7D14(game, object);
}

// Hands the object held in the global at 0x08CF3FB8 to 0x089757A4.
GT_FUNCTION(0x0897596Cu, func_0897596C, Word, (Game &game)) {
    return func_089757A4(game, word(game, 0x08CF3FB8u));
}

// Calls 0x08976870 with 1 and 0xFFFF.
GT_FUNCTION(0x089768C0u, func_089768C0, Word, (Game &game)) {
    return func_08976870(game, 1u, 0xFFFFu);
}

// Hands the object held in the global at 0x08CF4028 to 0x08976BE4.
GT_FUNCTION(0x08976CC4u, func_08976CC4, Word, (Game &game)) {
    return func_08976BE4(game, word(game, 0x08CF4028u));
}

// Calls 0x08976D94 with 1 and 0xFFFF.
GT_FUNCTION(0x08976DE4u, func_08976DE4, Word, (Game &game)) {
    return func_08976D94(game, 1u, 0xFFFFu);
}

// Hands the object held in the global at 0x08CF4044 to 0x08977108.
GT_FUNCTION(0x089771E8u, func_089771E8, Word, (Game &game)) {
    return func_08977108(game, word(game, 0x08CF4044u));
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0x94.
GT_FUNCTION(0x089771F4u, func_089771F4, Float, (Game &game, u32 object, u32 row, u32 column)) {
    return float_at(game, object + row * 0x58u + column * 4u + 0x94u);
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0xEC.
GT_FUNCTION(0x08977290u, func_08977290, Float, (Game &game, u32 object, u32 row, u32 column)) {
    return float_at(game, object + row * 0x58u + column * 4u + 0xECu);
}

} // namespace gt::game
