// Structured rewrites of functions from 0888FEB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888FEB4 {

using namespace gt::game::structured;

// Looks up a byte-swapped word in the table at +0xDC of the object that 0x0888F550 returns for
// argument 0, at entry (argument 1 << 5); the word is byte-swapped too.
void func_0888FEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 1);
    const u32 base = [&] {
        GuestFrame frame(ctx, 0x10u);
        return call(rt, ctx, 0x0888F550u, {argument(ctx, 0)});
    }();
    const u32 table = __builtin_bswap32(word(rt, base + 0xDCu));
    const u32 result = __builtin_bswap32(word(rt, table + (index << 5)));
    give(ctx, result);
}

} // namespace st_0888FEB4
} // namespace gt::game

GT_DECOMP(0x0888FEB4u, gt::game::st_0888FEB4::func_0888FEB4, gt::ReturnKind::Word);
