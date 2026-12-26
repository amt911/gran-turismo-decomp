// Structured rewrites of functions from 08A34EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08A34EAC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A34EFCu, func_08A34EFC, Word, (Game &game)) {
    return func_08A34EAC(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A35C30 with a0 = the pointer stored at 0x08CF66F4; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A35EE0u, func_08A35EE0, Word, (Game &game)) {
    return func_08A35C30(game, word(game, 0x08CF66F4u));
}

// Tail-calls 0x08A36DE8 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A36E38u, func_08A36E38, Word, (Game &game)) {
    return func_08A36DE8(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A37258 with a0 = the pointer stored at 0x08CF6710; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A37398u, func_08A37398, Word, (Game &game)) {
    return func_08A37258(game, word(game, 0x08CF6710u));
}

// Tail-calls 0x08A37654 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A376A4u, func_08A376A4, Word, (Game &game)) {
    return func_08A37654(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A37998 with a0 = the pointer stored at 0x08CF672C; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A37AD8u, func_08A37AD8, Word, (Game &game)) {
    return func_08A37998(game, word(game, 0x08CF672Cu));
}

// Tail-calls 0x08A37E34 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A37E84u, func_08A37E84, Word, (Game &game)) {
    return func_08A37E34(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A388AC with a0 = the pointer stored at 0x08CF6748; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A38A20u, func_08A38A20, Word, (Game &game)) {
    return func_08A388AC(game, word(game, 0x08CF6748u));
}

// Returns a float from the fields of the object in a0: 1.0 when field+0x18 <= field+0x14, otherwise
// (field+0x20 + field+0x1C - field+0x14) / (field+0x18 - field+0x14).
GT_FUNCTION(0x08A38BE0u, func_08A38BE0, Float, (Game &game, u32 object)) {
    const float base = float_at(game, object + 0x14u);
    const float span = float_at(game, object + 0x18u);
    float result = 1.0f;
    if (!(span <= base)) {
        const float offset = float_at(game, object + 0x1Cu);
        const float top = float_at(game, object + 0x20u);
        result = (top + offset - base) / (span - base);
    }
    return result;
}

// Computes 0x08A38BE0(object) (nudging by 0x3A83126F when it equals the stored value at object+0xD4,
// otherwise storing it), then calls 0x08B29034(object+0x24, clamped value, scale) with scale 0x3E99999A
// (0.3), 0x3C23D70A (0.01) when value < 1.0, or the value clamped to 1.0; returns the float at object+0x2C.
GT_FUNCTION(0x08A38C1Cu, func_08A38C1C, Float, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const float computed = func_08A38BE0(game, object);
        float value = computed;
        if (computed == float_at(game, object + 0xD4u)) {
            value = computed + float_of(0x3A83126Fu);
        } else {
            put_float(game, object + 0xD4u, computed);
        }
        float shown = value;
        float scale = float_of(0x3E99999Au);
        if (1.0f < value) {
            shown = 1.0f;
        } else if (value < 1.0f) {
            scale = float_of(0x3C23D70Au);
        }
        func_08B29034(game, object + 0x24u, shown, scale);
    }
    return float_at(game, object + 0x2Cu);
}

// Tail-calls 0x08A38CCC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A38D1Cu, func_08A38D1C, Word, (Game &game)) {
    return func_08A38CCC(game, 1u, 0xFFFFu);
}

} // namespace gt::game
