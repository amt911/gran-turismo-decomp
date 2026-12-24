// Structured rewrites of functions from 088B5534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B5534 {

using namespace gt::game::structured;

// Copies a transformed set of floats from the source pointer at word(source_slot + 4) into self: +0x28/+0x2C/+0x30 =
// (+0x10, +0x18, -+0x14), +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20),
// +0x64..+0x6C = (+0x6CC, +0x6D4, -+0x6D0). Returns the source pointer in v0 and -source[0x6D0] in f0.
void func_088B5534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    put_float(rt, self + 0x28u, float_at(rt, word(rt, source_slot + 4u) + 0x10u));
    put_float(rt, self + 0x2Cu, float_at(rt, word(rt, source_slot + 4u) + 0x18u));
    put_float(rt, self + 0x30u, -float_at(rt, word(rt, source_slot + 4u) + 0x14u));
    put_float(rt, self + 0x34u, -float_at(rt, word(rt, source_slot + 4u) + 0x28u));
    put_float(rt, self + 0x38u, -float_at(rt, word(rt, source_slot + 4u) + 0x30u));
    put_float(rt, self + 0x3Cu, float_at(rt, word(rt, source_slot + 4u) + 0x2Cu));
    put_float(rt, self + 0x40u, float_at(rt, word(rt, source_slot + 4u) + 0x1Cu));
    put_float(rt, self + 0x44u, float_at(rt, word(rt, source_slot + 4u) + 0x24u));
    put_float(rt, self + 0x48u, -float_at(rt, word(rt, source_slot + 4u) + 0x20u));
    put_float(rt, self + 0x64u, float_at(rt, word(rt, source_slot + 4u) + 0x6CCu));
    put_float(rt, self + 0x68u, float_at(rt, word(rt, source_slot + 4u) + 0x6D4u));
    const u32 source = word(rt, source_slot + 4u);
    const float last = -float_at(rt, source + 0x6D0u);
    put_float(rt, self + 0x6Cu, last);
    give_float(ctx, last);
    give(ctx, source);
}

} // namespace st_088B5534
} // namespace gt::game

GT_DECOMP(0x088B5534u, gt::game::st_088B5534::func_088B5534, gt::ReturnKind::Word);
