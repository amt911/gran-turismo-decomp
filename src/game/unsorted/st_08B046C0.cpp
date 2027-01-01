// Structured rewrites of functions from 08B046C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B046C0 {

using namespace gt::game::structured;

namespace {

// Makes the first three floats of `block` the unit vector along `axis`.
static void put_unit_axis_117(Runtime &rt, u32 block, u32 axis) {
    for (u32 i = 0u; i < 3u; ++i) put_float(rt, block + i * 4u, i == axis ? 1.0f : 0.0f);
}

// The packed word at block +0x6C: bits 0-11 all set, `middle` in bits 12-21, `top` in bits 22-31.
static void put_block_word_117(Runtime &rt, u32 block, u32 middle, u32 top) {
    u32 packed = word(rt, block + 0x6Cu);
    packed = with_bit_field(packed, 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, middle, 12u, 10u);
    packed = with_bit_field(packed, top, 22u, 10u);
    put(rt, block + 0x6Cu, packed);
}

// total + max-floored (total * record[+0x2C]), the floor being -min(record[+0x30], cap) * scale.
static float floored_total_117(Runtime &rt, u32 record, float total, float scale, float cap) {
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    if (!(scaled < floor_value)) scaled = floor_value;
    return scaled + total;
}

} // namespace

} // namespace st_08B046C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B046C0;

// Walks a chain of 84-byte elements in the table at owner +0x60, from the index in record +4 until a negative link (+0x52).
// Each element whose kind (+0x50) is below 3 is given to the visitor object (a3, virtual +0xC) with a1 and three of its floats.
GT_FUNCTION(0x08B046C0u, visit_chain_nodes, Word, (Game &game, Ptr<Object_08B03CE4> owner, u32 passed, Ptr<Object_08B046C0_2> record, u32 visitor)) {
    const s32 first = record->first_index;
    if (first < 0) {
        return static_cast<u32>(first);
    }
    GT_FRAME(0x60u);
    Ptr<Object_08B046C0_result> result = static_cast<u32>(first) * 84u;
    Ptr<Object_08B046C0_result> element = owner->results + result;
    while (element != 0u) {
        if (element->f50 < 3u) {
            call_virtual(game, visitor, 0xCu, {visitor, passed, element + 0xCu, element}, {element->f34, element->f24, element->f2C});
        }
        const s32 next = element->next;
        result = static_cast<u32>(next) * 12u;
        if (next < 0) break;
        result = owner->results;
        element = result + static_cast<u32>(next) * 84u;
    }
    return result;
}

// Sums two 0x08BBBEC4 products (vectors a0 +0 / +0xC against a2 +0x38 / +0x50) and adds the floored, record-scaled total.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
GT_FUNCTION(0x08B0603Cu, compute_two_product_total, Float, (Game &game, Ptr<Object_08B057F0_1> vectors, Ptr<Object_08B014BC_1> record, Ptr<Object_08AFD524> block, float scale, float cap)) {
    GT_FRAME(0x20u);
    const float along_first = func_08BBBEC4(game, address_of(vectors->first_vector), address_of(block->velocity));
    const float along_second = func_08BBBEC4(game, address_of(vectors->second_vector), address_of(block->f50));
    return floored_total_117(game, record, along_first + along_second, scale, cap);
}

} // namespace gt::game
