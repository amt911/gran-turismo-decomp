// Structured rewrites of functions from 08A61444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A61444 {

using namespace gt::game::structured;

// Builds a 12-byte entry for the object at owner+0x18 (0x08A5BC20(0xC, 4)): 0x08A61BD0 initialises the smart pointer at
// entry+8 from owner, then tail-calls 0x08B5C078(entry, target). owner = a1, target = a0 + 0x18.
void func_08A61444(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0) + 0x18u;
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    const u32 slot = entry + 8u;
    give(ctx, slot);
    if (slot != 0u) call(rt, ctx, 0x08A61BD0u, {slot, owner});
    give(ctx, slot);
    tail_call(ctx, 0x08B5C078u, {entry, target});
}

// Registration by (selector a0, mode a1): only (1, 0xFFFF) acts, calling 0x08A92114 with the class record and
// tail-calling 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). Otherwise returns v0 = 1 and v1 = a1.
void func_08A619FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 1u);
        give_pair(ctx, 1u, mode);
        if (selector != 1u) return;
        give(ctx, 0xFFFFu);
        if (mode != 0xFFFFu) return;
        call(rt, ctx, 0x08A92114u, {0x08CFF1E0u, 0x08CB0214u, 0x5Cu, 0x08A615E4u, 0x08A62170u, 0x08A61608u});
    }
    tail_call(ctx, 0x08B1A8E4u, {0x08CFF1FCu, 0x08A61614u, 0u});
}

// Appends a 12-byte node {vtable 0x08CD3660, value a1, this[0x3C][0x1C]} to the vector at this+0x24 (0x08C22ED8
// grows it when full), calls 0x08A615D4(this, 3) and returns the number of entries before the append. a0 = this.
void func_08A62D08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 0x3Cu);
    give(ctx, owner);
    const u32 shared = word(rt, owner + 0x1Cu);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    put(rt, node + 4u, value);
    put(rt, node, 0x08CD3660u);
    put(rt, node + 8u, shared);
    const u32 vector = self + 0x24u;
    const u32 begin = word(rt, self + 0x24u);
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    const s32 count = signed_of(end - begin) >> 2;
    put(rt, frame.at(0u), node);
    if (end == capacity) {
        call(rt, ctx, 0x08C22ED8u, {vector, end, frame.at(0u)});
    } else {
        if (end != 0u) {
            put(rt, end, node);
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
    }
    call(rt, ctx, 0x08A615D4u, {self, 3u});
    give(ctx, static_cast<u32>(count));
}

// Destructor: stores vtable 0x08CCB980, releases the objects of the pointer vector at +0x24 from the back (virtual
// +0xC and +4), frees the vector, releases member +0x1C weakly and calls 0x08A780B0(this).
void func_08A6397C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = self + 0x24u;
    put(rt, self, 0x08CCB980u);
    while ((signed_of(word(rt, vector + 4u) - word(rt, self + 0x24u)) >> 2) != 0) {
        const u32 object = word(rt, word(rt, vector + 4u) - 4u);
        call_virtual(rt, ctx, object, 0xCu, {object, self});
        call_virtual(rt, ctx, object, 4u, {object});
        const u32 end = word(rt, vector + 4u) - 4u;
        put(rt, vector + 4u, end);
        give(ctx, end);
    }
    call(rt, ctx, 0x08A72B94u, {word(rt, self + 0x3Cu), self});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x54u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x4Cu});
    call(rt, ctx, 0x08C1FBC4u, {word(rt, self + 0x24u), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x24u);
    const s32 capacity = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) << 2, 4u});
    const u32 member = word(rt, self + 0x1Cu);
    if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Runs the script machine set up by 0x08A62DC8 and stepped by 0x08A63F1C (state 2 pushes a new value 0x08A61E3C;
// 1 returns 0x08A6158C's result, 0 returns 0x08A615C4's) and stores the result in the holder `out` (a0), which it
// returns. a1 = machine, a2..t1 = arguments passed to 0x08A62DC8.
void func_08A64008(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 machine = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A62DC8u, {machine, argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5)});
    call(rt, ctx, 0x08A76AA0u, {out});
    u32 state;
    while (true) {
        state = call(rt, ctx, 0x08A63F1Cu, {machine, 0u});
        if (state == 2u) {
            call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
            call(rt, ctx, 0x08A61E3Cu, {machine, frame.at(0u)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
            continue;
        }
        if (state == 1u || state == 0u) break;
    }
    const u32 result = call(rt, ctx, state == 1u ? 0x08A6158Cu : 0x08A615C4u, {machine});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    give(ctx, out);
}

// Constructor: runs 0x08A644FC(self, 0x1C, second) and stores vtable 0x08CD2CF0 at self+0 (a0 = self, a1 = second).
void func_08A64668(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A644FCu, {self, 0x1Cu, second});
    put(rt, self, 0x08CD2CF0u);
    give(ctx, 0x08CD2CF0u);
}

// One-time setup of the static object at 0x08CFF288 guarded by the byte at 0x08CFF270 (0x08B6441C checks the guard,
// 0x08A64D64 builds, 0x08B64494 takes the guard, 0x08B77B1C registers destructor 0x08A64E14); returns 0x08CFF288.
void func_08A64D88(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 once_flag = 0x08CFF270u;
    const u32 object = 0x08CFF288u;
    if (s8_at(rt, once_flag) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {once_flag}) == 0u) {
            give(ctx, object);
            return;
        }
        call(rt, ctx, 0x08A64D64u, {object});
        call(rt, ctx, 0x08B64494u, {once_flag});
        call(rt, ctx, 0x08B77B1Cu, {0x08A64E14u});
    }
    give(ctx, object);
}

} // namespace st_08A61444
} // namespace gt::game

GT_DECOMP(0x08A61444u, gt::game::st_08A61444::func_08A61444, gt::ReturnKind::Word);
GT_DECOMP(0x08A619FCu, gt::game::st_08A61444::func_08A619FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A62D08u, gt::game::st_08A61444::func_08A62D08, gt::ReturnKind::Word);
GT_DECOMP(0x08A6397Cu, gt::game::st_08A61444::func_08A6397C, gt::ReturnKind::Word);
GT_DECOMP(0x08A64008u, gt::game::st_08A61444::func_08A64008, gt::ReturnKind::Word);
GT_DECOMP(0x08A64668u, gt::game::st_08A61444::func_08A64668, gt::ReturnKind::Word);
GT_DECOMP(0x08A64D88u, gt::game::st_08A61444::func_08A64D88, gt::ReturnKind::Word);
