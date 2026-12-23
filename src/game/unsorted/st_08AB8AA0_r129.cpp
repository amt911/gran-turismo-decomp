// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8AA0_r129 {

using namespace gt::game::structured;

// Returns the global object at 0x08CFF980 (created via 0x08B62344(0x40E0) and 0x08AD31E0 when null), stored at *out (a0 = out).
void func_08AB8AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 value = word(rt, 0x08CFF980u);
    if (value == 0u) {
        value = call(rt, ctx, 0x08B62344u, {0x40E0u});
        call(rt, ctx, 0x08AD31E0u, {value});
        put(rt, 0x08CFF980u, value);
    }
    put(rt, out, value);
}

} // namespace st_08AB8AA0_r129
} // namespace gt::game

GT_DECOMP(0x08AB8AA0u, gt::game::st_08AB8AA0_r129::func_08AB8AA0, gt::ReturnKind::Word);
