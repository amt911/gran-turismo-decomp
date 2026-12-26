// Structured rewrites of functions from 08B060E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// As 0x08B0603C with four products: vectors a0 +0 / +0xC against block a2 and +0x18 / +0x24 against block a3.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
GT_FUNCTION(0x08B060E8u, func_08B060E8, Float,
            (Game &game, u32 vectors, u32 record, u32 first_block, u32 second_block, float scale, float cap)) {
    Frame frame(game, 0x40u);
    const float product0 = func_08BBBEC4(game, vectors, first_block + 0x38u);
    const float product1 = func_08BBBEC4(game, vectors + 0xCu, first_block + 0x50u);
    const float product2 = func_08BBBEC4(game, vectors + 0x18u, second_block + 0x38u);
    const float product3 = func_08BBBEC4(game, vectors + 0x24u, second_block + 0x50u);
    const float total = (product0 + product1) + (product2 + product3);
    float limit = float_at(game, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    const float scaled = psp_mul(total, float_at(game, record + 0x2Cu));
    const float clamped = scaled < floor_value ? scaled : floor_value;
    return clamped + total;
}

} // namespace gt::game
