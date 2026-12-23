// Structured rewrites of functions from 089C12F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C12F4 {

using namespace gt::game::structured;

// Locks the mutex at self+0x2B0, fills a member at self+0x230 from `argument`, calls virtual slot 0x1C on the object at
// self+0x264 (with self+0x22C) when it exists, then unlocks the mutex as a tail call.
void func_089C12F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mutex = self + 0x2B0u;
    const u32 member = self + 0x22Cu;
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call(rt, ctx, guest::heap_lock, {mutex});
    call(rt, ctx, 0x08B855E0u, {self + 0x230u, value});
    const u32 object = word(rt, self + 0x264u);
    if (object != 0u) call_virtual(rt, ctx, object, 0x1Cu, {object, member});
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Stores `object` at self+0x78 and tail-calls 0x0896A35C(object, self+0x80, self+0x84, self+0x88, self+0x8C).
void func_089C172C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    put(rt, self + 0x78u, object);
    tail_call(ctx, 0x0896A35Cu, {object, self + 0x80u, self + 0x84u, self + 0x88u, self + 0x8Cu});
}

// Initializes the object at a0 with the class name 0x08CF6ED8 (0x08A0FD20) and tail-calls the cast/init 0x089C218C(a0, a1).
void func_089C2238(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    call(rt, ctx, 0x08A0FD20u, {out, 0x08CF6ED8u});
    tail_call(ctx, 0x089C218Cu, {out, source});
}

// If a2 is not null and 0x089660E8(a2) answers 0, tail-calls the virtual slot +0x1EC of a2 with (a2, a1, a0); otherwise
// returns 0.
void func_089C36D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    if (object != 0u && call(rt, ctx, 0x089660E8u, {object}) == 0u) {
        tail_call(ctx, word(rt, word(rt, object) + 0x1ECu), {object, source, self});
    }
    give(ctx, 0u);
}

// Scales f12 by 0.017453293 (0x3C8EFA35), asks 0x08B49F68 for a factor and adds factor * (self[0], self[4]) to
// (self[0xC], self[0x10]); f0 = factor * y.
void func_089C3CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const float scale = call_float(rt, ctx, 0x08B49F68u, {}, {psp_mul(float_argument(ctx, 0), float_of(0x3C8EFA35u))});
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float vx = float_at(rt, self + 0xCu);
    const float vy = float_at(rt, self + 0x10u);
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    put_float(rt, self + 0xCu, vx + dx);
    put_float(rt, self + 0x10u, vy + dy);
    give_float(ctx, dy);
}

// As 0x089C3CF0 with the offsets swapped: adds factor * (self[0xC], self[0x10]) to (self[0], self[4]); f0 = factor * y.
void func_089C3D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const float scale = call_float(rt, ctx, 0x08B49F68u, {}, {psp_mul(float_argument(ctx, 0), float_of(0x3C8EFA35u))});
    const float x = float_at(rt, self + 0xCu);
    const float y = float_at(rt, self + 0x10u);
    const float vx = float_at(rt, self);
    const float vy = float_at(rt, self + 4u);
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    put_float(rt, self, vx + dx);
    put_float(rt, self + 4u, vy + dy);
    give_float(ctx, dy);
}

// Constructor: base 0x089B0EAC(self), vtable 0x08CCD190, +0x180 = -1, +0x184 = 2, member at +0x188 initialized by 0x08AFB4B4,
// +0x25C = 0; then rounds the two floats at 0x08CDE760/0x08CDE764 to whole numbers and stores them at +0xC/+8 of the object
// pointed to by 0x08CF68E8. Leaves v0/v1 as the address high half / loaded target.
void func_089C5000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x089B0EACu, {self});
    put(rt, self, 0x08CCD190u);
    put(rt, self + 0x180u, 0xFFFFFFFFu);
    put(rt, self + 0x184u, 2u);
    call(rt, ctx, 0x08AFB4B4u, {self + 0x188u});
    put(rt, self + 0x25Cu, 0u);
    const s32 first_whole = gt::trunc_word(float_at(rt, 0x08CDE760u));
    const s32 second_whole = gt::trunc_word(float_at(rt, 0x08CDE764u));
    const u32 target = word(rt, 0x08CF68E8u);
    put_float(rt, target + 0xCu, static_cast<float>(first_whole));
    put_float(rt, target + 8u, static_cast<float>(second_whole));
    give(ctx, 0x08CF0000u);
}

} // namespace st_089C12F4
} // namespace gt::game

GT_DECOMP(0x089C12F4u, gt::game::st_089C12F4::func_089C12F4, gt::ReturnKind::Word);
GT_DECOMP(0x089C172Cu, gt::game::st_089C12F4::func_089C172C, gt::ReturnKind::Word);
GT_DECOMP(0x089C2238u, gt::game::st_089C12F4::func_089C2238, gt::ReturnKind::Void);
GT_DECOMP(0x089C36D4u, gt::game::st_089C12F4::func_089C36D4, gt::ReturnKind::Word);
GT_DECOMP(0x089C3CF0u, gt::game::st_089C12F4::func_089C3CF0, gt::ReturnKind::Word);
GT_DECOMP(0x089C3D4Cu, gt::game::st_089C12F4::func_089C3D4C, gt::ReturnKind::Word);
GT_DECOMP(0x089C5000u, gt::game::st_089C12F4::func_089C5000, gt::ReturnKind::Word);
