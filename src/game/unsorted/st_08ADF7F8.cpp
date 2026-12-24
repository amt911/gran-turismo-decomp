// Structured rewrites of functions from 08ADF7F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADF7F8 {

using namespace gt::game::structured;

// Looks up the entry for a0 in table 0x08C91128 with 0x08ADDD88; if found, calls 0x08ADF670(entry, a1, 0.0),
// otherwise returns 0. v0 is the lookup result or whatever 0x08ADF670 returns.
void func_08ADF7F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08ADDD88u, {key, 0x08C91128u});
    if (entry != 0u) call(rt, ctx, 0x08ADF670u, {entry, extra}, {0.0f});
}

} // namespace st_08ADF7F8
} // namespace gt::game

GT_DECOMP(0x08ADF7F8u, gt::game::st_08ADF7F8::func_08ADF7F8, gt::ReturnKind::Word);
