// Structured rewrites of functions from 08C752BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C752BC {

using namespace gt::game::structured;

// String member (a0 = string, a1 = position, a2 = pointer to the string data, a3 = count, t0 = limit): tail-calls
// 0x08C752BC(a0, a1, data + count, min(limit, size - count), limit, count). A count past the size is reported, then runs into 0x08C75504.
void func_08C754BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 data = word(rt, argument(ctx, 2));
    const u32 count = argument(ctx, 3);
    const u32 limit = argument(ctx, 4);
    u32 taken = limit;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 size = word(rt, data - 0xCu);
        if (size < count) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u, position, data, limit, limit, count});
            call(rt, ctx, 0x08C75504u);  // no epilogue: runs into the next function
            frame.release();
            return;
        }
        const u32 rest = size - count;
        if (!(limit < rest)) taken = rest;
    }
    tail_call(ctx, 0x08C752BCu, {string, position, data + count, taken, limit, count});
}

// String resize (a0 = string, a1 = new length, a2 = a signed byte filler): longer tail-calls 0x08C7598C(a0, new - length, filler),
// shorter tail-calls 0x08C74B68(a0, new, length - new, 0), equal returns 0. Above 0x3FFFFFFC reports the errors and runs into 0x08C75AF0.
void func_08C75A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 new_length = argument(ctx, 1);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 data = word(rt, self);
        length = word(rt, data - 0xCu);
        if (0x3FFFFFFCu < new_length) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5ADDCu, {0x08CB5934u, new_length, length, argument(ctx, 3), filler});
            call(rt, ctx, 0x08B5AEDCu, {0x08CB5908u});
            call(rt, ctx, 0x08C75AF0u);  // no epilogue: runs into the next function
            frame.release();
            return;
        }
    }
    give(ctx, 0u);
    if (length < new_length) {
        tail_call(ctx, 0x08C7598Cu, {self, new_length - length, filler});
    } else if (new_length < length) {
        tail_call(ctx, 0x08C74B68u, {self, new_length, length - new_length, 0u});
    }
}

} // namespace st_08C752BC
} // namespace gt::game

GT_DECOMP(0x08C754BCu, gt::game::st_08C752BC::func_08C754BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C75A68u, gt::game::st_08C752BC::func_08C75A68, gt::ReturnKind::Word);
