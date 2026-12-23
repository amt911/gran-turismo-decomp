// Structured rewrites of functions from 08B0F164 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0F164 {

using namespace gt::game::structured;

// Looks up the object named by `name` in the registry at `registry`; when found, sets its state to 5, stores the two
// values at +0xB8 and +0xBC, notifies it (0x08B0DE3C, 0x08B0EA58) and returns its field +0xA8, else 0x15.
void func_08B0F164(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x120u);
    call(rt, ctx, 0x08B0E0CCu, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), name});
    u32 answer = 0x15u;
    if (object != 0u) {
        put(rt, object + 0x7Cu, 5u);
        put(rt, object + 0xB8u, first);
        put(rt, object + 0xBCu, second);
        call(rt, ctx, 0x08B0DE3Cu, {object});
        answer = word(rt, object + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {object});
    }
    call(rt, ctx, 0x08B0DDF0u, {frame.at(0u)});
    give(ctx, answer);
}

// Runs 0x08B1039C on `self`, clears the flag byte at +0x9C and tail-calls 0x08B2E214 with the pointer at +0x90.
void func_08B10448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1039Cu, {self});
        const u32 object = word(rt, self + 0x90u);
        put8(rt, self + 0x9Cu, 0u);
        tail_call(ctx, 0x08B2E214u, {object});
    }
}

// Calls virtual slot 2 (+8) of `self`, then tail-calls virtual slot 5 (+0x14) of the same object.
void func_08B10598(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 8u, {self});
        tail_call(ctx, word(rt, word(rt, self) + 0x14u), {self});
    }
}

// Calls virtual slot 6 (+0x18) of `self`, then tail-calls virtual slot 3 (+0xC) of the same object.
void func_08B105D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0x18u, {self});
        tail_call(ctx, word(rt, word(rt, self) + 0xCu), {self});
    }
}

// (self, other): locks self + 0x14 and other + 4, moves the pair (self + 0x4C, other + 0x3C) with 0x08B1FCD4, clears
// other + 0xA4, releases the second lock, runs 0x08B10A7C(self, other) and tails the release of the first lock.
void func_08B10B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 first_lock = self + 0x14u;
    const u32 second_lock = other + 4u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {first_lock});
        call(rt, ctx, 0x08B34888u, {second_lock});
        call(rt, ctx, 0x08B1FCD4u, {self + 0x4Cu, other + 0x3Cu});
        put(rt, other + 0xA4u, 0u);
        call(rt, ctx, 0x08B34B24u, {second_lock});
        call(rt, ctx, 0x08B10A7Cu, {self, other});
        tail_call(ctx, 0x08B34B24u, {first_lock});
    }
}

// Walks the list at 0x08D47460 (next at +8) under the lock 0x08D47468, calling virtual +0x30 on each node's object (+0);
// returns 1 when any call returned nonzero, else 0.
void func_08B113B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {0x08D47468u});
    u32 any = 0u;
    for (u32 node = word(rt, 0x08D47460u); node != 0u; node = word(rt, node + 8u)) {
        const u32 object = word(rt, node);
        if (call_virtual(rt, ctx, object, 0x30u, {object}) != 0u) any = 1u;
    }
    call(rt, ctx, 0x08B34B24u, {0x08D47468u});
    give(ctx, any);
}

// Sets vtable 0x08CD7CA8, runs 0x08B10F7C(self) and 0x08B28BE0(self + 0x64), installs vtable 0x08CD7C98 at the
// sub-objects +0x58, +0x4C, +0x40 (each through 0x08B1FD74), then 0x08B28BE0(self + 0x14) and tails 0x08B64654(self).
static void reset_object_406(Runtime &rt, AllegrexContext &ctx, u32 self) {
    constexpr u32 kMarker = 0x08CD7C98u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD7CA8u);
    call(rt, ctx, 0x08B10F7Cu, {self});
    call(rt, ctx, 0x08B28BE0u, {self + 0x64u});
    for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
        put(rt, self + offset, kMarker);
        call(rt, ctx, 0x08B1FD74u, {self + offset});
    }
    call(rt, ctx, 0x08B28BE0u, {self + 0x14u});
    tail_call(ctx, 0x08B64654u, {self});
}

// Constructor of the object at `self`: resets it like 08B11918 (0x08CD7CA8, sub-objects, 0x08B64654 tail).
void func_08B119F8(Runtime &rt, AllegrexContext &ctx) {
    reset_object_406(rt, ctx, argument(ctx, 0));
}

} // namespace st_08B0F164
} // namespace gt::game

GT_DECOMP(0x08B0F164u, gt::game::st_08B0F164::func_08B0F164, gt::ReturnKind::Word);
GT_DECOMP(0x08B10448u, gt::game::st_08B0F164::func_08B10448, gt::ReturnKind::Word);
GT_DECOMP(0x08B10598u, gt::game::st_08B0F164::func_08B10598, gt::ReturnKind::Word);
GT_DECOMP(0x08B105D0u, gt::game::st_08B0F164::func_08B105D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B10B38u, gt::game::st_08B0F164::func_08B10B38, gt::ReturnKind::Word);
GT_DECOMP(0x08B113B4u, gt::game::st_08B0F164::func_08B113B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B119F8u, gt::game::st_08B0F164::func_08B119F8, gt::ReturnKind::Word);
