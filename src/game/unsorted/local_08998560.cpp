// Functions that share the helpers of this file.
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 insert_bits(u32 target, u32 source, unsigned pos, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

} // namespace

// 0x08998560 (a0 = self): a constructor: vtable 0x08CCBE20, base 0x089946BC, a flags word at +0x12C (bits 0-2 cleared, bits 3-4
// set to 2), the vtable 0x08CCC078 at +0x38, the floats 0.1 and 10.0 at +0x124/+0x128, two zeroed 12-byte records at +0x158,
// the word pair from 0x08C8C260 at +0x170/+0x174, 1.0 at +0x178, then 0x08A76AA0(+0x180) and 0x089D8A54(+0x184).
GT_FUNCTION(0x08998560u, func_08998560, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089946BC(game, self);
    put(game, self, 0x08CCBE20u);
    // ins a0, zero, 0, 3 then ins a0, v1(=2), 3, 2
    const u32 flags = insert_bits(insert_bits(word(game, self + 0x12Cu), 0u, 0u, 3u), 2u, 3u, 2u);
    put(game, self + 0x38u, 0x08CCC078u);
    put_float(game, self + 0x124u, float_of(0x3E99999Au));
    put_float(game, self + 0x128u, float_of(0x41200000u));
    put(game, self + 0x12Cu, flags);
    put(game, self + 0x120u, 0u);
    for (u32 offset = 0x130u; offset <= 0x154u; offset += 4u) {
        put(game, self + offset, 0u);
    }
    for (u32 k = 0; k < 2u; ++k) {
        const u32 record = self + 0x158u + 12u * k;
        put(game, record, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
    }
    const u32 global = 0x08C8C260u;
    const u32 second = word(game, global + 4u);
    const u32 first = word(game, global);
    put(game, self + 0x174u, second);
    put(game, self + 0x170u, first);
    put_float(game, self + 0x178u, 1.0f);
    put(game, self + 0x17Cu, 0u);
    func_08A76AA0(game, self + 0x180u);
    func_089D8A54(game, self + 0x184u);
    put(game, self + 0x188u, 0u);
}

} // namespace gt::game
