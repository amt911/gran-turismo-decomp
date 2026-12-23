// Structured rewrites of functions from 08C55664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C55664 {

using namespace gt::game::structured;

// Constructor of an object with a sub-object at +8: initialises the sub-object with 0x08B65660, sets both vtables and clears
// the sub-object's flags and words. v0 = 0x08CDB174 (the object's vtable).
void func_08C55664(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 8u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B65660u, {sub});
    put(rt, sub, 0x08CDB188u);
    put8(rt, sub + 0x74u, 0u);
    put(rt, sub + 0x84u, 0u);
    put(rt, self, 0x08CDB174u);
    put(rt, self + 4u, 0u);
    put(rt, sub + 0x70u, 0u);
    put8(rt, sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
    give(ctx, 0x08CDB174u);
}

// Sets the flag byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the sign-extended low byte of a1;
// the first time (byte +0x75 == 0) it calls 0x08C5477C(sub, 0x20), sets +0x75 = 1 and +0x74 = 0. v0 = this.
void func_08C556D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1) & 0xFFu)));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = self + word(rt, word(rt, self) - 0xCu);
    const u32 flag = u8_at(rt, object + 0x75u);
    if (flag == 0u) {
        call(rt, ctx, 0x08C5477Cu, {object, 0x20u});
        put8(rt, object + 0x75u, 1u);
        put8(rt, object + 0x74u, 0u);
    }
    put8(rt, object + 0x74u, value);
    give(ctx, self);
}

// Constructor: vtable 0x08CDB838 at 0, (a3 != 0) at +4, +8 cleared, then the base constructor 0x08B60910(this).
void func_08C5D3C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB838u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60910u, {self});
}

// Constructor: vtable 0x08CDB838 at 0, (a3 != 0) at +4, +8 cleared, then the base constructor 0x08B60910(this).
void func_08C5D420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB838u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60910u, {self});
}

// Constructor: vtable 0x08CDB800 at 0, (a3 != 0) at +4, +8 cleared, then the base constructor 0x08B60C98(this).
void func_08C5D5F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB800u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60C98u, {self});
}

// Constructor: vtable 0x08CDB800 at 0, (a3 != 0) at +4, +8 cleared, then the base constructor 0x08B60C98(this).
void func_08C5D650(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB800u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60C98u, {self});
}

// Constructor: vtable 0x08CDB798 at 0, (a2 != 0) at +4, +8 cleared, then the base constructor 0x08B60DB8(this).
void func_08C5D9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60DB8u, {self});
}

// Constructor: vtable 0x08CDB798 at 0, (a2 != 0) at +4, +8 cleared, then the base constructor 0x08B60DB8(this).
void func_08C5DA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60DB8u, {self});
}

// Constructor: vtable 0x08CDB7F0 at 0, (a2 != 0) at +4, a1 at +8, the result of 0x08B5C274() at +0x10, then 0x08B610C0(this, 0).
void func_08C5DC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, object + 4u, flag);
    put(rt, object, 0x08CDB7F0u);
    put(rt, object + 8u, second);
    const u32 made = call(rt, ctx, 0x08B5C274u);
    put(rt, object + 0x10u, made);
    call(rt, ctx, 0x08B610C0u, {object, 0u});
}

// Constructor: vtable 0x08CDB870 at 0, (a1 != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
void func_08C5E0C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB870u);
    const u32 member = call(rt, ctx, 0x08B5C230u, {self});
    put(rt, self + 8u, member);
}

// Constructor: vtable 0x08CDB870 at 0, (a3 != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
void func_08C5E2F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB870u);
    const u32 member = call(rt, ctx, 0x08B5C230u, {self});
    put(rt, self + 8u, member);
}

// Constructor: vtable 0x08CDB870 at 0, (a3 != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
void func_08C5E348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 3) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB870u);
    const u32 member = call(rt, ctx, 0x08B5C230u, {self});
    put(rt, self + 8u, member);
}

} // namespace st_08C55664
} // namespace gt::game

GT_DECOMP(0x08C55664u, gt::game::st_08C55664::func_08C55664, gt::ReturnKind::Word);
GT_DECOMP(0x08C556D0u, gt::game::st_08C55664::func_08C556D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D3C8u, gt::game::st_08C55664::func_08C5D3C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D420u, gt::game::st_08C55664::func_08C5D420, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D5F8u, gt::game::st_08C55664::func_08C5D5F8, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D650u, gt::game::st_08C55664::func_08C5D650, gt::ReturnKind::Word);
GT_DECOMP(0x08C5D9C8u, gt::game::st_08C55664::func_08C5D9C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C5DA20u, gt::game::st_08C55664::func_08C5DA20, gt::ReturnKind::Word);
GT_DECOMP(0x08C5DC90u, gt::game::st_08C55664::func_08C5DC90, gt::ReturnKind::Word);
GT_DECOMP(0x08C5E0C8u, gt::game::st_08C55664::func_08C5E0C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C5E2F0u, gt::game::st_08C55664::func_08C5E2F0, gt::ReturnKind::Word);
GT_DECOMP(0x08C5E348u, gt::game::st_08C55664::func_08C5E348, gt::ReturnKind::Word);
