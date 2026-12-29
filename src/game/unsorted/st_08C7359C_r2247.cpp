// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7359C_r2247 {

using namespace gt::game::structured;

// Address of the character at `position` in the string object (character data pointer at +0, length at data - 0xC).
// A position not below the length calls the out-of-range thrower 0x08B5AEDC with the text at 0x08CB581C.
void func_08C7359C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
    if (position < word(rt, data - 0xCu)) {
        give(ctx, data + position);
        return;
    }
    give(ctx, 0u);
    call(rt, ctx, 0x08B5AEDCu, {text_08CB581C});
    call(rt, ctx, 0x08C735D0u);  // no epilogue: falls into the next function
    frame.release();             // and sp stays lowered
}

} // namespace st_08C7359C_r2247
} // namespace gt::game

GT_DECOMP(0x08C7359Cu, gt::game::st_08C7359C_r2247::func_08C7359C, gt::ReturnKind::Word);
