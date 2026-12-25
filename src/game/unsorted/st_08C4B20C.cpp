// Structured rewrites of functions from 08C4B20C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4B20C {

using namespace gt::game::structured;

// Copies count (a1) 4-byte elements, two halfwords each, from source (a2) to destination (a0); skips the stores when
// destination is null. v0 is left as the last halfword loaded (unchanged when count is 0 or destination is null).
void func_08C4B20C(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        if (destination != 0u) {
            const u32 low = u16_at(rt, source);
            const u32 high = u16_at(rt, source + 2u);
            put16(rt, destination, low);
            put16(rt, destination + 2u, high);
            give(ctx, low);  // v0 keeps the first halfword loaded, not the second
        }
        ++done;
        destination += 4u;
    } while (done != count);
}

} // namespace st_08C4B20C
} // namespace gt::game

GT_DECOMP(0x08C4B20Cu, gt::game::st_08C4B20C::func_08C4B20C, gt::ReturnKind::Word);
