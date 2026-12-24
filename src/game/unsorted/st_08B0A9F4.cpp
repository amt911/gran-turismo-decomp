// Structured rewrites of functions from 08B0A9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A9F4 {

using namespace gt::game::structured;

// Under the lock at +0x48, walks the 16-entry ring of words at +8 from the index at +4 up to the one at +0 and returns the
// last word read (0 when both indices are equal). The indices are not changed.
void func_08B0A9F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 lock = ring + 0x48u;
    u32 last = 0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {lock});
    u32 index = word(rt, ring + 4u);
    const u32 end = word(rt, ring);
    if (index != end) {
        do {
            last = word(rt, ring + index * 4u + 8u);
            index = (index + 1u) & 0xFu;
        } while (index != end);
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, last);
}

} // namespace st_08B0A9F4
} // namespace gt::game

GT_DECOMP(0x08B0A9F4u, gt::game::st_08B0A9F4::func_08B0A9F4, gt::ReturnKind::Word);
