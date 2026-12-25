// Structured rewrites of functions from 088A5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A5748 {

using namespace gt::game::structured;

// Releases the object held at self + 0x4C0: 0x0892FBE0 on it, then its second virtual function if it is still there, and clears the field.
void func_088A5748(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x4C0u);
    give(ctx, object);
    if (object == 0u) return;
    call(rt, ctx, 0x0892FBE0u, {object});
    const u32 current = word(rt, self + 0x4C0u);
    give(ctx, current);
    if (current != 0u) {
        const u32 table = word(rt, current);
        const u32 method = word(rt, table + 4u);
        give(ctx, table);  // v0 holds the table, not the target, when the method starts
        call(rt, ctx, method, {current});
    }
    put(rt, self + 0x4C0u, 0u);
}

} // namespace st_088A5748
} // namespace gt::game

GT_DECOMP(0x088A5748u, gt::game::st_088A5748::func_088A5748, gt::ReturnKind::Word);
