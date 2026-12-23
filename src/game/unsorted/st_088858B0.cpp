// Structured rewrites of functions from 088858B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088858B0 {

using namespace gt::game::structured;

// a0 = this, f12 = scale: 0x08885994(this->+0xC, this->+8), then finishes with the tail call 0x08884C80(this->+0xC, scale).
void func_08885B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08885994u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    {
        const u32 held = word(rt, self + 0xCu);
        frame.~GuestFrame();
        tail_call(ctx, 0x08884C80u, {held});
        (void)scale;  // the scale (f12) is passed on by the tail call's caller convention
    }
}

// a0 = this: destroys the members at +0x190 and +0x194 through their virtual +0x2C, runs the base teardown 0x08884B98,
// frees the blocks behind +0x188 and +0x184, releases the reference at +0x6C and finally destroys the sub-object at +0x50.
void func_08885CEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 member = word(rt, self + 0x190u);
    if (member != 0u) {
        call_virtual(rt, ctx, member, 0x2Cu, {member});
        put(rt, self + 0x190u, 0u);
    }
    member = word(rt, self + 0x194u);
    if (member != 0u) {
        call_virtual(rt, ctx, member, 0x2Cu, {member});
        put(rt, self + 0x194u, 0u);
    }
    call(rt, ctx, 0x08884B98u, {self});
    const u32 empty = 0x08D75298u;
    u32 block = word(rt, self + 0x188u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {block - 0xCu, frame.at(1u)});
        }
    }
    block = word(rt, self + 0x184u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {block - 0xCu, frame.at(0u)});
        }
    }
    release_block(rt, ctx, word(rt, self + 0x6Cu));
    put(rt, self + 0x50u, 0x08CC1798u);
    call(rt, ctx, 0x08AF86DCu, {self + 0x50u});
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 and finishes with the tail call 0x08B64654(this).
void func_08885E48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC16E8u);
    call(rt, ctx, 0x0888598Cu, {self});
    const u32 held = word(rt, self + 0xCu);
    if (held != 0u) {
        call(rt, ctx, 0x08885CECu, {held});
        call(rt, ctx, 0x08B64654u, {held});
    }
    put(rt, self + 0xCu, 0u);
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
    frame.~GuestFrame();
    tail_call(ctx, 0x08B64654u, {self});
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 (also left in v0).
void func_08885F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC16E8u);
    give(ctx, 0x08CC16E8u);
    call(rt, ctx, 0x0888598Cu, {self});
    const u32 held = word(rt, self + 0xCu);
    if (held != 0u) {
        call(rt, ctx, 0x08885CECu, {held});
        call(rt, ctx, 0x08B64654u, {held});
    }
    put(rt, self + 0xCu, 0u);
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Tail-calls the virtual method at vtable slot +0x18 of the member object at a0+4.
void func_08886EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x18u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Tail-calls the virtual method at vtable slot +0x1C of the member object at a0+4.
void func_08886EF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1Cu);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Tail-calls the virtual method at vtable slot +0x20 of the member object at a0+4.
void func_08886F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Tail-calls the virtual method at vtable slot +0x24 of the member object at a0+4.
void func_08886F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x24u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Tail-calls the virtual method at vtable slot +0x28 of the member object at a0+4.
void func_08886F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x28u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Tail-calls the virtual method at vtable slot +0x10 of the member object at a0+4.
void func_08886F5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x10u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Copies the pair 0x08887094(a1, a2) returns into *a0 (word and shared pointer), retaining the shared pointer; returns a0.
void func_08887180(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08887094u, {argument(ctx, 1), argument(ctx, 2)});
    const u32 source = given(ctx);
    put(rt, out, word(rt, source));
    const u32 shared = word(rt, source + 4u);
    put(rt, out + 4u, shared);
    retain_block(rt, ctx, shared);
    give(ctx, out);
}

} // namespace st_088858B0
} // namespace gt::game

GT_DECOMP(0x08885B50u, gt::game::st_088858B0::func_08885B50, gt::ReturnKind::Word);
GT_DECOMP(0x08885CECu, gt::game::st_088858B0::func_08885CEC, gt::ReturnKind::Word);
GT_DECOMP(0x08885E48u, gt::game::st_088858B0::func_08885E48, gt::ReturnKind::Word);
GT_DECOMP(0x08885F14u, gt::game::st_088858B0::func_08885F14, gt::ReturnKind::Word);
GT_DECOMP(0x08886EDCu, gt::game::st_088858B0::func_08886EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08886EF4u, gt::game::st_088858B0::func_08886EF4, gt::ReturnKind::Word);
GT_DECOMP(0x08886F0Cu, gt::game::st_088858B0::func_08886F0C, gt::ReturnKind::Word);
GT_DECOMP(0x08886F24u, gt::game::st_088858B0::func_08886F24, gt::ReturnKind::Word);
GT_DECOMP(0x08886F3Cu, gt::game::st_088858B0::func_08886F3C, gt::ReturnKind::Word);
GT_DECOMP(0x08886F5Cu, gt::game::st_088858B0::func_08886F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08887180u, gt::game::st_088858B0::func_08887180, gt::ReturnKind::Word);
