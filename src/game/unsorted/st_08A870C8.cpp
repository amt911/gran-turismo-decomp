// Structured rewrites of functions from 08A870C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A870C8 {

using namespace gt::game::structured;

// Calls 0x08A76AA0 on a stack slot, then calls the object at a0+0x14's vtable slot +0x38 with the slot (and a null
// object hits the 0x08A5BB7C check), and destroys the slot with 0x08A5B9EC.
void func_08A870C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const u32 object = word(rt, holder + 0x14u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB190Cu});
    call_virtual(rt, ctx, object, 0x38u, {object, frame.at(0u), 0u, 0u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Constructor: runs 0x08A76ACC(this, value), stores the float value at +0x14 and the vtable 0x08CBBF20 at +0; v0 = vtable.
void func_08A876C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self}, {value});
    put_float(rt, self + 0x14u, value);
    put(rt, self, 0x08CBBF20u);
    give(ctx, 0x08CBBF20u);
}

// If dst != src, calls 0x08A781D4(dst, src) and copies the float at src+0x14 to dst+0x14 (f0 = it); returns dst.
void func_08A877D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (dst != src) {
        call(rt, ctx, 0x08A781D4u, {dst, src});
        const float value = float_at(rt, src + 0x14u);
        give_float(ctx, value);
        put_float(rt, dst + 0x14u, value);
    }
    give(ctx, dst);
}

// Adds 1.0 to the float at self+0x14 (stored back), fills the slot with 0x08A87EEC(slot, f12), releases arg1 if it is
// not the slot (0x08A5BAD8(arg1, slot)), then destroys the slot (0x08A5B9EC).
void func_08A88838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, self);
    const float value = float_at(rt, self + 0x14u) + 1.0f;
    put_float(rt, self + 0x14u, value);
    call(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
    if (arg1 != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {arg1, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Subtracts 1.0 from the float at self+0x14 (stored back), fills the slot with 0x08A87EEC(slot, f12), releases arg1 if it
// is not the slot (0x08A5BAD8(arg1, slot)), then destroys the slot (0x08A5B9EC).
void func_08A88894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, self);
    const float value = float_at(rt, self + 0x14u) - 1.0f;
    put_float(rt, self + 0x14u, value);
    call(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
    if (arg1 != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {arg1, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Copies out = 0x08A76AB4(out, 0x08CF6ED8) then tail-calls 0x08A899F4(out, source).
void func_08A89AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A899F4u, {out, source});
}

// Constructor: calls 0x08A5CFB8(object, 0x08CF6FDC), sets vtable 0x08CD3438 at +0, 0x08A76ABC(object+0x18, value), then
// tail-calls 0x08A76ABC(object+0x1C, last).
void func_08A8A214(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5CFB8u, {object, 0x08CF6FDCu});
        put(rt, object, 0x08CD3438u);
        call(rt, ctx, 0x08A76ABCu, {object + 0x18u, value});
    }
    tail_call(ctx, 0x08A76ABCu, {object + 0x1Cu, last});
}

// Constructor: calls 0x08A5CFB8(object, 0x08CF6FDC), sets vtable 0x08CD3438 at +0, 0x08A76ABC(object+0x18, value), then
// tail-calls 0x08A76ABC(object+0x1C, last).
void func_08A8A278(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5CFB8u, {object, 0x08CF6FDCu});
        put(rt, object, 0x08CD3438u);
        call(rt, ctx, 0x08A76ABCu, {object + 0x18u, value});
    }
    tail_call(ctx, 0x08A76ABCu, {object + 0x1Cu, last});
}

// Sets the vtable 0x08CD3438 at this+0, destroys the holders at this+0x1C and this+0x18 (0x08A5B9EC), then tail-calls
// 0x08A5D354(this).
void func_08A8A690(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD3438u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x1Cu});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x18u});
    }
    tail_call(ctx, 0x08A5D354u, {self});
}

// Copies out = 0x08A76AB4(out, 0x08CF6ED8) then tail-calls 0x08A8ADC0(out, source).
void func_08A8AE70(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A8ADC0u, {out, source});
}

} // namespace st_08A870C8
} // namespace gt::game

GT_DECOMP(0x08A870C8u, gt::game::st_08A870C8::func_08A870C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A876C8u, gt::game::st_08A870C8::func_08A876C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A877D0u, gt::game::st_08A870C8::func_08A877D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A88838u, gt::game::st_08A870C8::func_08A88838, gt::ReturnKind::Word);
GT_DECOMP(0x08A88894u, gt::game::st_08A870C8::func_08A88894, gt::ReturnKind::Word);
GT_DECOMP(0x08A89AA0u, gt::game::st_08A870C8::func_08A89AA0, gt::ReturnKind::Void);
GT_DECOMP(0x08A8A214u, gt::game::st_08A870C8::func_08A8A214, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A278u, gt::game::st_08A870C8::func_08A8A278, gt::ReturnKind::Word);
GT_DECOMP(0x08A8A690u, gt::game::st_08A870C8::func_08A8A690, gt::ReturnKind::Word);
GT_DECOMP(0x08A8AE70u, gt::game::st_08A870C8::func_08A8AE70, gt::ReturnKind::Void);
