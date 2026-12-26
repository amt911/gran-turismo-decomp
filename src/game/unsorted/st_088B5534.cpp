// Structured rewrites of functions from 088B5534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies a transformed set of floats from the source pointer at word(source_slot + 4) into self: +0x28/+0x2C/+0x30 =
// (+0x10, +0x18, -+0x14), +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20),
// +0x64..+0x6C = (+0x6CC, +0x6D4, -+0x6D0). Returns the source pointer in v0 and -source[0x6D0] in f0.
GT_FUNCTION(0x088B5534u, func_088B5534, Void, (Game &game, u32 self, u32 source_slot)) {
    put_float(game, self + 0x28u, float_at(game, word(game, source_slot + 4u) + 0x10u));
    put_float(game, self + 0x2Cu, float_at(game, word(game, source_slot + 4u) + 0x18u));
    put_float(game, self + 0x30u, -float_at(game, word(game, source_slot + 4u) + 0x14u));
    put_float(game, self + 0x34u, -float_at(game, word(game, source_slot + 4u) + 0x28u));
    put_float(game, self + 0x38u, -float_at(game, word(game, source_slot + 4u) + 0x30u));
    put_float(game, self + 0x3Cu, float_at(game, word(game, source_slot + 4u) + 0x2Cu));
    put_float(game, self + 0x40u, float_at(game, word(game, source_slot + 4u) + 0x1Cu));
    put_float(game, self + 0x44u, float_at(game, word(game, source_slot + 4u) + 0x24u));
    put_float(game, self + 0x48u, -float_at(game, word(game, source_slot + 4u) + 0x20u));
    put_float(game, self + 0x64u, float_at(game, word(game, source_slot + 4u) + 0x6CCu));
    put_float(game, self + 0x68u, float_at(game, word(game, source_slot + 4u) + 0x6D4u));
    const u32 source = word(game, source_slot + 4u);
    const float last = -float_at(game, source + 0x6D0u);
    put_float(game, self + 0x6Cu, last);
}

} // namespace gt::game
