// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC_r2105 {

using namespace gt::game::structured;

// Allocates a string representation for `length` characters (argument 0), given the old capacity (argument 1): the capacity
// at least doubles when it grows, and large blocks are rounded up to whole pages. Returns the block.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 old_capacity = argument(ctx, 1);
    constexpr u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    // The call throws. Should it return, the original goes on with the a1 it leaves.
    if (max_length < length) old_capacity = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u}).a1;
    if (old_capacity < length && length < old_capacity * 2u) length = old_capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    if (request == 0u) {
        give(ctx, 0u);
        put(rt, 4u, length);
        return;
    }
    const u32 block = call(rt, ctx, 0x08B35DA0u, {request});
    put(rt, block + 4u, length);
}

} // namespace st_08B931BC_r2105
} // namespace gt::game

GT_DECOMP(0x08B93B20u, gt::game::st_08B931BC_r2105::func_08B93B20, gt::ReturnKind::Word);
