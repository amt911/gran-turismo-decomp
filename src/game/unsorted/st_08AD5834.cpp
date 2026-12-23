// Structured rewrites of functions from 08AD5834 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD5834 {

using namespace gt::game::structured;

// For each of the 32 words at the object's (a0) +0x84: when the word is not negative, calls 0x08ADBA04(word) and
// stores -1 in it.
void func_08AD5834(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index < 32u; ++index) {
        const u32 value = word(rt, self + 0x84u + index * 4u);
        give(ctx, value);  // stays in v0 unless the callee changes it
        if (signed_of(value) >= 0) {
            call(rt, ctx, 0x08ADBA04u, {value});
            put(rt, self + 0x84u + index * 4u, 0xFFFFFFFFu);
        }
    }
}

} // namespace st_08AD5834
} // namespace gt::game

GT_DECOMP(0x08AD5834u, gt::game::st_08AD5834::func_08AD5834, gt::ReturnKind::Word);
