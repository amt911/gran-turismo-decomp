// Structured rewrites of functions from 08898D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08898D30 {

using namespace gt::game::structured;

// Calls the object at holder->+0xB04's virtual slot 0x74 with (holder, 1) and writes its float result to *out.
void func_0889968C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, argument(ctx, 1) + 0xB04u);
    const u32 table = word(rt, holder);
    const float result = call_float(rt, ctx, word(rt, table + 0x74u), {holder, 1u});
    put_float(rt, out, result);
}

// Calls the object at holder->+0xB04's virtual slot 0x74 with (holder, 0) and writes its float result to *out.
void func_0889A054(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, argument(ctx, 1) + 0xB04u);
    const u32 table = word(rt, holder);
    const float result = call_float(rt, ctx, word(rt, table + 0x74u), {holder, 0u});
    put_float(rt, out, result);
}

} // namespace st_08898D30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08898D30;

// Calls the object at holder->+0xB04's virtual slot 0x64 with (holder, table) and writes its float result to *out.
GT_FUNCTION(0x08899E50u, func_08899E50, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, a1 + 0xB04u);
    const u32 table = word(game, holder);
    const float result = call_pointer(game, word(game, table + 0x64u), {holder, table}).f0;
    put_float(game, out, result);
}

} // namespace gt::game

GT_DECOMP(0x0889968Cu, gt::game::st_08898D30::func_0889968C, gt::ReturnKind::Word);
GT_DECOMP(0x0889A054u, gt::game::st_08898D30::func_0889A054, gt::ReturnKind::Word);
