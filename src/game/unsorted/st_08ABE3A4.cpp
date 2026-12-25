// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4 {

using namespace gt::game::structured;

// Decrements the global counter at 0x08D404D0; when it reaches zero, frees the pointer at 0x08D404CC and clears it.
void func_08AD3B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08D404D0u) - 1u;
    put(rt, 0x08D404D0u, count);
    if (count == 0u) {
        GuestFrame frame(ctx, 0x10u);
        const u32 pointer = word(rt, 0x08D404CCu);
        call(rt, ctx, guest::free, {pointer});
        put(rt, 0x08D404CCu, 0u);
        return;  // v0 is the result of the free call
    }
    give(ctx, count);
}

} // namespace st_08ABE3A4
} // namespace gt::game

GT_DECOMP(0x08AD3B00u, gt::game::st_08ABE3A4::func_08AD3B00, gt::ReturnKind::Word);
