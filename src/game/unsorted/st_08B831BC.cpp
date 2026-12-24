// Structured rewrites of functions from 08B831BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B831BC {

using namespace gt::game::structured;

// Calls 0x08C7ABC0(table[index]) on the table of pointers at 0x08D740EC when index (a0) < 4 (unsigned); v0 is then the
// callee's result (0x80440010 if it leaves v0 alone), and 0x80440010 when the index is out of range.
void func_08B831BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (index >= 4u) {
        give(ctx, 0x80440010u);
        return;
    }
    const u32 entry = word(rt, 0x08D740ECu + index * 4u);
    give(ctx, 0x80440010u);
    call(rt, ctx, 0x08C7ABC0u, {entry});
}

} // namespace st_08B831BC
} // namespace gt::game

GT_DECOMP(0x08B831BCu, gt::game::st_08B831BC::func_08B831BC, gt::ReturnKind::Word);
