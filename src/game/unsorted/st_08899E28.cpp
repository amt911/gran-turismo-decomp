// Structured rewrites of functions from 08899E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08899E28 {

using namespace gt::game::structured;

// Tail-calls 0x08899DDC with a0 = 1, a1 = 0xFFFF (v0 still holds 1 when the callee starts).
void func_08899E28(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    tail_call(ctx, 0x08899DDCu, {1u, 0xFFFFu});
}

// Reads the float from virtual slot 0x9C of the object at +0xB04 of a1 (called with a1 = 0) and stores it at *a0.
void func_08899FA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, argument(ctx, 1) + 0xB04u);
    const float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x9Cu), {object, 0u});
    put_float(rt, out, value);
}

} // namespace st_08899E28
} // namespace gt::game

GT_DECOMP(0x08899E28u, gt::game::st_08899E28::func_08899E28, gt::ReturnKind::Word);
GT_DECOMP(0x08899FA8u, gt::game::st_08899E28::func_08899FA8, gt::ReturnKind::Void);
