// Structured rewrites of functions from 08AD3C38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD3C38 {

using namespace gt::game::structured;

// Forwards (context, x) to 0x08AD3A14 when the global context at 0x08D404CC is set, otherwise answers -1.
void func_08AD3C38(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = word(rt, 0x08D404CCu);
    if (context == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x08AD3A14u, {context, argument(ctx, 0)});
}

// Forwards x to 0x08AD3A14 with the global context at 0x08D404CC and passes the result to 0x08AD39E4; answers 0 without a context.
void func_08AD3C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 x = argument(ctx, 0);
    const u32 context = word(rt, 0x08D404CCu);
    if (context == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08AD3A14u, {context, x});
    }
    tail_call(ctx, 0x08AD39E4u, {context, value});
}

// The first time the counter at 0x08D404D0 reaches 1: formats the number from 0x08AD354C(1) into a frame buffer, converts it to a
// 0x3C-byte block copied to the frame base, and stores the block's word at +0x20 into 0x08D404CC before calling 0x08AD3D7C.
void func_08AD3E70(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x490u);
    const u32 count = word(rt, 0x08D404D0u) + 1u;
    put(rt, 0x08D404D0u, count);
    if (count != 1u) {
        give(ctx, 0x08D40000u);  // the lui result still in v0
        return;
    }
    const u32 number = call(rt, ctx, 0x08AD354Cu, {1u});
    call(rt, ctx, guest::sprintf, {frame.at(0x40u), 0x08CB4A3Cu, number});
    call(rt, ctx, 0x08B10204u, {frame.at(0x440u), frame.at(0x40u), 1u});
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x440u + offset)));
    for (u32 offset = 0x30u; offset < 0x3Cu; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x440u + offset)));
    const u32 value = word(rt, frame.at(0x20u));
    put(rt, 0x08D404CCu, value);
    call(rt, ctx, 0x08AD3D7Cu, {value});
}

// Calls the callback's function pointer at +0xC with its argument at +0x10 and the callback itself, when the pointer is set.
void func_08AD4050(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = argument(ctx, 0);
    const u32 function = word(rt, callback + 0xCu);
    if (function != 0u) tail_call(ctx, function, {word(rt, callback + 0x10u), callback});
}

// Tail call to 0x08AD4FE8 with (1, 0xFFFF).
void func_08AD508C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD4FE8u, {1u, 0xFFFFu});
}

// If the flag byte at self+0x10C is set, clears it, calls 0x08B1FA64(0x08D40598, self+0x48) and tail calls 0x08AD8294(self).
void func_08AD5940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = u8_at(rt, self + 0x10Cu);
    if (flag == 0u) {
        give(ctx, flag);
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 0x10Cu, 0u);
        call(rt, ctx, 0x08B1FA64u, {0x08D40598u, self + 0x48u});
    }
    tail_call(ctx, 0x08AD8294u, {self});
}

// Tail call to 0x08AD5E4C with (0, 0xFFFF).
void func_08AD5E98(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD5E4Cu, {0u, 0xFFFFu});
}

// Tail call to 0x08AD5E4C with (1, 0xFFFF).
void func_08AD5EA4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD5E4Cu, {1u, 0xFFFFu});
}

// Releases each child pointer at +0x94, +0x84, +0x74, +0x64, +0x54, +0x44 and +0x34 of the object through 0x08B64654 when set,
// then tail calls 0x08AD690C with the object + 8.
void func_08AD6950(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(rt, object + offset);
            if (child != 0u) call(rt, ctx, 0x08B64654u, {child});
        }
    }
    tail_call(ctx, 0x08AD690Cu, {object + 8u});
}

// Same as 0x08AD6950: releases the seven child pointers of the object through 0x08B64654 and tail calls 0x08AD690C with object + 8.
void func_08AD6A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(rt, object + offset);
            if (child != 0u) call(rt, ctx, 0x08B64654u, {child});
        }
    }
    tail_call(ctx, 0x08AD690Cu, {object + 8u});
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
void func_08AD6BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put_float(rt, self + 0x30u, 1.0f);
    put(rt, self, 0x08CD6EE8u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(rt, self + offset, 0u);
    put16(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    give(ctx, 0x08CD6EE8u);
    give_float(ctx, 1.0f);
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
void func_08AD6C34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put_float(rt, self + 0x30u, 1.0f);
    put(rt, self, 0x08CD6EE8u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(rt, self + offset, 0u);
    put16(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    give(ctx, 0x08CD6EE8u);
    give_float(ctx, 1.0f);
}

} // namespace st_08AD3C38
} // namespace gt::game

GT_DECOMP(0x08AD3C38u, gt::game::st_08AD3C38::func_08AD3C38, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3C5Cu, gt::game::st_08AD3C38::func_08AD3C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3E70u, gt::game::st_08AD3C38::func_08AD3E70, gt::ReturnKind::Word);
GT_DECOMP(0x08AD4050u, gt::game::st_08AD3C38::func_08AD4050, gt::ReturnKind::Void);
GT_DECOMP(0x08AD508Cu, gt::game::st_08AD3C38::func_08AD508C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD5940u, gt::game::st_08AD3C38::func_08AD5940, gt::ReturnKind::Void);
GT_DECOMP(0x08AD5E98u, gt::game::st_08AD3C38::func_08AD5E98, gt::ReturnKind::Word);
GT_DECOMP(0x08AD5EA4u, gt::game::st_08AD3C38::func_08AD5EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6950u, gt::game::st_08AD3C38::func_08AD6950, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6A08u, gt::game::st_08AD3C38::func_08AD6A08, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6BD4u, gt::game::st_08AD3C38::func_08AD6BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6C34u, gt::game::st_08AD3C38::func_08AD6C34, gt::ReturnKind::Word);
