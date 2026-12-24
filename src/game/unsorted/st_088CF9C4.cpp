// Structured rewrites of functions from 088CF9C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CF9C4 {

using namespace gt::game::structured;

// If word[+0xC0] < word[+0x64] (signed) leaves v0 = 1, else calls 0x088CF978 then 0x088CF2CC(self, word[+0xB4], its
// result), stores that at +0xB4 and adds the float +0xD4 into +0xD0; always clears +0xD4 and +0xB8.
void func_088CF9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s32_at(rt, object + 0xC0u) < s32_at(rt, object + 0x64u)) {
        give(ctx, 1u);
    } else {
        call(rt, ctx, 0x088CF978u);
        const u32 result = call(rt, ctx, 0x088CF2CCu, {object, word(rt, object + 0xB4u), given(ctx)});
        put(rt, object + 0xB4u, result);
        put_float(rt, object + 0xD0u, float_at(rt, object + 0xD0u) + float_at(rt, object + 0xD4u));
    }
    put(rt, object + 0xD4u, 0u);
    put(rt, object + 0xB8u, 0u);
}

} // namespace st_088CF9C4
} // namespace gt::game

GT_DECOMP(0x088CF9C4u, gt::game::st_088CF9C4::func_088CF9C4, gt::ReturnKind::Word);
