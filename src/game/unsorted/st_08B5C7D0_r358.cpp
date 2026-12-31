// Structured rewrites of functions from 08B5C7D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C7D0_r358 {

using namespace gt::game::structured;

// Clears *result and compares `name` with the string at 0x08CB5B14; a difference raises the message at 0x08CB5B1C
// (0x08B5AFDC). That path has no epilogue: it runs on into 0x08B61BC8 with the frame still live.
void func_08B61B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    put(rt, result, 0u);
    if (call(rt, ctx, 0x08B35FD8u, {name, table_c_locale_name}) == 0u) return;
    throw_call(frame, ctx, 0x08B5AFDCu, 0x08B61BC8u, {text_08CB5B1C});
}

} // namespace st_08B5C7D0_r358
} // namespace gt::game

GT_DECOMP(0x08B61B90u, gt::game::st_08B5C7D0_r358::func_08B61B90, gt::ReturnKind::Word);
