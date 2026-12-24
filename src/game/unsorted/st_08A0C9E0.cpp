// Structured rewrites of functions from 08A0C9E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0C9E0 {

using namespace gt::game::structured;

// Tail call to 0x08A0C990 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A0C9E0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0C990u, {1u, 0xFFFFu});
}

// Tail call to 0x08A0CDA4 with a0 = the word at 0x08CF602C; no arguments of its own.
void func_08A0CF74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0CDA4u, {word(rt, 0x08CF602Cu)});
}

// Constructor of self (a0): calls 0x08A02B98(self), installs the vtables at +0 and +0x38, sets bit 0 of self+0x110,
// clears the four halfwords at +0x118..+0x11E and tail calls 0x0896A824(self, 1).
void func_08A0CFC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08A02B98u, {self});
    }
    put(rt, self, 0x08CBA830u);
    put(rt, self + 0x38u, 0x08CBAA88u);
    put(rt, self + 0x110u, word(rt, self + 0x110u) | 1u);
    put16(rt, self + 0x118u, 0u);
    put16(rt, self + 0x11Au, 0u);
    put16(rt, self + 0x11Cu, 0u);
    put16(rt, self + 0x11Eu, 0u);
    tail_call(ctx, 0x0896A824u, {self, 1u});
}

// Tail call to 0x08A0D214 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A0D4A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0D214u, {1u, 0xFFFFu});
}

// Constructor of self (a0): stores vtable 0x08CBAA88 at +0x38 and vtable 0x08CBA830 at +0, then tail calls
// 0x08A0298C(self).
void func_08A0DD40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x38u, 0x08CBAA88u);
    put(rt, self, 0x08CBA830u);
    tail_call(ctx, 0x08A0298Cu, {self});
}

// Constructor of self (a0), same as 0x08A0DD40: vtable 0x08CBAA88 at +0x38, vtable 0x08CBA830 at +0, tail call
// 0x08A0298C(self).
void func_08A0DD5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x38u, 0x08CBAA88u);
    put(rt, self, 0x08CBA830u);
    tail_call(ctx, 0x08A0298Cu, {self});
}

// Tail call to 0x08A0DDC0 with a0 = the word at 0x08CF6058; no arguments of its own.
void func_08A0DF10(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0DDC0u, {word(rt, 0x08CF6058u)});
}

// If 0x08C14764() returns a pointer whose +0x14 word is nonzero, returns (v0 = that pointer); otherwise tail calls
// 0x08A027C8(self) with self = a0.
void func_08A0E050(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08C14764u, {});
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A027C8u, {self});
}

// Constructor of self (a0): calls 0x08A76ACC(self), then stores vtable 0x08CC6BD0 at +0, 1.0f at +0x18, 0 at +0x14 and
// clears the bytes at +0x1C and +0x1D.
void func_08A0E8D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CC6BD0u);
    put_float(rt, self + 0x18u, 1.0f);
    put8(rt, self + 0x1Du, 0u);
    put(rt, self + 0x14u, 0u);
    put8(rt, self + 0x1Cu, 0u);
    give(ctx, 0x08CC6BD0u);
}

// Tail call to 0x08A0E9E0 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A0EA30(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0E9E0u, {1u, 0xFFFFu});
}

// Tail call to 0x08A0EF38 with a0 = the word at 0x08CF6114; no arguments of its own.
void func_08A0F030(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0EF38u, {word(rt, 0x08CF6114u)});
}

// Tail call to 0x08A0F5D4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A0F7E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0F5D4u, {1u, 0xFFFFu});
}

} // namespace st_08A0C9E0
} // namespace gt::game

GT_DECOMP(0x08A0C9E0u, gt::game::st_08A0C9E0::func_08A0C9E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0CF74u, gt::game::st_08A0C9E0::func_08A0CF74, gt::ReturnKind::Word);
GT_DECOMP(0x08A0CFC4u, gt::game::st_08A0C9E0::func_08A0CFC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0D4A4u, gt::game::st_08A0C9E0::func_08A0D4A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0DD40u, gt::game::st_08A0C9E0::func_08A0DD40, gt::ReturnKind::Word);
GT_DECOMP(0x08A0DD5Cu, gt::game::st_08A0C9E0::func_08A0DD5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0DF10u, gt::game::st_08A0C9E0::func_08A0DF10, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E050u, gt::game::st_08A0C9E0::func_08A0E050, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E8D0u, gt::game::st_08A0C9E0::func_08A0E8D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0EA30u, gt::game::st_08A0C9E0::func_08A0EA30, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F030u, gt::game::st_08A0C9E0::func_08A0F030, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F7E8u, gt::game::st_08A0C9E0::func_08A0F7E8, gt::ReturnKind::Word);
