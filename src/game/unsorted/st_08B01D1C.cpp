// Structured rewrites of functions from 08B01D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01D1C {

using namespace gt::game::structured;

// (self): tail-calls the virtual method at slot +0x20 of `self` with self; v0 keeps self's table for the jump.
void func_08B40148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x20u), {self});
}

} // namespace st_08B01D1C
} // namespace gt::game

GT_DECOMP(0x08B40148u, gt::game::st_08B01D1C::func_08B40148, gt::ReturnKind::Word);
