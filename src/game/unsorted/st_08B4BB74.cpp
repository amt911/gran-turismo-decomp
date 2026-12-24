// Structured rewrites of functions from 08B4BB74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4BB74 {

using namespace gt::game::structured;

// out (a0, 12 bytes): writes the unit quaternion (0, 0, 0, 1) if the length of the 3-float vector a1 is below 1e-6,
// else 0x08B4A5E8 scales the vector into the frame by 1 / length and 0x08B4BB00 writes out from it.
void func_08B4BB74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const float length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {vector}));
    if (length < float_of(0x358637BEu)) {
        put_float(rt, out + 0xCu, 1.0f);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put(rt, out + 8u, 0u);
    } else {
        const float scale = 1.0f / length;
        put_float(rt, frame.at(0u), float_at(rt, vector));
        put_float(rt, frame.at(4u), float_at(rt, vector + 4u));
        put_float(rt, frame.at(8u), float_at(rt, vector + 8u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {scale});
        call(rt, ctx, 0x08B4BB00u, {out, frame.at(0u)}, {length});
    }
}

// self (a0), a1, a2: stores the vtable 0x08CDAC58 at self+0, func_08B51508(self) at self+0x14, allocates a 0x28-byte
// block (0x08B62344) kept at self+0xC20 and filled by 0x08B52238(block, a1, a2, first); zeros self+4/+8/+0xC.
void func_08B515FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CDAC58u);
    const u32 first = call(rt, ctx, 0x08B51508u, {self});
    put(rt, self + 0x14u, first);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x28u});
    call(rt, ctx, 0x08B52238u, {block, second, third, first});
    put(rt, self + 0xC20u, block);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
}

// phase (a0) and priority (a1): if priority is 0xFFFF, phase 1 tail-calls 0x08B5BB0C and phase 0 tail-calls 0x08B5B714
// with the object 0x08D695A8; otherwise returns 0xFFFF.
void func_08B51898(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B5BB0Cu, {0x08D695A8u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B5B714u, {0x08D695A8u});
}

// Calls 0x08B51EE8 on a0: a nonzero result returns a0 + 4; a zero one sets byte +0x24 to 1 and returns 0.
void func_08B51F38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B51EE8u, {object});
    if (result == 0u) {
        put8(rt, object + 0x24u, 1u);
        give(ctx, 0u);
        return;
    }
    give(ctx, object + 4u);
}

} // namespace st_08B4BB74
} // namespace gt::game

GT_DECOMP(0x08B4BB74u, gt::game::st_08B4BB74::func_08B4BB74, gt::ReturnKind::Word);
GT_DECOMP(0x08B515FCu, gt::game::st_08B4BB74::func_08B515FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B51898u, gt::game::st_08B4BB74::func_08B51898, gt::ReturnKind::Word);
GT_DECOMP(0x08B51F38u, gt::game::st_08B4BB74::func_08B51F38, gt::ReturnKind::Word);
