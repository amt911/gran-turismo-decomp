// Structured rewrites of functions from 08B93B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B93B20_r2226 {

using namespace gt::game::structured;

// Allocates a block for `length` characters (argument 0) with room for `old_capacity` (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the capacity at block+4. Throws via 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    const u32 old_capacity = argument(ctx, 1);
    constexpr u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (max_length < length) {
        constexpr u32 message = 0x08C9F670u;
        // The callee throws. If it returned, the original goes on with a1 and a0 as they were left: a1 untouched (the
        // original capacity), a0 the message, and length stays the original request.
        call_full(rt, ctx, 0x08B5ADDCu, {message, old_capacity, max_length, length});
    }
    if (old_capacity < length && length < old_capacity * 2u) length = old_capacity * 2u;
    u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        size = length + 0x1Du;
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    if (request == 0u) {
        give(ctx, 0u);
    } else {
        const u32 block = call(rt, ctx, 0x08B35DA0u, {request, old_capacity, max_length, length});
        put(rt, block + 4u, length);
    }
}

} // namespace st_08B93B20_r2226
} // namespace gt::game

GT_DECOMP(0x08B93B20u, gt::game::st_08B93B20_r2226::func_08B93B20, gt::ReturnKind::Word);
