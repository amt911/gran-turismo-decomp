// Structured rewrites of functions from 08B060E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// As 0x08B0603C with four products: vectors a0 +0 / +0xC against block a2 and +0x18 / +0x24 against block a3.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
GT_FUNCTION(0x08B060E8u, compute_four_product_total, Float,
            (Game &game, Ptr<Object_08B060E8> vectors, Ptr<Object_08B014BC_1> record, Ptr<Object_08AFD524> first_block, Ptr<Object_08B060E8_3> second_block, float scale, float cap)) {
    GT_FRAME(0x40u);
    const float product0 = func_08BBBEC4(game, address_of(vectors->f0), address_of(first_block->velocity));
    const float product1 = func_08BBBEC4(game, address_of(vectors->fC), address_of(first_block->f50));
    const float product2 = func_08BBBEC4(game, address_of(vectors->f18), address_of(second_block->f38));
    const float product3 = func_08BBBEC4(game, address_of(vectors->f24), address_of(second_block->f50));
    const float total = (product0 + product1) + (product2 + product3);
    float limit = record->records[0u].f30;
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    const float scaled = psp_mul(total, record->records[0u].f2C);
    const float clamped = scaled < floor_value ? scaled : floor_value;
    return clamped + total;
}

} // namespace gt::game
